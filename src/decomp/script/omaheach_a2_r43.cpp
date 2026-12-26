// script / OMAHEACH mission section, agent 2 round 43: omaheach level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_omaheach_ObjectiveAddLocalizedWithPosition_ObjectiveCurrent_active (00694410): calls the script interface's GScr_ObjectiveAddLocalizedWithPosition ("active"), the script interface's GScr_ObjectiveCurrent, ScrWait_NotifyName ("objective_complete_1"), the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveAddLocalizedWithPosition ("active"), the script interface's GScr_ObjectiveCurrent, ScrWait_NotifyName ("objective_complete_2"), the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveAddLocalizedWithPosition ("active"), the script interface's GScr_ObjectiveCurrent, ScrWait_NotifyName ("objective_complete_3"), the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveAddLocalizedWithPosition ("active"), the script interface's GScr_ObjectiveCurrent, ScrWait_NotifyName ("objective_complete_4"), the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveAddLocalizedWithPosition ("active"), the script interface's GScr_ObjectiveCurrent, ScrWait_NotifyName ("objective_complete_5"), the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveAddLocalizedWithPosition ("active"), the script interface's GScr_ObjectiveCurrent, ScrWait_NotifyName ("objective_complete_6"), the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveAddLocalizedWithPosition ("active"), the script interface's GScr_ObjectiveCurrent, ScrWait_NotifyName ("objective_complete_7"), the script interface's Scr_SetObjectiveState ("done"); in an SEH frame, its script strings released
void BroLvl_omaheach_ObjectiveAddLocalizedWithPosition_ObjectiveCurrent_active(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00694410 push 0xFFFFFFFF
    Push(c, 0x35B8CCu);  // 00694412 push 0x35B8CC
    c.eax = R32(c.fs_base);  // 00694417 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069441D push eax
    W32(c.fs_base, c.esp);  // 0069441E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00694425 sub esp, 0x20
    c.eax = R32(0x921F94u);  // 00694428 mov eax, [0x00921F94]
    Push(c, c.esi);  // 0069442D push esi
    Push(c, 0x83AECCu);  // 0069442E push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 00694433 lea ecx, [esp+0x08]
    W32(c.eax + 0x850u, 0x1u);  // 00694437 mov dword ptr [eax+0x850], 0x01
    CallAt(c, 0x0011EB50, 0x00694446);  // 00694441 call 0x0011EB50
    LoadSS(c, 0, R32(0x815D54u));  // 00694446 movss xmm0, dword ptr [0x00815D54]
    c.ecx = R32(0x921F94u);  // 0069444E mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x850u);  // 00694454 mov eax, [ecx+0x850]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0069445A movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x815D50u));  // 00694460 movss xmm0, dword ptr [0x00815D50]
    c.edx = R32(c.esp + 0xCu);  // 00694468 mov edx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0069446C movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 00694472 mov ecx, [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 00694476 xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.edx);  // 00694479 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 0069447D mov [esp+0x1C], ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00694481 movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 00694487 mov edx, [esp+0x14]
    c.ecx = c.esp + 0x18u;  // 0069448B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0069448F push ecx
    W32(c.esp + 0x24u, c.edx);  // 00694490 mov [esp+0x24], edx
    Push(c, 0x9573AA59u);  // 00694494 push 0x9573AA59
    c.edx = c.esp + 0xCu;  // 00694499 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0069449D push edx
    Push(c, c.eax);  // 0069449E push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 0069449F mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9222B4u), 0x006944AD);  // 006944A7 call [0x009222B4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006944AD or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006944B0 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006944B3 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 006944B7 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006944C0);  // 006944BB call 0x0011D640
    c.eax = R32(0x921F94u);  // 006944C0 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x850u);  // 006944C5 mov eax, [eax+0x850]
    Push(c, c.eax);  // 006944CB push eax
    CallAt(c, R32(0x9222D0u), 0x006944D2);  // 006944CC call [0x009222D0]
    c.eax = R32(0x921F94u);  // 006944D2 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006944D7 add esp, 0x04
    if (c.eax != 0) {  // 006944DC jz 0x006944E3
        c.ecx = c.eax + 0x4u;  // 006944DE lea ecx, [eax+0x04]
        goto loc_006944E5;  // 006944E1 jmp 0x006944E5
    }
    c.ecx = 0u;  // 006944E3 xor ecx, ecx
loc_006944E5:
    Push(c, 0x815D38u);  // 006944E5 push 0x815D38
    Push(c, c.ecx);  // 006944EA push ecx
    c.ecx = R32(c.ecx);  // 006944EB mov ecx, [ecx]
    c.eax = c.esp;  // 006944ED mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006944EF mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006944F3 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006944FA);  // 006944F5 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006944FA add esp, 0x08
    Push(c, 0x83AE34u);  // 006944FD push 0x83AE34
    c.ecx = c.esp + 0x8u;  // 00694502 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0069450B);  // 00694506 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 0069450B mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 00694511 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x4u;  // 00694517 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0069451B push ecx
    Push(c, c.eax);  // 0069451C push eax
    W32(c.esp + 0x34u, 0x1u);  // 0069451D mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9222BCu), 0x0069452B);  // 00694525 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0069452B add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0069452E lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 00694532 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0069453B);  // 00694536 call 0x0011D640
    c.eax = R32(0x921F94u);  // 0069453B mov eax, [0x00921F94]
    W32(c.eax + 0x850u, R32(c.eax + 0x850u) + 1u);  // 00694540 inc [eax+0x850]
    Push(c, 0x83AECCu);  // 00694546 push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 0069454B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00694554);  // 0069454F call 0x0011EB50
    LoadSS(c, 0, R32(0x815D54u));  // 00694554 movss xmm0, dword ptr [0x00815D54]
    c.edx = R32(0x921F94u);  // 0069455C mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 00694562 mov eax, [edx+0x850]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00694568 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x815D50u));  // 0069456E movss xmm0, dword ptr [0x00815D50]
    c.ecx = R32(c.esp + 0xCu);  // 00694576 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0069457A movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 00694580 mov edx, [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 00694584 xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.ecx);  // 00694587 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 0069458B mov [esp+0x1C], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0069458F movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 00694595 mov ecx, [esp+0x14]
    c.edx = c.esp + 0x18u;  // 00694599 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0069459D push edx
    W32(c.esp + 0x24u, c.ecx);  // 0069459E mov [esp+0x24], ecx
    Push(c, 0x3CCD3322u);  // 006945A2 push 0x3CCD3322
    c.ecx = c.esp + 0xCu;  // 006945A7 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006945AB push ecx
    Push(c, c.eax);  // 006945AC push eax
    W32(c.esp + 0x3Cu, 0x2u);  // 006945AD mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9222B4u), 0x006945BB);  // 006945B5 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 006945BB add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006945BE lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 006945C2 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006945CB);  // 006945C6 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006945CB mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006945D1 mov eax, [edx+0x850]
    Push(c, c.eax);  // 006945D7 push eax
    CallAt(c, R32(0x9222D0u), 0x006945DE);  // 006945D8 call [0x009222D0]
    c.eax = R32(0x921F94u);  // 006945DE mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006945E3 add esp, 0x04
    if (c.eax != 0) {  // 006945E8 jz 0x006945EF
        c.ecx = c.eax + 0x4u;  // 006945EA lea ecx, [eax+0x04]
        goto loc_006945F1;  // 006945ED jmp 0x006945F1
    }
    c.ecx = 0u;  // 006945EF xor ecx, ecx
loc_006945F1:
    Push(c, 0x815D20u);  // 006945F1 push 0x815D20
    Push(c, c.ecx);  // 006945F6 push ecx
    c.ecx = R32(c.ecx);  // 006945F7 mov ecx, [ecx]
    c.eax = c.esp;  // 006945F9 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006945FB mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006945FF mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00694606);  // 00694601 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00694606 add esp, 0x08
    Push(c, 0x83AE34u);  // 00694609 push 0x83AE34
    c.ecx = c.esp + 0x8u;  // 0069460E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00694617);  // 00694612 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 00694617 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 0069461D mov eax, [edx+0x850]
    c.ecx = c.esp + 0x4u;  // 00694623 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00694627 push ecx
    Push(c, c.eax);  // 00694628 push eax
    W32(c.esp + 0x34u, 0x3u);  // 00694629 mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9222BCu), 0x00694637);  // 00694631 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00694637 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0069463A lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 0069463E mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00694647);  // 00694642 call 0x0011D640
    c.eax = R32(0x921F94u);  // 00694647 mov eax, [0x00921F94]
    W32(c.eax + 0x850u, R32(c.eax + 0x850u) + 1u);  // 0069464C inc [eax+0x850]
    Push(c, 0x83AECCu);  // 00694652 push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 00694657 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00694660);  // 0069465B call 0x0011EB50
    LoadSS(c, 0, R32(0x815D1Cu));  // 00694660 movss xmm0, dword ptr [0x00815D1C]
    c.edx = R32(0x921F94u);  // 00694668 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 0069466E mov eax, [edx+0x850]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00694674 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x815D18u));  // 0069467A movss xmm0, dword ptr [0x00815D18]
    c.ecx = R32(c.esp + 0xCu);  // 00694682 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00694686 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 0069468C mov edx, [esp+0x10]
    LoadSS(c, 0, R32(0x815D14u));  // 00694690 movss xmm0, dword ptr [0x00815D14]
    W32(c.esp + 0x18u, c.ecx);  // 00694698 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 0069469C mov [esp+0x1C], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006946A0 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 006946A6 mov ecx, [esp+0x14]
    c.edx = c.esp + 0x18u;  // 006946AA lea edx, [esp+0x18]
    Push(c, c.edx);  // 006946AE push edx
    W32(c.esp + 0x24u, c.ecx);  // 006946AF mov [esp+0x24], ecx
    Push(c, 0xA988A0A2u);  // 006946B3 push 0xA988A0A2
    c.ecx = c.esp + 0xCu;  // 006946B8 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006946BC push ecx
    Push(c, c.eax);  // 006946BD push eax
    W32(c.esp + 0x3Cu, 0x4u);  // 006946BE mov dword ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x9222B4u), 0x006946CC);  // 006946C6 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 006946CC add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006946CF lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 006946D3 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006946DC);  // 006946D7 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006946DC mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006946E2 mov eax, [edx+0x850]
    Push(c, c.eax);  // 006946E8 push eax
    CallAt(c, R32(0x9222D0u), 0x006946EF);  // 006946E9 call [0x009222D0]
    c.eax = R32(0x921F94u);  // 006946EF mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006946F4 add esp, 0x04
    if (c.eax != 0) {  // 006946F9 jz 0x00694700
        c.ecx = c.eax + 0x4u;  // 006946FB lea ecx, [eax+0x04]
        goto loc_00694702;  // 006946FE jmp 0x00694702
    }
    c.ecx = 0u;  // 00694700 xor ecx, ecx
loc_00694702:
    Push(c, 0x815CFCu);  // 00694702 push 0x815CFC
    Push(c, c.ecx);  // 00694707 push ecx
    c.ecx = R32(c.ecx);  // 00694708 mov ecx, [ecx]
    c.eax = c.esp;  // 0069470A mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0069470C mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00694710 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00694717);  // 00694712 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00694717 add esp, 0x08
    Push(c, 0x83AE34u);  // 0069471A push 0x83AE34
    c.ecx = c.esp + 0x8u;  // 0069471F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00694728);  // 00694723 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 00694728 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 0069472E mov eax, [edx+0x850]
    c.ecx = c.esp + 0x4u;  // 00694734 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00694738 push ecx
    Push(c, c.eax);  // 00694739 push eax
    W32(c.esp + 0x34u, 0x5u);  // 0069473A mov dword ptr [esp+0x34], 0x05
    CallAt(c, R32(0x9222BCu), 0x00694748);  // 00694742 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00694748 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0069474B lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 0069474F mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00694758);  // 00694753 call 0x0011D640
    c.eax = R32(0x921F94u);  // 00694758 mov eax, [0x00921F94]
    W32(c.eax + 0x850u, R32(c.eax + 0x850u) + 1u);  // 0069475D inc [eax+0x850]
    Push(c, 0x83AECCu);  // 00694763 push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 00694768 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00694771);  // 0069476C call 0x0011EB50
    LoadSS(c, 0, R32(0x815D1Cu));  // 00694771 movss xmm0, dword ptr [0x00815D1C]
    c.edx = R32(0x921F94u);  // 00694779 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 0069477F mov eax, [edx+0x850]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00694785 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x815D18u));  // 0069478B movss xmm0, dword ptr [0x00815D18]
    c.ecx = R32(c.esp + 0xCu);  // 00694793 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00694797 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 0069479D mov edx, [esp+0x10]
    LoadSS(c, 0, R32(0x815D14u));  // 006947A1 movss xmm0, dword ptr [0x00815D14]
    W32(c.esp + 0x18u, c.ecx);  // 006947A9 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 006947AD mov [esp+0x1C], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006947B1 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 006947B7 mov ecx, [esp+0x14]
    c.edx = c.esp + 0x18u;  // 006947BB lea edx, [esp+0x18]
    Push(c, c.edx);  // 006947BF push edx
    W32(c.esp + 0x24u, c.ecx);  // 006947C0 mov [esp+0x24], ecx
    Push(c, 0xE2E178AFu);  // 006947C4 push 0xE2E178AF
    c.ecx = c.esp + 0xCu;  // 006947C9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006947CD push ecx
    Push(c, c.eax);  // 006947CE push eax
    W32(c.esp + 0x3Cu, 0x6u);  // 006947CF mov dword ptr [esp+0x3C], 0x06
    CallAt(c, R32(0x9222B4u), 0x006947DD);  // 006947D7 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 006947DD add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006947E0 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 006947E4 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006947ED);  // 006947E8 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006947ED mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006947F3 mov eax, [edx+0x850]
    Push(c, c.eax);  // 006947F9 push eax
    CallAt(c, R32(0x9222D0u), 0x00694800);  // 006947FA call [0x009222D0]
    c.eax = R32(0x921F94u);  // 00694800 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 00694805 add esp, 0x04
    if (c.eax != 0) {  // 0069480A jz 0x00694811
        c.ecx = c.eax + 0x4u;  // 0069480C lea ecx, [eax+0x04]
        goto loc_00694813;  // 0069480F jmp 0x00694813
    }
    c.ecx = 0u;  // 00694811 xor ecx, ecx
loc_00694813:
    Push(c, 0x815CE4u);  // 00694813 push 0x815CE4
    Push(c, c.ecx);  // 00694818 push ecx
    c.ecx = R32(c.ecx);  // 00694819 mov ecx, [ecx]
    c.eax = c.esp;  // 0069481B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0069481D mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00694821 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00694828);  // 00694823 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00694828 add esp, 0x08
    Push(c, 0x83AE34u);  // 0069482B push 0x83AE34
    c.ecx = c.esp + 0x8u;  // 00694830 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00694839);  // 00694834 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 00694839 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 0069483F mov eax, [edx+0x850]
    c.ecx = c.esp + 0x4u;  // 00694845 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00694849 push ecx
    Push(c, c.eax);  // 0069484A push eax
    W32(c.esp + 0x34u, 0x7u);  // 0069484B mov dword ptr [esp+0x34], 0x07
    CallAt(c, R32(0x9222BCu), 0x00694859);  // 00694853 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00694859 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0069485C lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 00694860 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00694869);  // 00694864 call 0x0011D640
    c.eax = R32(0x921F94u);  // 00694869 mov eax, [0x00921F94]
    W32(c.eax + 0x850u, R32(c.eax + 0x850u) + 1u);  // 0069486E inc [eax+0x850]
    Push(c, 0x83AECCu);  // 00694874 push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 00694879 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00694882);  // 0069487D call 0x0011EB50
    LoadSS(c, 0, R32(0x815CE0u));  // 00694882 movss xmm0, dword ptr [0x00815CE0]
    c.edx = R32(0x921F94u);  // 0069488A mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 00694890 mov eax, [edx+0x850]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00694896 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x815CDCu));  // 0069489C movss xmm0, dword ptr [0x00815CDC]
    c.ecx = R32(c.esp + 0xCu);  // 006948A4 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006948A8 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 006948AE mov edx, [esp+0x10]
    LoadSS(c, 0, R32(0x813D64u));  // 006948B2 movss xmm0, dword ptr [0x00813D64]
    W32(c.esp + 0x18u, c.ecx);  // 006948BA mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 006948BE mov [esp+0x1C], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006948C2 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 006948C8 mov ecx, [esp+0x14]
    c.edx = c.esp + 0x18u;  // 006948CC lea edx, [esp+0x18]
    Push(c, c.edx);  // 006948D0 push edx
    W32(c.esp + 0x24u, c.ecx);  // 006948D1 mov [esp+0x24], ecx
    Push(c, 0x71E7ECE1u);  // 006948D5 push 0x71E7ECE1
    c.ecx = c.esp + 0xCu;  // 006948DA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006948DE push ecx
    Push(c, c.eax);  // 006948DF push eax
    W32(c.esp + 0x3Cu, 0x8u);  // 006948E0 mov dword ptr [esp+0x3C], 0x08
    CallAt(c, R32(0x9222B4u), 0x006948EE);  // 006948E8 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 006948EE add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006948F1 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 006948F5 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006948FE);  // 006948F9 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006948FE mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 00694904 mov eax, [edx+0x850]
    Push(c, c.eax);  // 0069490A push eax
    CallAt(c, R32(0x9222D0u), 0x00694911);  // 0069490B call [0x009222D0]
    c.eax = R32(0x921F94u);  // 00694911 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 00694916 add esp, 0x04
    if (c.eax != 0) {  // 0069491B jz 0x00694922
        c.ecx = c.eax + 0x4u;  // 0069491D lea ecx, [eax+0x04]
        goto loc_00694924;  // 00694920 jmp 0x00694924
    }
    c.ecx = 0u;  // 00694922 xor ecx, ecx
loc_00694924:
    Push(c, 0x815CC4u);  // 00694924 push 0x815CC4
    Push(c, c.ecx);  // 00694929 push ecx
    c.ecx = R32(c.ecx);  // 0069492A mov ecx, [ecx]
    c.eax = c.esp;  // 0069492C mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0069492E mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00694932 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00694939);  // 00694934 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00694939 add esp, 0x08
    Push(c, 0x83AE34u);  // 0069493C push 0x83AE34
    c.ecx = c.esp + 0x8u;  // 00694941 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0069494A);  // 00694945 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 0069494A mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 00694950 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x4u;  // 00694956 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0069495A push ecx
    Push(c, c.eax);  // 0069495B push eax
    W32(c.esp + 0x34u, 0x9u);  // 0069495C mov dword ptr [esp+0x34], 0x09
    CallAt(c, R32(0x9222BCu), 0x0069496A);  // 00694964 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0069496A add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0069496D lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 00694971 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0069497A);  // 00694975 call 0x0011D640
    c.eax = R32(0x921F94u);  // 0069497A mov eax, [0x00921F94]
    W32(c.eax + 0x850u, R32(c.eax + 0x850u) + 1u);  // 0069497F inc [eax+0x850]
    Push(c, 0x83AECCu);  // 00694985 push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 0069498A lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00694993);  // 0069498E call 0x0011EB50
    LoadSS(c, 0, R32(0x815CC0u));  // 00694993 movss xmm0, dword ptr [0x00815CC0]
    c.edx = R32(0x921F94u);  // 0069499B mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006949A1 mov eax, [edx+0x850]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006949A7 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x815CBCu));  // 006949AD movss xmm0, dword ptr [0x00815CBC]
    c.ecx = R32(c.esp + 0xCu);  // 006949B5 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006949B9 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 006949BF mov edx, [esp+0x10]
    LoadSS(c, 0, R32(0x815CB8u));  // 006949C3 movss xmm0, dword ptr [0x00815CB8]
    W32(c.esp + 0x18u, c.ecx);  // 006949CB mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 006949CF mov [esp+0x1C], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006949D3 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 006949D9 mov ecx, [esp+0x14]
    c.edx = c.esp + 0x18u;  // 006949DD lea edx, [esp+0x18]
    Push(c, c.edx);  // 006949E1 push edx
    W32(c.esp + 0x24u, c.ecx);  // 006949E2 mov [esp+0x24], ecx
    Push(c, 0x2681968u);  // 006949E6 push 0x2681968
    c.ecx = c.esp + 0xCu;  // 006949EB lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006949EF push ecx
    Push(c, c.eax);  // 006949F0 push eax
    W32(c.esp + 0x3Cu, 0xAu);  // 006949F1 mov dword ptr [esp+0x3C], 0x0A
    CallAt(c, R32(0x9222B4u), 0x006949FF);  // 006949F9 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 006949FF add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00694A02 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 00694A06 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00694A0F);  // 00694A0A call 0x0011D640
    c.edx = R32(0x921F94u);  // 00694A0F mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 00694A15 mov eax, [edx+0x850]
    Push(c, c.eax);  // 00694A1B push eax
    CallAt(c, R32(0x9222D0u), 0x00694A22);  // 00694A1C call [0x009222D0]
    c.eax = R32(0x921F94u);  // 00694A22 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 00694A27 add esp, 0x04
    if (c.eax != 0) {  // 00694A2C jz 0x00694A33
        c.ecx = c.eax + 0x4u;  // 00694A2E lea ecx, [eax+0x04]
        goto loc_00694A35;  // 00694A31 jmp 0x00694A35
    }
    c.ecx = 0u;  // 00694A33 xor ecx, ecx
loc_00694A35:
    Push(c, 0x815CA0u);  // 00694A35 push 0x815CA0
    Push(c, c.ecx);  // 00694A3A push ecx
    c.ecx = R32(c.ecx);  // 00694A3B mov ecx, [ecx]
    c.eax = c.esp;  // 00694A3D mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00694A3F mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00694A43 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00694A4A);  // 00694A45 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00694A4A add esp, 0x08
    Push(c, 0x83AE34u);  // 00694A4D push 0x83AE34
    c.ecx = c.esp + 0x8u;  // 00694A52 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00694A5B);  // 00694A56 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 00694A5B mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 00694A61 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x4u;  // 00694A67 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00694A6B push ecx
    Push(c, c.eax);  // 00694A6C push eax
    W32(c.esp + 0x34u, 0xBu);  // 00694A6D mov dword ptr [esp+0x34], 0x0B
    CallAt(c, R32(0x9222BCu), 0x00694A7B);  // 00694A75 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00694A7B add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00694A7E lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 00694A82 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00694A8B);  // 00694A86 call 0x0011D640
    c.eax = R32(0x921F94u);  // 00694A8B mov eax, [0x00921F94]
    W32(c.eax + 0x850u, R32(c.eax + 0x850u) + 1u);  // 00694A90 inc [eax+0x850]
    Push(c, 0x83AECCu);  // 00694A96 push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 00694A9B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00694AA4);  // 00694A9F call 0x0011EB50
    LoadSS(c, 0, R32(0x815C9Cu));  // 00694AA4 movss xmm0, dword ptr [0x00815C9C]
    c.edx = R32(0x921F94u);  // 00694AAC mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 00694AB2 mov eax, [edx+0x850]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00694AB8 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x815C98u));  // 00694ABE movss xmm0, dword ptr [0x00815C98]
    c.ecx = R32(c.esp + 0xCu);  // 00694AC6 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00694ACA movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 00694AD0 mov edx, [esp+0x10]
    LoadSS(c, 0, R32(0x815C94u));  // 00694AD4 movss xmm0, dword ptr [0x00815C94]
    W32(c.esp + 0x18u, c.ecx);  // 00694ADC mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 00694AE0 mov [esp+0x1C], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00694AE4 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 00694AEA mov ecx, [esp+0x14]
    c.edx = c.esp + 0x18u;  // 00694AEE lea edx, [esp+0x18]
    Push(c, c.edx);  // 00694AF2 push edx
    W32(c.esp + 0x24u, c.ecx);  // 00694AF3 mov [esp+0x24], ecx
    Push(c, 0xF5A7D628u);  // 00694AF7 push 0xF5A7D628
    c.ecx = c.esp + 0xCu;  // 00694AFC lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00694B00 push ecx
    Push(c, c.eax);  // 00694B01 push eax
    W32(c.esp + 0x3Cu, 0xCu);  // 00694B02 mov dword ptr [esp+0x3C], 0x0C
    CallAt(c, R32(0x9222B4u), 0x00694B10);  // 00694B0A call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 00694B10 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00694B13 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 00694B17 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00694B20);  // 00694B1B call 0x0011D640
    c.edx = R32(0x921F94u);  // 00694B20 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 00694B26 mov eax, [edx+0x850]
    Push(c, c.eax);  // 00694B2C push eax
    CallAt(c, R32(0x9222D0u), 0x00694B33);  // 00694B2D call [0x009222D0]
    c.eax = R32(0x921F94u);  // 00694B33 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 00694B38 add esp, 0x04
    if (c.eax != 0) {  // 00694B3D jz 0x00694B44
        c.ecx = c.eax + 0x4u;  // 00694B3F lea ecx, [eax+0x04]
        goto loc_00694B46;  // 00694B42 jmp 0x00694B46
    }
    c.ecx = 0u;  // 00694B44 xor ecx, ecx
loc_00694B46:
    Push(c, 0x815C7Cu);  // 00694B46 push 0x815C7C
    Push(c, c.ecx);  // 00694B4B push ecx
    c.ecx = R32(c.ecx);  // 00694B4C mov ecx, [ecx]
    c.eax = c.esp;  // 00694B4E mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00694B50 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00694B54 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00694B5B);  // 00694B56 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00694B5B add esp, 0x08
    Push(c, 0x83AE34u);  // 00694B5E push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 00694B63 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00694B6C);  // 00694B67 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 00694B6C mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 00694B72 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x8u;  // 00694B78 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00694B7C push ecx
    Push(c, c.eax);  // 00694B7D push eax
    W32(c.esp + 0x34u, 0xDu);  // 00694B7E mov dword ptr [esp+0x34], 0x0D
    CallAt(c, R32(0x9222BCu), 0x00694B8C);  // 00694B86 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00694B8C add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00694B8F lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, c.esi);  // 00694B93 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00694B9C);  // 00694B97 call 0x0011D640
    c.eax = R32(0x921F94u);  // 00694B9C mov eax, [0x00921F94]
    W32(c.eax + 0x850u, R32(c.eax + 0x850u) + 1u);  // 00694BA1 inc [eax+0x850]
    c.ecx = R32(c.esp + 0x24u);  // 00694BA7 mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 00694BAB mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00694BB2 pop esi
    c.esp = c.esp + 0x2Cu;  // 00694BB3 add esp, 0x2C
    return Ret(c);  // 00694BB6 ret
}

// BroLvl_omaha_beach_Bunker1Explosion (006AAF00): calls the script interface's GScr_GetEntArray ("bunker1_anim1"), the script interface's GScr_GetEntArray ("bunker1_anim2"), the script interface's GScr_GetEntArray ("bunker1_anim3"), the script interface's GScr_GetEntArray ("bunker1_anim4"), the script interface's GScr_GetEntArray ("bunker1_left_delete"), the script interface's GScr_GetEntArray ("depot_exp", "origin_bunker_1_exp"), the script interface's GScr_PlaySound, the script interface's GScr_GetEntArray ("fire_fuel_a150_xxlg_a", "origin_bunker_1_exp"), the script interface's GScr_PlaySound, the script interface's GScr_GetEntArray ("Building_explo", "origin_bunker_1_exp"), the script interface's GScr_PlaySound, Scr_GetEntArray ("building_1_squad_1_guy"), DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, BroScr_DeathPhysicsLaunchNoForce, the script interface's GScr_SetEntFlag400, the script interface's GScr_MoverNotSolid, the script interface's GScr_UseAnimTree ("omaha_depot_bunkers"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's GScr_UseAnimTree ("omaha_depot_bunkers"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's GScr_UseAnimTree ("omaha_depot_bunkers"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's GScr_UseAnimTree ("omaha_depot_bunkers"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's GScr_GetEntArray ("bunker1_rubbleleft"), the script interface's Ent_ClearFlag400, the script interface's GScr_GetEntArray ("bunker1_rubbleleft"), the script interface's ScriptEnt_SetSolid, Scr_Free; in an SEH frame, its script strings released
void BroLvl_omaha_beach_Bunker1Explosion(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006AAF00 push 0xFFFFFFFF
    Push(c, 0x35D39Cu);  // 006AAF02 push 0x35D39C
    c.eax = R32(c.fs_base);  // 006AAF07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006AAF0D push eax
    W32(c.fs_base, c.esp);  // 006AAF0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 006AAF15 sub esp, 0x50
    Push(c, c.ebx);  // 006AAF18 push ebx
    Push(c, c.ebp);  // 006AAF19 push ebp
    Push(c, c.esi);  // 006AAF1A push esi
    Push(c, c.edi);  // 006AAF1B push edi
    Push(c, 0x81789Cu);  // 006AAF1C push 0x81789C
    c.ecx = c.esp + 0x18u;  // 006AAF21 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AAF2A);  // 006AAF25 call 0x0011EB50
    Push(c, 0x0u);  // 006AAF2A push 0x00
    Push(c, 0x0u);  // 006AAF2C push 0x00
    Push(c, 0x0u);  // 006AAF2E push 0x00
    c.eax = c.esp + 0x20u;  // 006AAF30 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006AAF34 push 0xD786B4C
    Push(c, c.eax);  // 006AAF39 push eax
    W32(c.esp + 0x7Cu, 0x0u);  // 006AAF3A mov dword ptr [esp+0x7C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006AAF48);  // 006AAF42 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006AAF48 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006AAF4B add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AAF4E lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006AAF52 mov esi, eax
    W32(c.esp + 0x68u, c.ebx);  // 006AAF54 mov [esp+0x68], ebx
    CallAt(c, 0x0011D640, 0x006AAF5D);  // 006AAF58 call 0x0011D640
    Push(c, 0x81788Cu);  // 006AAF5D push 0x81788C
    c.ecx = c.esp + 0x18u;  // 006AAF62 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AAF6B);  // 006AAF66 call 0x0011EB50
    Push(c, 0x0u);  // 006AAF6B push 0x00
    Push(c, 0x0u);  // 006AAF6D push 0x00
    Push(c, 0x0u);  // 006AAF6F push 0x00
    c.ecx = c.esp + 0x20u;  // 006AAF71 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006AAF75 push 0xD786B4C
    Push(c, c.ecx);  // 006AAF7A push ecx
    W32(c.esp + 0x7Cu, 0x1u);  // 006AAF7B mov dword ptr [esp+0x7C], 0x01
    CallAt(c, R32(0x9221C4u), 0x006AAF89);  // 006AAF83 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AAF89 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AAF8C lea ecx, [esp+0x14]
    c.edi = c.eax;  // 006AAF90 mov edi, eax
    W32(c.esp + 0x68u, c.ebx);  // 006AAF92 mov [esp+0x68], ebx
    CallAt(c, 0x0011D640, 0x006AAF9B);  // 006AAF96 call 0x0011D640
    Push(c, 0x81787Cu);  // 006AAF9B push 0x81787C
    c.ecx = c.esp + 0x18u;  // 006AAFA0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AAFA9);  // 006AAFA4 call 0x0011EB50
    Push(c, 0x0u);  // 006AAFA9 push 0x00
    Push(c, 0x0u);  // 006AAFAB push 0x00
    Push(c, 0x0u);  // 006AAFAD push 0x00
    c.edx = c.esp + 0x20u;  // 006AAFAF lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006AAFB3 push 0xD786B4C
    Push(c, c.edx);  // 006AAFB8 push edx
    W32(c.esp + 0x7Cu, 0x2u);  // 006AAFB9 mov dword ptr [esp+0x7C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006AAFC7);  // 006AAFC1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AAFC7 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AAFCA lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 006AAFCE mov ebp, eax
    W32(c.esp + 0x68u, c.ebx);  // 006AAFD0 mov [esp+0x68], ebx
    CallAt(c, 0x0011D640, 0x006AAFD9);  // 006AAFD4 call 0x0011D640
    Push(c, 0x81786Cu);  // 006AAFD9 push 0x81786C
    c.ecx = c.esp + 0x18u;  // 006AAFDE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AAFE7);  // 006AAFE2 call 0x0011EB50
    Push(c, 0x0u);  // 006AAFE7 push 0x00
    Push(c, 0x0u);  // 006AAFE9 push 0x00
    Push(c, 0x0u);  // 006AAFEB push 0x00
    c.eax = c.esp + 0x20u;  // 006AAFED lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006AAFF1 push 0xD786B4C
    Push(c, c.eax);  // 006AAFF6 push eax
    W32(c.esp + 0x7Cu, 0x3u);  // 006AAFF7 mov dword ptr [esp+0x7C], 0x03
    CallAt(c, R32(0x9221C4u), 0x006AB005);  // 006AAFFF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AB005 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AB008 lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 006AB00C mov ebx, eax
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 006AB00E mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006AB01B);  // 006AB016 call 0x0011D640
    Push(c, 0x817858u);  // 006AB01B push 0x817858
    c.ecx = c.esp + 0x18u;  // 006AB020 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AB029);  // 006AB024 call 0x0011EB50
    Push(c, 0x0u);  // 006AB029 push 0x00
    Push(c, 0x0u);  // 006AB02B push 0x00
    W32(c.esp + 0x70u, 0x4u);  // 006AB02D mov dword ptr [esp+0x70], 0x04
    Push(c, 0x0u);  // 006AB035 push 0x00
    c.ecx = c.esp + 0x20u;  // 006AB037 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006AB03B push 0xD786B4C
    Push(c, c.ecx);  // 006AB040 push ecx
    CallAt(c, R32(0x9221C4u), 0x006AB047);  // 006AB041 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AB047 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AB04A lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 006AB04E mov [esp+0x18], eax
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 006AB052 mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006AB05F);  // 006AB05A call 0x0011D640
    Push(c, 0x816048u);  // 006AB05F push 0x816048
    c.ecx = c.esp + 0x14u;  // 006AB064 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AB06D);  // 006AB068 call 0x0011EB50
    Push(c, 0x816008u);  // 006AB06D push 0x816008
    c.ecx = c.esp + 0x18u;  // 006AB072 lea ecx, [esp+0x18]
    W32(c.esp + 0x6Cu, 0x5u);  // 006AB076 mov dword ptr [esp+0x6C], 0x05
    CallAt(c, 0x0011EB50, 0x006AB083);  // 006AB07E call 0x0011EB50
    Push(c, 0x0u);  // 006AB083 push 0x00
    Push(c, 0x0u);  // 006AB085 push 0x00
    Push(c, 0x0u);  // 006AB087 push 0x00
    c.edx = c.esp + 0x20u;  // 006AB089 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006AB08D push 0xD786B4C
    Push(c, c.edx);  // 006AB092 push edx
    W8(c.esp + 0x7Cu, uint8_t(0x6u));  // 006AB093 mov byte ptr [esp+0x7C], 0x06
    CallAt(c, R32(0x9221C4u), 0x006AB09E);  // 006AB098 call [0x009221C4]
    Push(c, 0x0u);  // 006AB09E push 0x00
    Push(c, 0x0u);  // 006AB0A0 push 0x00
    Push(c, 0x0u);  // 006AB0A2 push 0x00
    c.ecx = c.esp + 0x30u;  // 006AB0A4 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006AB0A8 push ecx
    Push(c, c.eax);  // 006AB0A9 push eax
    CallAt(c, R32(0x9221DCu), 0x006AB0B0);  // 006AB0AA call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 006AB0B0 add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 006AB0B3 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 006AB0B7 mov byte ptr [esp+0x68], 0x05
    CallAt(c, 0x0011D640, 0x006AB0C1);  // 006AB0BC call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006AB0C1 lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 006AB0C5 mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006AB0D2);  // 006AB0CD call 0x0011D640
    Push(c, 0x81601Cu);  // 006AB0D2 push 0x81601C
    c.ecx = c.esp + 0x14u;  // 006AB0D7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AB0E0);  // 006AB0DB call 0x0011EB50
    Push(c, 0x816008u);  // 006AB0E0 push 0x816008
    c.ecx = c.esp + 0x18u;  // 006AB0E5 lea ecx, [esp+0x18]
    W32(c.esp + 0x6Cu, 0x7u);  // 006AB0E9 mov dword ptr [esp+0x6C], 0x07
    CallAt(c, 0x0011EB50, 0x006AB0F6);  // 006AB0F1 call 0x0011EB50
    Push(c, 0x0u);  // 006AB0F6 push 0x00
    Push(c, 0x0u);  // 006AB0F8 push 0x00
    Push(c, 0x0u);  // 006AB0FA push 0x00
    c.edx = c.esp + 0x20u;  // 006AB0FC lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006AB100 push 0xD786B4C
    Push(c, c.edx);  // 006AB105 push edx
    W8(c.esp + 0x7Cu, uint8_t(0x8u));  // 006AB106 mov byte ptr [esp+0x7C], 0x08
    CallAt(c, R32(0x9221C4u), 0x006AB111);  // 006AB10B call [0x009221C4]
    Push(c, 0x0u);  // 006AB111 push 0x00
    Push(c, 0x0u);  // 006AB113 push 0x00
    Push(c, 0x0u);  // 006AB115 push 0x00
    c.ecx = c.esp + 0x30u;  // 006AB117 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006AB11B push ecx
    Push(c, c.eax);  // 006AB11C push eax
    CallAt(c, R32(0x9221DCu), 0x006AB123);  // 006AB11D call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 006AB123 add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 006AB126 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x7u));  // 006AB12A mov byte ptr [esp+0x68], 0x07
    CallAt(c, 0x0011D640, 0x006AB134);  // 006AB12F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006AB134 lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 006AB138 mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006AB145);  // 006AB140 call 0x0011D640
    Push(c, 0x802C68u);  // 006AB145 push 0x802C68
    c.ecx = c.esp + 0x14u;  // 006AB14A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AB153);  // 006AB14E call 0x0011EB50
    Push(c, 0x816008u);  // 006AB153 push 0x816008
    c.ecx = c.esp + 0x18u;  // 006AB158 lea ecx, [esp+0x18]
    W32(c.esp + 0x6Cu, 0x9u);  // 006AB15C mov dword ptr [esp+0x6C], 0x09
    CallAt(c, 0x0011EB50, 0x006AB169);  // 006AB164 call 0x0011EB50
    W8(c.esp + 0x68u, uint8_t(0xAu));  // 006AB169 mov byte ptr [esp+0x68], 0x0A
    Push(c, 0x0u);  // 006AB16E push 0x00
    Push(c, 0x0u);  // 006AB170 push 0x00
    Push(c, 0x0u);  // 006AB172 push 0x00
    c.edx = c.esp + 0x20u;  // 006AB174 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006AB178 push 0xD786B4C
    Push(c, c.edx);  // 006AB17D push edx
    CallAt(c, R32(0x9221C4u), 0x006AB184);  // 006AB17E call [0x009221C4]
    Push(c, 0x0u);  // 006AB184 push 0x00
    Push(c, 0x0u);  // 006AB186 push 0x00
    Push(c, 0x0u);  // 006AB188 push 0x00
    c.ecx = c.esp + 0x30u;  // 006AB18A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006AB18E push ecx
    Push(c, c.eax);  // 006AB18F push eax
    CallAt(c, R32(0x9221DCu), 0x006AB196);  // 006AB190 call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 006AB196 add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 006AB199 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x9u));  // 006AB19D mov byte ptr [esp+0x68], 0x09
    CallAt(c, 0x0011D640, 0x006AB1A7);  // 006AB1A2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006AB1A7 lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 006AB1AB mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006AB1B8);  // 006AB1B3 call 0x0011D640
    c.eax = 0u;  // 006AB1B8 xor eax, eax
    W32(c.esp + 0x24u, c.eax);  // 006AB1BA mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.eax);  // 006AB1BE mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.eax);  // 006AB1C2 mov [esp+0x2C], eax
    Push(c, 0x816824u);  // 006AB1C6 push 0x816824
    c.ecx = c.esp + 0x18u;  // 006AB1CB lea ecx, [esp+0x18]
    W32(c.esp + 0x6Cu, 0xBu);  // 006AB1CF mov dword ptr [esp+0x6C], 0x0B
    CallAt(c, 0x0011EB50, 0x006AB1DC);  // 006AB1D7 call 0x0011EB50
    Push(c, 0x0u);  // 006AB1DC push 0x00
    c.edx = c.esp + 0x28u;  // 006AB1DE lea edx, [esp+0x28]
    Push(c, c.edx);  // 006AB1E2 push edx
    c.eax = 0xD786B4Cu;  // 006AB1E3 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006AB1E8 push eax
    c.eax = c.esp + 0x20u;  // 006AB1E9 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006AB1ED push eax
    W8(c.esp + 0x78u, uint8_t(0xCu));  // 006AB1EE mov byte ptr [esp+0x78], 0x0C
    CallAt(c, 0x0011F5D0, 0x006AB1F8);  // 006AB1F3 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006AB1F8 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006AB1FB lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0xBu));  // 006AB1FF mov byte ptr [esp+0x68], 0x0B
    CallAt(c, 0x0011D640, 0x006AB209);  // 006AB204 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 006AB209 mov ecx, [esp+0x2C]
    c.edx = 0u;  // 006AB20D xor edx, edx
    c.eax = 0u;  // 006AB20F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 006AB213 setnle al
    W32(c.esp + 0x10u, c.edx);  // 006AB216 mov [esp+0x10], edx
    if (c.eax == 0) goto loc_006AB3D1;  // 006AB21C jz 0x006AB3D1
    c.eax = 0x1u;  // 006AB222 mov eax, 0x01
    W32(c.esp + 0x14u, c.eax);  // 006AB227 mov [esp+0x14], eax
    goto loc_006AB235;  // 006AB22B jmp 0x006AB235
loc_006AB22D:
    c.eax = R32(c.esp + 0x14u);  // 006AB22D mov eax, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 006AB231 mov edx, [esp+0x10]
loc_006AB235:
    if (c.edx < c.ecx) {  // 006AB237 jnb 0x006AB242
        c.ecx = R32(c.esp + 0x24u);  // 006AB239 mov ecx, [esp+0x24]
        c.eax = c.ecx + c.edx * 4;  // 006AB23D lea eax, [ecx+edx*4]
        goto loc_006AB25B;  // 006AB240 jmp 0x006AB25B
    }
    c.edx = c.eax + 0x3u;  // 006AB242 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006AB245 push edx
    Push(c, c.eax);  // 006AB246 push eax
    c.ecx = c.esp + 0x2Cu;  // 006AB247 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x006AB250);  // 006AB24B call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 006AB250 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x10u);  // 006AB254 mov ecx, [esp+0x10]
    c.eax = c.eax + c.ecx * 4;  // 006AB258 lea eax, [eax+ecx*4]
loc_006AB25B:
    c.edx = R32(c.eax);  // 006AB25B mov edx, [eax]
    Push(c, c.edx);  // 006AB25D push edx
    CallAt(c, R32(0x922214u), 0x006AB264);  // 006AB25E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006AB264 add esp, 0x04
    if (c.eax == 0) goto loc_006AB2AB;  // 006AB269 jz 0x006AB2AB
    c.eax = R32(c.esp + 0x10u);  // 006AB26B mov eax, [esp+0x10]
    if (c.eax < R32(c.esp + 0x2Cu)) {  // 006AB273 jnb 0x006AB27E
        c.ecx = R32(c.esp + 0x24u);  // 006AB275 mov ecx, [esp+0x24]
        c.eax = c.ecx + c.eax * 4;  // 006AB279 lea eax, [ecx+eax*4]
        goto loc_006AB29B;  // 006AB27C jmp 0x006AB29B
    }
    c.eax = R32(c.esp + 0x14u);  // 006AB27E mov eax, [esp+0x14]
    c.edx = c.eax + 0x3u;  // 006AB282 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006AB285 push edx
    Push(c, c.eax);  // 006AB286 push eax
    c.ecx = c.esp + 0x2Cu;  // 006AB287 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x006AB290);  // 006AB28B call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 006AB290 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x10u);  // 006AB294 mov ecx, [esp+0x10]
    c.eax = c.eax + c.ecx * 4;  // 006AB298 lea eax, [eax+ecx*4]
loc_006AB29B:
    c.eax = R32(c.eax);  // 006AB29B mov eax, [eax]
    Push(c, c.eax);  // 006AB29D push eax
    CallAt(c, R32(0x922210u), 0x006AB2A4);  // 006AB29E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006AB2A4 add esp, 0x04
    if (c.eax != 0) goto loc_006AB2D7;  // 006AB2A9 jnz 0x006AB2D7
loc_006AB2AB:
    c.eax = R32(c.esp + 0x10u);  // 006AB2AB mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 006AB2AF mov ecx, [esp+0x14]
    c.eax = c.eax + 1u;  // 006AB2B3 inc eax
    c.ecx = c.ecx + 1u;  // 006AB2B4 inc ecx
    c.edx = 0u;  // 006AB2B5 xor edx, edx
    W32(c.esp + 0x14u, c.ecx);  // 006AB2B7 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 006AB2BB mov ecx, [esp+0x2C]
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006AB2C1 setl dl
    W32(c.esp + 0x10u, c.eax);  // 006AB2C4 mov [esp+0x10], eax
    c.eax = c.edx;  // 006AB2C8 mov eax, edx
    if (c.eax != 0) goto loc_006AB22D;  // 006AB2CC jnz 0x006AB22D
    goto loc_006AB3D1;  // 006AB2D2 jmp 0x006AB3D1
loc_006AB2D7:
    c.eax = R32(c.esp + 0x10u);  // 006AB2D7 mov eax, [esp+0x10]
    if (c.eax < R32(c.esp + 0x2Cu)) {  // 006AB2DF jnb 0x006AB2EA
        c.ecx = R32(c.esp + 0x24u);  // 006AB2E1 mov ecx, [esp+0x24]
        c.eax = c.ecx + c.eax * 4;  // 006AB2E5 lea eax, [ecx+eax*4]
        goto loc_006AB304;  // 006AB2E8 jmp 0x006AB304
    }
    c.edx = c.eax + 0x4u;  // 006AB2EA lea edx, [eax+0x04]
    Push(c, c.edx);  // 006AB2ED push edx
    c.eax = c.eax + 1u;  // 006AB2EE inc eax
    Push(c, c.eax);  // 006AB2EF push eax
    c.ecx = c.esp + 0x2Cu;  // 006AB2F0 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x006AB2F9);  // 006AB2F4 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 006AB2F9 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x10u);  // 006AB2FD mov ecx, [esp+0x10]
    c.eax = c.eax + c.ecx * 4;  // 006AB301 lea eax, [eax+ecx*4]
loc_006AB304:
    c.edx = R32(c.eax);  // 006AB304 mov edx, [eax]
    Push(c, 0x83AB88u);  // 006AB306 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 006AB30B lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.edx);  // 006AB30F mov [esp+0x14], edx
    CallAt(c, 0x0011EB50, 0x006AB318);  // 006AB313 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 006AB318 mov eax, [esp+0x10]
    Push(c, c.eax);  // 006AB31C push eax
    c.ecx = c.esp + 0x4Cu;  // 006AB31D lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006AB321 push ecx
    W8(c.esp + 0x70u, uint8_t(0x12u));  // 006AB322 mov byte ptr [esp+0x70], 0x12
    CallAt(c, R32(0x922B20u), 0x006AB32D);  // 006AB327 call [0x00922B20]
    c.edx = R32(c.eax);  // 006AB32D mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006AB32F mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 006AB332 mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 006AB336 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 006AB339 movss xmm2, dword ptr [esp+0x38]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EB90u));  // 006AB33F addss xmm2, [0x0083EB90]
    W32(c.esp + 0x3Cu, c.ecx);  // 006AB347 mov [esp+0x3C], ecx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 006AB34B movss xmm1, dword ptr [esp+0x3C]
    Push(c, 0x0u);  // 006AB351 push 0x00
    c.eax = c.esp + 0x48u;  // 006AB353 lea eax, [esp+0x48]
    W32(c.esp + 0x44u, c.edx);  // 006AB357 mov [esp+0x44], edx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 006AB35B movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ED80u));  // 006AB361 addss xmm0, [0x0083ED80]
    Push(c, c.eax);  // 006AB369 push eax
    c.ecx = c.esp + 0x24u;  // 006AB36A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006AB36E push ecx
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 006AB36F movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 006AB375 movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006AB37B movss [esp+0x58], xmm0
    CallAt(c, R32(0x9222F0u), 0x006AB387);  // 006AB381 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006AB387 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AB38A lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 006AB38E mov [esp+0x20], eax
    W8(c.esp + 0x68u, uint8_t(0xBu));  // 006AB392 mov byte ptr [esp+0x68], 0x0B
    CallAt(c, 0x0011D640, 0x006AB39C);  // 006AB397 call 0x0011D640
    LoadSS(c, 0, R32(0x83EDCCu));  // 006AB39C movss xmm0, dword ptr [0x0083EDCC]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006AB3A4 movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 006AB3AA mov edx, [esp+0x1C]
    Push(c, c.edx);  // 006AB3AE push edx
    c.edx = R32(c.esp + 0x14u);  // 006AB3AF mov edx, [esp+0x14]
    Push(c, c.ecx);  // 006AB3B3 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 006AB3B4 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 006AB3B8 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006AB3BA mov [esp+0x24], esp
    Push(c, c.ecx);  // 006AB3BE push ecx
    W32(c.eax, c.ecx);  // 006AB3BF mov [eax], ecx
    c.eax = c.esp;  // 006AB3C1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006AB3C3 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 006AB3C7 mov [eax], edx
    CallAt(c, 0x001285E0, 0x006AB3CE);  // 006AB3C9 call 0x001285E0
    c.esp = c.esp + 0xCu;  // 006AB3CE add esp, 0x0C
loc_006AB3D1:
    c.eax = R32(c.esp + 0x18u);  // 006AB3D1 mov eax, [esp+0x18]
    Push(c, c.eax);  // 006AB3D5 push eax
    CallAt(c, R32(0x922568u), 0x006AB3DC);  // 006AB3D6 call [0x00922568]
    c.ecx = R32(c.esp + 0x1Cu);  // 006AB3DC mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006AB3E0 push ecx
    CallAt(c, R32(0x9227C0u), 0x006AB3E7);  // 006AB3E1 call [0x009227C0]
    c.esp = c.esp + 0x8u;  // 006AB3E7 add esp, 0x08
    Push(c, 0x815B50u);  // 006AB3EA push 0x815B50
    c.ecx = c.esp + 0x1Cu;  // 006AB3EF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006AB3F8);  // 006AB3F3 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 006AB3F8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006AB3FC push edx
    Push(c, c.esi);  // 006AB3FD push esi
    W8(c.esp + 0x70u, uint8_t(0x13u));  // 006AB3FE mov byte ptr [esp+0x70], 0x13
    CallAt(c, R32(0x9225F0u), 0x006AB409);  // 006AB403 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006AB409 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006AB40C lea ecx, [esp+0x18]
    W8(c.esp + 0x68u, uint8_t(0xBu));  // 006AB410 mov byte ptr [esp+0x68], 0x0B
    CallAt(c, 0x0011D640, 0x006AB41A);  // 006AB415 call 0x0011D640
    c.eax = c.esp + 0x48u;  // 006AB41A lea eax, [esp+0x48]
    Push(c, c.esi);  // 006AB41E push esi
    Push(c, c.eax);  // 006AB41F push eax
    CallAt(c, R32(0x922BA0u), 0x006AB426);  // 006AB420 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006AB426 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 006AB428 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 006AB42C mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 006AB42F mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 006AB433 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x5Cu;  // 006AB436 lea ecx, [esp+0x5C]
    Push(c, c.esi);  // 006AB43A push esi
    Push(c, c.ecx);  // 006AB43B push ecx
    W32(c.esp + 0x54u, c.eax);  // 006AB43C mov [esp+0x54], eax
    CallAt(c, R32(0x922B20u), 0x006AB446);  // 006AB440 call [0x00922B20]
    c.edx = R32(c.eax);  // 006AB446 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 006AB448 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 006AB44C mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 006AB44F mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 006AB453 mov edx, [eax+0x08]
    c.eax = R32(0x8CAC58u);  // 006AB456 mov eax, [0x008CAC58]
    Push(c, c.eax);  // 006AB45B push eax
    c.ecx = c.esp + 0x50u;  // 006AB45C lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 006AB460 push ecx
    W32(c.esp + 0x50u, c.edx);  // 006AB461 mov [esp+0x50], edx
    c.edx = c.esp + 0x48u;  // 006AB465 lea edx, [esp+0x48]
    Push(c, c.edx);  // 006AB469 push edx
    Push(c, 0x120596FBu);  // 006AB46A push 0x120596FB
    Push(c, c.esi);  // 006AB46F push esi
    CallAt(c, R32(0x9224C0u), 0x006AB476);  // 006AB470 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006AB476 add esp, 0x24
    Push(c, 0x815B50u);  // 006AB479 push 0x815B50
    c.ecx = c.esp + 0x1Cu;  // 006AB47E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006AB487);  // 006AB482 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 006AB487 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006AB48B push eax
    Push(c, c.edi);  // 006AB48C push edi
    W8(c.esp + 0x70u, uint8_t(0x14u));  // 006AB48D mov byte ptr [esp+0x70], 0x14
    CallAt(c, R32(0x9225F0u), 0x006AB498);  // 006AB492 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006AB498 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006AB49B lea ecx, [esp+0x18]
    W8(c.esp + 0x68u, uint8_t(0xBu));  // 006AB49F mov byte ptr [esp+0x68], 0x0B
    CallAt(c, 0x0011D640, 0x006AB4A9);  // 006AB4A4 call 0x0011D640
    c.ecx = c.esp + 0x54u;  // 006AB4A9 lea ecx, [esp+0x54]
    Push(c, c.edi);  // 006AB4AD push edi
    Push(c, c.ecx);  // 006AB4AE push ecx
    CallAt(c, R32(0x922BA0u), 0x006AB4B5);  // 006AB4AF call [0x00922BA0]
    c.edx = R32(c.eax);  // 006AB4B5 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 006AB4B7 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 006AB4BB mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 006AB4BE mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 006AB4C2 mov edx, [eax+0x08]
    c.eax = c.esp + 0x50u;  // 006AB4C5 lea eax, [esp+0x50]
    Push(c, c.edi);  // 006AB4C9 push edi
    Push(c, c.eax);  // 006AB4CA push eax
    W32(c.esp + 0x54u, c.edx);  // 006AB4CB mov [esp+0x54], edx
    CallAt(c, R32(0x922B20u), 0x006AB4D5);  // 006AB4CF call [0x00922B20]
    c.ecx = R32(c.eax);  // 006AB4D5 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 006AB4D7 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 006AB4DB mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 006AB4DE mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 006AB4E2 mov eax, [eax+0x08]
    c.ecx = R32(0x8CAC64u);  // 006AB4E5 mov ecx, [0x008CAC64]
    Push(c, c.ecx);  // 006AB4EB push ecx
    c.edx = c.esp + 0x50u;  // 006AB4EC lea edx, [esp+0x50]
    Push(c, c.edx);  // 006AB4F0 push edx
    W32(c.esp + 0x50u, c.eax);  // 006AB4F1 mov [esp+0x50], eax
    c.eax = c.esp + 0x48u;  // 006AB4F5 lea eax, [esp+0x48]
    Push(c, c.eax);  // 006AB4F9 push eax
    Push(c, 0x140596FBu);  // 006AB4FA push 0x140596FB
    Push(c, c.edi);  // 006AB4FF push edi
    CallAt(c, R32(0x9224C0u), 0x006AB506);  // 006AB500 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006AB506 add esp, 0x24
    Push(c, 0x815B50u);  // 006AB509 push 0x815B50
    c.ecx = c.esp + 0x1Cu;  // 006AB50E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006AB517);  // 006AB512 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 006AB517 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006AB51B push ecx
    Push(c, c.ebp);  // 006AB51C push ebp
    W8(c.esp + 0x70u, uint8_t(0x15u));  // 006AB51D mov byte ptr [esp+0x70], 0x15
    CallAt(c, R32(0x9225F0u), 0x006AB528);  // 006AB522 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006AB528 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006AB52B lea ecx, [esp+0x18]
    W8(c.esp + 0x68u, uint8_t(0xBu));  // 006AB52F mov byte ptr [esp+0x68], 0x0B
    CallAt(c, 0x0011D640, 0x006AB539);  // 006AB534 call 0x0011D640
    c.edx = c.esp + 0x54u;  // 006AB539 lea edx, [esp+0x54]
    Push(c, c.ebp);  // 006AB53D push ebp
    Push(c, c.edx);  // 006AB53E push edx
    CallAt(c, R32(0x922BA0u), 0x006AB545);  // 006AB53F call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006AB545 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 006AB547 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 006AB54B mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 006AB54E mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 006AB552 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x50u;  // 006AB555 lea ecx, [esp+0x50]
    Push(c, c.ebp);  // 006AB559 push ebp
    Push(c, c.ecx);  // 006AB55A push ecx
    W32(c.esp + 0x54u, c.eax);  // 006AB55B mov [esp+0x54], eax
    CallAt(c, R32(0x922B20u), 0x006AB565);  // 006AB55F call [0x00922B20]
    c.edx = R32(c.eax);  // 006AB565 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 006AB567 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 006AB56B mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 006AB56E mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 006AB572 mov edx, [eax+0x08]
    c.eax = R32(0x8CAC70u);  // 006AB575 mov eax, [0x008CAC70]
    Push(c, c.eax);  // 006AB57A push eax
    c.ecx = c.esp + 0x50u;  // 006AB57B lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 006AB57F push ecx
    W32(c.esp + 0x50u, c.edx);  // 006AB580 mov [esp+0x50], edx
    c.edx = c.esp + 0x48u;  // 006AB584 lea edx, [esp+0x48]
    Push(c, c.edx);  // 006AB588 push edx
    Push(c, 0x160596FBu);  // 006AB589 push 0x160596FB
    Push(c, c.ebp);  // 006AB58E push ebp
    CallAt(c, R32(0x9224C0u), 0x006AB595);  // 006AB58F call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006AB595 add esp, 0x24
    Push(c, 0x815B50u);  // 006AB598 push 0x815B50
    c.ecx = c.esp + 0x1Cu;  // 006AB59D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006AB5A6);  // 006AB5A1 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 006AB5A6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006AB5AA push eax
    Push(c, c.ebx);  // 006AB5AB push ebx
    W8(c.esp + 0x70u, uint8_t(0x16u));  // 006AB5AC mov byte ptr [esp+0x70], 0x16
    CallAt(c, R32(0x9225F0u), 0x006AB5B7);  // 006AB5B1 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006AB5B7 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006AB5BA lea ecx, [esp+0x18]
    W8(c.esp + 0x68u, uint8_t(0xBu));  // 006AB5BE mov byte ptr [esp+0x68], 0x0B
    CallAt(c, 0x0011D640, 0x006AB5C8);  // 006AB5C3 call 0x0011D640
    c.ecx = c.esp + 0x54u;  // 006AB5C8 lea ecx, [esp+0x54]
    Push(c, c.ebx);  // 006AB5CC push ebx
    Push(c, c.ecx);  // 006AB5CD push ecx
    CallAt(c, R32(0x922BA0u), 0x006AB5D4);  // 006AB5CE call [0x00922BA0]
    c.edx = R32(c.eax);  // 006AB5D4 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 006AB5D6 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 006AB5DA mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 006AB5DD mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 006AB5E1 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 006AB5E4 push ebx
    c.eax = c.esp + 0x54u;  // 006AB5E5 lea eax, [esp+0x54]
    W32(c.esp + 0x50u, c.edx);  // 006AB5E9 mov [esp+0x50], edx
    Push(c, c.eax);  // 006AB5ED push eax
    CallAt(c, R32(0x922B20u), 0x006AB5F4);  // 006AB5EE call [0x00922B20]
    c.ecx = R32(c.eax);  // 006AB5F4 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 006AB5F6 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 006AB5FA mov edx, [eax+0x04]
    c.ecx = R32(0x8CAC7Cu);  // 006AB5FD mov ecx, [0x008CAC7C]
    W32(c.esp + 0x44u, c.edx);  // 006AB603 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 006AB607 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006AB60A push ecx
    c.edx = c.esp + 0x50u;  // 006AB60B lea edx, [esp+0x50]
    Push(c, c.edx);  // 006AB60F push edx
    W32(c.esp + 0x50u, c.eax);  // 006AB610 mov [esp+0x50], eax
    c.eax = c.esp + 0x48u;  // 006AB614 lea eax, [esp+0x48]
    Push(c, c.eax);  // 006AB618 push eax
    Push(c, 0x180596FBu);  // 006AB619 push 0x180596FB
    Push(c, c.ebx);  // 006AB61E push ebx
    CallAt(c, R32(0x9224C0u), 0x006AB625);  // 006AB61F call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006AB625 add esp, 0x24
    Push(c, 0x815AC8u);  // 006AB628 push 0x815AC8
    c.ecx = c.esp + 0x1Cu;  // 006AB62D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006AB636);  // 006AB631 call 0x0011EB50
    Push(c, 0x0u);  // 006AB636 push 0x00
    Push(c, 0x0u);  // 006AB638 push 0x00
    Push(c, 0x0u);  // 006AB63A push 0x00
    c.ecx = c.esp + 0x24u;  // 006AB63C lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006AB640 push 0xD786B4C
    Push(c, c.ecx);  // 006AB645 push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x17u));  // 006AB646 mov byte ptr [esp+0x7C], 0x17
    CallAt(c, R32(0x9221C4u), 0x006AB651);  // 006AB64B call [0x009221C4]
    Push(c, c.eax);  // 006AB651 push eax
    CallAt(c, R32(0x922564u), 0x006AB658);  // 006AB652 call [0x00922564]
    c.esp = c.esp + 0x18u;  // 006AB658 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 006AB65B lea ecx, [esp+0x18]
    W8(c.esp + 0x68u, uint8_t(0xBu));  // 006AB65F mov byte ptr [esp+0x68], 0x0B
    CallAt(c, 0x0011D640, 0x006AB669);  // 006AB664 call 0x0011D640
    Push(c, 0x815AC8u);  // 006AB669 push 0x815AC8
    c.ecx = c.esp + 0x20u;  // 006AB66E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006AB677);  // 006AB672 call 0x0011EB50
    Push(c, 0x0u);  // 006AB677 push 0x00
    Push(c, 0x0u);  // 006AB679 push 0x00
    Push(c, 0x0u);  // 006AB67B push 0x00
    c.edx = c.esp + 0x28u;  // 006AB67D lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 006AB681 push 0xD786B4C
    Push(c, c.edx);  // 006AB686 push edx
    W8(c.esp + 0x7Cu, uint8_t(0x18u));  // 006AB687 mov byte ptr [esp+0x7C], 0x18
    CallAt(c, R32(0x9221C4u), 0x006AB692);  // 006AB68C call [0x009221C4]
    Push(c, c.eax);  // 006AB692 push eax
    CallAt(c, R32(0x9227BCu), 0x006AB699);  // 006AB693 call [0x009227BC]
    c.esp = c.esp + 0x18u;  // 006AB699 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 006AB69C lea ecx, [esp+0x1C]
    W8(c.esp + 0x68u, uint8_t(0xBu));  // 006AB6A0 mov byte ptr [esp+0x68], 0x0B
    CallAt(c, 0x0011D640, 0x006AB6AA);  // 006AB6A5 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 006AB6AA mov eax, [esp+0x24]
    ua = c.eax;
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 006AB6B0 mov dword ptr [esp+0x68], 0xFFFFFFFF
    if (ua != 0) {  // 006AB6B8 jz 0x006AB6C3
        Push(c, c.eax);  // 006AB6BA push eax
        CallAt(c, 0x002F5E10, 0x006AB6C0);  // 006AB6BB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AB6C0 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x60u);  // 006AB6C3 mov ecx, [esp+0x60]
    c.edi = Pop(c);  // 006AB6C7 pop edi
    c.esi = Pop(c);  // 006AB6C8 pop esi
    c.ebp = Pop(c);  // 006AB6C9 pop ebp
    W32(c.fs_base, c.ecx);  // 006AB6CA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006AB6D1 pop ebx
    c.esp = c.esp + 0x5Cu;  // 006AB6D2 add esp, 0x5C
    return Ret(c);  // 006AB6D5 ret
}

// BroLvl_omaha_beach_MidTrench (006AEAC0): calls the script interface's GScr_GetEntArray ("trigger_mid_trench"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("mid_trench_guys"), DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), ScrWait_NotifyName ("finished spawning"), DynArray_Resize ("node_mid_trench_1"), Scr_StartThread_ent_str_PROLOGUE, the script interface's Scr_RandomFloat, Scr_Wait, DynArray_Resize ("node_mid_trench_2"), Scr_StartThread_ent_str_PROLOGUE, the script interface's Scr_RandomFloat, Scr_Wait, DynArray_Resize ("node_mid_trench_3"), Scr_StartThread_ent_str_PROLOGUE, the script interface's GScr_GetEntArray ("trigger_trench_more"), Scr_WaitTill, Scr_GetEntArray ("mid_trench_guys_more"), DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), ScrWait_NotifyName ("finished spawning"), DynArray_Resize ("node_trench_more_1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, Scr_Wait, DynArray_Resize ("node_trench_more_2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_MVT_03_KeepMoving"), Scr_Free (3 times); sets to 1 the byte +0x44 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaha_beach_MidTrench(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006AEAC0 push 0xFFFFFFFF
    Push(c, 0x35D7F4u);  // 006AEAC2 push 0x35D7F4
    c.eax = R32(c.fs_base);  // 006AEAC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006AEACD push eax
    W32(c.fs_base, c.esp);  // 006AEACE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006AEAD5 sub esp, 0x2C
    Push(c, c.ebx);  // 006AEAD8 push ebx
    Push(c, c.ebp);  // 006AEAD9 push ebp
    c.ebp = 0u;  // 006AEADA xor ebp, ebp
    Push(c, c.esi);  // 006AEADC push esi
    Push(c, c.edi);  // 006AEADD push edi
    W32(c.esp + 0x30u, c.ebp);  // 006AEADE mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 006AEAE2 mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 006AEAE6 mov [esp+0x38], ebp
    W32(c.esp + 0x44u, c.ebp);  // 006AEAEA mov [esp+0x44], ebp
    W32(c.esp + 0x24u, c.ebp);  // 006AEAEE mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 006AEAF2 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 006AEAF6 mov [esp+0x2C], ebp
    c.ebx = 0u;  // 006AEAFA xor ebx, ebx
    W32(c.esp + 0x18u, c.ebx);  // 006AEAFC mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebp);  // 006AEB00 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 006AEB04 mov [esp+0x20], ebp
    Push(c, 0x817CF0u);  // 006AEB08 push 0x817CF0
    c.ecx = c.esp + 0x14u;  // 006AEB0D lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 006AEB11 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011EB50, 0x006AEB1B);  // 006AEB16 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 006AEB1B mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006AEB20 push eax
    Push(c, c.ecx);  // 006AEB21 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 006AEB22 mov [esp+0x1C], esp
    c.esi = c.esp;  // 006AEB26 mov esi, esp
    Push(c, c.ebp);  // 006AEB28 push ebp
    Push(c, c.ebp);  // 006AEB29 push ebp
    Push(c, c.ebp);  // 006AEB2A push ebp
    c.eax = c.esp + 0x24u;  // 006AEB2B lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006AEB2F push 0xD786B4C
    Push(c, c.eax);  // 006AEB34 push eax
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 006AEB35 mov byte ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221C4u), 0x006AEB40);  // 006AEB3A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AEB40 add esp, 0x14
    W32(c.esi, c.eax);  // 006AEB43 mov [esi], eax
    CallAt(c, 0x0011E570, 0x006AEB4A);  // 006AEB45 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006AEB4A add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006AEB4D lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 006AEB51 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x006AEB5B);  // 006AEB56 call 0x0011D640
    Push(c, 0xCu);  // 006AEB5B push 0x0C
    CallAt(c, R32(0x922928u), 0x006AEB63);  // 006AEB5D call [0x00922928]
    c.ecx = R32(c.esp + 0x50u);  // 006AEB63 mov ecx, [esp+0x50]
    c.esp = c.esp + 0x4u;  // 006AEB67 add esp, 0x04
    if (c.eax != c.ebp) {  // 006AEB6C jz 0x006AEB80
        W32(c.eax, 0x7F5BA0u);  // 006AEB6E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69C760u);  // 006AEB74 mov dword ptr [eax+0x04], 0x69C760
        W32(c.eax + 0x8u, c.ecx);  // 006AEB7B mov [eax+0x08], ecx
        goto loc_006AEB82;  // 006AEB7E jmp 0x006AEB82
    }
    c.eax = 0u;  // 006AEB80 xor eax, eax
loc_006AEB82:
    Push(c, c.ebp);  // 006AEB82 push ebp
    Push(c, c.eax);  // 006AEB83 push eax
    Push(c, c.ecx);  // 006AEB84 push ecx
    Push(c, c.ebp);  // 006AEB85 push ebp
    Push(c, c.ebp);  // 006AEB86 push ebp
    Push(c, c.ebp);  // 006AEB87 push ebp
    CallAt(c, R32(0x92216Cu), 0x006AEB8E);  // 006AEB88 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006AEB8E add esp, 0x18
    Push(c, 0x817CE0u);  // 006AEB91 push 0x817CE0
    c.ecx = c.esp + 0x50u;  // 006AEB96 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x006AEB9F);  // 006AEB9A call 0x0011EB50
    Push(c, c.ebp);  // 006AEB9F push ebp
    c.ecx = c.esp + 0x34u;  // 006AEBA0 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006AEBA4 push ecx
    c.eax = 0x2D36ED4Eu;  // 006AEBA5 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006AEBAA push eax
    c.edx = c.esp + 0x58u;  // 006AEBAB lea edx, [esp+0x58]
    Push(c, c.edx);  // 006AEBAF push edx
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 006AEBB0 mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011F5D0, 0x006AEBBA);  // 006AEBB5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006AEBBA add esp, 0x10
    c.ecx = c.esp + 0x4Cu;  // 006AEBBD lea ecx, [esp+0x4C]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 006AEBC1 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x006AEBCB);  // 006AEBC6 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 006AEBCB mov ecx, [esp+0x38]
    c.eax = 0u;  // 006AEBCF xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006AEBD3 setnle al
    if (c.eax == c.ebp) goto loc_006AEC8D;  // 006AEBD8 jz 0x006AEC8D
    c.edi = 0u;  // 006AEBDE xor edi, edi
    c.esi = 0x1u;  // 006AEBE0 mov esi, 0x01
loc_006AEBE5:
    c.ebp = c.esi - 0x1u;  // 006AEBE5 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006AEBEA jnb 0x006AEBF4
        c.eax = R32(c.esp + 0x30u);  // 006AEBEC mov eax, [esp+0x30]
        c.eax = c.eax + c.edi;  // 006AEBF0 add eax, edi
        goto loc_006AEC09;  // 006AEBF2 jmp 0x006AEC09
    }
    c.ecx = c.esi + 0x3u;  // 006AEBF4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AEBF7 push ecx
    Push(c, c.esi);  // 006AEBF8 push esi
    c.ecx = c.esp + 0x38u;  // 006AEBF9 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006AEC02);  // 006AEBFD call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 006AEC02 mov edx, [esp+0x30]
    c.eax = c.edi + c.edx * 1;  // 006AEC06 lea eax, [edi+edx*1]
loc_006AEC09:
    c.eax = R32(c.eax);  // 006AEC09 mov eax, [eax]
    Push(c, 0x0u);  // 006AEC0B push 0x00
    Push(c, c.eax);  // 006AEC0D push eax
    CallAt(c, R32(0x922520u), 0x006AEC14);  // 006AEC0E call [0x00922520]
    W32(c.esp + 0x54u, c.eax);  // 006AEC14 mov [esp+0x54], eax
    c.eax = R32(c.esp + 0x28u);  // 006AEC18 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006AEC1C add esp, 0x08
    if (c.ebp >= c.eax) {  // 006AEC21 jb 0x006AEC35
        c.eax = c.esi + 0x3u;  // 006AEC23 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006AEC26 push eax
        Push(c, c.esi);  // 006AEC27 push esi
        c.ecx = c.esp + 0x20u;  // 006AEC28 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006AEC31);  // 006AEC2C call 0x00015A90
        c.ebx = R32(c.esp + 0x18u);  // 006AEC31 mov ebx, [esp+0x18]
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 006AEC35 mov ecx, [esp+0x4C]
    c.eax = c.edi + c.ebx * 1;  // 006AEC39 lea eax, [edi+ebx*1]
    W32(c.eax, c.ecx);  // 006AEC3C mov [eax], ecx
    if (c.ebp >= R32(c.esp + 0x20u)) {  // 006AEC42 jb 0x006AEC59
        c.edx = c.esi + 0x3u;  // 006AEC44 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006AEC47 push edx
        Push(c, c.esi);  // 006AEC48 push esi
        c.ecx = c.esp + 0x20u;  // 006AEC49 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006AEC52);  // 006AEC4D call 0x00015A90
        c.ebx = R32(c.esp + 0x18u);  // 006AEC52 mov ebx, [esp+0x18]
        c.eax = c.edi + c.ebx * 1;  // 006AEC56 lea eax, [edi+ebx*1]
    }
    c.eax = R32(c.eax);  // 006AEC59 mov eax, [eax]
    Push(c, 0x7F6000u);  // 006AEC5B push 0x7F6000
    Push(c, c.ecx);  // 006AEC60 push ecx
    c.ecx = c.esp;  // 006AEC61 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 006AEC63 mov [esp+0x54], esp
    W32(c.ecx, c.eax);  // 006AEC67 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006AEC6E);  // 006AEC69 call 0x0011E750
    c.ecx = R32(c.esp + 0x40u);  // 006AEC6E mov ecx, [esp+0x40]
    c.esp = c.esp + 0x8u;  // 006AEC72 add esp, 0x08
    c.esi = c.esi + 1u;  // 006AEC75 inc esi
    c.eax = 0u;  // 006AEC76 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006AEC78 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006AEC7B lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006AEC80 setl al
    if (c.eax != 0) goto loc_006AEBE5;  // 006AEC85 jnz 0x006AEBE5
    c.ebp = 0u;  // 006AEC8B xor ebp, ebp
loc_006AEC8D:
    Push(c, 0x817CCCu);  // 006AEC8D push 0x817CCC
    c.ecx = c.esp + 0x50u;  // 006AEC92 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x006AEC9B);  // 006AEC96 call 0x0011EB50
    c.esi = c.eax;  // 006AEC9B mov esi, eax
    ua = R32(c.esp + 0x20u); ub = c.ebp;
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 006AECA1 mov byte ptr [esp+0x44], 0x05
    if (ua <= ub) {  // 006AECA6 jnbe 0x006AECB9
        Push(c, 0x4u);  // 006AECA8 push 0x04
        Push(c, 0x1u);  // 006AECAA push 0x01
        c.ecx = c.esp + 0x20u;  // 006AECAC lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006AECB5);  // 006AECB0 call 0x00015A90
        c.ebx = R32(c.esp + 0x18u);  // 006AECB5 mov ebx, [esp+0x18]
    }
    Push(c, c.esi);  // 006AECB9 push esi
    Push(c, c.ecx);  // 006AECBA push ecx
    c.ecx = R32(c.ebx);  // 006AECBB mov ecx, [ebx]
    c.eax = c.esp;  // 006AECBD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006AECBF mov [esp+0x1C], esp
    Push(c, 0x69C070u);  // 006AECC3 push 0x69C070
    Push(c, c.ebp);  // 006AECC8 push ebp
    Push(c, c.ebp);  // 006AECC9 push ebp
    Push(c, c.ebp);  // 006AECCA push ebp
    Push(c, c.ebp);  // 006AECCB push ebp
    W32(c.eax, c.ecx);  // 006AECCC mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006AECD3);  // 006AECCE call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006AECD3 add esp, 0x1C
    c.ecx = c.esp + 0x4Cu;  // 006AECD6 lea ecx, [esp+0x4C]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 006AECDA mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x006AECE4);  // 006AECDF call 0x0011D640
    Push(c, 0x3FC00000u);  // 006AECE4 push 0x3FC00000
    CallAt(c, R32(0x922230u), 0x006AECEF);  // 006AECE9 call [0x00922230]
    FstpF(c, c.esp);  // 006AECEF fstp [esp]
    CallAt(c, 0x0011E4F0, 0x006AECF7);  // 006AECF2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006AECF7 add esp, 0x04
    Push(c, 0x817CB8u);  // 006AECFA push 0x817CB8
    c.ecx = c.esp + 0x50u;  // 006AECFF lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x006AED08);  // 006AED03 call 0x0011EB50
    c.esi = c.eax;  // 006AED08 mov esi, eax
    ua = R32(c.esp + 0x20u); ub = 0x1u;
    W8(c.esp + 0x44u, uint8_t(0x6u));  // 006AED0F mov byte ptr [esp+0x44], 0x06
    if (ua <= ub) {  // 006AED14 jnbe 0x006AED27
        Push(c, 0x5u);  // 006AED16 push 0x05
        Push(c, 0x2u);  // 006AED18 push 0x02
        c.ecx = c.esp + 0x20u;  // 006AED1A lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006AED23);  // 006AED1E call 0x00015A90
        c.ebx = R32(c.esp + 0x18u);  // 006AED23 mov ebx, [esp+0x18]
    }
    c.edx = R32(c.ebx + 0x4u);  // 006AED27 mov edx, [ebx+0x04]
    Push(c, c.esi);  // 006AED2A push esi
    Push(c, c.ecx);  // 006AED2B push ecx
    c.eax = c.esp;  // 006AED2C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006AED2E mov [esp+0x1C], esp
    Push(c, 0x69C070u);  // 006AED32 push 0x69C070
    Push(c, c.ebp);  // 006AED37 push ebp
    Push(c, c.ebp);  // 006AED38 push ebp
    Push(c, c.ebp);  // 006AED39 push ebp
    Push(c, c.ebp);  // 006AED3A push ebp
    W32(c.eax, c.edx);  // 006AED3B mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006AED42);  // 006AED3D call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006AED42 add esp, 0x1C
    c.ecx = c.esp + 0x4Cu;  // 006AED45 lea ecx, [esp+0x4C]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 006AED49 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x006AED53);  // 006AED4E call 0x0011D640
    Push(c, 0x3FC00000u);  // 006AED53 push 0x3FC00000
    CallAt(c, R32(0x922230u), 0x006AED5E);  // 006AED58 call [0x00922230]
    FstpF(c, c.esp);  // 006AED5E fstp [esp]
    CallAt(c, 0x0011E4F0, 0x006AED66);  // 006AED61 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006AED66 add esp, 0x04
    Push(c, 0x817CA4u);  // 006AED69 push 0x817CA4
    c.ecx = c.esp + 0x50u;  // 006AED6E lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x006AED77);  // 006AED72 call 0x0011EB50
    c.esi = c.eax;  // 006AED77 mov esi, eax
    ua = R32(c.esp + 0x20u); ub = 0x2u;
    W8(c.esp + 0x44u, uint8_t(0x7u));  // 006AED7E mov byte ptr [esp+0x44], 0x07
    if (ua <= ub) {  // 006AED83 jnbe 0x006AED96
        Push(c, 0x6u);  // 006AED85 push 0x06
        Push(c, 0x3u);  // 006AED87 push 0x03
        c.ecx = c.esp + 0x20u;  // 006AED89 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006AED92);  // 006AED8D call 0x00015A90
        c.ebx = R32(c.esp + 0x18u);  // 006AED92 mov ebx, [esp+0x18]
    }
    Push(c, c.esi);  // 006AED96 push esi
    Push(c, c.ecx);  // 006AED97 push ecx
    c.ecx = R32(c.ebx + 0x8u);  // 006AED98 mov ecx, [ebx+0x08]
    c.eax = c.esp;  // 006AED9B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006AED9D mov [esp+0x1C], esp
    Push(c, 0x69C070u);  // 006AEDA1 push 0x69C070
    Push(c, c.ebp);  // 006AEDA6 push ebp
    Push(c, c.ebp);  // 006AEDA7 push ebp
    Push(c, c.ebp);  // 006AEDA8 push ebp
    Push(c, c.ebp);  // 006AEDA9 push ebp
    W32(c.eax, c.ecx);  // 006AEDAA mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006AEDB1);  // 006AEDAC call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006AEDB1 add esp, 0x1C
    c.ecx = c.esp + 0x4Cu;  // 006AEDB4 lea ecx, [esp+0x4C]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 006AEDB8 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x006AEDC2);  // 006AEDBD call 0x0011D640
    Push(c, 0x817C90u);  // 006AEDC2 push 0x817C90
    c.ecx = c.esp + 0x50u;  // 006AEDC7 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x006AEDD0);  // 006AEDCB call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 006AEDD0 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006AEDD5 push eax
    Push(c, c.ecx);  // 006AEDD6 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 006AEDD7 mov [esp+0x1C], esp
    c.esi = c.esp;  // 006AEDDB mov esi, esp
    Push(c, c.ebp);  // 006AEDDD push ebp
    Push(c, c.ebp);  // 006AEDDE push ebp
    Push(c, c.ebp);  // 006AEDDF push ebp
    c.edx = c.esp + 0x60u;  // 006AEDE0 lea edx, [esp+0x60]
    Push(c, 0xD786B4Cu);  // 006AEDE4 push 0xD786B4C
    Push(c, c.edx);  // 006AEDE9 push edx
    W8(c.esp + 0x60u, uint8_t(0x8u));  // 006AEDEA mov byte ptr [esp+0x60], 0x08
    CallAt(c, R32(0x9221C4u), 0x006AEDF5);  // 006AEDEF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AEDF5 add esp, 0x14
    W32(c.esi, c.eax);  // 006AEDF8 mov [esi], eax
    CallAt(c, 0x0011E570, 0x006AEDFF);  // 006AEDFA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006AEDFF add esp, 0x08
    c.ecx = c.esp + 0x4Cu;  // 006AEE02 lea ecx, [esp+0x4C]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 006AEE06 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x006AEE10);  // 006AEE0B call 0x0011D640
    Push(c, 0x817C78u);  // 006AEE10 push 0x817C78
    c.ecx = c.esp + 0x50u;  // 006AEE15 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x006AEE1E);  // 006AEE19 call 0x0011EB50
    Push(c, c.ebp);  // 006AEE1E push ebp
    c.ecx = c.esp + 0x28u;  // 006AEE1F lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006AEE23 push ecx
    c.eax = 0x2D36ED4Eu;  // 006AEE24 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006AEE29 push eax
    c.edx = c.esp + 0x58u;  // 006AEE2A lea edx, [esp+0x58]
    Push(c, c.edx);  // 006AEE2E push edx
    W8(c.esp + 0x54u, uint8_t(0x9u));  // 006AEE2F mov byte ptr [esp+0x54], 0x09
    CallAt(c, 0x0011F5D0, 0x006AEE39);  // 006AEE34 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006AEE39 add esp, 0x10
    c.ecx = c.esp + 0x4Cu;  // 006AEE3C lea ecx, [esp+0x4C]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 006AEE40 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x006AEE4A);  // 006AEE45 call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 006AEE4A mov eax, [esp+0x2C]
    c.ecx = 0u;  // 006AEE4E xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 006AEE52 setnle cl
    if (c.ecx == c.ebp) goto loc_006AEF0E;  // 006AEE57 jz 0x006AEF0E
    c.edi = 0u;  // 006AEE5D xor edi, edi
    c.esi = 0x1u;  // 006AEE5F mov esi, 0x01
loc_006AEE64:
    c.ebp = c.esi - 0x1u;  // 006AEE64 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 006AEE69 jnb 0x006AEE73
        c.eax = R32(c.esp + 0x24u);  // 006AEE6B mov eax, [esp+0x24]
        c.eax = c.eax + c.edi;  // 006AEE6F add eax, edi
        goto loc_006AEE88;  // 006AEE71 jmp 0x006AEE88
    }
    c.ecx = c.esi + 0x3u;  // 006AEE73 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AEE76 push ecx
    Push(c, c.esi);  // 006AEE77 push esi
    c.ecx = c.esp + 0x2Cu;  // 006AEE78 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x006AEE81);  // 006AEE7C call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 006AEE81 mov edx, [esp+0x24]
    c.eax = c.edi + c.edx * 1;  // 006AEE85 lea eax, [edi+edx*1]
loc_006AEE88:
    c.eax = R32(c.eax);  // 006AEE88 mov eax, [eax]
    Push(c, 0x0u);  // 006AEE8A push 0x00
    Push(c, c.eax);  // 006AEE8C push eax
    CallAt(c, R32(0x922520u), 0x006AEE93);  // 006AEE8D call [0x00922520]
    W32(c.esp + 0x54u, c.eax);  // 006AEE93 mov [esp+0x54], eax
    c.eax = R32(c.esp + 0x28u);  // 006AEE97 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006AEE9B add esp, 0x08
    if (c.ebp >= c.eax) {  // 006AEEA0 jb 0x006AEEB4
        c.eax = c.esi + 0x3u;  // 006AEEA2 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006AEEA5 push eax
        Push(c, c.esi);  // 006AEEA6 push esi
        c.ecx = c.esp + 0x20u;  // 006AEEA7 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006AEEB0);  // 006AEEAB call 0x00015A90
        c.ebx = R32(c.esp + 0x18u);  // 006AEEB0 mov ebx, [esp+0x18]
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 006AEEB4 mov ecx, [esp+0x4C]
    c.eax = c.edi + c.ebx * 1;  // 006AEEB8 lea eax, [edi+ebx*1]
    W32(c.eax, c.ecx);  // 006AEEBB mov [eax], ecx
    if (c.ebp >= R32(c.esp + 0x20u)) {  // 006AEEC1 jb 0x006AEED8
        c.edx = c.esi + 0x3u;  // 006AEEC3 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006AEEC6 push edx
        Push(c, c.esi);  // 006AEEC7 push esi
        c.ecx = c.esp + 0x20u;  // 006AEEC8 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006AEED1);  // 006AEECC call 0x00015A90
        c.ebx = R32(c.esp + 0x18u);  // 006AEED1 mov ebx, [esp+0x18]
        c.eax = c.edi + c.ebx * 1;  // 006AEED5 lea eax, [edi+ebx*1]
    }
    c.eax = R32(c.eax);  // 006AEED8 mov eax, [eax]
    Push(c, 0x7F6000u);  // 006AEEDA push 0x7F6000
    Push(c, c.ecx);  // 006AEEDF push ecx
    c.ecx = c.esp;  // 006AEEE0 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 006AEEE2 mov [esp+0x54], esp
    W32(c.ecx, c.eax);  // 006AEEE6 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006AEEED);  // 006AEEE8 call 0x0011E750
    c.eax = R32(c.esp + 0x34u);  // 006AEEED mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 006AEEF1 add esp, 0x08
    c.esi = c.esi + 1u;  // 006AEEF4 inc esi
    c.edx = 0u;  // 006AEEF5 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 006AEEF7 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006AEEFA add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 006AEEFF setl dl
    c.ecx = c.edx;  // 006AEF02 mov ecx, edx
    if (c.ecx != 0) goto loc_006AEE64;  // 006AEF06 jnz 0x006AEE64
    c.ebp = 0u;  // 006AEF0C xor ebp, ebp
loc_006AEF0E:
    Push(c, 0x817C64u);  // 006AEF0E push 0x817C64
    c.ecx = c.esp + 0x14u;  // 006AEF13 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AEF1C);  // 006AEF17 call 0x0011EB50
    W32(c.esp + 0x4Cu, c.eax);  // 006AEF1C mov [esp+0x4C], eax
    ua = R32(c.esp + 0x20u); ub = c.ebp;
    W8(c.esp + 0x44u, uint8_t(0xAu));  // 006AEF24 mov byte ptr [esp+0x44], 0x0A
    if (ua <= ub) {  // 006AEF29 jnbe 0x006AEF3C
        Push(c, 0x4u);  // 006AEF2B push 0x04
        Push(c, 0x1u);  // 006AEF2D push 0x01
        c.ecx = c.esp + 0x20u;  // 006AEF2F lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006AEF38);  // 006AEF33 call 0x00015A90
        c.ebx = R32(c.esp + 0x18u);  // 006AEF38 mov ebx, [esp+0x18]
    }
    c.edi = R32(c.ebx);  // 006AEF3C mov edi, [ebx]
    Push(c, 0x10u);  // 006AEF3E push 0x10
    CallAt(c, R32(0x922928u), 0x006AEF46);  // 006AEF40 call [0x00922928]
    c.esi = c.eax;  // 006AEF46 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006AEF48 add esp, 0x04
    W32(c.esp + 0x14u, c.esi);  // 006AEF4B mov [esp+0x14], esi
    if (c.esi != c.ebp) {  // 006AEF51 jz 0x006AEF77
        c.eax = R32(c.esp + 0x4Cu);  // 006AEF53 mov eax, [esp+0x4C]
        W32(c.esi, 0x7F4A40u);  // 006AEF57 mov dword ptr [esi], 0x7F4A40
        W32(c.esi + 0x4u, 0x69C070u);  // 006AEF5D mov dword ptr [esi+0x04], 0x69C070
        Push(c, c.eax);  // 006AEF64 push eax
        c.ecx = c.esi + 0xCu;  // 006AEF65 lea ecx, [esi+0x0C]
        W8(c.esp + 0x48u, uint8_t(0xCu));  // 006AEF68 mov byte ptr [esp+0x48], 0x0C
        W32(c.esi + 0x8u, c.edi);  // 006AEF6D mov [esi+0x08], edi
        CallAt(c, 0x0011D5E0, 0x006AEF75);  // 006AEF70 call 0x0011D5E0
        goto loc_006AEF79;  // 006AEF75 jmp 0x006AEF79
    }
    c.esi = 0u;  // 006AEF77 xor esi, esi
loc_006AEF79:
    Push(c, c.ebp);  // 006AEF79 push ebp
    Push(c, c.esi);  // 006AEF7A push esi
    Push(c, c.edi);  // 006AEF7B push edi
    Push(c, c.ebp);  // 006AEF7C push ebp
    Push(c, c.ebp);  // 006AEF7D push ebp
    Push(c, c.ebp);  // 006AEF7E push ebp
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 006AEF7F mov byte ptr [esp+0x5C], 0x0A
    CallAt(c, R32(0x92216Cu), 0x006AEF8A);  // 006AEF84 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006AEF8A add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006AEF8D lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 006AEF91 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x006AEF9B);  // 006AEF96 call 0x0011D640
    Push(c, 0x3FC00000u);  // 006AEF9B push 0x3FC00000
    CallAt(c, R32(0x922230u), 0x006AEFA6);  // 006AEFA0 call [0x00922230]
    FstpF(c, c.esp);  // 006AEFA6 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x006AEFAE);  // 006AEFA9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006AEFAE add esp, 0x04
    Push(c, 0x817C50u);  // 006AEFB1 push 0x817C50
    c.ecx = c.esp + 0x14u;  // 006AEFB6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AEFBF);  // 006AEFBA call 0x0011EB50
    W32(c.esp + 0x4Cu, c.eax);  // 006AEFBF mov [esp+0x4C], eax
    ua = R32(c.esp + 0x20u); ub = 0x1u;
    W8(c.esp + 0x44u, uint8_t(0xDu));  // 006AEFC8 mov byte ptr [esp+0x44], 0x0D
    if (ua <= ub) {  // 006AEFCD jnbe 0x006AEFE0
        Push(c, 0x5u);  // 006AEFCF push 0x05
        Push(c, 0x2u);  // 006AEFD1 push 0x02
        c.ecx = c.esp + 0x20u;  // 006AEFD3 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006AEFDC);  // 006AEFD7 call 0x00015A90
        c.ebx = R32(c.esp + 0x18u);  // 006AEFDC mov ebx, [esp+0x18]
    }
    c.edi = R32(c.ebx + 0x4u);  // 006AEFE0 mov edi, [ebx+0x04]
    Push(c, 0x10u);  // 006AEFE3 push 0x10
    CallAt(c, R32(0x922928u), 0x006AEFEB);  // 006AEFE5 call [0x00922928]
    c.esi = c.eax;  // 006AEFEB mov esi, eax
    c.esp = c.esp + 0x4u;  // 006AEFED add esp, 0x04
    W32(c.esp + 0x14u, c.esi);  // 006AEFF0 mov [esp+0x14], esi
    if (c.esi != c.ebp) {  // 006AEFF6 jz 0x006AF01C
        c.ecx = R32(c.esp + 0x4Cu);  // 006AEFF8 mov ecx, [esp+0x4C]
        Push(c, c.ecx);  // 006AEFFC push ecx
        W32(c.esi, 0x7F4A40u);  // 006AEFFD mov dword ptr [esi], 0x7F4A40
        W32(c.esi + 0x4u, 0x69C070u);  // 006AF003 mov dword ptr [esi+0x04], 0x69C070
        c.ecx = c.esi + 0xCu;  // 006AF00A lea ecx, [esi+0x0C]
        W8(c.esp + 0x48u, uint8_t(0xFu));  // 006AF00D mov byte ptr [esp+0x48], 0x0F
        W32(c.esi + 0x8u, c.edi);  // 006AF012 mov [esi+0x08], edi
        CallAt(c, 0x0011D5E0, 0x006AF01A);  // 006AF015 call 0x0011D5E0
        goto loc_006AF01E;  // 006AF01A jmp 0x006AF01E
    }
    c.esi = 0u;  // 006AF01C xor esi, esi
loc_006AF01E:
    Push(c, c.ebp);  // 006AF01E push ebp
    Push(c, c.esi);  // 006AF01F push esi
    Push(c, c.edi);  // 006AF020 push edi
    Push(c, c.ebp);  // 006AF021 push ebp
    Push(c, c.ebp);  // 006AF022 push ebp
    Push(c, c.ebp);  // 006AF023 push ebp
    W8(c.esp + 0x5Cu, uint8_t(0xDu));  // 006AF024 mov byte ptr [esp+0x5C], 0x0D
    CallAt(c, R32(0x92216Cu), 0x006AF02F);  // 006AF029 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006AF02F add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006AF032 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 006AF036 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x006AF040);  // 006AF03B call 0x0011D640
    Push(c, 0x40000000u);  // 006AF040 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006AF04A);  // 006AF045 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006AF04A add esp, 0x04
    Push(c, 0x80AAECu);  // 006AF04D push 0x80AAEC
    c.ecx = c.esp + 0x50u;  // 006AF052 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x006AF05B);  // 006AF056 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006AF05B mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 006AF061 mov eax, [edx+0x8A0]
    Push(c, c.ebp);  // 006AF067 push ebp
    Push(c, c.ebp);  // 006AF068 push ebp
    c.ecx = c.esp + 0x54u;  // 006AF069 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 006AF06D push ecx
    Push(c, c.eax);  // 006AF06E push eax
    W8(c.esp + 0x54u, uint8_t(0x10u));  // 006AF06F mov byte ptr [esp+0x54], 0x10
    CallAt(c, R32(0x92220Cu), 0x006AF07A);  // 006AF074 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006AF07A add esp, 0x10
    c.ecx = c.esp + 0x4Cu;  // 006AF07D lea ecx, [esp+0x4C]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 006AF081 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x006AF08B);  // 006AF086 call 0x0011D640
    ua = c.ebx; ub = c.ebp;
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 006AF08D mov byte ptr [esp+0x44], 0x01
    if (ua != ub) {  // 006AF092 jz 0x006AF09D
        Push(c, c.ebx);  // 006AF094 push ebx
        CallAt(c, 0x002F5E10, 0x006AF09A);  // 006AF095 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AF09A add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 006AF09D mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 006AF0A3 mov byte ptr [esp+0x44], 0x00
    if (ua != ub) {  // 006AF0A8 jz 0x006AF0B3
        Push(c, c.eax);  // 006AF0AA push eax
        CallAt(c, 0x002F5E10, 0x006AF0B0);  // 006AF0AB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AF0B0 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 006AF0B3 mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 006AF0B9 mov dword ptr [esp+0x44], 0xFFFFFFFF
    if (ua != ub) {  // 006AF0C1 jz 0x006AF0CC
        Push(c, c.eax);  // 006AF0C3 push eax
        CallAt(c, 0x002F5E10, 0x006AF0C9);  // 006AF0C4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AF0C9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 006AF0CC mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 006AF0D0 pop edi
    c.esi = Pop(c);  // 006AF0D1 pop esi
    c.ebp = Pop(c);  // 006AF0D2 pop ebp
    W32(c.fs_base, c.ecx);  // 006AF0D3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006AF0DA pop ebx
    c.esp = c.esp + 0x38u;  // 006AF0DB add esp, 0x38
    return Ret(c);  // 006AF0DE ret
}

// BroLvl_omaheach_GetOrigin_Wait_wounded_drone (006B0EA0): calls the script interface's ScrEnt_GetOrigin, Scr_Wait, the script interface's ScrEnt_GetOrigin, BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0 ("wounded_drone"), BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0 ("sucker_tank"), BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0 ("tank_killer"), BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0 ("lci_beached"), BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0 ("trench_begin"), BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0 ("ridge"), BroLvl_omaheach_GetEntArray_DynArray_Resize ("weapon_kar98"), BroLvl_omaheach_GetEntArray_DynArray_Resize ("weapon_stielhandgranate"), BroLvl_omaheach_GetEntArray_DynArray_Resize ("weapon_mp44"), BroLvl_omaheach_GetEntArray_DynArray_Resize ("weapon_m1garand"), BroLvl_omaheach_GetEntArray_DynArray_Resize ("actor_omaha_wehrmacht_mp44"), BroLvl_omaheach_GetEntArray_DynArray_Resize ("actor_omaha_wehrmacht_kar98"), BroLvl_omaheach_GetEntArray_DynArray_Resize ("item_health_medium"), BroLvl_omaheach_GetEntArray_DynArray_Resize ("misc_mg42")
void BroLvl_omaheach_GetOrigin_Wait_wounded_drone(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x1Cu;  // 006B0EA0 sub esp, 0x1C
    c.eax = R32(0x921FA8u);  // 006B0EA3 mov eax, [0x00921FA8]
    Push(c, c.esi);  // 006B0EA8 push esi
    Push(c, c.eax);  // 006B0EA9 push eax
    c.ecx = c.esp + 0x18u;  // 006B0EAA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006B0EAE push ecx
    CallAt(c, R32(0x922B20u), 0x006B0EB5);  // 006B0EAF call [0x00922B20]
    c.edx = R32(c.eax);  // 006B0EB5 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006B0EB7 mov ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.edx);  // 006B0EBA mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x8u);  // 006B0EBE mov edx, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 006B0EC1 mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 006B0EC5 movss xmm0, dword ptr [esp+0x14]
    c.esp = c.esp + 0x8u;  // 006B0ECB add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(0x817F24u);
    W32(c.esp + 0x10u, c.edx);  // 006B0ED5 mov [esp+0x10], edx
    if (!(fa > fb)) goto loc_006B0F21;  // 006B0ED9 jbe 0x006B0F21
    goto loc_006B0EE0;  // 006B0EDB jmp 0x006B0EE0
loc_006B0EE0:
    Push(c, 0x3F000000u);  // 006B0EE0 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006B0EEA);  // 006B0EE5 call 0x0011E4F0
    c.eax = R32(0x921FA8u);  // 006B0EEA mov eax, [0x00921FA8]
    Push(c, c.eax);  // 006B0EEF push eax
    c.ecx = c.esp + 0x1Cu;  // 006B0EF0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B0EF4 push ecx
    CallAt(c, R32(0x922B20u), 0x006B0EFB);  // 006B0EF5 call [0x00922B20]
    c.edx = R32(c.eax);  // 006B0EFB mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006B0EFD mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 006B0F00 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 006B0F04 mov edx, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 006B0F07 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 006B0F0B movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0xCu;  // 006B0F11 add esp, 0x0C
    fa = c.xmm[0].f[0]; fb = F(0x817F24u);
    W32(c.esp + 0x10u, c.edx);  // 006B0F1B mov [esp+0x10], edx
    if (fa > fb) goto loc_006B0EE0;  // 006B0F1F jnbe 0x006B0EE0
loc_006B0F21:
    c.eax = R32(0x921F94u);  // 006B0F21 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B0F28 jz 0x006B0F2F
        c.esi = c.eax + 0x4u;  // 006B0F2A lea esi, [eax+0x04]
        goto loc_006B0F31;  // 006B0F2D jmp 0x006B0F31
    }
    c.esi = 0u;  // 006B0F2F xor esi, esi
loc_006B0F31:
    Push(c, c.ecx);  // 006B0F31 push ecx
    c.eax = c.esp;  // 006B0F32 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B0F34 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 006B0F38 mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B0F3B mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B0F40 push eax
    Push(c, c.ecx);  // 006B0F41 push ecx
    c.ecx = c.esp;  // 006B0F42 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B0F44 mov [esp+0x10], esp
    Push(c, 0x7F8270u);  // 006B0F48 push 0x7F8270
    CallAt(c, 0x0011EB50, 0x006B0F52);  // 006B0F4D call 0x0011EB50
    Push(c, c.ecx);  // 006B0F52 push ecx
    c.ecx = R32(c.esi);  // 006B0F53 mov ecx, [esi]
    c.eax = c.esp;  // 006B0F55 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B0F57 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006B0F5B mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B0F62);  // 006B0F5D call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B0F62 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B0F67 add esp, 0x10
    if (c.eax != 0) {  // 006B0F6C jz 0x006B0F73
        c.esi = c.eax + 0x4u;  // 006B0F6E lea esi, [eax+0x04]
        goto loc_006B0F75;  // 006B0F71 jmp 0x006B0F75
    }
    c.esi = 0u;  // 006B0F73 xor esi, esi
loc_006B0F75:
    Push(c, c.ecx);  // 006B0F75 push ecx
    c.eax = c.esp;  // 006B0F76 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B0F78 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 006B0F7C mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B0F7F mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B0F84 push eax
    Push(c, c.ecx);  // 006B0F85 push ecx
    c.ecx = c.esp;  // 006B0F86 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B0F88 mov [esp+0x10], esp
    Push(c, 0x816C38u);  // 006B0F8C push 0x816C38
    CallAt(c, 0x0011EB50, 0x006B0F96);  // 006B0F91 call 0x0011EB50
    c.edx = R32(c.esi);  // 006B0F96 mov edx, [esi]
    Push(c, c.ecx);  // 006B0F98 push ecx
    c.eax = c.esp;  // 006B0F99 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B0F9B mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006B0F9F mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006B0FA6);  // 006B0FA1 call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B0FA6 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B0FAB add esp, 0x10
    if (c.eax != 0) {  // 006B0FB0 jz 0x006B0FB7
        c.esi = c.eax + 0x4u;  // 006B0FB2 lea esi, [eax+0x04]
        goto loc_006B0FB9;  // 006B0FB5 jmp 0x006B0FB9
    }
    c.esi = 0u;  // 006B0FB7 xor esi, esi
loc_006B0FB9:
    Push(c, c.ecx);  // 006B0FB9 push ecx
    c.eax = c.esp;  // 006B0FBA mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B0FBC mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 006B0FC0 mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B0FC3 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B0FC8 push eax
    Push(c, c.ecx);  // 006B0FC9 push ecx
    c.ecx = c.esp;  // 006B0FCA mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B0FCC mov [esp+0x10], esp
    Push(c, 0x81638Cu);  // 006B0FD0 push 0x81638C
    CallAt(c, 0x0011EB50, 0x006B0FDA);  // 006B0FD5 call 0x0011EB50
    Push(c, c.ecx);  // 006B0FDA push ecx
    c.ecx = R32(c.esi);  // 006B0FDB mov ecx, [esi]
    c.eax = c.esp;  // 006B0FDD mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B0FDF mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006B0FE3 mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B0FEA);  // 006B0FE5 call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B0FEA mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B0FEF add esp, 0x10
    if (c.eax != 0) {  // 006B0FF4 jz 0x006B0FFB
        c.esi = c.eax + 0x4u;  // 006B0FF6 lea esi, [eax+0x04]
        goto loc_006B0FFD;  // 006B0FF9 jmp 0x006B0FFD
    }
    c.esi = 0u;  // 006B0FFB xor esi, esi
loc_006B0FFD:
    Push(c, c.ecx);  // 006B0FFD push ecx
    c.eax = c.esp;  // 006B0FFE mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B1000 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 006B1004 mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B1007 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B100C push eax
    Push(c, c.ecx);  // 006B100D push ecx
    c.ecx = c.esp;  // 006B100E mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B1010 mov [esp+0x10], esp
    Push(c, 0x817354u);  // 006B1014 push 0x817354
    CallAt(c, 0x0011EB50, 0x006B101E);  // 006B1019 call 0x0011EB50
    c.edx = R32(c.esi);  // 006B101E mov edx, [esi]
    Push(c, c.ecx);  // 006B1020 push ecx
    c.eax = c.esp;  // 006B1021 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B1023 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006B1027 mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006B102E);  // 006B1029 call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B102E mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B1033 add esp, 0x10
    if (c.eax != 0) {  // 006B1038 jz 0x006B103F
        c.esi = c.eax + 0x4u;  // 006B103A lea esi, [eax+0x04]
        goto loc_006B1041;  // 006B103D jmp 0x006B1041
    }
    c.esi = 0u;  // 006B103F xor esi, esi
loc_006B1041:
    Push(c, c.ecx);  // 006B1041 push ecx
    c.eax = c.esp;  // 006B1042 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B1044 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 006B1048 mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B104B mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B1050 push eax
    Push(c, c.ecx);  // 006B1051 push ecx
    c.ecx = c.esp;  // 006B1052 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B1054 mov [esp+0x10], esp
    Push(c, 0x817F14u);  // 006B1058 push 0x817F14
    CallAt(c, 0x0011EB50, 0x006B1062);  // 006B105D call 0x0011EB50
    Push(c, c.ecx);  // 006B1062 push ecx
    c.ecx = R32(c.esi);  // 006B1063 mov ecx, [esi]
    c.eax = c.esp;  // 006B1065 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B1067 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006B106B mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B1072);  // 006B106D call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B1072 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B1077 add esp, 0x10
    if (c.eax != 0) {  // 006B107C jz 0x006B1083
        c.esi = c.eax + 0x4u;  // 006B107E lea esi, [eax+0x04]
        goto loc_006B1085;  // 006B1081 jmp 0x006B1085
    }
    c.esi = 0u;  // 006B1083 xor esi, esi
loc_006B1085:
    Push(c, c.ecx);  // 006B1085 push ecx
    c.eax = c.esp;  // 006B1086 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B1088 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 006B108C mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B108F mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B1094 push eax
    Push(c, c.ecx);  // 006B1095 push ecx
    c.ecx = c.esp;  // 006B1096 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B1098 mov [esp+0x10], esp
    Push(c, 0x816D24u);  // 006B109C push 0x816D24
    CallAt(c, 0x0011EB50, 0x006B10A6);  // 006B10A1 call 0x0011EB50
    c.edx = R32(c.esi);  // 006B10A6 mov edx, [esi]
    Push(c, c.ecx);  // 006B10A8 push ecx
    c.eax = c.esp;  // 006B10A9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B10AB mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006B10AF mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006B10B6);  // 006B10B1 call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B10B6 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B10BB add esp, 0x10
    if (c.eax != 0) {  // 006B10C0 jz 0x006B10C7
        c.esi = c.eax + 0x4u;  // 006B10C2 lea esi, [eax+0x04]
        goto loc_006B10C9;  // 006B10C5 jmp 0x006B10C9
    }
    c.esi = 0u;  // 006B10C7 xor esi, esi
loc_006B10C9:
    LoadSS(c, 0, R32(0x817F10u));  // 006B10C9 movss xmm0, dword ptr [0x00817F10]
    LoadSS(c, 1, R32(0x817F0Cu));  // 006B10D1 movss xmm1, dword ptr [0x00817F0C]
    c.esp = c.esp - 0xCu;  // 006B10D9 sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006B10DC movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7D17B4u));  // 006B10E2 movss xmm0, dword ptr [0x007D17B4]
    c.ecx = R32(c.esp + 0x14u);  // 006B10EA mov ecx, [esp+0x14]
    c.eax = c.esp;  // 006B10EE mov eax, esp
    W32(c.eax, c.ecx);  // 006B10F0 mov [eax], ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006B10F2 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 006B10F8 xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x18u);  // 006B10FB mov edx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 006B10FF mov [eax+0x04], edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006B1102 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 006B1108 mov ecx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 006B110C mov [eax+0x08], ecx
    c.esp = c.esp - 0xCu;  // 006B110F sub esp, 0x0C
    c.edx = c.esp;  // 006B1112 mov edx, esp
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006B1114 movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x817F08u));  // 006B111A movss xmm1, dword ptr [0x00817F08]
    c.eax = R32(c.esp + 0x20u);  // 006B1122 mov eax, [esp+0x20]
    W32(c.edx, c.eax);  // 006B1126 mov [edx], eax
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006B1128 movss [esp+0x24], xmm1
    c.ecx = R32(c.esp + 0x24u);  // 006B112E mov ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006B1132 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 006B1138 mov eax, [esp+0x28]
    W32(c.edx + 0x4u, c.ecx);  // 006B113C mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 006B113F mov [edx+0x08], eax
    c.eax = 0xA106E9BDu;  // 006B1142 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006B1147 push eax
    Push(c, c.ecx);  // 006B1148 push ecx
    c.ecx = c.esp;  // 006B1149 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006B114B mov [esp+0x24], esp
    Push(c, 0x817EF8u);  // 006B114F push 0x817EF8
    CallAt(c, 0x0011EB50, 0x006B1159);  // 006B1154 call 0x0011EB50
    Push(c, c.ecx);  // 006B1159 push ecx
    c.ecx = R32(c.esi);  // 006B115A mov ecx, [esi]
    c.eax = c.esp;  // 006B115C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B115E mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B1162 mov [eax], ecx
    CallAt(c, 0x006A93E0, 0x006B1169);  // 006B1164 call 0x006A93E0
    c.eax = R32(0x921F94u);  // 006B1169 mov eax, [0x00921F94]
    c.esp = c.esp + 0x24u;  // 006B116E add esp, 0x24
    if (c.eax != 0) {  // 006B1173 jz 0x006B117A
        c.esi = c.eax + 0x4u;  // 006B1175 lea esi, [eax+0x04]
        goto loc_006B117C;  // 006B1178 jmp 0x006B117C
    }
    c.esi = 0u;  // 006B117A xor esi, esi
loc_006B117C:
    LoadSS(c, 0, R32(0x817F10u));  // 006B117C movss xmm0, dword ptr [0x00817F10]
    LoadSS(c, 1, R32(0x817F0Cu));  // 006B1184 movss xmm1, dword ptr [0x00817F0C]
    c.esp = c.esp - 0xCu;  // 006B118C sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006B118F movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7D17B4u));  // 006B1195 movss xmm0, dword ptr [0x007D17B4]
    c.eax = R32(c.esp + 0x14u);  // 006B119D mov eax, [esp+0x14]
    c.edx = c.esp;  // 006B11A1 mov edx, esp
    W32(c.edx, c.eax);  // 006B11A3 mov [edx], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006B11A5 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 006B11AB xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x18u);  // 006B11AE mov ecx, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 006B11B2 mov [edx+0x04], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006B11B5 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 006B11BB mov eax, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 006B11BF mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 006B11C2 sub esp, 0x0C
    c.ecx = c.esp;  // 006B11C5 mov ecx, esp
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006B11C7 movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x817F08u));  // 006B11CD movss xmm1, dword ptr [0x00817F08]
    c.edx = R32(c.esp + 0x20u);  // 006B11D5 mov edx, [esp+0x20]
    W32(c.ecx, c.edx);  // 006B11D9 mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006B11DB movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 006B11E1 mov eax, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 006B11E5 mov [ecx+0x04], eax
    c.eax = 0xA106E9BDu;  // 006B11E8 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006B11ED push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B11EE movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 006B11F4 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006B11F8 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006B11F9 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 006B11FC mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006B11FE mov [esp+0x24], esp
    Push(c, 0x82DE7Cu);  // 006B1202 push 0x82DE7C
    CallAt(c, 0x0011EB50, 0x006B120C);  // 006B1207 call 0x0011EB50
    Push(c, c.ecx);  // 006B120C push ecx
    c.ecx = R32(c.esi);  // 006B120D mov ecx, [esi]
    c.eax = c.esp;  // 006B120F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B1211 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B1215 mov [eax], ecx
    CallAt(c, 0x006A93E0, 0x006B121C);  // 006B1217 call 0x006A93E0
    c.eax = R32(0x921F94u);  // 006B121C mov eax, [0x00921F94]
    c.esp = c.esp + 0x24u;  // 006B1221 add esp, 0x24
    if (c.eax != 0) {  // 006B1226 jz 0x006B122D
        c.esi = c.eax + 0x4u;  // 006B1228 lea esi, [eax+0x04]
        goto loc_006B122F;  // 006B122B jmp 0x006B122F
    }
    c.esi = 0u;  // 006B122D xor esi, esi
loc_006B122F:
    LoadSS(c, 0, R32(0x817F10u));  // 006B122F movss xmm0, dword ptr [0x00817F10]
    LoadSS(c, 1, R32(0x817F0Cu));  // 006B1237 movss xmm1, dword ptr [0x00817F0C]
    c.esp = c.esp - 0xCu;  // 006B123F sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006B1242 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7D17B4u));  // 006B1248 movss xmm0, dword ptr [0x007D17B4]
    c.eax = R32(c.esp + 0x14u);  // 006B1250 mov eax, [esp+0x14]
    c.edx = c.esp;  // 006B1254 mov edx, esp
    W32(c.edx, c.eax);  // 006B1256 mov [edx], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006B1258 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 006B125E xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x18u);  // 006B1261 mov ecx, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 006B1265 mov [edx+0x04], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006B1268 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 006B126E mov eax, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 006B1272 mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 006B1275 sub esp, 0x0C
    c.ecx = c.esp;  // 006B1278 mov ecx, esp
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006B127A movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x817F08u));  // 006B1280 movss xmm1, dword ptr [0x00817F08]
    c.edx = R32(c.esp + 0x20u);  // 006B1288 mov edx, [esp+0x20]
    W32(c.ecx, c.edx);  // 006B128C mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006B128E movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 006B1294 mov eax, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 006B1298 mov [ecx+0x04], eax
    c.eax = 0xA106E9BDu;  // 006B129B mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006B12A0 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B12A1 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 006B12A7 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006B12AB push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006B12AC mov [ecx+0x08], edx
    c.ecx = c.esp;  // 006B12AF mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006B12B1 mov [esp+0x24], esp
    Push(c, 0x817EECu);  // 006B12B5 push 0x817EEC
    CallAt(c, 0x0011EB50, 0x006B12BF);  // 006B12BA call 0x0011EB50
    Push(c, c.ecx);  // 006B12BF push ecx
    c.ecx = R32(c.esi);  // 006B12C0 mov ecx, [esi]
    c.eax = c.esp;  // 006B12C2 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B12C4 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B12C8 mov [eax], ecx
    CallAt(c, 0x006A93E0, 0x006B12CF);  // 006B12CA call 0x006A93E0
    c.eax = R32(0x921F94u);  // 006B12CF mov eax, [0x00921F94]
    c.esp = c.esp + 0x24u;  // 006B12D4 add esp, 0x24
    if (c.eax != 0) {  // 006B12D9 jz 0x006B12E0
        c.esi = c.eax + 0x4u;  // 006B12DB lea esi, [eax+0x04]
        goto loc_006B12E2;  // 006B12DE jmp 0x006B12E2
    }
    c.esi = 0u;  // 006B12E0 xor esi, esi
loc_006B12E2:
    LoadSS(c, 0, R32(0x817F10u));  // 006B12E2 movss xmm0, dword ptr [0x00817F10]
    LoadSS(c, 1, R32(0x817F0Cu));  // 006B12EA movss xmm1, dword ptr [0x00817F0C]
    c.esp = c.esp - 0xCu;  // 006B12F2 sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006B12F5 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7D17B4u));  // 006B12FB movss xmm0, dword ptr [0x007D17B4]
    c.eax = R32(c.esp + 0x14u);  // 006B1303 mov eax, [esp+0x14]
    c.edx = c.esp;  // 006B1307 mov edx, esp
    W32(c.edx, c.eax);  // 006B1309 mov [edx], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006B130B movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 006B1311 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x18u);  // 006B1314 mov ecx, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 006B1318 mov [edx+0x04], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006B131B movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 006B1321 mov eax, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 006B1325 mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 006B1328 sub esp, 0x0C
    c.ecx = c.esp;  // 006B132B mov ecx, esp
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006B132D movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x817F08u));  // 006B1333 movss xmm1, dword ptr [0x00817F08]
    c.edx = R32(c.esp + 0x20u);  // 006B133B mov edx, [esp+0x20]
    W32(c.ecx, c.edx);  // 006B133F mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006B1341 movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 006B1347 mov eax, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 006B134B mov [ecx+0x04], eax
    c.eax = 0xA106E9BDu;  // 006B134E mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006B1353 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B1354 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 006B135A mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006B135E push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006B135F mov [ecx+0x08], edx
    c.ecx = c.esp;  // 006B1362 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006B1364 mov [esp+0x24], esp
    Push(c, 0x817EDCu);  // 006B1368 push 0x817EDC
    CallAt(c, 0x0011EB50, 0x006B1372);  // 006B136D call 0x0011EB50
    Push(c, c.ecx);  // 006B1372 push ecx
    c.ecx = R32(c.esi);  // 006B1373 mov ecx, [esi]
    c.eax = c.esp;  // 006B1375 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B1377 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B137B mov [eax], ecx
    CallAt(c, 0x006A93E0, 0x006B1382);  // 006B137D call 0x006A93E0
    c.eax = R32(0x921F94u);  // 006B1382 mov eax, [0x00921F94]
    c.esp = c.esp + 0x24u;  // 006B1387 add esp, 0x24
    if (c.eax != 0) {  // 006B138C jz 0x006B1393
        c.esi = c.eax + 0x4u;  // 006B138E lea esi, [eax+0x04]
        goto loc_006B1395;  // 006B1391 jmp 0x006B1395
    }
    c.esi = 0u;  // 006B1393 xor esi, esi
loc_006B1395:
    LoadSS(c, 0, R32(0x817F10u));  // 006B1395 movss xmm0, dword ptr [0x00817F10]
    LoadSS(c, 1, R32(0x817F0Cu));  // 006B139D movss xmm1, dword ptr [0x00817F0C]
    c.esp = c.esp - 0xCu;  // 006B13A5 sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006B13A8 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7D17B4u));  // 006B13AE movss xmm0, dword ptr [0x007D17B4]
    c.eax = R32(c.esp + 0x14u);  // 006B13B6 mov eax, [esp+0x14]
    c.edx = c.esp;  // 006B13BA mov edx, esp
    W32(c.edx, c.eax);  // 006B13BC mov [edx], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006B13BE movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 006B13C4 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x18u);  // 006B13C7 mov ecx, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 006B13CB mov [edx+0x04], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006B13CE movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 006B13D4 mov eax, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 006B13D8 mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 006B13DB sub esp, 0x0C
    c.ecx = c.esp;  // 006B13DE mov ecx, esp
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006B13E0 movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x817F08u));  // 006B13E6 movss xmm1, dword ptr [0x00817F08]
    c.edx = R32(c.esp + 0x20u);  // 006B13EE mov edx, [esp+0x20]
    W32(c.ecx, c.edx);  // 006B13F2 mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006B13F4 movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 006B13FA mov eax, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 006B13FE mov [ecx+0x04], eax
    c.eax = 0xA106E9BDu;  // 006B1401 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006B1406 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B1407 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 006B140D mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006B1411 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006B1412 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 006B1415 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006B1417 mov [esp+0x24], esp
    Push(c, 0x817820u);  // 006B141B push 0x817820
    CallAt(c, 0x0011EB50, 0x006B1425);  // 006B1420 call 0x0011EB50
    Push(c, c.ecx);  // 006B1425 push ecx
    c.ecx = R32(c.esi);  // 006B1426 mov ecx, [esi]
    c.eax = c.esp;  // 006B1428 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B142A mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B142E mov [eax], ecx
    CallAt(c, 0x006A93E0, 0x006B1435);  // 006B1430 call 0x006A93E0
    c.eax = R32(0x921F94u);  // 006B1435 mov eax, [0x00921F94]
    c.esp = c.esp + 0x24u;  // 006B143A add esp, 0x24
    if (c.eax != 0) {  // 006B143F jz 0x006B1446
        c.esi = c.eax + 0x4u;  // 006B1441 lea esi, [eax+0x04]
        goto loc_006B1448;  // 006B1444 jmp 0x006B1448
    }
    c.esi = 0u;  // 006B1446 xor esi, esi
loc_006B1448:
    LoadSS(c, 0, R32(0x817F10u));  // 006B1448 movss xmm0, dword ptr [0x00817F10]
    LoadSS(c, 1, R32(0x817F0Cu));  // 006B1450 movss xmm1, dword ptr [0x00817F0C]
    c.esp = c.esp - 0xCu;  // 006B1458 sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006B145B movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7D17B4u));  // 006B1461 movss xmm0, dword ptr [0x007D17B4]
    c.eax = R32(c.esp + 0x14u);  // 006B1469 mov eax, [esp+0x14]
    c.edx = c.esp;  // 006B146D mov edx, esp
    W32(c.edx, c.eax);  // 006B146F mov [edx], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006B1471 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 006B1477 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x18u);  // 006B147A mov ecx, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 006B147E mov [edx+0x04], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006B1481 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 006B1487 mov eax, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 006B148B mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 006B148E sub esp, 0x0C
    c.ecx = c.esp;  // 006B1491 mov ecx, esp
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006B1493 movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x817F08u));  // 006B1499 movss xmm1, dword ptr [0x00817F08]
    c.edx = R32(c.esp + 0x20u);  // 006B14A1 mov edx, [esp+0x20]
    W32(c.ecx, c.edx);  // 006B14A5 mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006B14A7 movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 006B14AD mov eax, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 006B14B1 mov [ecx+0x04], eax
    c.eax = 0xA106E9BDu;  // 006B14B4 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006B14B9 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B14BA movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 006B14C0 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006B14C4 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006B14C5 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 006B14C8 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006B14CA mov [esp+0x24], esp
    Push(c, 0x81783Cu);  // 006B14CE push 0x81783C
    CallAt(c, 0x0011EB50, 0x006B14D8);  // 006B14D3 call 0x0011EB50
    Push(c, c.ecx);  // 006B14D8 push ecx
    c.ecx = R32(c.esi);  // 006B14D9 mov ecx, [esi]
    c.eax = c.esp;  // 006B14DB mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B14DD mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B14E1 mov [eax], ecx
    CallAt(c, 0x006A93E0, 0x006B14E8);  // 006B14E3 call 0x006A93E0
    c.eax = R32(0x921F94u);  // 006B14E8 mov eax, [0x00921F94]
    c.esp = c.esp + 0x24u;  // 006B14ED add esp, 0x24
    if (c.eax != 0) {  // 006B14F2 jz 0x006B14F9
        c.esi = c.eax + 0x4u;  // 006B14F4 lea esi, [eax+0x04]
        goto loc_006B14FB;  // 006B14F7 jmp 0x006B14FB
    }
    c.esi = 0u;  // 006B14F9 xor esi, esi
loc_006B14FB:
    LoadSS(c, 0, R32(0x817F10u));  // 006B14FB movss xmm0, dword ptr [0x00817F10]
    LoadSS(c, 1, R32(0x817F0Cu));  // 006B1503 movss xmm1, dword ptr [0x00817F0C]
    c.esp = c.esp - 0xCu;  // 006B150B sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006B150E movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7D17B4u));  // 006B1514 movss xmm0, dword ptr [0x007D17B4]
    c.eax = R32(c.esp + 0x14u);  // 006B151C mov eax, [esp+0x14]
    c.edx = c.esp;  // 006B1520 mov edx, esp
    W32(c.edx, c.eax);  // 006B1522 mov [edx], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006B1524 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 006B152A xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x18u);  // 006B152D mov ecx, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 006B1531 mov [edx+0x04], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006B1534 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 006B153A mov eax, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 006B153E mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 006B1541 sub esp, 0x0C
    c.ecx = c.esp;  // 006B1544 mov ecx, esp
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006B1546 movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x817F08u));  // 006B154C movss xmm1, dword ptr [0x00817F08]
    c.edx = R32(c.esp + 0x20u);  // 006B1554 mov edx, [esp+0x20]
    W32(c.ecx, c.edx);  // 006B1558 mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006B155A movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 006B1560 mov eax, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 006B1564 mov [ecx+0x04], eax
    c.eax = 0xA106E9BDu;  // 006B1567 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006B156C push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B156D movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 006B1573 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006B1577 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006B1578 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 006B157B mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006B157D mov [esp+0x24], esp
    Push(c, 0x8372E4u);  // 006B1581 push 0x8372E4
    CallAt(c, 0x0011EB50, 0x006B158B);  // 006B1586 call 0x0011EB50
    Push(c, c.ecx);  // 006B158B push ecx
    c.ecx = R32(c.esi);  // 006B158C mov ecx, [esi]
    c.eax = c.esp;  // 006B158E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B1590 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B1594 mov [eax], ecx
    CallAt(c, 0x006A93E0, 0x006B159B);  // 006B1596 call 0x006A93E0
    c.eax = R32(0x921F94u);  // 006B159B mov eax, [0x00921F94]
    c.esp = c.esp + 0x24u;  // 006B15A0 add esp, 0x24
    if (c.eax != 0) {  // 006B15A5 jz 0x006B15AC
        c.esi = c.eax + 0x4u;  // 006B15A7 lea esi, [eax+0x04]
        goto loc_006B15AE;  // 006B15AA jmp 0x006B15AE
    }
    c.esi = 0u;  // 006B15AC xor esi, esi
loc_006B15AE:
    LoadSS(c, 0, R32(0x817F10u));  // 006B15AE movss xmm0, dword ptr [0x00817F10]
    LoadSS(c, 1, R32(0x817F0Cu));  // 006B15B6 movss xmm1, dword ptr [0x00817F0C]
    c.esp = c.esp - 0xCu;  // 006B15BE sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006B15C1 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7D17B4u));  // 006B15C7 movss xmm0, dword ptr [0x007D17B4]
    c.eax = R32(c.esp + 0x14u);  // 006B15CF mov eax, [esp+0x14]
    c.edx = c.esp;  // 006B15D3 mov edx, esp
    W32(c.edx, c.eax);  // 006B15D5 mov [edx], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006B15D7 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 006B15DD xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x18u);  // 006B15E0 mov ecx, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 006B15E4 mov [edx+0x04], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006B15E7 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 006B15ED mov eax, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 006B15F1 mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 006B15F4 sub esp, 0x0C
    c.ecx = c.esp;  // 006B15F7 mov ecx, esp
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006B15F9 movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x817F08u));  // 006B15FF movss xmm1, dword ptr [0x00817F08]
    c.edx = R32(c.esp + 0x20u);  // 006B1607 mov edx, [esp+0x20]
    W32(c.ecx, c.edx);  // 006B160B mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006B160D movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 006B1613 mov eax, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 006B1617 mov [ecx+0x04], eax
    c.eax = 0xA106E9BDu;  // 006B161A mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006B161F push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B1620 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 006B1626 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006B162A push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006B162B mov [ecx+0x08], edx
    c.ecx = c.esp;  // 006B162E mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006B1630 mov [esp+0x24], esp
    Push(c, 0x839E80u);  // 006B1634 push 0x839E80
    CallAt(c, 0x0011EB50, 0x006B163E);  // 006B1639 call 0x0011EB50
    Push(c, c.ecx);  // 006B163E push ecx
    c.ecx = R32(c.esi);  // 006B163F mov ecx, [esi]
    c.eax = c.esp;  // 006B1641 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B1643 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B1647 mov [eax], ecx
    CallAt(c, 0x006A93E0, 0x006B164E);  // 006B1649 call 0x006A93E0
    c.esp = c.esp + 0x24u;  // 006B164E add esp, 0x24
    c.esi = Pop(c);  // 006B1651 pop esi
    c.esp = c.esp + 0x1Cu;  // 006B1652 add esp, 0x1C
    return Ret(c);  // 006B1655 ret
}

// BroLvl_omaheach_Wait_GetOrigin_wounded_drone (006B0EDD): calls Scr_Wait, the script interface's ScrEnt_GetOrigin, BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0 ("wounded_drone"), BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0 ("sucker_tank"), BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0 ("tank_killer"), BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0 ("lci_beached"), BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0 ("trench_begin"), BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0 ("ridge"), BroLvl_omaheach_GetEntArray_DynArray_Resize ("weapon_kar98"), BroLvl_omaheach_GetEntArray_DynArray_Resize ("weapon_stielhandgranate"), BroLvl_omaheach_GetEntArray_DynArray_Resize ("weapon_mp44"), BroLvl_omaheach_GetEntArray_DynArray_Resize ("weapon_m1garand"), BroLvl_omaheach_GetEntArray_DynArray_Resize ("actor_omaha_wehrmacht_mp44"), BroLvl_omaheach_GetEntArray_DynArray_Resize ("actor_omaha_wehrmacht_kar98"), BroLvl_omaheach_GetEntArray_DynArray_Resize ("item_health_medium"), BroLvl_omaheach_GetEntArray_DynArray_Resize ("misc_mg42")
void BroLvl_omaheach_Wait_GetOrigin_wounded_drone(X86Context& c) {
    float fa = 0, fb = 0;
    c.ecx = c.ecx;  // 006B0EDD lea ecx, [ecx]
loc_006B0EE0:
    Push(c, 0x3F000000u);  // 006B0EE0 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006B0EEA);  // 006B0EE5 call 0x0011E4F0
    c.eax = R32(0x921FA8u);  // 006B0EEA mov eax, [0x00921FA8]
    Push(c, c.eax);  // 006B0EEF push eax
    c.ecx = c.esp + 0x1Cu;  // 006B0EF0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B0EF4 push ecx
    CallAt(c, R32(0x922B20u), 0x006B0EFB);  // 006B0EF5 call [0x00922B20]
    c.edx = R32(c.eax);  // 006B0EFB mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006B0EFD mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 006B0F00 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 006B0F04 mov edx, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 006B0F07 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 006B0F0B movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0xCu;  // 006B0F11 add esp, 0x0C
    fa = c.xmm[0].f[0]; fb = F(0x817F24u);
    W32(c.esp + 0x10u, c.edx);  // 006B0F1B mov [esp+0x10], edx
    if (fa > fb) goto loc_006B0EE0;  // 006B0F1F jnbe 0x006B0EE0
    c.eax = R32(0x921F94u);  // 006B0F21 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B0F28 jz 0x006B0F2F
        c.esi = c.eax + 0x4u;  // 006B0F2A lea esi, [eax+0x04]
        goto loc_006B0F31;  // 006B0F2D jmp 0x006B0F31
    }
    c.esi = 0u;  // 006B0F2F xor esi, esi
loc_006B0F31:
    Push(c, c.ecx);  // 006B0F31 push ecx
    c.eax = c.esp;  // 006B0F32 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B0F34 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 006B0F38 mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B0F3B mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B0F40 push eax
    Push(c, c.ecx);  // 006B0F41 push ecx
    c.ecx = c.esp;  // 006B0F42 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B0F44 mov [esp+0x10], esp
    Push(c, 0x7F8270u);  // 006B0F48 push 0x7F8270
    CallAt(c, 0x0011EB50, 0x006B0F52);  // 006B0F4D call 0x0011EB50
    Push(c, c.ecx);  // 006B0F52 push ecx
    c.ecx = R32(c.esi);  // 006B0F53 mov ecx, [esi]
    c.eax = c.esp;  // 006B0F55 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B0F57 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006B0F5B mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B0F62);  // 006B0F5D call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B0F62 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B0F67 add esp, 0x10
    if (c.eax != 0) {  // 006B0F6C jz 0x006B0F73
        c.esi = c.eax + 0x4u;  // 006B0F6E lea esi, [eax+0x04]
        goto loc_006B0F75;  // 006B0F71 jmp 0x006B0F75
    }
    c.esi = 0u;  // 006B0F73 xor esi, esi
loc_006B0F75:
    Push(c, c.ecx);  // 006B0F75 push ecx
    c.eax = c.esp;  // 006B0F76 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B0F78 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 006B0F7C mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B0F7F mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B0F84 push eax
    Push(c, c.ecx);  // 006B0F85 push ecx
    c.ecx = c.esp;  // 006B0F86 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B0F88 mov [esp+0x10], esp
    Push(c, 0x816C38u);  // 006B0F8C push 0x816C38
    CallAt(c, 0x0011EB50, 0x006B0F96);  // 006B0F91 call 0x0011EB50
    c.edx = R32(c.esi);  // 006B0F96 mov edx, [esi]
    Push(c, c.ecx);  // 006B0F98 push ecx
    c.eax = c.esp;  // 006B0F99 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B0F9B mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006B0F9F mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006B0FA6);  // 006B0FA1 call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B0FA6 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B0FAB add esp, 0x10
    if (c.eax != 0) {  // 006B0FB0 jz 0x006B0FB7
        c.esi = c.eax + 0x4u;  // 006B0FB2 lea esi, [eax+0x04]
        goto loc_006B0FB9;  // 006B0FB5 jmp 0x006B0FB9
    }
    c.esi = 0u;  // 006B0FB7 xor esi, esi
loc_006B0FB9:
    Push(c, c.ecx);  // 006B0FB9 push ecx
    c.eax = c.esp;  // 006B0FBA mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B0FBC mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 006B0FC0 mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B0FC3 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B0FC8 push eax
    Push(c, c.ecx);  // 006B0FC9 push ecx
    c.ecx = c.esp;  // 006B0FCA mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B0FCC mov [esp+0x10], esp
    Push(c, 0x81638Cu);  // 006B0FD0 push 0x81638C
    CallAt(c, 0x0011EB50, 0x006B0FDA);  // 006B0FD5 call 0x0011EB50
    Push(c, c.ecx);  // 006B0FDA push ecx
    c.ecx = R32(c.esi);  // 006B0FDB mov ecx, [esi]
    c.eax = c.esp;  // 006B0FDD mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B0FDF mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006B0FE3 mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B0FEA);  // 006B0FE5 call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B0FEA mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B0FEF add esp, 0x10
    if (c.eax != 0) {  // 006B0FF4 jz 0x006B0FFB
        c.esi = c.eax + 0x4u;  // 006B0FF6 lea esi, [eax+0x04]
        goto loc_006B0FFD;  // 006B0FF9 jmp 0x006B0FFD
    }
    c.esi = 0u;  // 006B0FFB xor esi, esi
loc_006B0FFD:
    Push(c, c.ecx);  // 006B0FFD push ecx
    c.eax = c.esp;  // 006B0FFE mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B1000 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 006B1004 mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B1007 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B100C push eax
    Push(c, c.ecx);  // 006B100D push ecx
    c.ecx = c.esp;  // 006B100E mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B1010 mov [esp+0x10], esp
    Push(c, 0x817354u);  // 006B1014 push 0x817354
    CallAt(c, 0x0011EB50, 0x006B101E);  // 006B1019 call 0x0011EB50
    c.edx = R32(c.esi);  // 006B101E mov edx, [esi]
    Push(c, c.ecx);  // 006B1020 push ecx
    c.eax = c.esp;  // 006B1021 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B1023 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006B1027 mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006B102E);  // 006B1029 call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B102E mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B1033 add esp, 0x10
    if (c.eax != 0) {  // 006B1038 jz 0x006B103F
        c.esi = c.eax + 0x4u;  // 006B103A lea esi, [eax+0x04]
        goto loc_006B1041;  // 006B103D jmp 0x006B1041
    }
    c.esi = 0u;  // 006B103F xor esi, esi
loc_006B1041:
    Push(c, c.ecx);  // 006B1041 push ecx
    c.eax = c.esp;  // 006B1042 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B1044 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 006B1048 mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B104B mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B1050 push eax
    Push(c, c.ecx);  // 006B1051 push ecx
    c.ecx = c.esp;  // 006B1052 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B1054 mov [esp+0x10], esp
    Push(c, 0x817F14u);  // 006B1058 push 0x817F14
    CallAt(c, 0x0011EB50, 0x006B1062);  // 006B105D call 0x0011EB50
    Push(c, c.ecx);  // 006B1062 push ecx
    c.ecx = R32(c.esi);  // 006B1063 mov ecx, [esi]
    c.eax = c.esp;  // 006B1065 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B1067 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006B106B mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B1072);  // 006B106D call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B1072 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B1077 add esp, 0x10
    if (c.eax != 0) {  // 006B107C jz 0x006B1083
        c.esi = c.eax + 0x4u;  // 006B107E lea esi, [eax+0x04]
        goto loc_006B1085;  // 006B1081 jmp 0x006B1085
    }
    c.esi = 0u;  // 006B1083 xor esi, esi
loc_006B1085:
    Push(c, c.ecx);  // 006B1085 push ecx
    c.eax = c.esp;  // 006B1086 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B1088 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 006B108C mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B108F mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B1094 push eax
    Push(c, c.ecx);  // 006B1095 push ecx
    c.ecx = c.esp;  // 006B1096 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B1098 mov [esp+0x10], esp
    Push(c, 0x816D24u);  // 006B109C push 0x816D24
    CallAt(c, 0x0011EB50, 0x006B10A6);  // 006B10A1 call 0x0011EB50
    c.edx = R32(c.esi);  // 006B10A6 mov edx, [esi]
    Push(c, c.ecx);  // 006B10A8 push ecx
    c.eax = c.esp;  // 006B10A9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B10AB mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006B10AF mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006B10B6);  // 006B10B1 call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B10B6 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B10BB add esp, 0x10
    if (c.eax != 0) {  // 006B10C0 jz 0x006B10C7
        c.esi = c.eax + 0x4u;  // 006B10C2 lea esi, [eax+0x04]
        goto loc_006B10C9;  // 006B10C5 jmp 0x006B10C9
    }
    c.esi = 0u;  // 006B10C7 xor esi, esi
loc_006B10C9:
    LoadSS(c, 0, R32(0x817F10u));  // 006B10C9 movss xmm0, dword ptr [0x00817F10]
    LoadSS(c, 1, R32(0x817F0Cu));  // 006B10D1 movss xmm1, dword ptr [0x00817F0C]
    c.esp = c.esp - 0xCu;  // 006B10D9 sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006B10DC movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7D17B4u));  // 006B10E2 movss xmm0, dword ptr [0x007D17B4]
    c.ecx = R32(c.esp + 0x14u);  // 006B10EA mov ecx, [esp+0x14]
    c.eax = c.esp;  // 006B10EE mov eax, esp
    W32(c.eax, c.ecx);  // 006B10F0 mov [eax], ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006B10F2 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 006B10F8 xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x18u);  // 006B10FB mov edx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 006B10FF mov [eax+0x04], edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006B1102 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 006B1108 mov ecx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 006B110C mov [eax+0x08], ecx
    c.esp = c.esp - 0xCu;  // 006B110F sub esp, 0x0C
    c.edx = c.esp;  // 006B1112 mov edx, esp
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006B1114 movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x817F08u));  // 006B111A movss xmm1, dword ptr [0x00817F08]
    c.eax = R32(c.esp + 0x20u);  // 006B1122 mov eax, [esp+0x20]
    W32(c.edx, c.eax);  // 006B1126 mov [edx], eax
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006B1128 movss [esp+0x24], xmm1
    c.ecx = R32(c.esp + 0x24u);  // 006B112E mov ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006B1132 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 006B1138 mov eax, [esp+0x28]
    W32(c.edx + 0x4u, c.ecx);  // 006B113C mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 006B113F mov [edx+0x08], eax
    c.eax = 0xA106E9BDu;  // 006B1142 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006B1147 push eax
    Push(c, c.ecx);  // 006B1148 push ecx
    c.ecx = c.esp;  // 006B1149 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006B114B mov [esp+0x24], esp
    Push(c, 0x817EF8u);  // 006B114F push 0x817EF8
    CallAt(c, 0x0011EB50, 0x006B1159);  // 006B1154 call 0x0011EB50
    Push(c, c.ecx);  // 006B1159 push ecx
    c.ecx = R32(c.esi);  // 006B115A mov ecx, [esi]
    c.eax = c.esp;  // 006B115C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B115E mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B1162 mov [eax], ecx
    CallAt(c, 0x006A93E0, 0x006B1169);  // 006B1164 call 0x006A93E0
    c.eax = R32(0x921F94u);  // 006B1169 mov eax, [0x00921F94]
    c.esp = c.esp + 0x24u;  // 006B116E add esp, 0x24
    if (c.eax != 0) {  // 006B1173 jz 0x006B117A
        c.esi = c.eax + 0x4u;  // 006B1175 lea esi, [eax+0x04]
        goto loc_006B117C;  // 006B1178 jmp 0x006B117C
    }
    c.esi = 0u;  // 006B117A xor esi, esi
loc_006B117C:
    LoadSS(c, 0, R32(0x817F10u));  // 006B117C movss xmm0, dword ptr [0x00817F10]
    LoadSS(c, 1, R32(0x817F0Cu));  // 006B1184 movss xmm1, dword ptr [0x00817F0C]
    c.esp = c.esp - 0xCu;  // 006B118C sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006B118F movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7D17B4u));  // 006B1195 movss xmm0, dword ptr [0x007D17B4]
    c.eax = R32(c.esp + 0x14u);  // 006B119D mov eax, [esp+0x14]
    c.edx = c.esp;  // 006B11A1 mov edx, esp
    W32(c.edx, c.eax);  // 006B11A3 mov [edx], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006B11A5 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 006B11AB xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x18u);  // 006B11AE mov ecx, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 006B11B2 mov [edx+0x04], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006B11B5 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 006B11BB mov eax, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 006B11BF mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 006B11C2 sub esp, 0x0C
    c.ecx = c.esp;  // 006B11C5 mov ecx, esp
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006B11C7 movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x817F08u));  // 006B11CD movss xmm1, dword ptr [0x00817F08]
    c.edx = R32(c.esp + 0x20u);  // 006B11D5 mov edx, [esp+0x20]
    W32(c.ecx, c.edx);  // 006B11D9 mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006B11DB movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 006B11E1 mov eax, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 006B11E5 mov [ecx+0x04], eax
    c.eax = 0xA106E9BDu;  // 006B11E8 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006B11ED push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B11EE movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 006B11F4 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006B11F8 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006B11F9 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 006B11FC mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006B11FE mov [esp+0x24], esp
    Push(c, 0x82DE7Cu);  // 006B1202 push 0x82DE7C
    CallAt(c, 0x0011EB50, 0x006B120C);  // 006B1207 call 0x0011EB50
    Push(c, c.ecx);  // 006B120C push ecx
    c.ecx = R32(c.esi);  // 006B120D mov ecx, [esi]
    c.eax = c.esp;  // 006B120F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B1211 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B1215 mov [eax], ecx
    CallAt(c, 0x006A93E0, 0x006B121C);  // 006B1217 call 0x006A93E0
    c.eax = R32(0x921F94u);  // 006B121C mov eax, [0x00921F94]
    c.esp = c.esp + 0x24u;  // 006B1221 add esp, 0x24
    if (c.eax != 0) {  // 006B1226 jz 0x006B122D
        c.esi = c.eax + 0x4u;  // 006B1228 lea esi, [eax+0x04]
        goto loc_006B122F;  // 006B122B jmp 0x006B122F
    }
    c.esi = 0u;  // 006B122D xor esi, esi
loc_006B122F:
    LoadSS(c, 0, R32(0x817F10u));  // 006B122F movss xmm0, dword ptr [0x00817F10]
    LoadSS(c, 1, R32(0x817F0Cu));  // 006B1237 movss xmm1, dword ptr [0x00817F0C]
    c.esp = c.esp - 0xCu;  // 006B123F sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006B1242 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7D17B4u));  // 006B1248 movss xmm0, dword ptr [0x007D17B4]
    c.eax = R32(c.esp + 0x14u);  // 006B1250 mov eax, [esp+0x14]
    c.edx = c.esp;  // 006B1254 mov edx, esp
    W32(c.edx, c.eax);  // 006B1256 mov [edx], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006B1258 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 006B125E xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x18u);  // 006B1261 mov ecx, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 006B1265 mov [edx+0x04], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006B1268 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 006B126E mov eax, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 006B1272 mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 006B1275 sub esp, 0x0C
    c.ecx = c.esp;  // 006B1278 mov ecx, esp
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006B127A movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x817F08u));  // 006B1280 movss xmm1, dword ptr [0x00817F08]
    c.edx = R32(c.esp + 0x20u);  // 006B1288 mov edx, [esp+0x20]
    W32(c.ecx, c.edx);  // 006B128C mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006B128E movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 006B1294 mov eax, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 006B1298 mov [ecx+0x04], eax
    c.eax = 0xA106E9BDu;  // 006B129B mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006B12A0 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B12A1 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 006B12A7 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006B12AB push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006B12AC mov [ecx+0x08], edx
    c.ecx = c.esp;  // 006B12AF mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006B12B1 mov [esp+0x24], esp
    Push(c, 0x817EECu);  // 006B12B5 push 0x817EEC
    CallAt(c, 0x0011EB50, 0x006B12BF);  // 006B12BA call 0x0011EB50
    Push(c, c.ecx);  // 006B12BF push ecx
    c.ecx = R32(c.esi);  // 006B12C0 mov ecx, [esi]
    c.eax = c.esp;  // 006B12C2 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B12C4 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B12C8 mov [eax], ecx
    CallAt(c, 0x006A93E0, 0x006B12CF);  // 006B12CA call 0x006A93E0
    c.eax = R32(0x921F94u);  // 006B12CF mov eax, [0x00921F94]
    c.esp = c.esp + 0x24u;  // 006B12D4 add esp, 0x24
    if (c.eax != 0) {  // 006B12D9 jz 0x006B12E0
        c.esi = c.eax + 0x4u;  // 006B12DB lea esi, [eax+0x04]
        goto loc_006B12E2;  // 006B12DE jmp 0x006B12E2
    }
    c.esi = 0u;  // 006B12E0 xor esi, esi
loc_006B12E2:
    LoadSS(c, 0, R32(0x817F10u));  // 006B12E2 movss xmm0, dword ptr [0x00817F10]
    LoadSS(c, 1, R32(0x817F0Cu));  // 006B12EA movss xmm1, dword ptr [0x00817F0C]
    c.esp = c.esp - 0xCu;  // 006B12F2 sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006B12F5 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7D17B4u));  // 006B12FB movss xmm0, dword ptr [0x007D17B4]
    c.eax = R32(c.esp + 0x14u);  // 006B1303 mov eax, [esp+0x14]
    c.edx = c.esp;  // 006B1307 mov edx, esp
    W32(c.edx, c.eax);  // 006B1309 mov [edx], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006B130B movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 006B1311 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x18u);  // 006B1314 mov ecx, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 006B1318 mov [edx+0x04], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006B131B movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 006B1321 mov eax, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 006B1325 mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 006B1328 sub esp, 0x0C
    c.ecx = c.esp;  // 006B132B mov ecx, esp
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006B132D movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x817F08u));  // 006B1333 movss xmm1, dword ptr [0x00817F08]
    c.edx = R32(c.esp + 0x20u);  // 006B133B mov edx, [esp+0x20]
    W32(c.ecx, c.edx);  // 006B133F mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006B1341 movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 006B1347 mov eax, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 006B134B mov [ecx+0x04], eax
    c.eax = 0xA106E9BDu;  // 006B134E mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006B1353 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B1354 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 006B135A mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006B135E push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006B135F mov [ecx+0x08], edx
    c.ecx = c.esp;  // 006B1362 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006B1364 mov [esp+0x24], esp
    Push(c, 0x817EDCu);  // 006B1368 push 0x817EDC
    CallAt(c, 0x0011EB50, 0x006B1372);  // 006B136D call 0x0011EB50
    Push(c, c.ecx);  // 006B1372 push ecx
    c.ecx = R32(c.esi);  // 006B1373 mov ecx, [esi]
    c.eax = c.esp;  // 006B1375 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B1377 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B137B mov [eax], ecx
    CallAt(c, 0x006A93E0, 0x006B1382);  // 006B137D call 0x006A93E0
    c.eax = R32(0x921F94u);  // 006B1382 mov eax, [0x00921F94]
    c.esp = c.esp + 0x24u;  // 006B1387 add esp, 0x24
    if (c.eax != 0) {  // 006B138C jz 0x006B1393
        c.esi = c.eax + 0x4u;  // 006B138E lea esi, [eax+0x04]
        goto loc_006B1395;  // 006B1391 jmp 0x006B1395
    }
    c.esi = 0u;  // 006B1393 xor esi, esi
loc_006B1395:
    LoadSS(c, 0, R32(0x817F10u));  // 006B1395 movss xmm0, dword ptr [0x00817F10]
    LoadSS(c, 1, R32(0x817F0Cu));  // 006B139D movss xmm1, dword ptr [0x00817F0C]
    c.esp = c.esp - 0xCu;  // 006B13A5 sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006B13A8 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7D17B4u));  // 006B13AE movss xmm0, dword ptr [0x007D17B4]
    c.eax = R32(c.esp + 0x14u);  // 006B13B6 mov eax, [esp+0x14]
    c.edx = c.esp;  // 006B13BA mov edx, esp
    W32(c.edx, c.eax);  // 006B13BC mov [edx], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006B13BE movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 006B13C4 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x18u);  // 006B13C7 mov ecx, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 006B13CB mov [edx+0x04], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006B13CE movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 006B13D4 mov eax, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 006B13D8 mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 006B13DB sub esp, 0x0C
    c.ecx = c.esp;  // 006B13DE mov ecx, esp
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006B13E0 movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x817F08u));  // 006B13E6 movss xmm1, dword ptr [0x00817F08]
    c.edx = R32(c.esp + 0x20u);  // 006B13EE mov edx, [esp+0x20]
    W32(c.ecx, c.edx);  // 006B13F2 mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006B13F4 movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 006B13FA mov eax, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 006B13FE mov [ecx+0x04], eax
    c.eax = 0xA106E9BDu;  // 006B1401 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006B1406 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B1407 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 006B140D mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006B1411 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006B1412 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 006B1415 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006B1417 mov [esp+0x24], esp
    Push(c, 0x817820u);  // 006B141B push 0x817820
    CallAt(c, 0x0011EB50, 0x006B1425);  // 006B1420 call 0x0011EB50
    Push(c, c.ecx);  // 006B1425 push ecx
    c.ecx = R32(c.esi);  // 006B1426 mov ecx, [esi]
    c.eax = c.esp;  // 006B1428 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B142A mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B142E mov [eax], ecx
    CallAt(c, 0x006A93E0, 0x006B1435);  // 006B1430 call 0x006A93E0
    c.eax = R32(0x921F94u);  // 006B1435 mov eax, [0x00921F94]
    c.esp = c.esp + 0x24u;  // 006B143A add esp, 0x24
    if (c.eax != 0) {  // 006B143F jz 0x006B1446
        c.esi = c.eax + 0x4u;  // 006B1441 lea esi, [eax+0x04]
        goto loc_006B1448;  // 006B1444 jmp 0x006B1448
    }
    c.esi = 0u;  // 006B1446 xor esi, esi
loc_006B1448:
    LoadSS(c, 0, R32(0x817F10u));  // 006B1448 movss xmm0, dword ptr [0x00817F10]
    LoadSS(c, 1, R32(0x817F0Cu));  // 006B1450 movss xmm1, dword ptr [0x00817F0C]
    c.esp = c.esp - 0xCu;  // 006B1458 sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006B145B movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7D17B4u));  // 006B1461 movss xmm0, dword ptr [0x007D17B4]
    c.eax = R32(c.esp + 0x14u);  // 006B1469 mov eax, [esp+0x14]
    c.edx = c.esp;  // 006B146D mov edx, esp
    W32(c.edx, c.eax);  // 006B146F mov [edx], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006B1471 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 006B1477 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x18u);  // 006B147A mov ecx, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 006B147E mov [edx+0x04], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006B1481 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 006B1487 mov eax, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 006B148B mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 006B148E sub esp, 0x0C
    c.ecx = c.esp;  // 006B1491 mov ecx, esp
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006B1493 movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x817F08u));  // 006B1499 movss xmm1, dword ptr [0x00817F08]
    c.edx = R32(c.esp + 0x20u);  // 006B14A1 mov edx, [esp+0x20]
    W32(c.ecx, c.edx);  // 006B14A5 mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006B14A7 movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 006B14AD mov eax, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 006B14B1 mov [ecx+0x04], eax
    c.eax = 0xA106E9BDu;  // 006B14B4 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006B14B9 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B14BA movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 006B14C0 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006B14C4 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006B14C5 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 006B14C8 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006B14CA mov [esp+0x24], esp
    Push(c, 0x81783Cu);  // 006B14CE push 0x81783C
    CallAt(c, 0x0011EB50, 0x006B14D8);  // 006B14D3 call 0x0011EB50
    Push(c, c.ecx);  // 006B14D8 push ecx
    c.ecx = R32(c.esi);  // 006B14D9 mov ecx, [esi]
    c.eax = c.esp;  // 006B14DB mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B14DD mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B14E1 mov [eax], ecx
    CallAt(c, 0x006A93E0, 0x006B14E8);  // 006B14E3 call 0x006A93E0
    c.eax = R32(0x921F94u);  // 006B14E8 mov eax, [0x00921F94]
    c.esp = c.esp + 0x24u;  // 006B14ED add esp, 0x24
    if (c.eax != 0) {  // 006B14F2 jz 0x006B14F9
        c.esi = c.eax + 0x4u;  // 006B14F4 lea esi, [eax+0x04]
        goto loc_006B14FB;  // 006B14F7 jmp 0x006B14FB
    }
    c.esi = 0u;  // 006B14F9 xor esi, esi
loc_006B14FB:
    LoadSS(c, 0, R32(0x817F10u));  // 006B14FB movss xmm0, dword ptr [0x00817F10]
    LoadSS(c, 1, R32(0x817F0Cu));  // 006B1503 movss xmm1, dword ptr [0x00817F0C]
    c.esp = c.esp - 0xCu;  // 006B150B sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006B150E movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7D17B4u));  // 006B1514 movss xmm0, dword ptr [0x007D17B4]
    c.eax = R32(c.esp + 0x14u);  // 006B151C mov eax, [esp+0x14]
    c.edx = c.esp;  // 006B1520 mov edx, esp
    W32(c.edx, c.eax);  // 006B1522 mov [edx], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006B1524 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 006B152A xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x18u);  // 006B152D mov ecx, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 006B1531 mov [edx+0x04], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006B1534 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 006B153A mov eax, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 006B153E mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 006B1541 sub esp, 0x0C
    c.ecx = c.esp;  // 006B1544 mov ecx, esp
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006B1546 movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x817F08u));  // 006B154C movss xmm1, dword ptr [0x00817F08]
    c.edx = R32(c.esp + 0x20u);  // 006B1554 mov edx, [esp+0x20]
    W32(c.ecx, c.edx);  // 006B1558 mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006B155A movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 006B1560 mov eax, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 006B1564 mov [ecx+0x04], eax
    c.eax = 0xA106E9BDu;  // 006B1567 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006B156C push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B156D movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 006B1573 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006B1577 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006B1578 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 006B157B mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006B157D mov [esp+0x24], esp
    Push(c, 0x8372E4u);  // 006B1581 push 0x8372E4
    CallAt(c, 0x0011EB50, 0x006B158B);  // 006B1586 call 0x0011EB50
    Push(c, c.ecx);  // 006B158B push ecx
    c.ecx = R32(c.esi);  // 006B158C mov ecx, [esi]
    c.eax = c.esp;  // 006B158E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B1590 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B1594 mov [eax], ecx
    CallAt(c, 0x006A93E0, 0x006B159B);  // 006B1596 call 0x006A93E0
    c.eax = R32(0x921F94u);  // 006B159B mov eax, [0x00921F94]
    c.esp = c.esp + 0x24u;  // 006B15A0 add esp, 0x24
    if (c.eax != 0) {  // 006B15A5 jz 0x006B15AC
        c.esi = c.eax + 0x4u;  // 006B15A7 lea esi, [eax+0x04]
        goto loc_006B15AE;  // 006B15AA jmp 0x006B15AE
    }
    c.esi = 0u;  // 006B15AC xor esi, esi
loc_006B15AE:
    LoadSS(c, 0, R32(0x817F10u));  // 006B15AE movss xmm0, dword ptr [0x00817F10]
    LoadSS(c, 1, R32(0x817F0Cu));  // 006B15B6 movss xmm1, dword ptr [0x00817F0C]
    c.esp = c.esp - 0xCu;  // 006B15BE sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006B15C1 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7D17B4u));  // 006B15C7 movss xmm0, dword ptr [0x007D17B4]
    c.eax = R32(c.esp + 0x14u);  // 006B15CF mov eax, [esp+0x14]
    c.edx = c.esp;  // 006B15D3 mov edx, esp
    W32(c.edx, c.eax);  // 006B15D5 mov [edx], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006B15D7 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 006B15DD xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x18u);  // 006B15E0 mov ecx, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 006B15E4 mov [edx+0x04], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006B15E7 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 006B15ED mov eax, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 006B15F1 mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 006B15F4 sub esp, 0x0C
    c.ecx = c.esp;  // 006B15F7 mov ecx, esp
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006B15F9 movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x817F08u));  // 006B15FF movss xmm1, dword ptr [0x00817F08]
    c.edx = R32(c.esp + 0x20u);  // 006B1607 mov edx, [esp+0x20]
    W32(c.ecx, c.edx);  // 006B160B mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006B160D movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 006B1613 mov eax, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 006B1617 mov [ecx+0x04], eax
    c.eax = 0xA106E9BDu;  // 006B161A mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006B161F push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B1620 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 006B1626 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006B162A push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006B162B mov [ecx+0x08], edx
    c.ecx = c.esp;  // 006B162E mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006B1630 mov [esp+0x24], esp
    Push(c, 0x839E80u);  // 006B1634 push 0x839E80
    CallAt(c, 0x0011EB50, 0x006B163E);  // 006B1639 call 0x0011EB50
    Push(c, c.ecx);  // 006B163E push ecx
    c.ecx = R32(c.esi);  // 006B163F mov ecx, [esi]
    c.eax = c.esp;  // 006B1641 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B1643 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B1647 mov [eax], ecx
    CallAt(c, 0x006A93E0, 0x006B164E);  // 006B1649 call 0x006A93E0
    c.esp = c.esp + 0x24u;  // 006B164E add esp, 0x24
    c.esi = Pop(c);  // 006B1651 pop esi
    c.esp = c.esp + 0x1Cu;  // 006B1652 add esp, 0x1C
    return Ret(c);  // 006B1655 ret
}

// BroLvl_omaha_beach_Building1Squad (006B90F0): calls the script interface's GScr_GetEntArray ("trigger_building_1"), Scr_WaitTill, BroLvl_omaha_beach_Bunker1Explosion, the script interface's Scr_QueueNotify (3 times), DynArray_Resize4_PROLOGUE, BroLvl_omaheach_Call2FE3B0ByName, the script interface's Scr_SetObjectiveState ("done"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("building_4_squad_done", "building_4_squad_1"), Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("building_4_squad_done", "building_4_squad_2"), the script interface's Scr_RandomInt, the script interface's GScr_PlaySoundWithNotify ("SQD_SMI_CHA_02_NiceShotMa"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("OMA_E07L04r_SMI_Morekraut"), DynArray_Resize4_PROLOGUE, the script interface's GScr_GetEntArray ("building_3_panzer_dude"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrIface_Alloc ("SQD_HAW_SIT_12_Panzerschr"), the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify (2 times), Scr_StartThreadFunctor1, the script interface's Scr_RandomFloat, Scr_Wait, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("level_completed", "end_road_squad"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x1802C7FE, 0xF2DC3092, 0xF4DC3092, 0x40000000, 0xFB8308CA, 0x17B2C8E0, 0xA06FB168); sets to 1 the byte +0x974 of an object it holds (the level object for a notify); threads of BroScr_SquadManagerSpawnSquad, BroLvl_omaha_beach_DepotScene; in an SEH frame, its script strings released
void BroLvl_omaha_beach_Building1Squad(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006B90F0 push 0xFFFFFFFF
    Push(c, 0x35E352u);  // 006B90F2 push 0x35E352
    c.eax = R32(c.fs_base);  // 006B90F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B90FD push eax
    W32(c.fs_base, c.esp);  // 006B90FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 006B9105 sub esp, 0x1C
    Push(c, c.ebx);  // 006B9108 push ebx
    Push(c, c.ebp);  // 006B9109 push ebp
    Push(c, c.esi);  // 006B910A push esi
    Push(c, c.edi);  // 006B910B push edi
    Push(c, 0x818828u);  // 006B910C push 0x818828
    c.ecx = c.esp + 0x14u;  // 006B9111 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B911A);  // 006B9115 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 006B911A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006B911F push eax
    Push(c, c.ecx);  // 006B9120 push ecx
    W32(c.esp + 0x24u, c.esp);  // 006B9121 mov [esp+0x24], esp
    c.esi = c.esp;  // 006B9125 mov esi, esp
    Push(c, 0x0u);  // 006B9127 push 0x00
    Push(c, 0x0u);  // 006B9129 push 0x00
    Push(c, 0x0u);  // 006B912B push 0x00
    c.eax = c.esp + 0x24u;  // 006B912D lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006B9131 push 0xD786B4C
    Push(c, c.eax);  // 006B9136 push eax
    W32(c.esp + 0x50u, 0x0u);  // 006B9137 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x006B9145);  // 006B913F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B9145 add esp, 0x14
    W32(c.esi, c.eax);  // 006B9148 mov [esi], eax
    CallAt(c, 0x0011E570, 0x006B914F);  // 006B914A call 0x0011E570
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006B914F or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 006B9152 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006B9155 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.ebx);  // 006B9159 mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x006B9162);  // 006B915D call 0x0011D640
    CallAt(c, 0x006AAF00, 0x006B9167);  // 006B9162 call 0x006AAF00
    c.eax = R32(0x921F94u);  // 006B9167 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B916E jz 0x006B9175
        c.eax = c.eax + 0x4u;  // 006B9170 add eax, 0x04
        goto loc_006B9177;  // 006B9173 jmp 0x006B9177
    }
    c.eax = 0u;  // 006B9175 xor eax, eax
loc_006B9177:
    c.eax = R32(c.eax);  // 006B9177 mov eax, [eax]
    Push(c, 0x1802C7FEu);  // 006B9179 push 0x1802C7FE
    Push(c, c.eax);  // 006B917E push eax
    CallAt(c, R32(0x9221A4u), 0x006B9185);  // 006B917F call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006B9185 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B918A add esp, 0x08
    if (c.eax != 0) {  // 006B918F jz 0x006B9196
        c.eax = c.eax + 0x4u;  // 006B9191 add eax, 0x04
        goto loc_006B9198;  // 006B9194 jmp 0x006B9198
    }
    c.eax = 0u;  // 006B9196 xor eax, eax
loc_006B9198:
    c.eax = R32(c.eax);  // 006B9198 mov eax, [eax]
    Push(c, 0xF2DC3092u);  // 006B919A push 0xF2DC3092
    Push(c, c.eax);  // 006B919F push eax
    CallAt(c, R32(0x9221A4u), 0x006B91A6);  // 006B91A0 call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006B91A6 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B91AB add esp, 0x08
    if (c.eax != 0) {  // 006B91B0 jz 0x006B91B7
        c.eax = c.eax + 0x4u;  // 006B91B2 add eax, 0x04
        goto loc_006B91B9;  // 006B91B5 jmp 0x006B91B9
    }
    c.eax = 0u;  // 006B91B7 xor eax, eax
loc_006B91B9:
    c.eax = R32(c.eax);  // 006B91B9 mov eax, [eax]
    Push(c, 0xF4DC3092u);  // 006B91BB push 0xF4DC3092
    Push(c, c.eax);  // 006B91C0 push eax
    CallAt(c, R32(0x9221A4u), 0x006B91C7);  // 006B91C1 call [0x009221A4]
    c.esi = R32(0x921F94u);  // 006B91C7 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA10u);  // 006B91CD mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 006B91D3 add esi, 0xA08
    c.esp = c.esp + 0x8u;  // 006B91D9 add esp, 0x08
    ua = c.eax;
    c.ebp = 0x1u;  // 006B91DE mov ebp, 0x01
    if (int32_t(ua) == 0) {  // 006B91E3 jnbe 0x006B91EF
        Push(c, 0x4u);  // 006B91E5 push 0x04
        Push(c, c.ebp);  // 006B91E7 push ebp
        c.ecx = c.esi;  // 006B91E8 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006B91EF);  // 006B91EA call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 006B91EF mov esi, [esi]
    W32(c.esi, c.ebp);  // 006B91F1 mov [esi], ebp
    c.eax = R32(0x921F94u);  // 006B91F3 mov eax, [0x00921F94]
    W32(c.eax + 0xA80u, R32(c.eax + 0xA80u) - 1u);  // 006B91F8 dec [eax+0xA80]
    CallAt(c, 0x00697700, 0x006B9203);  // 006B91FE call 0x00697700
    Push(c, 0x83AE34u);  // 006B9203 push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 006B9208 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B9211);  // 006B920C call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006B9211 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x850u);  // 006B9217 mov eax, [ecx+0x850]
    c.edx = c.esp + 0x10u;  // 006B921D lea edx, [esp+0x10]
    c.eax = c.eax + 1u;  // 006B9221 inc eax
    Push(c, c.edx);  // 006B9222 push edx
    Push(c, c.eax);  // 006B9223 push eax
    W32(c.esp + 0x3Cu, c.ebp);  // 006B9224 mov [esp+0x3C], ebp
    CallAt(c, R32(0x9222BCu), 0x006B922E);  // 006B9228 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006B922E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006B9231 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.ebx);  // 006B9235 mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x006B923E);  // 006B9239 call 0x0011D640
    Push(c, 0xCu);  // 006B923E push 0x0C
    CallAt(c, R32(0x922928u), 0x006B9246);  // 006B9240 call [0x00922928]
    c.edi = R32(c.esp + 0x40u);  // 006B9246 mov edi, [esp+0x40]
    c.esp = c.esp + 0x4u;  // 006B924A add esp, 0x04
    if (c.eax != 0) {  // 006B924F jz 0x006B9263
        W32(c.eax, 0x7F5BA0u);  // 006B9251 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6AA0C0u);  // 006B9257 mov dword ptr [eax+0x04], 0x6AA0C0
        W32(c.eax + 0x8u, c.edi);  // 006B925E mov [eax+0x08], edi
        goto loc_006B9265;  // 006B9261 jmp 0x006B9265
    }
    c.eax = 0u;  // 006B9263 xor eax, eax
loc_006B9265:
    Push(c, 0x0u);  // 006B9265 push 0x00
    Push(c, c.eax);  // 006B9267 push eax
    Push(c, c.edi);  // 006B9268 push edi
    Push(c, 0x0u);  // 006B9269 push 0x00
    Push(c, 0x0u);  // 006B926B push 0x00
    Push(c, 0x0u);  // 006B926D push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B9275);  // 006B926F call [0x0092216C]
    c.ecx = R32(0x921F94u);  // 006B9275 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0xA80u);  // 006B927B mov eax, [ecx+0xA80]
    c.esp = c.esp + 0x18u;  // 006B9281 add esp, 0x18
    if (c.eax != 0x3u) goto loc_006B9486;  // 006B9287 jnz 0x006B9486
    c.esi = c.ecx + 0x4u;  // 006B928D lea esi, [ecx+0x04]
    Push(c, 0x818810u);  // 006B9290 push 0x818810
    c.ecx = c.esp + 0x20u;  // 006B9295 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006B929E);  // 006B9299 call 0x0011EB50
    c.edi = c.eax;  // 006B929E mov edi, eax
    Push(c, 0x8187FCu);  // 006B92A0 push 0x8187FC
    c.ecx = c.esp + 0x1Cu;  // 006B92A5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, 0x2u);  // 006B92A9 mov dword ptr [esp+0x38], 0x02
    CallAt(c, 0x0011EB50, 0x006B92B6);  // 006B92B1 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006B92B6 mov ecx, [0x00921F94]
    LoadSS(c, 0, R32(0x83EB58u));  // 006B92BC movss xmm0, dword ptr [0x0083EB58]
    c.ecx = c.ecx + 0x9B8u;  // 006B92C4 add ecx, 0x9B8
    Push(c, c.ecx);  // 006B92CA push ecx
    c.edx = c.esp + 0x40u;  // 006B92CB lea edx, [esp+0x40]
    Push(c, c.edx);  // 006B92CF push edx
    Push(c, c.edi);  // 006B92D0 push edi
    c.ecx = c.esp + 0x1Cu;  // 006B92D1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B92D5 push ecx
    c.edx = c.esp + 0x24u;  // 006B92D6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006B92DA push edx
    Push(c, c.eax);  // 006B92DB push eax
    Push(c, c.ecx);  // 006B92DC push ecx
    c.ecx = R32(c.esi);  // 006B92DD mov ecx, [esi]
    c.eax = c.esp;  // 006B92DF mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006B92E1 mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 006B92E5 push 0x14C5A0
    Push(c, 0x0u);  // 006B92EA push 0x00
    Push(c, 0x0u);  // 006B92EC push 0x00
    Push(c, 0x0u);  // 006B92EE push 0x00
    Push(c, 0x0u);  // 006B92F0 push 0x00
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 006B92F2 mov byte ptr [esp+0x64], 0x03
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006B92F7 movss [esp+0x6C], xmm0
    W32(c.esp + 0x40u, c.ebp);  // 006B92FD mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 006B9301 mov [esp+0x44], ebp
    W32(c.eax, c.ecx);  // 006B9305 mov [eax], ecx
    CallAt(c, 0x00660320, 0x006B930C);  // 006B9307 call 0x00660320
    c.esp = c.esp + 0x30u;  // 006B930C add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 006B930F lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 006B9313 mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D640, 0x006B931D);  // 006B9318 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 006B931D lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, c.ebx);  // 006B9321 mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x006B932A);  // 006B9325 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B932A mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B9331 jz 0x006B9338
        c.edi = c.eax + 0x4u;  // 006B9333 lea edi, [eax+0x04]
        goto loc_006B933A;  // 006B9336 jmp 0x006B933A
    }
    c.edi = 0u;  // 006B9338 xor edi, edi
loc_006B933A:
    Push(c, 0x818810u);  // 006B933A push 0x818810
    c.ecx = c.esp + 0x14u;  // 006B933F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B9348);  // 006B9343 call 0x0011EB50
    c.esi = c.eax;  // 006B9348 mov esi, eax
    Push(c, 0x816118u);  // 006B934A push 0x816118
    c.ecx = c.esp + 0x18u;  // 006B934F lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, 0x4u);  // 006B9353 mov dword ptr [esp+0x38], 0x04
    CallAt(c, 0x0011EB50, 0x006B9360);  // 006B935B call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006B9360 mov edx, [0x00921F94]
    LoadSS(c, 0, R32(0x83EB58u));  // 006B9366 movss xmm0, dword ptr [0x0083EB58]
    c.edx = c.edx + 0xA5Cu;  // 006B936E add edx, 0xA5C
    Push(c, c.edx);  // 006B9374 push edx
    c.ecx = c.esp + 0x40u;  // 006B9375 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006B9379 push ecx
    Push(c, c.esi);  // 006B937A push esi
    c.edx = c.esp + 0x28u;  // 006B937B lea edx, [esp+0x28]
    Push(c, c.edx);  // 006B937F push edx
    c.edx = R32(c.edi);  // 006B9380 mov edx, [edi]
    c.ecx = c.esp + 0x28u;  // 006B9382 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006B9386 push ecx
    Push(c, c.eax);  // 006B9387 push eax
    Push(c, c.ecx);  // 006B9388 push ecx
    c.eax = c.esp;  // 006B9389 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006B938B mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 006B938F push 0x14C5A0
    Push(c, 0x0u);  // 006B9394 push 0x00
    Push(c, 0x0u);  // 006B9396 push 0x00
    Push(c, 0x0u);  // 006B9398 push 0x00
    Push(c, 0x0u);  // 006B939A push 0x00
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 006B939C mov byte ptr [esp+0x64], 0x05
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006B93A1 movss [esp+0x6C], xmm0
    W32(c.esp + 0x4Cu, c.ebp);  // 006B93A7 mov [esp+0x4C], ebp
    W32(c.esp + 0x48u, c.ebp);  // 006B93AB mov [esp+0x48], ebp
    W32(c.eax, c.edx);  // 006B93AF mov [eax], edx
    CallAt(c, 0x00660320, 0x006B93B6);  // 006B93B1 call 0x00660320
    c.esp = c.esp + 0x30u;  // 006B93B6 add esp, 0x30
    c.ecx = c.esp + 0x14u;  // 006B93B9 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 006B93BD mov byte ptr [esp+0x34], 0x04
    CallAt(c, 0x0011D640, 0x006B93C7);  // 006B93C2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006B93C7 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.ebx);  // 006B93CB mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x006B93D4);  // 006B93CF call 0x0011D640
    Push(c, 0x2u);  // 006B93D4 push 0x02
    CallAt(c, R32(0x92222Cu), 0x006B93DC);  // 006B93D6 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 006B93DC add esp, 0x04
    if (c.eax == c.ebp) {  // 006B93E1 jnz 0x006B9424
        Push(c, 0x8187E0u);  // 006B93E3 push 0x8187E0
        c.ecx = c.esp + 0x40u;  // 006B93E8 lea ecx, [esp+0x40]
        CallAt(c, 0x0011EB50, 0x006B93F1);  // 006B93EC call 0x0011EB50
        c.eax = R32(0x921F94u);  // 006B93F1 mov eax, [0x00921F94]
        c.eax = R32(c.eax + 0x968u);  // 006B93F6 mov eax, [eax+0x968]
        Push(c, 0x0u);  // 006B93FC push 0x00
        Push(c, 0x0u);  // 006B93FE push 0x00
        c.ecx = c.esp + 0x44u;  // 006B9400 lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 006B9404 push ecx
        Push(c, c.eax);  // 006B9405 push eax
        W32(c.esp + 0x44u, 0x6u);  // 006B9406 mov dword ptr [esp+0x44], 0x06
        CallAt(c, R32(0x92220Cu), 0x006B9414);  // 006B940E call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 006B9414 add esp, 0x10
        c.ecx = c.esp + 0x3Cu;  // 006B9417 lea ecx, [esp+0x3C]
        W32(c.esp + 0x34u, c.ebx);  // 006B941B mov [esp+0x34], ebx
        CallAt(c, 0x0011D640, 0x006B9424);  // 006B941F call 0x0011D640
    }
    Push(c, 0x40000000u);  // 006B9424 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006B942E);  // 006B9429 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006B942E add esp, 0x04
    Push(c, 0x816EA0u);  // 006B9431 push 0x816EA0
    c.ecx = c.esp + 0x40u;  // 006B9436 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x006B943F);  // 006B943A call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006B943F mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 006B9445 mov eax, [edx+0x968]
    W32(c.esp + 0x34u, 0x7u);  // 006B944B mov dword ptr [esp+0x34], 0x07
loc_006B9453:
    Push(c, 0x0u);  // 006B9453 push 0x00
    Push(c, 0x0u);  // 006B9455 push 0x00
    c.ecx = c.esp + 0x44u;  // 006B9457 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006B945B push ecx
    Push(c, c.eax);  // 006B945C push eax
    CallAt(c, R32(0x92220Cu), 0x006B9463);  // 006B945D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006B9463 add esp, 0x10
    c.ecx = c.esp + 0x3Cu;  // 006B9466 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.ebx);  // 006B946A mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x006B9473);  // 006B946E call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 006B9473 mov ecx, [esp+0x2C]
    W32(c.fs_base, c.ecx);  // 006B9477 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 006B947E pop edi
    c.esi = Pop(c);  // 006B947F pop esi
    c.ebp = Pop(c);  // 006B9480 pop ebp
    c.ebx = Pop(c);  // 006B9481 pop ebx
    c.esp = c.esp + 0x28u;  // 006B9482 add esp, 0x28
    return Ret(c);  // 006B9485 ret
loc_006B9486:
    if (c.eax != 0x2u) goto loc_006B9547;  // 006B9489 jnz 0x006B9547
    c.eax = R32(c.ecx + 0xA10u);  // 006B948F mov eax, [ecx+0xA10]
    ua = c.eax; ub = 0x2u;
    c.esi = c.ecx + 0xA08u;  // 006B9498 lea esi, [ecx+0xA08]
    if (ua <= ub) {  // 006B949E jnbe 0x006B94B1
        Push(c, 0x6u);  // 006B94A0 push 0x06
        Push(c, 0x3u);  // 006B94A2 push 0x03
        c.ecx = c.esi;  // 006B94A4 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006B94AB);  // 006B94A6 call 0x0045CAD0
        c.ecx = R32(0x921F94u);  // 006B94AB mov ecx, [0x00921F94]
    }
    c.eax = R32(c.esi);  // 006B94B1 mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 006B94B3 mov edx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 006B94B6 add eax, 0x08
    if (c.edx != 0) goto loc_006B9547;  // 006B94BB jnz 0x006B9547
    Push(c, 0x8178ACu);  // 006B94C1 push 0x8178AC
    c.ecx = c.esp + 0x40u;  // 006B94C6 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x006B94CF);  // 006B94CA call 0x0011EB50
    Push(c, 0x0u);  // 006B94CF push 0x00
    Push(c, 0x0u);  // 006B94D1 push 0x00
    Push(c, 0x0u);  // 006B94D3 push 0x00
    c.edx = c.esp + 0x48u;  // 006B94D5 lea edx, [esp+0x48]
    Push(c, 0xD786B4Cu);  // 006B94D9 push 0xD786B4C
    Push(c, c.edx);  // 006B94DE push edx
    W32(c.esp + 0x48u, 0x8u);  // 006B94DF mov dword ptr [esp+0x48], 0x08
    CallAt(c, R32(0x9221C4u), 0x006B94ED);  // 006B94E7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B94ED add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 006B94F0 lea ecx, [esp+0x3C]
    c.esi = c.eax;  // 006B94F4 mov esi, eax
    W32(c.esp + 0x34u, c.ebx);  // 006B94F6 mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x006B94FF);  // 006B94FA call 0x0011D640
    Push(c, 0x0u);  // 006B94FF push 0x00
    Push(c, c.esi);  // 006B9501 push esi
    CallAt(c, R32(0x922520u), 0x006B9508);  // 006B9502 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006B9508 add esp, 0x08
    Push(c, 0x7F6000u);  // 006B950B push 0x7F6000
    Push(c, c.ecx);  // 006B9510 push ecx
    c.ecx = c.esp;  // 006B9511 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 006B9513 mov [esp+0x44], esp
    W32(c.ecx, c.eax);  // 006B9517 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006B951E);  // 006B9519 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006B951E add esp, 0x08
    Push(c, 0x8187C4u);  // 006B9521 push 0x8187C4
    c.ecx = c.esp + 0x40u;  // 006B9526 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x006B952F);  // 006B952A call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006B952F mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 006B9534 mov eax, [eax+0x8A0]
    W32(c.esp + 0x34u, 0x9u);  // 006B953A mov dword ptr [esp+0x34], 0x09
    goto loc_006B9453;  // 006B9542 jmp 0x006B9453
loc_006B9547:
    c.eax = R32(c.ecx + 0xA80u);  // 006B9547 mov eax, [ecx+0xA80]
    if (c.eax != c.ebp) goto loc_006B959A;  // 006B954F jnz 0x006B959A
    Push(c, 0xCu);  // 006B9551 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B9559);  // 006B9553 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B9559 add esp, 0x04
    if (c.eax != 0) {  // 006B955E jz 0x006B9572
        W32(c.eax, 0x7F5BA0u);  // 006B9560 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6AA170u);  // 006B9566 mov dword ptr [eax+0x04], 0x6AA170
        W32(c.eax + 0x8u, c.edi);  // 006B956D mov [eax+0x08], edi
        goto loc_006B9574;  // 006B9570 jmp 0x006B9574
    }
    c.eax = 0u;  // 006B9572 xor eax, eax
loc_006B9574:
    Push(c, 0x0u);  // 006B9574 push 0x00
    Push(c, c.eax);  // 006B9576 push eax
    Push(c, c.edi);  // 006B9577 push edi
    Push(c, 0x0u);  // 006B9578 push 0x00
    Push(c, 0x0u);  // 006B957A push 0x00
    Push(c, 0x0u);  // 006B957C push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B9584);  // 006B957E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006B9584 add esp, 0x18
    c.ecx = R32(c.esp + 0x2Cu);  // 006B9587 mov ecx, [esp+0x2C]
    W32(c.fs_base, c.ecx);  // 006B958B mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 006B9592 pop edi
    c.esi = Pop(c);  // 006B9593 pop esi
    c.ebp = Pop(c);  // 006B9594 pop ebp
    c.ebx = Pop(c);  // 006B9595 pop ebx
    c.esp = c.esp + 0x28u;  // 006B9596 add esp, 0x28
    return Ret(c);  // 006B9599 ret
loc_006B959A:
    if (int32_t(c.eax) > 0) goto loc_006B96EA;  // 006B959C jnle 0x006B96EA
    c.ecx = R32(c.ecx + 0x4u);  // 006B95A2 mov ecx, [ecx+0x04]
    Push(c, 0xFB8308CAu);  // 006B95A5 push 0xFB8308CA
    Push(c, c.ecx);  // 006B95AA push ecx
    CallAt(c, R32(0x9221A4u), 0x006B95B1);  // 006B95AB call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006B95B1 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B95B6 add esp, 0x08
    if (c.eax != 0) {  // 006B95BB jz 0x006B95C2
        c.eax = c.eax + 0x4u;  // 006B95BD add eax, 0x04
        goto loc_006B95C4;  // 006B95C0 jmp 0x006B95C4
    }
    c.eax = 0u;  // 006B95C2 xor eax, eax
loc_006B95C4:
    c.eax = R32(c.eax);  // 006B95C4 mov eax, [eax]
    Push(c, 0x17B2C8E0u);  // 006B95C6 push 0x17B2C8E0
    Push(c, c.eax);  // 006B95CB push eax
    CallAt(c, R32(0x9221A4u), 0x006B95D2);  // 006B95CC call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 006B95D2 add esp, 0x04
    c.eax = c.esp;  // 006B95D5 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006B95D7 mov [esp+0x40], esp
    Push(c, 0x6B77E0u);  // 006B95DB push 0x6B77E0
    Push(c, 0x0u);  // 006B95E0 push 0x00
    Push(c, 0x0u);  // 006B95E2 push 0x00
    Push(c, 0x0u);  // 006B95E4 push 0x00
    Push(c, 0x0u);  // 006B95E6 push 0x00
    W32(c.eax, c.edi);  // 006B95E8 mov [eax], edi
    CallAt(c, 0x0011A910, 0x006B95EF);  // 006B95EA call 0x0011A910
    Push(c, 0x40000000u);  // 006B95EF push 0x40000000
    CallAt(c, R32(0x922230u), 0x006B95FA);  // 006B95F4 call [0x00922230]
    FstpF(c, c.esp + 0x18u);  // 006B95FA fstp [esp+0x18]
    c.esp = c.esp + 0x18u;  // 006B95FE add esp, 0x18
    CallAt(c, 0x0011E4F0, 0x006B9606);  // 006B9601 call 0x0011E4F0
    c.edi = R32(0x921F94u);  // 006B9606 mov edi, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006B960C add esp, 0x04
    if (c.edi != 0) {  // 006B9611 jz 0x006B9618
        c.edi = c.edi + 0x4u;  // 006B9613 add edi, 0x04
        goto loc_006B961A;  // 006B9616 jmp 0x006B961A
    }
    c.edi = 0u;  // 006B9618 xor edi, edi
loc_006B961A:
    Push(c, 0x817770u);  // 006B961A push 0x817770
    c.ecx = c.esp + 0x28u;  // 006B961F lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006B9628);  // 006B9623 call 0x0011EB50
    c.esi = c.eax;  // 006B9628 mov esi, eax
    c.ebx = 0xAu;  // 006B962A mov ebx, 0x0A
    Push(c, 0x8187B4u);  // 006B962F push 0x8187B4
    c.ecx = c.esp + 0x24u;  // 006B9634 lea ecx, [esp+0x24]
    W32(c.esp + 0x38u, c.ebx);  // 006B9638 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x006B9641);  // 006B963C call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006B9641 mov edx, [0x00921F94]
    LoadSS(c, 0, R32(0x83EB58u));  // 006B9647 movss xmm0, dword ptr [0x0083EB58]
    c.edx = c.edx + 0x9B8u;  // 006B964F add edx, 0x9B8
    Push(c, c.edx);  // 006B9655 push edx
    c.ecx = c.esp + 0x40u;  // 006B9656 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006B965A push ecx
    Push(c, c.esi);  // 006B965B push esi
    c.edx = c.esp + 0x28u;  // 006B965C lea edx, [esp+0x28]
    Push(c, c.edx);  // 006B9660 push edx
    c.edx = R32(c.edi);  // 006B9661 mov edx, [edi]
    c.ecx = c.esp + 0x28u;  // 006B9663 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006B9667 push ecx
    Push(c, c.eax);  // 006B9668 push eax
    Push(c, c.ecx);  // 006B9669 push ecx
    c.eax = c.esp;  // 006B966A mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006B966C mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 006B9670 push 0x14C5A0
    Push(c, 0x0u);  // 006B9675 push 0x00
    Push(c, 0x0u);  // 006B9677 push 0x00
    Push(c, 0x0u);  // 006B9679 push 0x00
    Push(c, 0x0u);  // 006B967B push 0x00
    W8(c.esp + 0x64u, uint8_t(0xBu));  // 006B967D mov byte ptr [esp+0x64], 0x0B
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006B9682 movss [esp+0x6C], xmm0
    W32(c.esp + 0x4Cu, 0x2u);  // 006B9688 mov dword ptr [esp+0x4C], 0x02
    W32(c.esp + 0x48u, c.ebp);  // 006B9690 mov [esp+0x48], ebp
    W32(c.eax, c.edx);  // 006B9694 mov [eax], edx
    CallAt(c, 0x00660320, 0x006B969B);  // 006B9696 call 0x00660320
    c.esp = c.esp + 0x30u;  // 006B969B add esp, 0x30
    c.ecx = c.esp + 0x20u;  // 006B969E lea ecx, [esp+0x20]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006B96A2 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006B96AB);  // 006B96A6 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 006B96AB lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 006B96AF mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B96BC);  // 006B96B7 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B96BC mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B96C3 jz 0x006B96CA
        c.eax = c.eax + 0x4u;  // 006B96C5 add eax, 0x04
        goto loc_006B96CC;  // 006B96C8 jmp 0x006B96CC
    }
    c.eax = 0u;  // 006B96CA xor eax, eax
loc_006B96CC:
    c.eax = R32(c.eax);  // 006B96CC mov eax, [eax]
    Push(c, 0xA06FB168u);  // 006B96CE push 0xA06FB168
    Push(c, c.eax);  // 006B96D3 push eax
    CallAt(c, R32(0x9221A4u), 0x006B96DA);  // 006B96D4 call [0x009221A4]
    c.ecx = R32(0x921F94u);  // 006B96DA mov ecx, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B96E0 add esp, 0x08
    W8(c.ecx + 0x974u, uint8_t(0x1u));  // 006B96E3 mov byte ptr [ecx+0x974], 0x01
loc_006B96EA:
    c.ecx = R32(c.esp + 0x2Cu);  // 006B96EA mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 006B96EE pop edi
    c.esi = Pop(c);  // 006B96EF pop esi
    c.ebp = Pop(c);  // 006B96F0 pop ebp
    W32(c.fs_base, c.ecx);  // 006B96F1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B96F8 pop ebx
    c.esp = c.esp + 0x28u;  // 006B96F9 add esp, 0x28
    return Ret(c);  // 006B96FC ret
}

// BroLvl_omaheach_DynArray_Resize_Ent_SetFlag20000000_lci (006BAA38): calls DynArray_Resize ("lci"), DynArray_Resize, the script interface's Ent_SetFlag20000000, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_GScr_GetCvar ("skipto"), Scr_GetEntArray ("higgin"), DynArray_Resize, the script interface's ScrEnt_SetHealth, DynArray_Resize, the script interface's Ent_SetFlag20000000, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_Free, Scr_GetEntArray ("floater"), DynArray_Resize, the script interface's Ent_SetFlag20000000, Scr_HashName ("lci_sinking"), the script interface's Scr_QueueNotify, Scr_Free (2 times) (notify hashes 0xFFFFFFDC, 0x42280000, 0xFFFFFFFF); threads of BroLvl_omaha_beach_LciSink; in an SEH frame, its script strings released
void BroLvl_omaheach_DynArray_Resize_Ent_SetFlag20000000_lci(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 006BAA38 lea esp, [esp]
loc_006BAA40:
    Push(c, 0x817600u);  // 006BAA40 push 0x817600
    c.ecx = c.esp + 0x18u;  // 006BAA45 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006BAA4E);  // 006BAA49 call 0x0011EB50
    c.eax = R32(c.esp + 0x30u);  // 006BAA4E mov eax, [esp+0x30]
    c.ebx = c.esi - 0x1u;  // 006BAA52 lea ebx, [esi-0x01]
    ua = c.ebx; ub = c.eax;
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 006BAA57 mov byte ptr [esp+0x48], 0x02
    if (ua >= ub) {  // 006BAA5C jb 0x006BAA6C
        c.eax = c.esi + 0x3u;  // 006BAA5E lea eax, [esi+0x03]
        Push(c, c.eax);  // 006BAA61 push eax
        Push(c, c.esi);  // 006BAA62 push esi
        c.ecx = c.esp + 0x30u;  // 006BAA63 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x006BAA6C);  // 006BAA67 call 0x00015A90
    }
    c.ecx = c.esp + 0x14u;  // 006BAA6C lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 006BAA70 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x006BAA7A);  // 006BAA75 call 0x0011D640
    if (c.ebx < R32(c.esp + 0x30u)) {  // 006BAA7E jnb 0x006BAA89
        c.ecx = R32(c.esp + 0x28u);  // 006BAA80 mov ecx, [esp+0x28]
        c.eax = c.ecx + c.ebp * 1;  // 006BAA84 lea eax, [ecx+ebp*1]
        goto loc_006BAA9D;  // 006BAA87 jmp 0x006BAA9D
    }
    c.edx = c.esi + 0x3u;  // 006BAA89 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006BAA8C push edx
    Push(c, c.esi);  // 006BAA8D push esi
    c.ecx = c.esp + 0x30u;  // 006BAA8E lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006BAA97);  // 006BAA92 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 006BAA97 mov eax, [esp+0x28]
    c.eax = c.eax + c.ebp;  // 006BAA9B add eax, ebp
loc_006BAA9D:
    c.eax = R32(c.eax);  // 006BAA9D mov eax, [eax]
    Push(c, c.edi);  // 006BAA9F push edi
    Push(c, 0x1u);  // 006BAAA0 push 0x01
    Push(c, c.eax);  // 006BAAA2 push eax
    CallAt(c, R32(0x9223A4u), 0x006BAAA9);  // 006BAAA3 call [0x009223A4]
    c.eax = R32(c.esp + 0x3Cu);  // 006BAAA9 mov eax, [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 006BAAAD add esp, 0x0C
    if (c.ebx < c.eax) {  // 006BAAB2 jnb 0x006BAABD
        c.ecx = R32(c.esp + 0x28u);  // 006BAAB4 mov ecx, [esp+0x28]
        c.eax = c.ecx + c.ebp * 1;  // 006BAAB8 lea eax, [ecx+ebp*1]
        goto loc_006BAAD1;  // 006BAABB jmp 0x006BAAD1
    }
    c.edx = c.esi + 0x3u;  // 006BAABD lea edx, [esi+0x03]
    Push(c, c.edx);  // 006BAAC0 push edx
    Push(c, c.esi);  // 006BAAC1 push esi
    c.ecx = c.esp + 0x30u;  // 006BAAC2 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006BAACB);  // 006BAAC6 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 006BAACB mov eax, [esp+0x28]
    c.eax = c.eax + c.ebp;  // 006BAACF add eax, ebp
loc_006BAAD1:
    c.edi = R32(c.eax);  // 006BAAD1 mov edi, [eax]
    Push(c, 0xCu);  // 006BAAD3 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BAADB);  // 006BAAD5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BAADB add esp, 0x04
    if (c.eax != 0) {  // 006BAAE0 jz 0x006BAAF4
        W32(c.eax, 0x7F5BA0u);  // 006BAAE2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B3B20u);  // 006BAAE8 mov dword ptr [eax+0x04], 0x6B3B20
        W32(c.eax + 0x8u, c.edi);  // 006BAAEF mov [eax+0x08], edi
        goto loc_006BAAF6;  // 006BAAF2 jmp 0x006BAAF6
    }
    c.eax = 0u;  // 006BAAF4 xor eax, eax
loc_006BAAF6:
    Push(c, 0x0u);  // 006BAAF6 push 0x00
    Push(c, c.eax);  // 006BAAF8 push eax
    Push(c, c.edi);  // 006BAAF9 push edi
    Push(c, 0x0u);  // 006BAAFA push 0x00
    Push(c, 0x0u);  // 006BAAFC push 0x00
    Push(c, 0x0u);  // 006BAAFE push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BAB06);  // 006BAB00 call [0x0092216C]
    c.eax = R32(c.esp + 0x48u);  // 006BAB06 mov eax, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 006BAB0A add esp, 0x18
    if (c.ebx < c.eax) {  // 006BAB0F jnb 0x006BAB1A
        c.ecx = R32(c.esp + 0x28u);  // 006BAB11 mov ecx, [esp+0x28]
        c.eax = c.ecx + c.ebp * 1;  // 006BAB15 lea eax, [ecx+ebp*1]
        goto loc_006BAB2E;  // 006BAB18 jmp 0x006BAB2E
    }
    c.edx = c.esi + 0x3u;  // 006BAB1A lea edx, [esi+0x03]
    Push(c, c.edx);  // 006BAB1D push edx
    Push(c, c.esi);  // 006BAB1E push esi
    c.ecx = c.esp + 0x30u;  // 006BAB1F lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006BAB28);  // 006BAB23 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 006BAB28 mov eax, [esp+0x28]
    c.eax = c.eax + c.ebp;  // 006BAB2C add eax, ebp
loc_006BAB2E:
    c.edi = R32(c.eax);  // 006BAB2E mov edi, [eax]
    Push(c, 0xCu);  // 006BAB30 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BAB38);  // 006BAB32 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BAB38 add esp, 0x04
    if (c.eax != 0) {  // 006BAB3D jz 0x006BAB51
        W32(c.eax, 0x7F5BA0u);  // 006BAB3F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B3E70u);  // 006BAB45 mov dword ptr [eax+0x04], 0x6B3E70
        W32(c.eax + 0x8u, c.edi);  // 006BAB4C mov [eax+0x08], edi
        goto loc_006BAB53;  // 006BAB4F jmp 0x006BAB53
    }
    c.eax = 0u;  // 006BAB51 xor eax, eax
loc_006BAB53:
    Push(c, 0x0u);  // 006BAB53 push 0x00
    Push(c, c.eax);  // 006BAB55 push eax
    Push(c, c.edi);  // 006BAB56 push edi
    Push(c, 0x0u);  // 006BAB57 push 0x00
    Push(c, 0x0u);  // 006BAB59 push 0x00
    Push(c, 0x0u);  // 006BAB5B push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BAB63);  // 006BAB5D call [0x0092216C]
    c.eax = R32(c.esp + 0x48u);  // 006BAB63 mov eax, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 006BAB67 add esp, 0x18
    if (c.ebx < c.eax) {  // 006BAB6C jnb 0x006BAB77
        c.ecx = R32(c.esp + 0x28u);  // 006BAB6E mov ecx, [esp+0x28]
        c.eax = c.ecx + c.ebp * 1;  // 006BAB72 lea eax, [ecx+ebp*1]
        goto loc_006BAB8B;  // 006BAB75 jmp 0x006BAB8B
    }
    c.edx = c.esi + 0x3u;  // 006BAB77 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006BAB7A push edx
    Push(c, c.esi);  // 006BAB7B push esi
    c.ecx = c.esp + 0x30u;  // 006BAB7C lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006BAB85);  // 006BAB80 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 006BAB85 mov eax, [esp+0x28]
    c.eax = c.eax + c.ebp;  // 006BAB89 add eax, ebp
loc_006BAB8B:
    c.edi = R32(c.eax);  // 006BAB8B mov edi, [eax]
    Push(c, 0x10u);  // 006BAB8D push 0x10
    CallAt(c, R32(0x922928u), 0x006BAB95);  // 006BAB8F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BAB95 add esp, 0x04
    if (c.eax != 0) {  // 006BAB9A jz 0x006BABB5
        W32(c.eax, 0x7F4A1Cu);  // 006BAB9C mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x6923E0u);  // 006BABA2 mov dword ptr [eax+0x04], 0x6923E0
        W32(c.eax + 0x8u, c.edi);  // 006BABA9 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x186A0u);  // 006BABAC mov dword ptr [eax+0x0C], 0x186A0
        goto loc_006BABB7;  // 006BABB3 jmp 0x006BABB7
    }
    c.eax = 0u;  // 006BABB5 xor eax, eax
loc_006BABB7:
    Push(c, 0x0u);  // 006BABB7 push 0x00
    Push(c, c.eax);  // 006BABB9 push eax
    Push(c, c.edi);  // 006BABBA push edi
    Push(c, 0x0u);  // 006BABBB push 0x00
    Push(c, 0x0u);  // 006BABBD push 0x00
    Push(c, 0x0u);  // 006BABBF push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BABC7);  // 006BABC1 call [0x0092216C]
    c.edx = R32(c.esp + 0x48u);  // 006BABC7 mov edx, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 006BABCB add esp, 0x18
    c.esi = c.esi + 1u;  // 006BABCE inc esi
    c.eax = 0u;  // 006BABCF xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 006BABD1 add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 006BABD4 lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 006BABD9 setl al
    c.edi = 0u;  // 006BABDC xor edi, edi
    if (c.eax != 0) goto loc_006BAA40;  // 006BABE0 jnz 0x006BAA40
    c.edx = R32(0x921F94u);  // 006BABE6 mov edx, [0x00921F94]
    if (R32(c.edx + 0x844u) != c.edi) goto loc_006BAC26;  // 006BABF2 jnz 0x006BAC26
    c.eax = c.esp + 0x14u;  // 006BABF4 lea eax, [esp+0x14]
    Push(c, 0x7F4CCCu);  // 006BABF8 push 0x7F4CCC
    Push(c, c.eax);  // 006BABFD push eax
    CallAt(c, 0x0011A6B0, 0x006BAC03);  // 006BABFE call 0x0011A6B0
    Push(c, 0x82E098u);  // 006BAC03 push 0x82E098
    Push(c, c.eax);  // 006BAC08 push eax
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 006BAC09 mov byte ptr [esp+0x58], 0x03
    W32(c.esp + 0x28u, 0x1u);  // 006BAC0E mov dword ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D7C0, 0x006BAC1B);  // 006BAC16 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006BAC1B add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_006BAC26;  // 006BAC20 jz 0x006BAC26
    SetLow8(c.ebx, 0x1u);  // 006BAC22 mov bl, 0x01
    goto loc_006BAC28;  // 006BAC24 jmp 0x006BAC28
loc_006BAC26:
    SetLow8(c.ebx, 0u);  // 006BAC26 xor bl, bl
loc_006BAC28:
    ua = uint32_t(R8(c.esp + 0x18u)); ub = 0x1u;
    W32(c.esp + 0x48u, c.edi);  // 006BAC2D mov [esp+0x48], edi
    if ((ua & ub) != 0) {  // 006BAC31 jz 0x006BAC3C
        c.ecx = c.esp + 0x14u;  // 006BAC33 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D640, 0x006BAC3C);  // 006BAC37 call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_006BAEB1;  // 006BAC3E jz 0x006BAEB1
    W32(c.esp + 0x1Cu, c.edi);  // 006BAC44 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 006BAC48 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 006BAC4C mov [esp+0x24], edi
    Push(c, 0x8175B0u);  // 006BAC50 push 0x8175B0
    c.ecx = c.esp + 0x1Cu;  // 006BAC55 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 006BAC59 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011EB50, 0x006BAC63);  // 006BAC5E call 0x0011EB50
    Push(c, c.edi);  // 006BAC63 push edi
    c.ecx = c.esp + 0x20u;  // 006BAC64 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006BAC68 push ecx
    c.eax = 0xD786B4Cu;  // 006BAC69 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006BAC6E push eax
    c.edx = c.esp + 0x24u;  // 006BAC6F lea edx, [esp+0x24]
    Push(c, c.edx);  // 006BAC73 push edx
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 006BAC74 mov byte ptr [esp+0x58], 0x05
    CallAt(c, 0x0011F5D0, 0x006BAC7E);  // 006BAC79 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006BAC7E add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006BAC81 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 006BAC85 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011D640, 0x006BAC8F);  // 006BAC8A call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 006BAC8F mov ecx, [esp+0x24]
    c.eax = 0u;  // 006BAC93 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 006BAC97 setnle al
    if (c.eax == c.edi) goto loc_006BAE4D;  // 006BAC9C jz 0x006BAE4D
    c.ebp = 0u;  // 006BACA2 xor ebp, ebp
    c.esi = 0x1u;  // 006BACA4 mov esi, 0x01
    c.esp = c.esp;  // 006BACA9 lea esp, [esp]
loc_006BACB0:
    c.ebx = c.esi - 0x1u;  // 006BACB0 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 006BACB5 jnb 0x006BACBF
        c.eax = R32(c.esp + 0x1Cu);  // 006BACB7 mov eax, [esp+0x1C]
        c.eax = c.eax + c.ebp;  // 006BACBB add eax, ebp
        goto loc_006BACD4;  // 006BACBD jmp 0x006BACD4
    }
    c.ecx = c.esi + 0x3u;  // 006BACBF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006BACC2 push ecx
    Push(c, c.esi);  // 006BACC3 push esi
    c.ecx = c.esp + 0x24u;  // 006BACC4 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006BACCD);  // 006BACC8 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 006BACCD mov edx, [esp+0x1C]
    c.eax = c.edx + c.ebp * 1;  // 006BACD1 lea eax, [edx+ebp*1]
loc_006BACD4:
    c.eax = R32(c.eax);  // 006BACD4 mov eax, [eax]
    Push(c, 0x186A0u);  // 006BACD6 push 0x186A0
    Push(c, c.eax);  // 006BACDB push eax
    CallAt(c, R32(0x922B94u), 0x006BACE2);  // 006BACDC call [0x00922B94]
    c.eax = R32(c.esp + 0x2Cu);  // 006BACE2 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 006BACE6 add esp, 0x08
    if (c.ebx < c.eax) {  // 006BACEB jnb 0x006BACF6
        c.ecx = R32(c.esp + 0x1Cu);  // 006BACED mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.ebp * 1;  // 006BACF1 lea eax, [ecx+ebp*1]
        goto loc_006BAD0A;  // 006BACF4 jmp 0x006BAD0A
    }
    c.edx = c.esi + 0x3u;  // 006BACF6 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006BACF9 push edx
    Push(c, c.esi);  // 006BACFA push esi
    c.ecx = c.esp + 0x24u;  // 006BACFB lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006BAD04);  // 006BACFF call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006BAD04 mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebp;  // 006BAD08 add eax, ebp
loc_006BAD0A:
    c.eax = R32(c.eax);  // 006BAD0A mov eax, [eax]
    Push(c, 0xFFFFFFDCu);  // 006BAD0C push 0xFFFFFFDC
    Push(c, 0x1u);  // 006BAD0E push 0x01
    Push(c, c.eax);  // 006BAD10 push eax
    CallAt(c, R32(0x9223A4u), 0x006BAD17);  // 006BAD11 call [0x009223A4]
    c.eax = R32(c.esp + 0x30u);  // 006BAD17 mov eax, [esp+0x30]
    c.esp = c.esp + 0xCu;  // 006BAD1B add esp, 0x0C
    if (c.ebx < c.eax) {  // 006BAD20 jnb 0x006BAD2B
        c.ecx = R32(c.esp + 0x1Cu);  // 006BAD22 mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.ebp * 1;  // 006BAD26 lea eax, [ecx+ebp*1]
        goto loc_006BAD3F;  // 006BAD29 jmp 0x006BAD3F
    }
    c.edx = c.esi + 0x3u;  // 006BAD2B lea edx, [esi+0x03]
    Push(c, c.edx);  // 006BAD2E push edx
    Push(c, c.esi);  // 006BAD2F push esi
    c.ecx = c.esp + 0x24u;  // 006BAD30 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006BAD39);  // 006BAD34 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006BAD39 mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebp;  // 006BAD3D add eax, ebp
loc_006BAD3F:
    c.edi = R32(c.eax);  // 006BAD3F mov edi, [eax]
    Push(c, 0xCu);  // 006BAD41 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BAD49);  // 006BAD43 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BAD49 add esp, 0x04
    if (c.eax != 0) {  // 006BAD4E jz 0x006BAD62
        W32(c.eax, 0x7F5BA0u);  // 006BAD50 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6BA6A0u);  // 006BAD56 mov dword ptr [eax+0x04], 0x6BA6A0
        W32(c.eax + 0x8u, c.edi);  // 006BAD5D mov [eax+0x08], edi
        goto loc_006BAD64;  // 006BAD60 jmp 0x006BAD64
    }
    c.eax = 0u;  // 006BAD62 xor eax, eax
loc_006BAD64:
    Push(c, 0x0u);  // 006BAD64 push 0x00
    Push(c, c.eax);  // 006BAD66 push eax
    Push(c, c.edi);  // 006BAD67 push edi
    Push(c, 0x0u);  // 006BAD68 push 0x00
    Push(c, 0x0u);  // 006BAD6A push 0x00
    Push(c, 0x0u);  // 006BAD6C push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BAD74);  // 006BAD6E call [0x0092216C]
    c.eax = R32(c.esp + 0x3Cu);  // 006BAD74 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 006BAD78 add esp, 0x18
    if (c.ebx < c.eax) {  // 006BAD7D jnb 0x006BAD88
        c.ecx = R32(c.esp + 0x1Cu);  // 006BAD7F mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.ebp * 1;  // 006BAD83 lea eax, [ecx+ebp*1]
        goto loc_006BAD9C;  // 006BAD86 jmp 0x006BAD9C
    }
    c.edx = c.esi + 0x3u;  // 006BAD88 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006BAD8B push edx
    Push(c, c.esi);  // 006BAD8C push esi
    c.ecx = c.esp + 0x24u;  // 006BAD8D lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006BAD96);  // 006BAD91 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006BAD96 mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebp;  // 006BAD9A add eax, ebp
loc_006BAD9C:
    c.edi = R32(c.eax);  // 006BAD9C mov edi, [eax]
    Push(c, 0xCu);  // 006BAD9E push 0x0C
    CallAt(c, R32(0x922928u), 0x006BADA6);  // 006BADA0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BADA6 add esp, 0x04
    if (c.eax != 0) {  // 006BADAB jz 0x006BADBF
        W32(c.eax, 0x7F5BA0u);  // 006BADAD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B3B20u);  // 006BADB3 mov dword ptr [eax+0x04], 0x6B3B20
        W32(c.eax + 0x8u, c.edi);  // 006BADBA mov [eax+0x08], edi
        goto loc_006BADC1;  // 006BADBD jmp 0x006BADC1
    }
    c.eax = 0u;  // 006BADBF xor eax, eax
loc_006BADC1:
    Push(c, 0x0u);  // 006BADC1 push 0x00
    Push(c, c.eax);  // 006BADC3 push eax
    Push(c, c.edi);  // 006BADC4 push edi
    Push(c, 0x0u);  // 006BADC5 push 0x00
    Push(c, 0x0u);  // 006BADC7 push 0x00
    Push(c, 0x0u);  // 006BADC9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BADD1);  // 006BADCB call [0x0092216C]
    c.eax = R32(c.esp + 0x3Cu);  // 006BADD1 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 006BADD5 add esp, 0x18
    if (c.ebx < c.eax) {  // 006BADDA jnb 0x006BADE5
        c.ecx = R32(c.esp + 0x1Cu);  // 006BADDC mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.ebp * 1;  // 006BADE0 lea eax, [ecx+ebp*1]
        goto loc_006BADF9;  // 006BADE3 jmp 0x006BADF9
    }
    c.edx = c.esi + 0x3u;  // 006BADE5 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006BADE8 push edx
    Push(c, c.esi);  // 006BADE9 push esi
    c.ecx = c.esp + 0x24u;  // 006BADEA lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006BADF3);  // 006BADEE call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006BADF3 mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebp;  // 006BADF7 add eax, ebp
loc_006BADF9:
    c.edi = R32(c.eax);  // 006BADF9 mov edi, [eax]
    Push(c, 0xCu);  // 006BADFB push 0x0C
    CallAt(c, R32(0x922928u), 0x006BAE03);  // 006BADFD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BAE03 add esp, 0x04
    if (c.eax != 0) {  // 006BAE08 jz 0x006BAE1C
        W32(c.eax, 0x7F5BA0u);  // 006BAE0A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B3FB0u);  // 006BAE10 mov dword ptr [eax+0x04], 0x6B3FB0
        W32(c.eax + 0x8u, c.edi);  // 006BAE17 mov [eax+0x08], edi
        goto loc_006BAE1E;  // 006BAE1A jmp 0x006BAE1E
    }
    c.eax = 0u;  // 006BAE1C xor eax, eax
loc_006BAE1E:
    Push(c, 0x0u);  // 006BAE1E push 0x00
    Push(c, c.eax);  // 006BAE20 push eax
    Push(c, c.edi);  // 006BAE21 push edi
    Push(c, 0x0u);  // 006BAE22 push 0x00
    Push(c, 0x0u);  // 006BAE24 push 0x00
    Push(c, 0x0u);  // 006BAE26 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BAE2E);  // 006BAE28 call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 006BAE2E mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 006BAE32 add esp, 0x18
    c.esi = c.esi + 1u;  // 006BAE35 inc esi
    c.eax = 0u;  // 006BAE36 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 006BAE38 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 006BAE3B lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006BAE40 setl al
    if (c.eax != 0) goto loc_006BACB0;  // 006BAE45 jnz 0x006BACB0
    c.edi = 0u;  // 006BAE4B xor edi, edi
loc_006BAE4D:
    c.eax = R32(0x921F94u);  // 006BAE4D mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006BAE54 jz 0x006BAE5B
        c.eax = c.eax + 0x4u;  // 006BAE56 add eax, 0x04
        goto loc_006BAE5D;  // 006BAE59 jmp 0x006BAE5D
    }
    c.eax = 0u;  // 006BAE5B xor eax, eax
loc_006BAE5D:
    c.esi = R32(c.eax);  // 006BAE5D mov esi, [eax]
    Push(c, 0xCu);  // 006BAE5F push 0x0C
    CallAt(c, R32(0x922928u), 0x006BAE67);  // 006BAE61 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BAE67 add esp, 0x04
    if (c.eax != c.edi) {  // 006BAE6C jz 0x006BAE80
        W32(c.eax, 0x7F5BA0u);  // 006BAE6E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B7070u);  // 006BAE74 mov dword ptr [eax+0x04], 0x6B7070
        W32(c.eax + 0x8u, c.esi);  // 006BAE7B mov [eax+0x08], esi
        goto loc_006BAE82;  // 006BAE7E jmp 0x006BAE82
    }
    c.eax = 0u;  // 006BAE80 xor eax, eax
loc_006BAE82:
    Push(c, c.edi);  // 006BAE82 push edi
    Push(c, c.eax);  // 006BAE83 push eax
    Push(c, c.esi);  // 006BAE84 push esi
    Push(c, c.edi);  // 006BAE85 push edi
    Push(c, c.edi);  // 006BAE86 push edi
    Push(c, c.edi);  // 006BAE87 push edi
    CallAt(c, R32(0x92216Cu), 0x006BAE8E);  // 006BAE88 call [0x0092216C]
    Push(c, 0x42280000u);  // 006BAE8E push 0x42280000
    CallAt(c, 0x0011E4F0, 0x006BAE98);  // 006BAE93 call 0x0011E4F0
    c.eax = R32(c.esp + 0x38u);  // 006BAE98 mov eax, [esp+0x38]
    c.esp = c.esp + 0x1Cu;  // 006BAE9C add esp, 0x1C
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 006BAEA1 mov byte ptr [esp+0x48], 0x00
    if (ua == ub) goto loc_006BAEB1;  // 006BAEA6 jz 0x006BAEB1
    Push(c, c.eax);  // 006BAEA8 push eax
    CallAt(c, 0x002F5E10, 0x006BAEAE);  // 006BAEA9 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006BAEAE add esp, 0x04
loc_006BAEB1:
    W32(c.esp + 0x34u, c.edi);  // 006BAEB1 mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 006BAEB5 mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.edi);  // 006BAEB9 mov [esp+0x3C], edi
    SetLow8(c.ebx, 0x6u);  // 006BAEBD mov bl, 0x06
    Push(c, 0x818878u);  // 006BAEBF push 0x818878
    c.ecx = c.esp + 0x1Cu;  // 006BAEC4 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006BAEC8 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011EB50, 0x006BAED1);  // 006BAECC call 0x0011EB50
    Push(c, c.edi);  // 006BAED1 push edi
    c.ecx = c.esp + 0x38u;  // 006BAED2 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006BAED6 push ecx
    c.eax = 0xD786B4Cu;  // 006BAED7 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006BAEDC push eax
    c.edx = c.esp + 0x24u;  // 006BAEDD lea edx, [esp+0x24]
    Push(c, c.edx);  // 006BAEE1 push edx
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 006BAEE2 mov byte ptr [esp+0x58], 0x07
    CallAt(c, 0x0011F5D0, 0x006BAEEC);  // 006BAEE7 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006BAEEC add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006BAEEF lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 006BAEF3 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x006BAEFC);  // 006BAEF7 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 006BAEFC mov ecx, [esp+0x3C]
    c.eax = 0u;  // 006BAF00 xor eax, eax
    c.esi = 0u;  // 006BAF02 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 006BAF06 setnle al
    if (c.eax == c.edi) goto loc_006BAF54;  // 006BAF0B jz 0x006BAF54
    c.ecx = c.ecx;  // 006BAF0D lea ecx, [ecx]
loc_006BAF10:
    if (c.esi < c.ecx) {  // 006BAF12 jnb 0x006BAF1D
        c.eax = R32(c.esp + 0x34u);  // 006BAF14 mov eax, [esp+0x34]
        c.eax = c.eax + c.esi * 4;  // 006BAF18 lea eax, [eax+esi*4]
        goto loc_006BAF35;  // 006BAF1B jmp 0x006BAF35
    }
    c.eax = c.esi + 0x1u;  // 006BAF1D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006BAF20 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006BAF23 push ecx
    Push(c, c.eax);  // 006BAF24 push eax
    c.ecx = c.esp + 0x3Cu;  // 006BAF25 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x006BAF2E);  // 006BAF29 call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 006BAF2E mov edx, [esp+0x34]
    c.eax = c.edx + c.esi * 4;  // 006BAF32 lea eax, [edx+esi*4]
loc_006BAF35:
    c.eax = R32(c.eax);  // 006BAF35 mov eax, [eax]
    Push(c, c.edi);  // 006BAF37 push edi
    Push(c, 0x1u);  // 006BAF38 push 0x01
    Push(c, c.eax);  // 006BAF3A push eax
    CallAt(c, R32(0x9223A4u), 0x006BAF41);  // 006BAF3B call [0x009223A4]
    c.ecx = R32(c.esp + 0x48u);  // 006BAF41 mov ecx, [esp+0x48]
    c.esp = c.esp + 0xCu;  // 006BAF45 add esp, 0x0C
    c.esi = c.esi + 1u;  // 006BAF48 inc esi
    c.eax = 0u;  // 006BAF49 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006BAF4D setl al
    if (c.eax != c.edi) goto loc_006BAF10;  // 006BAF52 jnz 0x006BAF10
loc_006BAF54:
    c.esi = R32(0x921F94u);  // 006BAF54 mov esi, [0x00921F94]
    if (c.esi != c.edi) {  // 006BAF5C jz 0x006BAF63
        c.esi = c.esi + 0x4u;  // 006BAF5E add esi, 0x04
        goto loc_006BAF65;  // 006BAF61 jmp 0x006BAF65
    }
    c.esi = 0u;  // 006BAF63 xor esi, esi
loc_006BAF65:
    c.eax = c.esp + 0x18u;  // 006BAF65 lea eax, [esp+0x18]
    Push(c, 0x815FB0u);  // 006BAF69 push 0x815FB0
    Push(c, c.eax);  // 006BAF6E push eax
    CallAt(c, 0x0011D890, 0x006BAF74);  // 006BAF6F call 0x0011D890
    c.eax = R32(c.eax);  // 006BAF74 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006BAF76 mov ecx, [esi]
    Push(c, c.eax);  // 006BAF78 push eax
    Push(c, c.ecx);  // 006BAF79 push ecx
    CallAt(c, R32(0x9221A4u), 0x006BAF80);  // 006BAF7A call [0x009221A4]
    c.eax = R32(c.esp + 0x44u);  // 006BAF80 mov eax, [esp+0x44]
    c.esp = c.esp + 0x10u;  // 006BAF84 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 006BAF89 mov byte ptr [esp+0x48], 0x00
    if (ua != ub) {  // 006BAF8E jz 0x006BAF99
        Push(c, c.eax);  // 006BAF90 push eax
        CallAt(c, 0x002F5E10, 0x006BAF96);  // 006BAF91 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006BAF96 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 006BAF99 mov eax, [esp+0x28]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 006BAF9F mov dword ptr [esp+0x48], 0xFFFFFFFF
    if (ua != ub) {  // 006BAFA7 jz 0x006BAFB2
        Push(c, c.eax);  // 006BAFA9 push eax
        CallAt(c, 0x002F5E10, 0x006BAFAF);  // 006BAFAA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006BAFAF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x40u);  // 006BAFB2 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 006BAFB6 pop edi
    c.esi = Pop(c);  // 006BAFB7 pop esi
    c.ebp = Pop(c);  // 006BAFB8 pop ebp
    W32(c.fs_base, c.ecx);  // 006BAFB9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006BAFC0 pop ebx
    c.esp = c.esp + 0x3Cu;  // 006BAFC1 add esp, 0x3C
    return Ret(c);  // 006BAFC4 ret
}

// BroLvl_omaheach_EndOnString_ScrWait_NotifyName_hit_mines (006BD8B0): calls Scr_EndOnString ("hit_mines"), ScrWait_NotifyName ("lci_sinking"), StringMap_Index_PROLOGUE_461120 ("tracer_flak_distant"), the script interface's ScrIface_Alloc, AeThreadFunctor9_ent_hash_vec_i_i_f_f_f_f_PROLOGUE_Ctor, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, AeThreadFunctor9_ent_hash_vec_i_i_f_f_f_f_PROLOGUE_Ctor, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, AeThreadFunctor9_ent_hash_vec_i_i_f_f_f_f_PROLOGUE_Ctor, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, AeThreadFunctor9_ent_hash_vec_i_i_f_f_f_f_PROLOGUE_Ctor, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, AeThreadFunctor9_ent_hash_vec_i_i_f_f_f_f_PROLOGUE_Ctor, the script interface's Scr_CreateThread, Scr_GetEntArray ("sky_flash"), the script interface's Scr_RandomInt, the script interface's Scr_RandomFloat, Scr_Wait, DynArray_Resize ("cloud_distant_flash"), the script interface's GScr_PlaySound, DynArray_Resize ("flak_generic_50"), the script interface's GScr_PlaySound; sets to 1 the byte +0x60 of an object it holds (the level object for a notify); threads of BroScr_SpawnLoopSoundOriginCall_4; in an SEH frame, its script strings released
void BroLvl_omaheach_EndOnString_ScrWait_NotifyName_hit_mines(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006BD8B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006BD8B6 push 0xFFFFFFFF
    Push(c, 0x35E795u);  // 006BD8B8 push 0x35E795
    Push(c, c.eax);  // 006BD8BD push eax
    c.eax = R32(0x921F94u);  // 006BD8BE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006BD8C3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 006BD8CA sub esp, 0x3C
    Push(c, c.ebx);  // 006BD8CD push ebx
    c.ebx = 0u;  // 006BD8CE xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 006BD8D2 push esi
    Push(c, c.edi);  // 006BD8D3 push edi
    if (ua != ub) {  // 006BD8D4 jz 0x006BD8DB
        c.ecx = c.eax + 0x4u;  // 006BD8D6 lea ecx, [eax+0x04]
        goto loc_006BD8DD;  // 006BD8D9 jmp 0x006BD8DD
    }
    c.ecx = 0u;  // 006BD8DB xor ecx, ecx
loc_006BD8DD:
    Push(c, 0x81694Cu);  // 006BD8DD push 0x81694C
    Push(c, c.ecx);  // 006BD8E2 push ecx
    c.ecx = R32(c.ecx);  // 006BD8E3 mov ecx, [ecx]
    c.eax = c.esp;  // 006BD8E5 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006BD8E7 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 006BD8EB mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006BD8F2);  // 006BD8ED call 0x0011D930
    c.eax = R32(0x921F94u);  // 006BD8F2 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006BD8F7 add esp, 0x08
    if (c.eax != c.ebx) {  // 006BD8FC jz 0x006BD903
        c.ecx = c.eax + 0x4u;  // 006BD8FE lea ecx, [eax+0x04]
        goto loc_006BD905;  // 006BD901 jmp 0x006BD905
    }
    c.ecx = 0u;  // 006BD903 xor ecx, ecx
loc_006BD905:
    c.edx = R32(c.ecx);  // 006BD905 mov edx, [ecx]
    Push(c, 0x815FB0u);  // 006BD907 push 0x815FB0
    Push(c, c.ecx);  // 006BD90C push ecx
    c.eax = c.esp;  // 006BD90D mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006BD90F mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 006BD913 mov [eax], edx
    CallAt(c, 0x0011E750, 0x006BD91A);  // 006BD915 call 0x0011E750
    c.ecx = R32(0x921F94u);  // 006BD91A mov ecx, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006BD920 add esp, 0x08
    Push(c, 0x7F7E30u);  // 006BD923 push 0x7F7E30
    c.eax = c.esp + 0x10u;  // 006BD928 lea eax, [esp+0x10]
    c.edi = 0x9AEFECF3u;  // 006BD92C mov edi, 0x9AEFECF3
    Push(c, c.eax);  // 006BD931 push eax
    c.ecx = c.ecx + 0x57Cu;  // 006BD932 add ecx, 0x57C
    W32(c.esp + 0x14u, c.edi);  // 006BD938 mov [esp+0x14], edi
    CallAt(c, 0x00461120, 0x006BD941);  // 006BD93C call 0x00461120
    c.ecx = c.eax;  // 006BD941 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006BD948);  // 006BD943 call 0x0011DD20
    c.eax = R32(0x921F94u);  // 006BD948 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006BD94F jz 0x006BD956
        c.eax = c.eax + 0x4u;  // 006BD951 add eax, 0x04
        goto loc_006BD958;  // 006BD954 jmp 0x006BD958
    }
    c.eax = 0u;  // 006BD956 xor eax, eax
loc_006BD958:
    LoadSS(c, 0, R32(0x83EB24u));  // 006BD958 movss xmm0, dword ptr [0x0083EB24]
    LoadSS(c, 1, R32(0x83EBF8u));  // 006BD960 movss xmm1, dword ptr [0x0083EBF8]
    c.esi = R32(c.eax);  // 006BD968 mov esi, [eax]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006BD96A movss [esp+0x0C], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006BD970 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x818B80u));  // 006BD976 movss xmm0, dword ptr [0x00818B80]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006BD97E movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x818B7Cu));  // 006BD984 movss xmm0, dword ptr [0x00818B7C]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 006BD98C movss [esp+0x14], xmm1
    LoadSS(c, 1, R32(0x83ECE8u));  // 006BD992 movss xmm1, dword ptr [0x0083ECE8]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006BD99A movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83F194u));  // 006BD9A0 movss xmm0, dword ptr [0x0083F194]
    Push(c, 0x34u);  // 006BD9A8 push 0x34
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 006BD9AA movss [esp+0x1C], xmm1
    W32(c.esp + 0x24u, 0x9u);  // 006BD9B0 mov dword ptr [esp+0x24], 0x09
    W32(c.esp + 0x28u, 0x3u);  // 006BD9B8 mov dword ptr [esp+0x28], 0x03
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006BD9C0 movss [esp+0x48], xmm0
    W32(c.esp + 0x2Cu, c.edi);  // 006BD9C6 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.esi);  // 006BD9CA mov [esp+0x30], esi
    CallAt(c, R32(0x922928u), 0x006BD9D4);  // 006BD9CE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BD9D4 add esp, 0x04
    if (c.eax != c.ebx) {  // 006BD9D9 jz 0x006BDA16
        c.ecx = c.esp + 0xCu;  // 006BD9DB lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 006BD9DF push ecx
        c.edx = c.esp + 0x18u;  // 006BD9E0 lea edx, [esp+0x18]
        Push(c, c.edx);  // 006BD9E4 push edx
        c.ecx = c.esp + 0x20u;  // 006BD9E5 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 006BD9E9 push ecx
        c.edx = c.esp + 0x28u;  // 006BD9EA lea edx, [esp+0x28]
        Push(c, c.edx);  // 006BD9EE push edx
        c.ecx = c.esp + 0x30u;  // 006BD9EF lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 006BD9F3 push ecx
        c.edx = c.esp + 0x38u;  // 006BD9F4 lea edx, [esp+0x38]
        Push(c, c.edx);  // 006BD9F8 push edx
        c.ecx = c.esp + 0x54u;  // 006BD9F9 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 006BD9FD push ecx
        c.edx = c.esp + 0x44u;  // 006BD9FE lea edx, [esp+0x44]
        Push(c, c.edx);  // 006BDA02 push edx
        c.ecx = c.esp + 0x4Cu;  // 006BDA03 lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 006BDA07 push ecx
        Push(c, 0x1665C0u);  // 006BDA08 push 0x1665C0
        c.ecx = c.eax;  // 006BDA0D mov ecx, eax
        CallAt(c, 0x0045A140, 0x006BDA14);  // 006BDA0F call 0x0045A140
        goto loc_006BDA18;  // 006BDA14 jmp 0x006BDA18
    }
    c.eax = 0u;  // 006BDA16 xor eax, eax
loc_006BDA18:
    Push(c, c.ebx);  // 006BDA18 push ebx
    Push(c, c.eax);  // 006BDA19 push eax
    Push(c, c.esi);  // 006BDA1A push esi
    Push(c, c.ebx);  // 006BDA1B push ebx
    Push(c, c.ebx);  // 006BDA1C push ebx
    Push(c, c.ebx);  // 006BDA1D push ebx
    CallAt(c, R32(0x92216Cu), 0x006BDA24);  // 006BDA1E call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006BDA24 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006BDA29 add esp, 0x18
    if (c.eax != c.ebx) {  // 006BDA2E jz 0x006BDA35
        c.eax = c.eax + 0x4u;  // 006BDA30 add eax, 0x04
        goto loc_006BDA37;  // 006BDA33 jmp 0x006BDA37
    }
    c.eax = 0u;  // 006BDA35 xor eax, eax
loc_006BDA37:
    LoadSS(c, 0, R32(0x83EB24u));  // 006BDA37 movss xmm0, dword ptr [0x0083EB24]
    LoadSS(c, 1, R32(0x83EBF8u));  // 006BDA3F movss xmm1, dword ptr [0x0083EBF8]
    c.esi = R32(c.eax);  // 006BDA47 mov esi, [eax]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006BDA49 movss [esp+0x2C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006BDA4F movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x818B78u));  // 006BDA55 movss xmm0, dword ptr [0x00818B78]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006BDA5D movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x818B74u));  // 006BDA63 movss xmm0, dword ptr [0x00818B74]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 006BDA6B movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(0x83ECE8u));  // 006BDA71 movss xmm1, dword ptr [0x0083ECE8]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006BDA79 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x818B70u));  // 006BDA7F movss xmm0, dword ptr [0x00818B70]
    Push(c, 0x34u);  // 006BDA87 push 0x34
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 006BDA89 movss [esp+0x28], xmm1
    W32(c.esp + 0x20u, 0xDu);  // 006BDA8F mov dword ptr [esp+0x20], 0x0D
    W32(c.esp + 0x1Cu, 0x3u);  // 006BDA97 mov dword ptr [esp+0x1C], 0x03
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006BDA9F movss [esp+0x48], xmm0
    W32(c.esp + 0x18u, c.edi);  // 006BDAA5 mov [esp+0x18], edi
    W32(c.esp + 0x10u, c.esi);  // 006BDAA9 mov [esp+0x10], esi
    CallAt(c, R32(0x922928u), 0x006BDAB3);  // 006BDAAD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BDAB3 add esp, 0x04
    if (c.eax != c.ebx) {  // 006BDAB8 jz 0x006BDAF5
        c.edx = c.esp + 0x2Cu;  // 006BDABA lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006BDABE push edx
        c.ecx = c.esp + 0x2Cu;  // 006BDABF lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006BDAC3 push ecx
        c.edx = c.esp + 0x2Cu;  // 006BDAC4 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006BDAC8 push edx
        c.ecx = c.esp + 0x2Cu;  // 006BDAC9 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006BDACD push ecx
        c.edx = c.esp + 0x2Cu;  // 006BDACE lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006BDAD2 push edx
        c.ecx = c.esp + 0x2Cu;  // 006BDAD3 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006BDAD7 push ecx
        c.edx = c.esp + 0x54u;  // 006BDAD8 lea edx, [esp+0x54]
        Push(c, c.edx);  // 006BDADC push edx
        c.ecx = c.esp + 0x30u;  // 006BDADD lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 006BDAE1 push ecx
        c.edx = c.esp + 0x2Cu;  // 006BDAE2 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006BDAE6 push edx
        Push(c, 0x1665C0u);  // 006BDAE7 push 0x1665C0
        c.ecx = c.eax;  // 006BDAEC mov ecx, eax
        CallAt(c, 0x0045A140, 0x006BDAF3);  // 006BDAEE call 0x0045A140
        goto loc_006BDAF7;  // 006BDAF3 jmp 0x006BDAF7
    }
    c.eax = 0u;  // 006BDAF5 xor eax, eax
loc_006BDAF7:
    Push(c, c.ebx);  // 006BDAF7 push ebx
    Push(c, c.eax);  // 006BDAF8 push eax
    Push(c, c.esi);  // 006BDAF9 push esi
    Push(c, c.ebx);  // 006BDAFA push ebx
    Push(c, c.ebx);  // 006BDAFB push ebx
    Push(c, c.ebx);  // 006BDAFC push ebx
    CallAt(c, R32(0x92216Cu), 0x006BDB03);  // 006BDAFD call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006BDB03 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006BDB08 add esp, 0x18
    if (c.eax != c.ebx) {  // 006BDB0D jz 0x006BDB14
        c.eax = c.eax + 0x4u;  // 006BDB0F add eax, 0x04
        goto loc_006BDB16;  // 006BDB12 jmp 0x006BDB16
    }
    c.eax = 0u;  // 006BDB14 xor eax, eax
loc_006BDB16:
    LoadSS(c, 0, R32(0x83EB24u));  // 006BDB16 movss xmm0, dword ptr [0x0083EB24]
    LoadSS(c, 1, R32(0x83EBF8u));  // 006BDB1E movss xmm1, dword ptr [0x0083EBF8]
    c.esi = R32(c.eax);  // 006BDB26 mov esi, [eax]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006BDB28 movss [esp+0x2C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006BDB2E movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x818B6Cu));  // 006BDB34 movss xmm0, dword ptr [0x00818B6C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006BDB3C movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x818B68u));  // 006BDB42 movss xmm0, dword ptr [0x00818B68]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 006BDB4A movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(0x83ECE8u));  // 006BDB50 movss xmm1, dword ptr [0x0083ECE8]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006BDB58 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EE3Cu));  // 006BDB5E movss xmm0, dword ptr [0x0083EE3C]
    Push(c, 0x34u);  // 006BDB66 push 0x34
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 006BDB68 movss [esp+0x28], xmm1
    W32(c.esp + 0x20u, 0xDu);  // 006BDB6E mov dword ptr [esp+0x20], 0x0D
    W32(c.esp + 0x1Cu, 0x3u);  // 006BDB76 mov dword ptr [esp+0x1C], 0x03
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006BDB7E movss [esp+0x48], xmm0
    W32(c.esp + 0x18u, c.edi);  // 006BDB84 mov [esp+0x18], edi
    W32(c.esp + 0x10u, c.esi);  // 006BDB88 mov [esp+0x10], esi
    CallAt(c, R32(0x922928u), 0x006BDB92);  // 006BDB8C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BDB92 add esp, 0x04
    if (c.eax != c.ebx) {  // 006BDB97 jz 0x006BDBD4
        c.ecx = c.esp + 0x2Cu;  // 006BDB99 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006BDB9D push ecx
        c.edx = c.esp + 0x2Cu;  // 006BDB9E lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006BDBA2 push edx
        c.ecx = c.esp + 0x2Cu;  // 006BDBA3 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006BDBA7 push ecx
        c.edx = c.esp + 0x2Cu;  // 006BDBA8 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006BDBAC push edx
        c.ecx = c.esp + 0x2Cu;  // 006BDBAD lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006BDBB1 push ecx
        c.edx = c.esp + 0x2Cu;  // 006BDBB2 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006BDBB6 push edx
        c.ecx = c.esp + 0x54u;  // 006BDBB7 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 006BDBBB push ecx
        c.edx = c.esp + 0x30u;  // 006BDBBC lea edx, [esp+0x30]
        Push(c, c.edx);  // 006BDBC0 push edx
        c.ecx = c.esp + 0x2Cu;  // 006BDBC1 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006BDBC5 push ecx
        Push(c, 0x1665C0u);  // 006BDBC6 push 0x1665C0
        c.ecx = c.eax;  // 006BDBCB mov ecx, eax
        CallAt(c, 0x0045A140, 0x006BDBD2);  // 006BDBCD call 0x0045A140
        goto loc_006BDBD6;  // 006BDBD2 jmp 0x006BDBD6
    }
    c.eax = 0u;  // 006BDBD4 xor eax, eax
loc_006BDBD6:
    Push(c, c.ebx);  // 006BDBD6 push ebx
    Push(c, c.eax);  // 006BDBD7 push eax
    Push(c, c.esi);  // 006BDBD8 push esi
    Push(c, c.ebx);  // 006BDBD9 push ebx
    Push(c, c.ebx);  // 006BDBDA push ebx
    Push(c, c.ebx);  // 006BDBDB push ebx
    CallAt(c, R32(0x92216Cu), 0x006BDBE2);  // 006BDBDC call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006BDBE2 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006BDBE7 add esp, 0x18
    if (c.eax != c.ebx) {  // 006BDBEC jz 0x006BDBF3
        c.eax = c.eax + 0x4u;  // 006BDBEE add eax, 0x04
        goto loc_006BDBF5;  // 006BDBF1 jmp 0x006BDBF5
    }
    c.eax = 0u;  // 006BDBF3 xor eax, eax
loc_006BDBF5:
    LoadSS(c, 0, R32(0x83EB24u));  // 006BDBF5 movss xmm0, dword ptr [0x0083EB24]
    LoadSS(c, 1, R32(0x83EBF8u));  // 006BDBFD movss xmm1, dword ptr [0x0083EBF8]
    c.esi = R32(c.eax);  // 006BDC05 mov esi, [eax]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006BDC07 movss [esp+0x2C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006BDC0D movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x818B64u));  // 006BDC13 movss xmm0, dword ptr [0x00818B64]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006BDC1B movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x818B60u));  // 006BDC21 movss xmm0, dword ptr [0x00818B60]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 006BDC29 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(0x83ECE8u));  // 006BDC2F movss xmm1, dword ptr [0x0083ECE8]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006BDC37 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83F194u));  // 006BDC3D movss xmm0, dword ptr [0x0083F194]
    Push(c, 0x34u);  // 006BDC45 push 0x34
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 006BDC47 movss [esp+0x28], xmm1
    W32(c.esp + 0x20u, 0x9u);  // 006BDC4D mov dword ptr [esp+0x20], 0x09
    W32(c.esp + 0x1Cu, 0x3u);  // 006BDC55 mov dword ptr [esp+0x1C], 0x03
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006BDC5D movss [esp+0x48], xmm0
    W32(c.esp + 0x18u, c.edi);  // 006BDC63 mov [esp+0x18], edi
    W32(c.esp + 0x10u, c.esi);  // 006BDC67 mov [esp+0x10], esi
    CallAt(c, R32(0x922928u), 0x006BDC71);  // 006BDC6B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BDC71 add esp, 0x04
    if (c.eax != c.ebx) {  // 006BDC76 jz 0x006BDCB3
        c.edx = c.esp + 0x2Cu;  // 006BDC78 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006BDC7C push edx
        c.ecx = c.esp + 0x2Cu;  // 006BDC7D lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006BDC81 push ecx
        c.edx = c.esp + 0x2Cu;  // 006BDC82 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006BDC86 push edx
        c.ecx = c.esp + 0x2Cu;  // 006BDC87 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006BDC8B push ecx
        c.edx = c.esp + 0x2Cu;  // 006BDC8C lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006BDC90 push edx
        c.ecx = c.esp + 0x2Cu;  // 006BDC91 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006BDC95 push ecx
        c.edx = c.esp + 0x54u;  // 006BDC96 lea edx, [esp+0x54]
        Push(c, c.edx);  // 006BDC9A push edx
        c.ecx = c.esp + 0x30u;  // 006BDC9B lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 006BDC9F push ecx
        c.edx = c.esp + 0x2Cu;  // 006BDCA0 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006BDCA4 push edx
        Push(c, 0x1665C0u);  // 006BDCA5 push 0x1665C0
        c.ecx = c.eax;  // 006BDCAA mov ecx, eax
        CallAt(c, 0x0045A140, 0x006BDCB1);  // 006BDCAC call 0x0045A140
        goto loc_006BDCB5;  // 006BDCB1 jmp 0x006BDCB5
    }
    c.eax = 0u;  // 006BDCB3 xor eax, eax
loc_006BDCB5:
    Push(c, c.ebx);  // 006BDCB5 push ebx
    Push(c, c.eax);  // 006BDCB6 push eax
    Push(c, c.esi);  // 006BDCB7 push esi
    Push(c, c.ebx);  // 006BDCB8 push ebx
    Push(c, c.ebx);  // 006BDCB9 push ebx
    Push(c, c.ebx);  // 006BDCBA push ebx
    CallAt(c, R32(0x92216Cu), 0x006BDCC1);  // 006BDCBB call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006BDCC1 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006BDCC6 add esp, 0x18
    if (c.eax != c.ebx) {  // 006BDCCB jz 0x006BDCD2
        c.eax = c.eax + 0x4u;  // 006BDCCD add eax, 0x04
        goto loc_006BDCD4;  // 006BDCD0 jmp 0x006BDCD4
    }
    c.eax = 0u;  // 006BDCD2 xor eax, eax
loc_006BDCD4:
    LoadSS(c, 0, R32(0x83EB24u));  // 006BDCD4 movss xmm0, dword ptr [0x0083EB24]
    LoadSS(c, 1, R32(0x83EBF8u));  // 006BDCDC movss xmm1, dword ptr [0x0083EBF8]
    c.esi = R32(c.eax);  // 006BDCE4 mov esi, [eax]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006BDCE6 movss [esp+0x2C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006BDCEC movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x818B5Cu));  // 006BDCF2 movss xmm0, dword ptr [0x00818B5C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006BDCFA movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x818B58u));  // 006BDD00 movss xmm0, dword ptr [0x00818B58]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 006BDD08 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(0x83ECE8u));  // 006BDD0E movss xmm1, dword ptr [0x0083ECE8]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006BDD16 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83F194u));  // 006BDD1C movss xmm0, dword ptr [0x0083F194]
    Push(c, 0x34u);  // 006BDD24 push 0x34
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 006BDD26 movss [esp+0x28], xmm1
    W32(c.esp + 0x20u, 0xDu);  // 006BDD2C mov dword ptr [esp+0x20], 0x0D
    W32(c.esp + 0x1Cu, 0x3u);  // 006BDD34 mov dword ptr [esp+0x1C], 0x03
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006BDD3C movss [esp+0x48], xmm0
    W32(c.esp + 0x18u, c.edi);  // 006BDD42 mov [esp+0x18], edi
    W32(c.esp + 0x10u, c.esi);  // 006BDD46 mov [esp+0x10], esi
    CallAt(c, R32(0x922928u), 0x006BDD50);  // 006BDD4A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BDD50 add esp, 0x04
    if (c.eax != c.ebx) {  // 006BDD55 jz 0x006BDD92
        c.ecx = c.esp + 0x2Cu;  // 006BDD57 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006BDD5B push ecx
        c.edx = c.esp + 0x2Cu;  // 006BDD5C lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006BDD60 push edx
        c.ecx = c.esp + 0x2Cu;  // 006BDD61 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006BDD65 push ecx
        c.edx = c.esp + 0x2Cu;  // 006BDD66 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006BDD6A push edx
        c.ecx = c.esp + 0x2Cu;  // 006BDD6B lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006BDD6F push ecx
        c.edx = c.esp + 0x2Cu;  // 006BDD70 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006BDD74 push edx
        c.ecx = c.esp + 0x54u;  // 006BDD75 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 006BDD79 push ecx
        c.edx = c.esp + 0x30u;  // 006BDD7A lea edx, [esp+0x30]
        Push(c, c.edx);  // 006BDD7E push edx
        c.ecx = c.esp + 0x2Cu;  // 006BDD7F lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006BDD83 push ecx
        Push(c, 0x1665C0u);  // 006BDD84 push 0x1665C0
        c.ecx = c.eax;  // 006BDD89 mov ecx, eax
        CallAt(c, 0x0045A140, 0x006BDD90);  // 006BDD8B call 0x0045A140
        goto loc_006BDD94;  // 006BDD90 jmp 0x006BDD94
    }
    c.eax = 0u;  // 006BDD92 xor eax, eax
loc_006BDD94:
    Push(c, c.ebx);  // 006BDD94 push ebx
    Push(c, c.eax);  // 006BDD95 push eax
    Push(c, c.esi);  // 006BDD96 push esi
    Push(c, c.ebx);  // 006BDD97 push ebx
    Push(c, c.ebx);  // 006BDD98 push ebx
    Push(c, c.ebx);  // 006BDD99 push ebx
    CallAt(c, R32(0x92216Cu), 0x006BDDA0);  // 006BDD9A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006BDDA0 add esp, 0x18
    W32(c.esp + 0x30u, c.ebx);  // 006BDDA3 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006BDDA7 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 006BDDAB mov [esp+0x38], ebx
    Push(c, 0x818B4Cu);  // 006BDDAF push 0x818B4C
    c.ecx = c.esp + 0x10u;  // 006BDDB4 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.ebx);  // 006BDDB8 mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x006BDDC1);  // 006BDDBC call 0x0011EB50
    Push(c, c.ebx);  // 006BDDC1 push ebx
    c.edx = c.esp + 0x34u;  // 006BDDC2 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006BDDC6 push edx
    c.eax = 0xD786B4Cu;  // 006BDDC7 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006BDDCC push eax
    c.eax = c.esp + 0x18u;  // 006BDDCD lea eax, [esp+0x18]
    Push(c, c.eax);  // 006BDDD1 push eax
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 006BDDD2 mov byte ptr [esp+0x60], 0x01
    CallAt(c, 0x0011F5D0, 0x006BDDDC);  // 006BDDD7 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006BDDDC add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006BDDDF lea ecx, [esp+0x0C]
loc_006BDDE3:
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006BDDE3 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006BDDEC);  // 006BDDE7 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 006BDDEC mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 006BDDF0 push ecx
    CallAt(c, R32(0x92222Cu), 0x006BDDF7);  // 006BDDF1 call [0x0092222C]
    Push(c, 0x40000000u);  // 006BDDF7 push 0x40000000
    c.esi = c.eax;  // 006BDDFC mov esi, eax
    CallAt(c, R32(0x922230u), 0x006BDE04);  // 006BDDFE call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006BDE04 fadd [0x0083EBF8]
    c.esp = c.esp + 0x4u;  // 006BDE0A add esp, 0x04
    FstpF(c, c.esp);  // 006BDE0D fstp [esp]
    CallAt(c, 0x0011E4F0, 0x006BDE15);  // 006BDE10 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006BDE15 add esp, 0x04
    Push(c, 0x7F7E48u);  // 006BDE18 push 0x7F7E48
    c.ecx = c.esp + 0x10u;  // 006BDE1D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006BDE26);  // 006BDE21 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x38u);
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 006BDE2A mov byte ptr [esp+0x50], 0x02
    if (ua >= ub) {  // 006BDE2F jb 0x006BDE42
        c.eax = c.esi + 0x4u;  // 006BDE31 lea eax, [esi+0x04]
        Push(c, c.eax);  // 006BDE34 push eax
        c.ecx = c.esi + 0x1u;  // 006BDE35 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 006BDE38 push ecx
        c.ecx = c.esp + 0x38u;  // 006BDE39 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x006BDE42);  // 006BDE3D call 0x00015A90
    }
    c.edx = R32(c.esp + 0x30u);  // 006BDE42 mov edx, [esp+0x30]
    Push(c, c.ebx);  // 006BDE46 push ebx
    Push(c, c.ebx);  // 006BDE47 push ebx
    c.edi = c.esi * 4;  // 006BDE48 lea edi, [esi*4]
    c.eax = c.edi + c.edx * 1;  // 006BDE4F lea eax, [edi+edx*1]
    c.eax = R32(c.eax);  // 006BDE52 mov eax, [eax]
    Push(c, c.ebx);  // 006BDE54 push ebx
    c.ecx = c.esp + 0x18u;  // 006BDE55 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006BDE59 push ecx
    Push(c, c.eax);  // 006BDE5A push eax
    CallAt(c, R32(0x9221DCu), 0x006BDE61);  // 006BDE5B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006BDE61 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006BDE64 lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006BDE68 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006BDE71);  // 006BDE6C call 0x0011D640
    Push(c, 0x818B3Cu);  // 006BDE71 push 0x818B3C
    c.ecx = c.esp + 0x14u;  // 006BDE76 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BDE7F);  // 006BDE7A call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x38u);
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 006BDE83 mov byte ptr [esp+0x50], 0x03
    if (ua < ub) {  // 006BDE88 jnb 0x006BDE93
        c.edx = R32(c.esp + 0x30u);  // 006BDE8A mov edx, [esp+0x30]
        c.eax = c.edi + c.edx * 1;  // 006BDE8E lea eax, [edi+edx*1]
        goto loc_006BDEA9;  // 006BDE91 jmp 0x006BDEA9
    }
    c.eax = c.esi + 0x4u;  // 006BDE93 lea eax, [esi+0x04]
    Push(c, c.eax);  // 006BDE96 push eax
    c.esi = c.esi + 1u;  // 006BDE97 inc esi
    Push(c, c.esi);  // 006BDE98 push esi
    c.ecx = c.esp + 0x38u;  // 006BDE99 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006BDEA2);  // 006BDE9D call 0x00015A90
    c.ecx = R32(c.esp + 0x30u);  // 006BDEA2 mov ecx, [esp+0x30]
    c.eax = c.edi + c.ecx * 1;  // 006BDEA6 lea eax, [edi+ecx*1]
loc_006BDEA9:
    c.eax = R32(c.eax);  // 006BDEA9 mov eax, [eax]
    Push(c, c.ebx);  // 006BDEAB push ebx
    Push(c, c.ebx);  // 006BDEAC push ebx
    Push(c, c.ebx);  // 006BDEAD push ebx
    c.edx = c.esp + 0x1Cu;  // 006BDEAE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006BDEB2 push edx
    Push(c, c.eax);  // 006BDEB3 push eax
    CallAt(c, R32(0x9221DCu), 0x006BDEBA);  // 006BDEB4 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006BDEBA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006BDEBD lea ecx, [esp+0x10]
    goto loc_006BDDE3;  // 006BDEC1 jmp 0x006BDDE3
}

// BroLvl_omaha_beach_GunCrewEjecterLoaderPasser (006C0AA0): calls ScrIface_Jump9E8 ("ejecter", "tag_leader"), ScriptKeyTable_GetString, ScrField_Slot_62BEA65 ("ejecter"), ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, BroLvl_omaha_beach_WaitTill_692DC0 ("node_ejecter"), DynArray_Resize4_PROLOGUE, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's GScr_LinkToTagWithOffset, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8 ("loader", "tag_loader"), ScriptKeyTable_GetString, ScrField_Slot_62BEA65 ("loader"), ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, BroLvl_omaha_beach_WaitTill_692DC0 ("node_loader"), DynArray_Resize4_PROLOGUE, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's GScr_LinkToTagWithOffset, the script interface's ScrIface_Alloc, ScrIface_Jump9E8 ("passer", "tag_passer"), ScriptKeyTable_GetString, ScrField_Slot_62BEA65 ("passer"), ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, BroLvl_omaha_beach_WaitTill_692DC0 ("node_passer"), DynArray_Resize4_PROLOGUE, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's GScr_LinkToTagWithOffset, Scr_StartThread_ent_ent_PROLOGUE; in an SEH frame, its script strings released
void BroLvl_omaha_beach_GunCrewEjecterLoaderPasser(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006C0AA0 push 0xFFFFFFFF
    Push(c, 0x35E82Fu);  // 006C0AA2 push 0x35E82F
    c.eax = R32(c.fs_base);  // 006C0AA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C0AAD push eax
    W32(c.fs_base, c.esp);  // 006C0AAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 006C0AB5 sub esp, 0x1C
    Push(c, c.ebx);  // 006C0AB8 push ebx
    Push(c, c.esi);  // 006C0AB9 push esi
    Push(c, c.edi);  // 006C0ABA push edi
    c.eax = c.esp + 0x40u;  // 006C0ABB lea eax, [esp+0x40]
    Push(c, 0x7FF390u);  // 006C0ABF push 0x7FF390
    Push(c, c.eax);  // 006C0AC4 push eax
    W32(c.esp + 0x38u, 0x0u);  // 006C0AC5 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D7C0, 0x006C0AD2);  // 006C0ACD call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006C0AD2 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006C0D68;  // 006C0AD7 jz 0x006C0D68
    c.esi = R32(c.esp + 0x38u);  // 006C0ADD mov esi, [esp+0x38]
    Push(c, 0x7FF398u);  // 006C0AE1 push 0x7FF398
    Push(c, c.esi);  // 006C0AE6 push esi
    CallAt(c, 0x0011DB20, 0x006C0AEC);  // 006C0AE7 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C0AEC add esp, 0x04
    if (c.eax == 0) {  // 006C0AF1 jnz 0x006C0AF8
        c.eax = 0x922E94u;  // 006C0AF3 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 006C0AF8 push 0x1B231515
    c.ecx = c.eax;  // 006C0AFD mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006C0B04);  // 006C0AFF call 0x00458DA0
    c.ecx = c.eax;  // 006C0B04 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C0B0B);  // 006C0B06 call 0x0011DD20
    Push(c, 0x7FF390u);  // 006C0B0B push 0x7FF390
    Push(c, c.ecx);  // 006C0B10 push ecx
    c.eax = c.esp;  // 006C0B11 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006C0B13 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 006C0B17 mov [eax], esi
    CallAt(c, 0x0012C840, 0x006C0B1E);  // 006C0B19 call 0x0012C840
    c.esp = c.esp + 0x4u;  // 006C0B1E add esp, 0x04
    c.ecx = c.eax;  // 006C0B21 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C0B28);  // 006C0B23 call 0x0011DD20
    c.ecx = c.esp + 0xCu;  // 006C0B28 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006C0B2C push ecx
    Push(c, c.esi);  // 006C0B2D push esi
    W32(c.esp + 0x14u, 0xE2651DF9u);  // 006C0B2E mov dword ptr [esp+0x14], 0xE2651DF9
    CallAt(c, 0x0011DB20, 0x006C0B3B);  // 006C0B36 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C0B3B add esp, 0x04
    if (c.eax == 0) {  // 006C0B40 jnz 0x006C0B47
        c.eax = 0x922E94u;  // 006C0B42 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 006C0B47 push 0xCBA2ABE2
    c.ecx = c.eax;  // 006C0B4C mov ecx, eax
    CallAt(c, 0x004E9B30, 0x006C0B53);  // 006C0B4E call 0x004E9B30
    c.ecx = c.eax;  // 006C0B53 mov ecx, eax
    CallAt(c, 0x00461030, 0x006C0B5A);  // 006C0B55 call 0x00461030
    c.edx = R32(0x8CD260u);  // 006C0B5A mov edx, [0x008CD260]
    W32(c.eax, c.edx);  // 006C0B60 mov [eax], edx
    c.eax = c.esp + 0xCu;  // 006C0B62 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C0B66 push eax
    Push(c, c.esi);  // 006C0B67 push esi
    W32(c.esp + 0x14u, 0x3BDA2Eu);  // 006C0B68 mov dword ptr [esp+0x14], 0x3BDA2E
    CallAt(c, 0x0011DB20, 0x006C0B75);  // 006C0B70 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C0B75 add esp, 0x04
    if (c.eax == 0) {  // 006C0B7A jnz 0x006C0B81
        c.eax = 0x922E94u;  // 006C0B7C mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 006C0B81 push 0xCBA2ABE2
    c.ecx = c.eax;  // 006C0B86 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x006C0B8D);  // 006C0B88 call 0x004E9B30
    c.ecx = c.eax;  // 006C0B8D mov ecx, eax
    CallAt(c, 0x00461030, 0x006C0B94);  // 006C0B8F call 0x00461030
    c.ecx = R32(0x8CD278u);  // 006C0B94 mov ecx, [0x008CD278]
    c.edx = c.esp + 0xCu;  // 006C0B9A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C0B9E push edx
    Push(c, c.esi);  // 006C0B9F push esi
    W32(c.eax, c.ecx);  // 006C0BA0 mov [eax], ecx
    W32(c.esp + 0x14u, 0x32AA25u);  // 006C0BA2 mov dword ptr [esp+0x14], 0x32AA25
    CallAt(c, 0x0011DB20, 0x006C0BAF);  // 006C0BAA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C0BAF add esp, 0x04
    if (c.eax == 0) {  // 006C0BB4 jnz 0x006C0BBB
        c.eax = 0x922E94u;  // 006C0BB6 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 006C0BBB push 0xCBA2ABE2
    c.ecx = c.eax;  // 006C0BC0 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x006C0BC7);  // 006C0BC2 call 0x004E9B30
    c.ecx = c.eax;  // 006C0BC7 mov ecx, eax
    CallAt(c, 0x00461030, 0x006C0BCE);  // 006C0BC9 call 0x00461030
    c.ecx = R32(0x8CD23Cu);  // 006C0BCE mov ecx, [0x008CD23C]
    c.edx = c.esp + 0xCu;  // 006C0BD4 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C0BD8 push edx
    Push(c, c.esi);  // 006C0BD9 push esi
    W32(c.eax, c.ecx);  // 006C0BDA mov [eax], ecx
    W32(c.esp + 0x14u, 0x351DE5u);  // 006C0BDC mov dword ptr [esp+0x14], 0x351DE5
    CallAt(c, 0x0011DB20, 0x006C0BE9);  // 006C0BE4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C0BE9 add esp, 0x04
    if (c.eax == 0) {  // 006C0BEE jnz 0x006C0BF5
        c.eax = 0x922E94u;  // 006C0BF0 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 006C0BF5 push 0xCBA2ABE2
    c.ecx = c.eax;  // 006C0BFA mov ecx, eax
    CallAt(c, 0x004E9B30, 0x006C0C01);  // 006C0BFC call 0x004E9B30
    c.ecx = c.eax;  // 006C0C01 mov ecx, eax
    CallAt(c, 0x00461030, 0x006C0C08);  // 006C0C03 call 0x00461030
    c.ecx = R32(0x8CD254u);  // 006C0C08 mov ecx, [0x008CD254]
    c.edx = c.esp + 0xCu;  // 006C0C0E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C0C12 push edx
    Push(c, c.esi);  // 006C0C13 push esi
    W32(c.eax, c.ecx);  // 006C0C14 mov [eax], ecx
    W32(c.esp + 0x14u, 0xEF455C08u);  // 006C0C16 mov dword ptr [esp+0x14], 0xEF455C08
    CallAt(c, 0x0011DB20, 0x006C0C23);  // 006C0C1E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C0C23 add esp, 0x04
    if (c.eax == 0) {  // 006C0C28 jnz 0x006C0C2F
        c.eax = 0x922E94u;  // 006C0C2A mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 006C0C2F push 0xCBA2ABE2
    c.ecx = c.eax;  // 006C0C34 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x006C0C3B);  // 006C0C36 call 0x004E9B30
    c.ecx = c.eax;  // 006C0C3B mov ecx, eax
    CallAt(c, 0x00461030, 0x006C0C42);  // 006C0C3D call 0x00461030
    c.ecx = R32(0x8CD290u);  // 006C0C42 mov ecx, [0x008CD290]
    c.ebx = R32(c.esp + 0x3Cu);  // 006C0C48 mov ebx, [esp+0x3C]
    Push(c, c.ebx);  // 006C0C4C push ebx
    W32(c.eax, c.ecx);  // 006C0C4D mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x006C0C54);  // 006C0C4F call 0x0011DB20
    c.edi = c.eax;  // 006C0C54 mov edi, eax
    c.esp = c.esp + 0x4u;  // 006C0C56 add esp, 0x04
    if (c.edi == 0) {  // 006C0C5B jnz 0x006C0C62
        c.edi = 0x922E94u;  // 006C0C5D mov edi, 0x922E94
    }
    Push(c, 0xCC9734DCu);  // 006C0C62 push 0xCC9734DC
    c.ecx = c.edi;  // 006C0C67 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006C0C6E);  // 006C0C69 call 0x0011DB70
    if (c.eax == 0) {  // 006C0C70 jnz 0x006C0C7F
        Push(c, c.eax);  // 006C0C72 push eax
        Push(c, 0xCC9734DCu);  // 006C0C73 push 0xCC9734DC
        c.ecx = c.edi;  // 006C0C78 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006C0C7F);  // 006C0C7A call 0x0011EA10
    }
    Push(c, c.ecx);  // 006C0C7F push ecx
    c.ecx = c.esp;  // 006C0C80 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006C0C82 mov [esp+0x10], esp
    Push(c, 0x818BC0u);  // 006C0C86 push 0x818BC0
    W32(c.eax, c.esi);  // 006C0C8B mov [eax], esi
    CallAt(c, 0x0011EB50, 0x006C0C92);  // 006C0C8D call 0x0011EB50
    Push(c, c.ecx);  // 006C0C92 push ecx
    c.eax = c.esp;  // 006C0C93 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006C0C95 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 006C0C99 mov [eax], esi
    CallAt(c, 0x00692DC0, 0x006C0CA0);  // 006C0C9B call 0x00692DC0
    c.edi = R32(0x921F94u);  // 006C0CA0 mov edi, [0x00921F94]
    c.eax = R32(c.edi + 0xA9Cu);  // 006C0CA6 mov eax, [edi+0xA9C]
    c.edi = c.edi + 0xA94u;  // 006C0CAC add edi, 0xA94
    c.esp = c.esp + 0x8u;  // 006C0CB2 add esp, 0x08
    if (c.eax <= 0x1u) {  // 006C0CB8 jnbe 0x006C0CC5
        Push(c, 0x5u);  // 006C0CBA push 0x05
        Push(c, 0x2u);  // 006C0CBC push 0x02
        c.ecx = c.edi;  // 006C0CBE mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x006C0CC5);  // 006C0CC0 call 0x0045CAD0
    }
    c.xmm[0] = X86Xmm{};  // 006C0CC5 xorps xmm0, xmm0
    c.edi = R32(c.edi);  // 006C0CC8 mov edi, [edi]
    c.edi = c.edi + 0x4u;  // 006C0CCA add edi, 0x04
    Push(c, c.esi);  // 006C0CCD push esi
    W32(c.edi, 0x1u);  // 006C0CCE mov dword ptr [edi], 0x01
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006C0CD4 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006C0CDA movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006C0CE0 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006C0CE6 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006C0CEC movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006C0CF2 movss [esp+0x28], xmm0
    CallAt(c, 0x0011DB20, 0x006C0CFD);  // 006C0CF8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C0CFD add esp, 0x04
    if (c.eax == 0) {  // 006C0D02 jnz 0x006C0D09
        c.eax = 0x922E94u;  // 006C0D04 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 006C0D09 push 0x1B231515
    c.ecx = c.eax;  // 006C0D0E mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006C0D15);  // 006C0D10 call 0x00458DA0
    Push(c, 0x0u);  // 006C0D15 push 0x00
    c.edx = c.esp + 0x14u;  // 006C0D17 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006C0D1B push edx
    c.ecx = c.esp + 0x24u;  // 006C0D1C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006C0D20 push ecx
    Push(c, c.eax);  // 006C0D21 push eax
    Push(c, c.ebx);  // 006C0D22 push ebx
    Push(c, c.esi);  // 006C0D23 push esi
    CallAt(c, R32(0x9224F4u), 0x006C0D2A);  // 006C0D24 call [0x009224F4]
    Push(c, 0x10u);  // 006C0D2A push 0x10
    CallAt(c, R32(0x922928u), 0x006C0D32);  // 006C0D2C call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006C0D32 add esp, 0x1C
    if (c.eax == 0) goto loc_006C0D4E;  // 006C0D37 jz 0x006C0D4E
    W32(c.eax, 0x7F4A28u);  // 006C0D39 mov dword ptr [eax], 0x7F4A28
    W32(c.eax + 0x4u, 0x6C0560u);  // 006C0D3F mov dword ptr [eax+0x04], 0x6C0560
    W32(c.eax + 0x8u, c.esi);  // 006C0D46 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.ebx);  // 006C0D49 mov [eax+0x0C], ebx
    goto loc_006C0D50;  // 006C0D4C jmp 0x006C0D50
loc_006C0D4E:
    c.eax = 0u;  // 006C0D4E xor eax, eax
loc_006C0D50:
    Push(c, 0x0u);  // 006C0D50 push 0x00
    Push(c, c.eax);  // 006C0D52 push eax
    Push(c, c.esi);  // 006C0D53 push esi
    Push(c, 0x0u);  // 006C0D54 push 0x00
    Push(c, 0x0u);  // 006C0D56 push 0x00
    Push(c, 0x0u);  // 006C0D58 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C0D60);  // 006C0D5A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006C0D60 add esp, 0x18
    goto loc_006C121D;  // 006C0D63 jmp 0x006C121D
loc_006C0D68:
    c.edx = c.esp + 0x40u;  // 006C0D68 lea edx, [esp+0x40]
    Push(c, 0x7FF37Cu);  // 006C0D6C push 0x7FF37C
    Push(c, c.edx);  // 006C0D71 push edx
    CallAt(c, 0x0011D7C0, 0x006C0D77);  // 006C0D72 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006C0D77 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006C0D7C jz 0x006C0FC3
        c.esi = R32(c.esp + 0x38u);  // 006C0D82 mov esi, [esp+0x38]
        Push(c, 0x7FF384u);  // 006C0D86 push 0x7FF384
        Push(c, c.esi);  // 006C0D8B push esi
        CallAt(c, 0x0011DB20, 0x006C0D91);  // 006C0D8C call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006C0D91 add esp, 0x04
        if (c.eax == 0) {  // 006C0D96 jnz 0x006C0D9D
            c.eax = 0x922E94u;  // 006C0D98 mov eax, 0x922E94
        }
        Push(c, 0x1B231515u);  // 006C0D9D push 0x1B231515
        c.ecx = c.eax;  // 006C0DA2 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x006C0DA9);  // 006C0DA4 call 0x00458DA0
        c.ecx = c.eax;  // 006C0DA9 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x006C0DB0);  // 006C0DAB call 0x0011DD20
        Push(c, 0x7FF37Cu);  // 006C0DB0 push 0x7FF37C
        Push(c, c.ecx);  // 006C0DB5 push ecx
        c.eax = c.esp;  // 006C0DB6 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 006C0DB8 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 006C0DBC mov [eax], esi
        CallAt(c, 0x0012C840, 0x006C0DC3);  // 006C0DBE call 0x0012C840
        c.esp = c.esp + 0x4u;  // 006C0DC3 add esp, 0x04
        c.ecx = c.eax;  // 006C0DC6 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x006C0DCD);  // 006C0DC8 call 0x0011DD20
        c.eax = c.esp + 0xCu;  // 006C0DCD lea eax, [esp+0x0C]
        Push(c, c.eax);  // 006C0DD1 push eax
        Push(c, c.esi);  // 006C0DD2 push esi
        W32(c.esp + 0x14u, 0xE2651DF9u);  // 006C0DD3 mov dword ptr [esp+0x14], 0xE2651DF9
        CallAt(c, 0x0011DB20, 0x006C0DE0);  // 006C0DDB call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006C0DE0 add esp, 0x04
        if (c.eax == 0) {  // 006C0DE5 jnz 0x006C0DEC
            c.eax = 0x922E94u;  // 006C0DE7 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 006C0DEC push 0xCBA2ABE2
        c.ecx = c.eax;  // 006C0DF1 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x006C0DF8);  // 006C0DF3 call 0x004E9B30
        c.ecx = c.eax;  // 006C0DF8 mov ecx, eax
        CallAt(c, 0x00461030, 0x006C0DFF);  // 006C0DFA call 0x00461030
        c.ecx = R32(0x8CD314u);  // 006C0DFF mov ecx, [0x008CD314]
        c.edx = c.esp + 0xCu;  // 006C0E05 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 006C0E09 push edx
        Push(c, c.esi);  // 006C0E0A push esi
        W32(c.eax, c.ecx);  // 006C0E0B mov [eax], ecx
        W32(c.esp + 0x14u, 0x3BDA2Eu);  // 006C0E0D mov dword ptr [esp+0x14], 0x3BDA2E
        CallAt(c, 0x0011DB20, 0x006C0E1A);  // 006C0E15 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006C0E1A add esp, 0x04
        if (c.eax == 0) {  // 006C0E1F jnz 0x006C0E26
            c.eax = 0x922E94u;  // 006C0E21 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 006C0E26 push 0xCBA2ABE2
        c.ecx = c.eax;  // 006C0E2B mov ecx, eax
        CallAt(c, 0x004E9B30, 0x006C0E32);  // 006C0E2D call 0x004E9B30
        c.ecx = c.eax;  // 006C0E32 mov ecx, eax
        CallAt(c, 0x00461030, 0x006C0E39);  // 006C0E34 call 0x00461030
        c.ecx = R32(0x8CD32Cu);  // 006C0E39 mov ecx, [0x008CD32C]
        c.edx = c.esp + 0xCu;  // 006C0E3F lea edx, [esp+0x0C]
        Push(c, c.edx);  // 006C0E43 push edx
        Push(c, c.esi);  // 006C0E44 push esi
        W32(c.eax, c.ecx);  // 006C0E45 mov [eax], ecx
        W32(c.esp + 0x14u, 0x32AA25u);  // 006C0E47 mov dword ptr [esp+0x14], 0x32AA25
        CallAt(c, 0x0011DB20, 0x006C0E54);  // 006C0E4F call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006C0E54 add esp, 0x04
        if (c.eax == 0) {  // 006C0E59 jnz 0x006C0E60
            c.eax = 0x922E94u;  // 006C0E5B mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 006C0E60 push 0xCBA2ABE2
        c.ecx = c.eax;  // 006C0E65 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x006C0E6C);  // 006C0E67 call 0x004E9B30
        c.ecx = c.eax;  // 006C0E6C mov ecx, eax
        CallAt(c, 0x00461030, 0x006C0E73);  // 006C0E6E call 0x00461030
        c.ecx = R32(0x8CD2F0u);  // 006C0E73 mov ecx, [0x008CD2F0]
        c.edx = c.esp + 0xCu;  // 006C0E79 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 006C0E7D push edx
        Push(c, c.esi);  // 006C0E7E push esi
        W32(c.eax, c.ecx);  // 006C0E7F mov [eax], ecx
        W32(c.esp + 0x14u, 0x351DE5u);  // 006C0E81 mov dword ptr [esp+0x14], 0x351DE5
        CallAt(c, 0x0011DB20, 0x006C0E8E);  // 006C0E89 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006C0E8E add esp, 0x04
        if (c.eax == 0) {  // 006C0E93 jnz 0x006C0E9A
            c.eax = 0x922E94u;  // 006C0E95 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 006C0E9A push 0xCBA2ABE2
        c.ecx = c.eax;  // 006C0E9F mov ecx, eax
        CallAt(c, 0x004E9B30, 0x006C0EA6);  // 006C0EA1 call 0x004E9B30
        c.ecx = c.eax;  // 006C0EA6 mov ecx, eax
        CallAt(c, 0x00461030, 0x006C0EAD);  // 006C0EA8 call 0x00461030
        c.ecx = R32(0x8CD308u);  // 006C0EAD mov ecx, [0x008CD308]
        c.edx = c.esp + 0xCu;  // 006C0EB3 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 006C0EB7 push edx
        Push(c, c.esi);  // 006C0EB8 push esi
        W32(c.eax, c.ecx);  // 006C0EB9 mov [eax], ecx
        W32(c.esp + 0x14u, 0xEF455C08u);  // 006C0EBB mov dword ptr [esp+0x14], 0xEF455C08
        CallAt(c, 0x0011DB20, 0x006C0EC8);  // 006C0EC3 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006C0EC8 add esp, 0x04
        if (c.eax == 0) {  // 006C0ECD jnz 0x006C0ED4
            c.eax = 0x922E94u;  // 006C0ECF mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 006C0ED4 push 0xCBA2ABE2
        c.ecx = c.eax;  // 006C0ED9 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x006C0EE0);  // 006C0EDB call 0x004E9B30
        c.ecx = c.eax;  // 006C0EE0 mov ecx, eax
        CallAt(c, 0x00461030, 0x006C0EE7);  // 006C0EE2 call 0x00461030
        c.ecx = R32(0x8CD344u);  // 006C0EE7 mov ecx, [0x008CD344]
        Push(c, c.ecx);  // 006C0EED push ecx
        W32(c.eax, c.ecx);  // 006C0EEE mov [eax], ecx
        c.ecx = c.esp;  // 006C0EF0 mov ecx, esp
        W32(c.esp + 0x10u, c.esp);  // 006C0EF2 mov [esp+0x10], esp
        Push(c, 0x818BB4u);  // 006C0EF6 push 0x818BB4
        CallAt(c, 0x0011EB50, 0x006C0F00);  // 006C0EFB call 0x0011EB50
        Push(c, c.ecx);  // 006C0F00 push ecx
        c.eax = c.esp;  // 006C0F01 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 006C0F03 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 006C0F07 mov [eax], esi
        CallAt(c, 0x00692DC0, 0x006C0F0E);  // 006C0F09 call 0x00692DC0
        c.edi = R32(0x921F94u);  // 006C0F0E mov edi, [0x00921F94]
        c.eax = R32(c.edi + 0xA9Cu);  // 006C0F14 mov eax, [edi+0xA9C]
        c.edi = c.edi + 0xA94u;  // 006C0F1A add edi, 0xA94
        c.esp = c.esp + 0x8u;  // 006C0F20 add esp, 0x08
        if (int32_t(c.eax) == 0) {  // 006C0F25 jnbe 0x006C0F32
            Push(c, 0x4u);  // 006C0F27 push 0x04
            Push(c, 0x1u);  // 006C0F29 push 0x01
            c.ecx = c.edi;  // 006C0F2B mov ecx, edi
            CallAt(c, 0x0045CAD0, 0x006C0F32);  // 006C0F2D call 0x0045CAD0
        }
        c.xmm[0] = X86Xmm{};  // 006C0F32 xorps xmm0, xmm0
        c.edi = R32(c.edi);  // 006C0F35 mov edi, [edi]
        Push(c, c.esi);  // 006C0F37 push esi
        W32(c.edi, 0x1u);  // 006C0F38 mov dword ptr [edi], 0x01
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006C0F3E movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006C0F44 movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006C0F4A movss [esp+0x28], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006C0F50 movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006C0F56 movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006C0F5C movss [esp+0x1C], xmm0
        CallAt(c, 0x0011DB20, 0x006C0F67);  // 006C0F62 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006C0F67 add esp, 0x04
        if (c.eax == 0) {  // 006C0F6C jnz 0x006C0F73
            c.eax = 0x922E94u;  // 006C0F6E mov eax, 0x922E94
        }
        Push(c, 0x1B231515u);  // 006C0F73 push 0x1B231515
        c.ecx = c.eax;  // 006C0F78 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x006C0F7F);  // 006C0F7A call 0x00458DA0
        c.edi = R32(c.esp + 0x3Cu);  // 006C0F7F mov edi, [esp+0x3C]
        Push(c, 0x0u);  // 006C0F83 push 0x00
        c.edx = c.esp + 0x20u;  // 006C0F85 lea edx, [esp+0x20]
        Push(c, c.edx);  // 006C0F89 push edx
        c.ecx = c.esp + 0x18u;  // 006C0F8A lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 006C0F8E push ecx
        Push(c, c.eax);  // 006C0F8F push eax
        Push(c, c.edi);  // 006C0F90 push edi
        Push(c, c.esi);  // 006C0F91 push esi
        CallAt(c, R32(0x9224F4u), 0x006C0F98);  // 006C0F92 call [0x009224F4]
        Push(c, 0x10u);  // 006C0F98 push 0x10
        CallAt(c, R32(0x922928u), 0x006C0FA0);  // 006C0F9A call [0x00922928]
        c.esp = c.esp + 0x1Cu;  // 006C0FA0 add esp, 0x1C
        if (c.eax == 0) goto loc_006C0D4E;  // 006C0FA5 jz 0x006C0D4E
        W32(c.eax, 0x7F4A28u);  // 006C0FAB mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x6C0560u);  // 006C0FB1 mov dword ptr [eax+0x04], 0x6C0560
        W32(c.eax + 0x8u, c.esi);  // 006C0FB8 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 006C0FBB mov [eax+0x0C], edi
        goto loc_006C0D50;  // 006C0FBE jmp 0x006C0D50
    }
    c.edx = c.esp + 0x40u;  // 006C0FC3 lea edx, [esp+0x40]
    Push(c, 0x7FF368u);  // 006C0FC7 push 0x7FF368
    Push(c, c.edx);  // 006C0FCC push edx
    CallAt(c, 0x0011D7C0, 0x006C0FD2);  // 006C0FCD call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006C0FD2 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006C121D;  // 006C0FD7 jz 0x006C121D
    c.esi = R32(c.esp + 0x38u);  // 006C0FDD mov esi, [esp+0x38]
    Push(c, 0x7FF370u);  // 006C0FE1 push 0x7FF370
    Push(c, c.esi);  // 006C0FE6 push esi
    CallAt(c, 0x0011DB20, 0x006C0FEC);  // 006C0FE7 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C0FEC add esp, 0x04
    if (c.eax == 0) {  // 006C0FF1 jnz 0x006C0FF8
        c.eax = 0x922E94u;  // 006C0FF3 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 006C0FF8 push 0x1B231515
    c.ecx = c.eax;  // 006C0FFD mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006C1004);  // 006C0FFF call 0x00458DA0
    c.ecx = c.eax;  // 006C1004 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C100B);  // 006C1006 call 0x0011DD20
    Push(c, 0x7FF368u);  // 006C100B push 0x7FF368
    Push(c, c.ecx);  // 006C1010 push ecx
    c.eax = c.esp;  // 006C1011 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006C1013 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 006C1017 mov [eax], esi
    CallAt(c, 0x0012C840, 0x006C101E);  // 006C1019 call 0x0012C840
    c.esp = c.esp + 0x4u;  // 006C101E add esp, 0x04
    c.ecx = c.eax;  // 006C1021 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C1028);  // 006C1023 call 0x0011DD20
    c.eax = c.esp + 0xCu;  // 006C1028 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C102C push eax
    Push(c, c.esi);  // 006C102D push esi
    W32(c.esp + 0x14u, 0xE2651DF9u);  // 006C102E mov dword ptr [esp+0x14], 0xE2651DF9
    CallAt(c, 0x0011DB20, 0x006C103B);  // 006C1036 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C103B add esp, 0x04
    if (c.eax == 0) {  // 006C1040 jnz 0x006C1047
        c.eax = 0x922E94u;  // 006C1042 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 006C1047 push 0xCBA2ABE2
    c.ecx = c.eax;  // 006C104C mov ecx, eax
    CallAt(c, 0x004E9B30, 0x006C1053);  // 006C104E call 0x004E9B30
    c.ecx = c.eax;  // 006C1053 mov ecx, eax
    CallAt(c, 0x00461030, 0x006C105A);  // 006C1055 call 0x00461030
    c.ecx = R32(0x8CD368u);  // 006C105A mov ecx, [0x008CD368]
    c.edx = c.esp + 0xCu;  // 006C1060 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C1064 push edx
    Push(c, c.esi);  // 006C1065 push esi
    W32(c.eax, c.ecx);  // 006C1066 mov [eax], ecx
    W32(c.esp + 0x14u, 0x3BDA2Eu);  // 006C1068 mov dword ptr [esp+0x14], 0x3BDA2E
    CallAt(c, 0x0011DB20, 0x006C1075);  // 006C1070 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C1075 add esp, 0x04
    if (c.eax == 0) {  // 006C107A jnz 0x006C1081
        c.eax = 0x922E94u;  // 006C107C mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 006C1081 push 0xCBA2ABE2
    c.ecx = c.eax;  // 006C1086 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x006C108D);  // 006C1088 call 0x004E9B30
    c.ecx = c.eax;  // 006C108D mov ecx, eax
    CallAt(c, 0x00461030, 0x006C1094);  // 006C108F call 0x00461030
    c.ecx = R32(0x8CD374u);  // 006C1094 mov ecx, [0x008CD374]
    c.edx = c.esp + 0xCu;  // 006C109A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C109E push edx
    Push(c, c.esi);  // 006C109F push esi
    W32(c.eax, c.ecx);  // 006C10A0 mov [eax], ecx
    W32(c.esp + 0x14u, 0x32AA25u);  // 006C10A2 mov dword ptr [esp+0x14], 0x32AA25
    CallAt(c, 0x0011DB20, 0x006C10AF);  // 006C10AA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C10AF add esp, 0x04
    if (c.eax == 0) {  // 006C10B4 jnz 0x006C10BB
        c.eax = 0x922E94u;  // 006C10B6 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 006C10BB push 0xCBA2ABE2
    c.ecx = c.eax;  // 006C10C0 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x006C10C7);  // 006C10C2 call 0x004E9B30
    c.ecx = c.eax;  // 006C10C7 mov ecx, eax
    CallAt(c, 0x00461030, 0x006C10CE);  // 006C10C9 call 0x00461030
    c.ecx = R32(0x8CD350u);  // 006C10CE mov ecx, [0x008CD350]
    c.edx = c.esp + 0xCu;  // 006C10D4 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C10D8 push edx
    Push(c, c.esi);  // 006C10D9 push esi
    W32(c.eax, c.ecx);  // 006C10DA mov [eax], ecx
    W32(c.esp + 0x14u, 0x351DE5u);  // 006C10DC mov dword ptr [esp+0x14], 0x351DE5
    CallAt(c, 0x0011DB20, 0x006C10E9);  // 006C10E4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C10E9 add esp, 0x04
    if (c.eax == 0) {  // 006C10EE jnz 0x006C10F5
        c.eax = 0x922E94u;  // 006C10F0 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 006C10F5 push 0xCBA2ABE2
    c.ecx = c.eax;  // 006C10FA mov ecx, eax
    CallAt(c, 0x004E9B30, 0x006C1101);  // 006C10FC call 0x004E9B30
    c.ecx = c.eax;  // 006C1101 mov ecx, eax
    CallAt(c, 0x00461030, 0x006C1108);  // 006C1103 call 0x00461030
    c.ecx = R32(0x8CD35Cu);  // 006C1108 mov ecx, [0x008CD35C]
    c.edx = c.esp + 0xCu;  // 006C110E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C1112 push edx
    Push(c, c.esi);  // 006C1113 push esi
    W32(c.eax, c.ecx);  // 006C1114 mov [eax], ecx
    W32(c.esp + 0x14u, 0xEF455C08u);  // 006C1116 mov dword ptr [esp+0x14], 0xEF455C08
    CallAt(c, 0x0011DB20, 0x006C1123);  // 006C111E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C1123 add esp, 0x04
    if (c.eax == 0) {  // 006C1128 jnz 0x006C112F
        c.eax = 0x922E94u;  // 006C112A mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 006C112F push 0xCBA2ABE2
    c.ecx = c.eax;  // 006C1134 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x006C113B);  // 006C1136 call 0x004E9B30
    c.ecx = c.eax;  // 006C113B mov ecx, eax
    CallAt(c, 0x00461030, 0x006C1142);  // 006C113D call 0x00461030
    c.ecx = R32(0x8CD380u);  // 006C1142 mov ecx, [0x008CD380]
    Push(c, c.ecx);  // 006C1148 push ecx
    W32(c.eax, c.ecx);  // 006C1149 mov [eax], ecx
    c.ecx = c.esp;  // 006C114B mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006C114D mov [esp+0x10], esp
    Push(c, 0x818BA8u);  // 006C1151 push 0x818BA8
    CallAt(c, 0x0011EB50, 0x006C115B);  // 006C1156 call 0x0011EB50
    Push(c, c.ecx);  // 006C115B push ecx
    c.eax = c.esp;  // 006C115C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006C115E mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 006C1162 mov [eax], esi
    CallAt(c, 0x00692DC0, 0x006C1169);  // 006C1164 call 0x00692DC0
    c.edi = R32(0x921F94u);  // 006C1169 mov edi, [0x00921F94]
    c.eax = R32(c.edi + 0xA9Cu);  // 006C116F mov eax, [edi+0xA9C]
    c.edi = c.edi + 0xA94u;  // 006C1175 add edi, 0xA94
    c.esp = c.esp + 0x8u;  // 006C117B add esp, 0x08
    if (c.eax <= 0x2u) {  // 006C1181 jnbe 0x006C118E
        Push(c, 0x6u);  // 006C1183 push 0x06
        Push(c, 0x3u);  // 006C1185 push 0x03
        c.ecx = c.edi;  // 006C1187 mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x006C118E);  // 006C1189 call 0x0045CAD0
    }
    c.xmm[0] = X86Xmm{};  // 006C118E xorps xmm0, xmm0
    c.edi = R32(c.edi);  // 006C1191 mov edi, [edi]
    c.edi = c.edi + 0x8u;  // 006C1193 add edi, 0x08
    Push(c, c.esi);  // 006C1196 push esi
    W32(c.edi, 0x1u);  // 006C1197 mov dword ptr [edi], 0x01
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006C119D movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006C11A3 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006C11A9 movss [esp+0x28], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006C11AF movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006C11B5 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006C11BB movss [esp+0x1C], xmm0
    CallAt(c, 0x0011DB20, 0x006C11C6);  // 006C11C1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C11C6 add esp, 0x04
    if (c.eax == 0) {  // 006C11CB jnz 0x006C11D2
        c.eax = 0x922E94u;  // 006C11CD mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 006C11D2 push 0x1B231515
    c.ecx = c.eax;  // 006C11D7 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006C11DE);  // 006C11D9 call 0x00458DA0
    Push(c, 0x0u);  // 006C11DE push 0x00
    c.edx = c.esp + 0x20u;  // 006C11E0 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006C11E4 push edx
    c.edx = R32(c.esp + 0x44u);  // 006C11E5 mov edx, [esp+0x44]
    c.ecx = c.esp + 0x18u;  // 006C11E9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006C11ED push ecx
    Push(c, c.eax);  // 006C11EE push eax
    Push(c, c.edx);  // 006C11EF push edx
    Push(c, c.esi);  // 006C11F0 push esi
    CallAt(c, R32(0x9224F4u), 0x006C11F7);  // 006C11F1 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006C11F7 add esp, 0x18
    c.eax = c.esp + 0x3Cu;  // 006C11FA lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006C11FE push eax
    Push(c, c.ecx);  // 006C11FF push ecx
    c.eax = c.esp;  // 006C1200 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006C1202 mov [esp+0x14], esp
    Push(c, 0x6C0560u);  // 006C1206 push 0x6C0560
    Push(c, 0x0u);  // 006C120B push 0x00
    Push(c, 0x0u);  // 006C120D push 0x00
    Push(c, 0x0u);  // 006C120F push 0x00
    Push(c, 0x0u);  // 006C1211 push 0x00
    W32(c.eax, c.esi);  // 006C1213 mov [eax], esi
    CallAt(c, 0x0045A6D0, 0x006C121A);  // 006C1215 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 006C121A add esp, 0x1C
loc_006C121D:
    c.ecx = c.esp + 0x40u;  // 006C121D lea ecx, [esp+0x40]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 006C1221 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006C122E);  // 006C1229 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 006C122E mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 006C1232 pop edi
    c.esi = Pop(c);  // 006C1233 pop esi
    W32(c.fs_base, c.ecx);  // 006C1234 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006C123B pop ebx
    c.esp = c.esp + 0x28u;  // 006C123C add esp, 0x28
    return Ret(c);  // 006C123F ret
}

// BroLvl_omaheach_ScrIface_Alloc_CreateThread_trigger_multiple (006C5760): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName, PtrVector_Assign_PROLOGUE_45C270, DynArray_Resize, ScrCall_ScrEnt_GetTarget, DynArray_Resize, ScrCall_ScrEnt_GetTarget, Scr_GetEntArray, DynArray_Resize, ScrObj_GetString_B18, DynArray_Resize ("trigger_multiple"), DynArray_Resize, ScrObj_GetString_B18, DynArray_Resize ("script_origin"), DynArray_Resize (2 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, PtrVector_Assign_PROLOGUE_45C270, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, ScrField_hee367afa_IsDefined, DynArray_Resize, ScrField_hee367afa, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, PtrVector_Assign_PROLOGUE_45C270, Scr_Free (4 times); sets to 1 the byte +0x78 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaheach_ScrIface_Alloc_CreateThread_trigger_multiple(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006C5760 push 0xFFFFFFFF
    Push(c, 0x35EB98u);  // 006C5762 push 0x35EB98
    c.eax = R32(c.fs_base);  // 006C5767 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C576D push eax
    W32(c.fs_base, c.esp);  // 006C576E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 006C5775 sub esp, 0x60
    Push(c, c.ebx);  // 006C5778 push ebx
    Push(c, c.ebp);  // 006C5779 push ebp
    Push(c, c.esi);  // 006C577A push esi
    Push(c, c.edi);  // 006C577B push edi
    c.eax = R32(0x921F94u);  // 006C577C mov eax, [0x00921F94]
    W8(c.eax + 0x8B0u, uint8_t(0x0u));  // 006C5781 mov byte ptr [eax+0x8B0], 0x00
    c.eax = R32(0x921F94u);  // 006C5788 mov eax, [0x00921F94]
    c.esi = 0u;  // 006C578D xor esi, esi
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x78u, 0x2u);  // 006C5791 mov dword ptr [esp+0x78], 0x02
    if (ua != ub) {  // 006C5799 jz 0x006C57A0
        c.eax = c.eax + 0x4u;  // 006C579B add eax, 0x04
        goto loc_006C57A2;  // 006C579E jmp 0x006C57A2
    }
    c.eax = 0u;  // 006C57A0 xor eax, eax
loc_006C57A2:
    c.edi = R32(c.eax);  // 006C57A2 mov edi, [eax]
    Push(c, 0xCu);  // 006C57A4 push 0x0C
    CallAt(c, R32(0x922928u), 0x006C57AC);  // 006C57A6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C57AC add esp, 0x04
    if (c.eax != c.esi) {  // 006C57B1 jz 0x006C57C5
        W32(c.eax, 0x7F5BA0u);  // 006C57B3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6996F0u);  // 006C57B9 mov dword ptr [eax+0x04], 0x6996F0
        W32(c.eax + 0x8u, c.edi);  // 006C57C0 mov [eax+0x08], edi
        goto loc_006C57C7;  // 006C57C3 jmp 0x006C57C7
    }
    c.eax = 0u;  // 006C57C5 xor eax, eax
loc_006C57C7:
    Push(c, c.esi);  // 006C57C7 push esi
    Push(c, c.eax);  // 006C57C8 push eax
    Push(c, c.edi);  // 006C57C9 push edi
    Push(c, c.esi);  // 006C57CA push esi
    Push(c, c.esi);  // 006C57CB push esi
    Push(c, c.esi);  // 006C57CC push esi
    CallAt(c, R32(0x92216Cu), 0x006C57D3);  // 006C57CD call [0x0092216C]
    c.ecx = R32(c.esp + 0xA8u);  // 006C57D3 mov ecx, [esp+0xA8]
    c.esp = c.esp + 0x18u;  // 006C57DA add esp, 0x18
    if (c.ecx == c.esi) goto loc_006C5804;  // 006C57DF jz 0x006C5804
    c.eax = R32(0x921F94u);  // 006C57E1 mov eax, [0x00921F94]
    if (c.eax != c.esi) {  // 006C57E8 jz 0x006C57EF
        c.eax = c.eax + 0x4u;  // 006C57EA add eax, 0x04
        goto loc_006C57F1;  // 006C57ED jmp 0x006C57F1
    }
    c.eax = 0u;  // 006C57EF xor eax, eax
loc_006C57F1:
    c.eax = R32(c.eax);  // 006C57F1 mov eax, [eax]
    c.ecx = c.ecx + 0x6u;  // 006C57F3 add ecx, 0x06
    Push(c, c.ecx);  // 006C57F6 push ecx
    Push(c, c.ecx);  // 006C57F7 push ecx
    c.ecx = c.esp;  // 006C57F8 mov ecx, esp
    W32(c.ecx, c.eax);  // 006C57FA mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006C5801);  // 006C57FC call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006C5801 add esp, 0x08
loc_006C5804:
    W32(c.esp + 0x34u, c.esi);  // 006C5804 mov [esp+0x34], esi
    W32(c.esp + 0x38u, c.esi);  // 006C5808 mov [esp+0x38], esi
    W32(c.esp + 0x3Cu, c.esi);  // 006C580C mov [esp+0x3C], esi
    c.ecx = 0u;  // 006C5810 xor ecx, ecx
    W32(c.esp + 0x40u, c.ecx);  // 006C5812 mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.esi);  // 006C5816 mov [esp+0x44], esi
    W32(c.esp + 0x48u, c.esi);  // 006C581A mov [esp+0x48], esi
    c.edi = R32(c.esp + 0x8Cu);  // 006C581E mov edi, [esp+0x8C]
    c.eax = 0u;  // 006C5825 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.esi)) ? 1u : 0u);  // 006C5829 setnle al
    W32(c.esp + 0x1Cu, c.esi);  // 006C582C mov [esp+0x1C], esi
    if (c.eax == c.esi) goto loc_006C5D8D;  // 006C5832 jz 0x006C5D8D
    c.edi = 0x1u;  // 006C5838 mov edi, 0x01
    W32(c.esp + 0x4Cu, c.esi);  // 006C583D mov [esp+0x4C], esi
    W32(c.esp + 0x50u, c.esi);  // 006C5841 mov [esp+0x50], esi
    W32(c.esp + 0x54u, c.esi);  // 006C5845 mov [esp+0x54], esi
    W32(c.esp + 0x14u, c.esi);  // 006C5849 mov [esp+0x14], esi
    W32(c.esp + 0x20u, c.edi);  // 006C584D mov [esp+0x20], edi
loc_006C5851:
    c.ecx = c.esp + 0x4Cu;  // 006C5851 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006C5855 push ecx
    c.ecx = c.esp + 0x44u;  // 006C5856 lea ecx, [esp+0x44]
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 006C585A mov byte ptr [esp+0x7C], 0x05
    CallAt(c, 0x0045C270, 0x006C5864);  // 006C585F call 0x0045C270
    c.ecx = R32(c.esp + 0x8Cu);  // 006C5864 mov ecx, [esp+0x8C]
    c.eax = c.edi - 0x1u;  // 006C586B lea eax, [edi-0x01]
    ua = c.eax; ub = c.ecx;
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 006C5870 mov byte ptr [esp+0x78], 0x04
    if (ua < ub) {  // 006C5875 jnb 0x006C5887
        c.esi = R32(c.esp + 0x14u);  // 006C5877 mov esi, [esp+0x14]
        c.edx = R32(c.esp + 0x84u);  // 006C587B mov edx, [esp+0x84]
        c.ebp = c.esi + c.edx * 1;  // 006C5882 lea ebp, [esi+edx*1]
        goto loc_006C58A6;  // 006C5885 jmp 0x006C58A6
    }
    c.eax = c.edi + 0x3u;  // 006C5887 lea eax, [edi+0x03]
    Push(c, c.eax);  // 006C588A push eax
    Push(c, c.edi);  // 006C588B push edi
    c.ecx = c.esp + 0x8Cu;  // 006C588C lea ecx, [esp+0x8C]
    CallAt(c, 0x00015A90, 0x006C5898);  // 006C5893 call 0x00015A90
    c.esi = R32(c.esp + 0x14u);  // 006C5898 mov esi, [esp+0x14]
    c.ecx = R32(c.esp + 0x84u);  // 006C589C mov ecx, [esp+0x84]
    c.ebp = c.esi + c.ecx * 1;  // 006C58A3 lea ebp, [esi+ecx*1]
loc_006C58A6:
    c.edx = c.esp + 0x24u;  // 006C58A6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006C58AA push edx
    c.ecx = c.ebp;  // 006C58AB mov ecx, ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 006C58AD mov [esp+0x1C], ebp
    CallAt(c, 0x00119E50, 0x006C58B6);  // 006C58B1 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x24u;  // 006C58B9 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006C58BD setnz bl
    CallAt(c, 0x0011D640, 0x006C58C5);  // 006C58C0 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006C5BA4;  // 006C58C7 jz 0x006C5BA4
    c.ecx = R32(c.esp + 0x8Cu);  // 006C58CD mov ecx, [esp+0x8C]
    c.eax = c.edi - 0x1u;  // 006C58D4 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 006C58D9 jb 0x006C58FA
        c.eax = c.edi + 0x3u;  // 006C58DB lea eax, [edi+0x03]
        Push(c, c.eax);  // 006C58DE push eax
        Push(c, c.edi);  // 006C58DF push edi
        c.ecx = c.esp + 0x8Cu;  // 006C58E0 lea ecx, [esp+0x8C]
        CallAt(c, 0x00015A90, 0x006C58EC);  // 006C58E7 call 0x00015A90
        c.ecx = R32(c.esp + 0x84u);  // 006C58EC mov ecx, [esp+0x84]
        c.ebp = c.esi + c.ecx * 1;  // 006C58F3 lea ebp, [esi+ecx*1]
        W32(c.esp + 0x18u, c.ebp);  // 006C58F6 mov [esp+0x18], ebp
    }
    c.edx = c.esp + 0x28u;  // 006C58FA lea edx, [esp+0x28]
    Push(c, c.edx);  // 006C58FE push edx
    c.ecx = c.ebp;  // 006C58FF mov ecx, ebp
    CallAt(c, 0x00119E50, 0x006C5906);  // 006C5901 call 0x00119E50
    Push(c, 0x0u);  // 006C5906 push 0x00
    c.edx = c.esp + 0x38u;  // 006C5908 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006C590C push edx
    c.ecx = 0xD786B4Cu;  // 006C590D mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 006C5912 push ecx
    Push(c, c.eax);  // 006C5913 push eax
    W8(c.esp + 0x88u, uint8_t(0x6u));  // 006C5914 mov byte ptr [esp+0x88], 0x06
    CallAt(c, 0x0011F5D0, 0x006C5921);  // 006C591C call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006C5921 add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 006C5924 lea ecx, [esp+0x28]
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 006C5928 mov byte ptr [esp+0x78], 0x04
    CallAt(c, 0x0011D640, 0x006C5932);  // 006C592D call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 006C5932 mov ecx, [esp+0x3C]
    c.eax = 0u;  // 006C5936 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 006C593A setnle al
    if (c.eax == 0) goto loc_006C5AA8;  // 006C593F jz 0x006C5AA8
    c.edi = 0u;  // 006C5945 xor edi, edi
    c.esi = 0x1u;  // 006C5947 mov esi, 0x01
    c.esp = c.esp;  // 006C594C lea esp, [esp]
loc_006C5950:
    c.eax = c.esi - 0x1u;  // 006C5950 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 006C5955 jnb 0x006C5960
        c.eax = R32(c.esp + 0x34u);  // 006C5957 mov eax, [esp+0x34]
        c.ecx = c.edi + c.eax * 1;  // 006C595B lea ecx, [edi+eax*1]
        goto loc_006C5975;  // 006C595E jmp 0x006C5975
    }
    c.ecx = c.esi + 0x3u;  // 006C5960 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006C5963 push ecx
    Push(c, c.esi);  // 006C5964 push esi
    c.ecx = c.esp + 0x3Cu;  // 006C5965 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x006C596E);  // 006C5969 call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 006C596E mov edx, [esp+0x34]
    c.ecx = c.edi + c.edx * 1;  // 006C5972 lea ecx, [edi+edx*1]
loc_006C5975:
    c.eax = c.esp + 0x2Cu;  // 006C5975 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006C5979 push eax
    CallAt(c, 0x00119D00, 0x006C597F);  // 006C597A call 0x00119D00
    Push(c, 0x832270u);  // 006C597F push 0x832270
    Push(c, c.eax);  // 006C5984 push eax
    W8(c.esp + 0x80u, uint8_t(0x7u));  // 006C5985 mov byte ptr [esp+0x80], 0x07
    CallAt(c, 0x0011D7C0, 0x006C5992);  // 006C598D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006C5992 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 006C5995 lea ecx, [esp+0x2C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006C5999 mov bl, al
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 006C599B mov byte ptr [esp+0x78], 0x04
    CallAt(c, 0x0011D640, 0x006C59A5);  // 006C59A0 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = R32(c.esp + 0x3Cu);  // 006C59A7 mov ecx, [esp+0x3C]
    c.eax = c.esi - 0x1u;  // 006C59AB lea eax, [esi-0x01]
    if (ua != 0) {  // 006C59AE jz 0x006C59E6
        if (c.eax < c.ecx) {  // 006C59B2 jnb 0x006C59C6
            c.ecx = R32(c.esp + 0x34u);  // 006C59B4 mov ecx, [esp+0x34]
            c.eax = c.edi + c.ecx * 1;  // 006C59B8 lea eax, [edi+ecx*1]
            c.ecx = R32(c.eax);  // 006C59BB mov ecx, [eax]
            W32(c.esp + 0x1Cu, c.ecx);  // 006C59BD mov [esp+0x1C], ecx
            goto loc_006C5A86;  // 006C59C1 jmp 0x006C5A86
        }
        c.edx = c.esi + 0x3u;  // 006C59C6 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006C59C9 push edx
        Push(c, c.esi);  // 006C59CA push esi
        c.ecx = c.esp + 0x3Cu;  // 006C59CB lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x006C59D4);  // 006C59CF call 0x00015A90
        c.eax = R32(c.esp + 0x34u);  // 006C59D4 mov eax, [esp+0x34]
        c.ecx = R32(c.eax + c.edi * 1);  // 006C59D8 mov ecx, [eax+edi*1]
        c.eax = c.eax + c.edi;  // 006C59DB add eax, edi
        W32(c.esp + 0x1Cu, c.ecx);  // 006C59DD mov [esp+0x1C], ecx
        goto loc_006C5A86;  // 006C59E1 jmp 0x006C5A86
    }
    if (c.eax < c.ecx) {  // 006C59E8 jnb 0x006C59F3
        c.edx = R32(c.esp + 0x34u);  // 006C59EA mov edx, [esp+0x34]
        c.ecx = c.edi + c.edx * 1;  // 006C59EE lea ecx, [edi+edx*1]
        goto loc_006C5A07;  // 006C59F1 jmp 0x006C5A07
    }
    c.eax = c.esi + 0x3u;  // 006C59F3 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006C59F6 push eax
    Push(c, c.esi);  // 006C59F7 push esi
    c.ecx = c.esp + 0x3Cu;  // 006C59F8 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x006C5A01);  // 006C59FC call 0x00015A90
    c.ecx = R32(c.esp + 0x34u);  // 006C5A01 mov ecx, [esp+0x34]
    c.ecx = c.ecx + c.edi;  // 006C5A05 add ecx, edi
loc_006C5A07:
    c.edx = c.esp + 0x30u;  // 006C5A07 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006C5A0B push edx
    CallAt(c, 0x00119D00, 0x006C5A11);  // 006C5A0C call 0x00119D00
    Push(c, 0x83AB88u);  // 006C5A11 push 0x83AB88
    Push(c, c.eax);  // 006C5A16 push eax
    W8(c.esp + 0x80u, uint8_t(0x8u));  // 006C5A17 mov byte ptr [esp+0x80], 0x08
    CallAt(c, 0x0011D7C0, 0x006C5A24);  // 006C5A1F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006C5A24 add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 006C5A27 lea ecx, [esp+0x30]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006C5A2B mov bl, al
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 006C5A2D mov byte ptr [esp+0x78], 0x04
    CallAt(c, 0x0011D640, 0x006C5A37);  // 006C5A32 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006C5A86;  // 006C5A39 jz 0x006C5A86
    c.ecx = R32(c.esp + 0x3Cu);  // 006C5A3B mov ecx, [esp+0x3C]
    c.eax = c.esi - 0x1u;  // 006C5A3F lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 006C5A44 jnb 0x006C5A4F
        c.eax = R32(c.esp + 0x34u);  // 006C5A46 mov eax, [esp+0x34]
        c.ebx = c.edi + c.eax * 1;  // 006C5A4A lea ebx, [edi+eax*1]
        goto loc_006C5A64;  // 006C5A4D jmp 0x006C5A64
    }
    c.ecx = c.esi + 0x3u;  // 006C5A4F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006C5A52 push ecx
    Push(c, c.esi);  // 006C5A53 push esi
    c.ecx = c.esp + 0x3Cu;  // 006C5A54 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x006C5A5D);  // 006C5A58 call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 006C5A5D mov edx, [esp+0x34]
    c.ebx = c.edi + c.edx * 1;  // 006C5A61 lea ebx, [edi+edx*1]
loc_006C5A64:
    c.eax = R32(c.esp + 0x48u);  // 006C5A64 mov eax, [esp+0x48]
    c.ecx = c.eax + 0x4u;  // 006C5A68 lea ecx, [eax+0x04]
    c.ebp = c.eax;  // 006C5A6B mov ebp, eax
    Push(c, c.ecx);  // 006C5A6D push ecx
    c.eax = c.eax + 1u;  // 006C5A6E inc eax
    Push(c, c.eax);  // 006C5A6F push eax
    c.ecx = c.esp + 0x48u;  // 006C5A70 lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x006C5A79);  // 006C5A74 call 0x00015A90
    c.edx = R32(c.ebx);  // 006C5A79 mov edx, [ebx]
    c.eax = R32(c.esp + 0x40u);  // 006C5A7B mov eax, [esp+0x40]
    W32(c.eax + c.ebp * 4, c.edx);  // 006C5A7F mov [eax+ebp*4], edx
    c.ebp = R32(c.esp + 0x18u);  // 006C5A82 mov ebp, [esp+0x18]
loc_006C5A86:
    c.ecx = R32(c.esp + 0x3Cu);  // 006C5A86 mov ecx, [esp+0x3C]
    c.esi = c.esi + 1u;  // 006C5A8A inc esi
    c.eax = 0u;  // 006C5A8B xor eax, eax
    c.edi = c.edi + 0x4u;  // 006C5A8D add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006C5A90 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006C5A95 setl al
    if (c.eax != 0) goto loc_006C5950;  // 006C5A9A jnz 0x006C5950
    c.edi = R32(c.esp + 0x20u);  // 006C5AA0 mov edi, [esp+0x20]
    c.esi = R32(c.esp + 0x14u);  // 006C5AA4 mov esi, [esp+0x14]
loc_006C5AA8:
    c.ecx = R32(c.esp + 0x8Cu);  // 006C5AA8 mov ecx, [esp+0x8C]
    c.eax = c.edi - 0x1u;  // 006C5AAF lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 006C5AB4 jb 0x006C5AD1
        c.eax = c.edi + 0x3u;  // 006C5AB6 lea eax, [edi+0x03]
        Push(c, c.eax);  // 006C5AB9 push eax
        Push(c, c.edi);  // 006C5ABA push edi
        c.ecx = c.esp + 0x8Cu;  // 006C5ABB lea ecx, [esp+0x8C]
        CallAt(c, 0x00015A90, 0x006C5AC7);  // 006C5AC2 call 0x00015A90
        c.ecx = R32(c.esp + 0x84u);  // 006C5AC7 mov ecx, [esp+0x84]
        c.ebp = c.esi + c.ecx * 1;  // 006C5ACE lea ebp, [esi+ecx*1]
    }
    c.eax = R32(c.ebp);  // 006C5AD1 mov eax, [ebp]
    c.edx = c.esp + 0x40u;  // 006C5AD4 lea edx, [esp+0x40]
    Push(c, c.edx);  // 006C5AD8 push edx
    Push(c, c.eax);  // 006C5AD9 push eax
    CallAt(c, 0x0011DB20, 0x006C5ADF);  // 006C5ADA call 0x0011DB20
    c.esi = c.eax;  // 006C5ADF mov esi, eax
    c.ebx = 0u;  // 006C5AE1 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 006C5AE3 add esp, 0x04
    if (c.esi == c.ebx) {  // 006C5AE8 jnz 0x006C5AEF
        c.esi = 0x922E94u;  // 006C5AEA mov esi, 0x922E94
    }
    Push(c, 0x828396C6u);  // 006C5AEF push 0x828396C6
    c.ecx = c.esi;  // 006C5AF4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006C5AFB);  // 006C5AF6 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006C5AFD jnz 0x006C5B30
        W32(c.esp + 0x5Cu, c.ebx);  // 006C5AFF mov [esp+0x5C], ebx
        W32(c.esp + 0x60u, c.ebx);  // 006C5B03 mov [esp+0x60], ebx
        W32(c.esp + 0x64u, c.ebx);  // 006C5B07 mov [esp+0x64], ebx
        c.eax = c.esp + 0x5Cu;  // 006C5B0B lea eax, [esp+0x5C]
        Push(c, c.eax);  // 006C5B0F push eax
        Push(c, 0x828396C6u);  // 006C5B10 push 0x828396C6
        c.ecx = c.esi;  // 006C5B15 mov ecx, esi
        W8(c.esp + 0x84u, uint8_t(0x9u));  // 006C5B17 mov byte ptr [esp+0x84], 0x09
        CallAt(c, 0x0045CC80, 0x006C5B24);  // 006C5B1F call 0x0045CC80
        W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 006C5B24 mov byte ptr [esp+0x7C], 0x04
        c.esp = c.esp;  // 006C5B29 lea esp, [esp]
    }
    c.ecx = R32(c.eax);  // 006C5B30 mov ecx, [eax]
    CallAt(c, 0x0045C270, 0x006C5B37);  // 006C5B32 call 0x0045C270
    c.ecx = R32(c.esp + 0x8Cu);  // 006C5B37 mov ecx, [esp+0x8C]
    c.eax = c.edi - 0x1u;  // 006C5B3E lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 006C5B43 jb 0x006C5B64
        c.ecx = c.edi + 0x3u;  // 006C5B45 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 006C5B48 push ecx
        Push(c, c.edi);  // 006C5B49 push edi
        c.ecx = c.esp + 0x8Cu;  // 006C5B4A lea ecx, [esp+0x8C]
        CallAt(c, 0x00015A90, 0x006C5B56);  // 006C5B51 call 0x00015A90
        c.edx = R32(c.esp + 0x14u);  // 006C5B56 mov edx, [esp+0x14]
        c.eax = R32(c.esp + 0x84u);  // 006C5B5A mov eax, [esp+0x84]
        c.ebp = c.edx + c.eax * 1;  // 006C5B61 lea ebp, [edx+eax*1]
    }
    c.esi = R32(c.ebp);  // 006C5B64 mov esi, [ebp]
    Push(c, 0x10u);  // 006C5B67 push 0x10
    CallAt(c, R32(0x922928u), 0x006C5B6F);  // 006C5B69 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C5B6F add esp, 0x04
    if (c.eax != c.ebx) {  // 006C5B74 jz 0x006C5B8F
        c.ecx = R32(c.esp + 0x1Cu);  // 006C5B76 mov ecx, [esp+0x1C]
        W32(c.eax, 0x7F4A28u);  // 006C5B7A mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x6C5410u);  // 006C5B80 mov dword ptr [eax+0x04], 0x6C5410
        W32(c.eax + 0x8u, c.esi);  // 006C5B87 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 006C5B8A mov [eax+0x0C], ecx
        goto loc_006C5B91;  // 006C5B8D jmp 0x006C5B91
    }
    c.eax = 0u;  // 006C5B8F xor eax, eax
loc_006C5B91:
    Push(c, c.ebx);  // 006C5B91 push ebx
    Push(c, c.eax);  // 006C5B92 push eax
    Push(c, c.esi);  // 006C5B93 push esi
    Push(c, c.ebx);  // 006C5B94 push ebx
    Push(c, c.ebx);  // 006C5B95 push ebx
    Push(c, c.ebx);  // 006C5B96 push ebx
    CallAt(c, R32(0x92216Cu), 0x006C5B9D);  // 006C5B97 call [0x0092216C]
    c.esi = R32(c.esp + 0x2Cu);  // 006C5B9D mov esi, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 006C5BA1 add esp, 0x18
loc_006C5BA4:
    c.eax = R32(c.esp + 0x8Cu);  // 006C5BA4 mov eax, [esp+0x8C]
    c.ebx = c.edi - 0x1u;  // 006C5BAB lea ebx, [edi-0x01]
    if (c.ebx >= c.eax) {  // 006C5BB0 jb 0x006C5BCD
        c.edx = c.edi + 0x3u;  // 006C5BB2 lea edx, [edi+0x03]
        Push(c, c.edx);  // 006C5BB5 push edx
        Push(c, c.edi);  // 006C5BB6 push edi
        c.ecx = c.esp + 0x8Cu;  // 006C5BB7 lea ecx, [esp+0x8C]
        CallAt(c, 0x00015A90, 0x006C5BC3);  // 006C5BBE call 0x00015A90
        c.eax = R32(c.esp + 0x84u);  // 006C5BC3 mov eax, [esp+0x84]
        c.ebp = c.esi + c.eax * 1;  // 006C5BCA lea ebp, [esi+eax*1]
    }
    Push(c, c.ecx);  // 006C5BCD push ecx
    c.ecx = R32(c.ebp);  // 006C5BCE mov ecx, [ebp]
    c.eax = c.esp;  // 006C5BD1 mov eax, esp
    c.edx = c.esp + 0x17u;  // 006C5BD3 lea edx, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 006C5BD7 mov [esp+0x24], esp
    Push(c, c.edx);  // 006C5BDB push edx
    W32(c.eax, c.ecx);  // 006C5BDC mov [eax], ecx
    CallAt(c, 0x00192550, 0x006C5BE3);  // 006C5BDE call 0x00192550
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006C5BE3 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 006C5BE5 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 006C5BEA jz 0x006C5C28
        if (c.ebx >= R32(c.esp + 0x8Cu)) {  // 006C5BF3 jb 0x006C5C10
            c.eax = c.edi + 0x3u;  // 006C5BF5 lea eax, [edi+0x03]
            Push(c, c.eax);  // 006C5BF8 push eax
            Push(c, c.edi);  // 006C5BF9 push edi
            c.ecx = c.esp + 0x8Cu;  // 006C5BFA lea ecx, [esp+0x8C]
            CallAt(c, 0x00015A90, 0x006C5C06);  // 006C5C01 call 0x00015A90
            c.ecx = R32(c.esp + 0x84u);  // 006C5C06 mov ecx, [esp+0x84]
            c.ebp = c.esi + c.ecx * 1;  // 006C5C0D lea ebp, [esi+ecx*1]
        }
        c.edx = R32(c.ebp);  // 006C5C10 mov edx, [ebp]
        Push(c, c.ecx);  // 006C5C13 push ecx
        c.eax = c.esp;  // 006C5C14 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 006C5C16 mov [esp+0x24], esp
        W32(c.eax, c.edx);  // 006C5C1A mov [eax], edx
        CallAt(c, 0x00192510, 0x006C5C21);  // 006C5C1C call 0x00192510
        c.eax = R32(c.eax);  // 006C5C21 mov eax, [eax]
        c.esp = c.esp + 0x4u;  // 006C5C23 add esp, 0x04
        goto loc_006C5C3C;  // 006C5C26 jmp 0x006C5C3C
    }
    c.eax = R32(c.esp + 0xA0u);  // 006C5C28 mov eax, [esp+0xA0]
    if (c.eax != R32(0x922EC0u)) goto loc_006C5C43;  // 006C5C35 jnz 0x006C5C43
    c.eax = 0x1u;  // 006C5C37 mov eax, 0x01
loc_006C5C3C:
    W32(c.esp + 0xA0u, c.eax);  // 006C5C3C mov [esp+0xA0], eax
loc_006C5C43:
    c.ecx = 0u;  // 006C5C43 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x1u)) ? 1u : 0u);  // 006C5C48 setl cl
    c.eax = c.ecx;  // 006C5C4B mov eax, ecx
    if (c.eax != 0) {  // 006C5C4F jz 0x006C5C5C
        W32(c.esp + 0xA0u, 0x1u);  // 006C5C51 mov dword ptr [esp+0xA0], 0x01
    }
    if (c.ebx >= R32(c.esp + 0x8Cu)) {  // 006C5C63 jb 0x006C5C80
        c.edx = c.edi + 0x3u;  // 006C5C65 lea edx, [edi+0x03]
        Push(c, c.edx);  // 006C5C68 push edx
        Push(c, c.edi);  // 006C5C69 push edi
        c.ecx = c.esp + 0x8Cu;  // 006C5C6A lea ecx, [esp+0x8C]
        CallAt(c, 0x00015A90, 0x006C5C76);  // 006C5C71 call 0x00015A90
        c.eax = R32(c.esp + 0x84u);  // 006C5C76 mov eax, [esp+0x84]
        c.ebp = c.esi + c.eax * 1;  // 006C5C7D lea ebp, [esi+eax*1]
    }
    c.eax = R32(c.ebp);  // 006C5C80 mov eax, [ebp]
    Push(c, c.eax);  // 006C5C83 push eax
    CallAt(c, 0x0011DB20, 0x006C5C89);  // 006C5C84 call 0x0011DB20
    c.esi = c.eax;  // 006C5C89 mov esi, eax
    c.ebx = 0u;  // 006C5C8B xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 006C5C8D add esp, 0x04
    if (c.esi == c.ebx) {  // 006C5C92 jnz 0x006C5C99
        c.esi = 0x922E94u;  // 006C5C94 mov esi, 0x922E94
    }
    Push(c, 0x8D3BA799u);  // 006C5C99 push 0x8D3BA799
    c.ecx = c.esi;  // 006C5C9E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006C5CA5);  // 006C5CA0 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006C5CA7 jnz 0x006C5CBB
        c.eax = R32(0x922EC0u);  // 006C5CA9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006C5CAE push eax
        Push(c, 0x8D3BA799u);  // 006C5CAF push 0x8D3BA799
        c.ecx = c.esi;  // 006C5CB4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006C5CBB);  // 006C5CB6 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0xA0u);  // 006C5CBB mov ecx, [esp+0xA0]
    W32(c.eax, c.ecx);  // 006C5CC2 mov [eax], ecx
    if (R32(c.esp + 0x98u) != c.ebx) {  // 006C5CCB jz 0x006C5D5E
        c.ecx = R32(c.esp + 0x8Cu);  // 006C5CD1 mov ecx, [esp+0x8C]
        c.eax = c.edi - 0x1u;  // 006C5CD8 lea eax, [edi-0x01]
        if (c.eax >= c.ecx) {  // 006C5CDD jb 0x006C5CFE
            c.edx = c.edi + 0x3u;  // 006C5CDF lea edx, [edi+0x03]
            Push(c, c.edx);  // 006C5CE2 push edx
            Push(c, c.edi);  // 006C5CE3 push edi
            c.ecx = c.esp + 0x8Cu;  // 006C5CE4 lea ecx, [esp+0x8C]
            CallAt(c, 0x00015A90, 0x006C5CF0);  // 006C5CEB call 0x00015A90
            c.eax = R32(c.esp + 0x84u);  // 006C5CF0 mov eax, [esp+0x84]
            c.ecx = R32(c.esp + 0x14u);  // 006C5CF7 mov ecx, [esp+0x14]
            c.ebp = c.ecx + c.eax * 1;  // 006C5CFB lea ebp, [ecx+eax*1]
        }
        c.ebp = R32(c.ebp);  // 006C5CFE mov ebp, [ebp]
        c.edx = c.esp + 0x94u;  // 006C5D01 lea edx, [esp+0x94]
        Push(c, c.edx);  // 006C5D08 push edx
        Push(c, c.ebp);  // 006C5D09 push ebp
        CallAt(c, 0x0011DB20, 0x006C5D0F);  // 006C5D0A call 0x0011DB20
        c.esi = c.eax;  // 006C5D0F mov esi, eax
        c.esp = c.esp + 0x4u;  // 006C5D11 add esp, 0x04
        if (c.esi == c.ebx) {  // 006C5D16 jnz 0x006C5D1D
            c.esi = 0x922E94u;  // 006C5D18 mov esi, 0x922E94
        }
        Push(c, 0x6C6AD902u);  // 006C5D1D push 0x6C6AD902
        c.ecx = c.esi;  // 006C5D22 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x006C5D29);  // 006C5D24 call 0x0011DB70
        if (c.eax == c.ebx) {  // 006C5D2B jnz 0x006C5D57
            W32(c.esp + 0x68u, c.ebx);  // 006C5D2D mov [esp+0x68], ebx
            W32(c.esp + 0x6Cu, c.ebx);  // 006C5D31 mov [esp+0x6C], ebx
            W32(c.esp + 0x70u, c.ebx);  // 006C5D35 mov [esp+0x70], ebx
            c.eax = c.esp + 0x68u;  // 006C5D39 lea eax, [esp+0x68]
            Push(c, c.eax);  // 006C5D3D push eax
            Push(c, 0x6C6AD902u);  // 006C5D3E push 0x6C6AD902
            c.ecx = c.esi;  // 006C5D43 mov ecx, esi
            W8(c.esp + 0x84u, uint8_t(0xAu));  // 006C5D45 mov byte ptr [esp+0x84], 0x0A
            CallAt(c, 0x0045CC80, 0x006C5D52);  // 006C5D4D call 0x0045CC80
            W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 006C5D52 mov byte ptr [esp+0x7C], 0x04
        }
        c.ecx = R32(c.eax);  // 006C5D57 mov ecx, [eax]
        CallAt(c, 0x0045C270, 0x006C5D5E);  // 006C5D59 call 0x0045C270
    }
    c.esi = R32(c.esp + 0x14u);  // 006C5D5E mov esi, [esp+0x14]
    c.edx = R32(c.esp + 0x8Cu);  // 006C5D62 mov edx, [esp+0x8C]
    c.edi = c.edi + 1u;  // 006C5D69 inc edi
    c.esi = c.esi + 0x4u;  // 006C5D6A add esi, 0x04
    c.eax = 0u;  // 006C5D6D xor eax, eax
    c.ecx = c.edi - 0x1u;  // 006C5D6F lea ecx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 006C5D74 setl al
    W32(c.esp + 0x20u, c.edi);  // 006C5D77 mov [esp+0x20], edi
    W32(c.esp + 0x14u, c.esi);  // 006C5D7B mov [esp+0x14], esi
    if (c.eax != c.ebx) goto loc_006C5851;  // 006C5D81 jnz 0x006C5851
    c.ecx = R32(c.esp + 0x40u);  // 006C5D87 mov ecx, [esp+0x40]
    c.esi = 0u;  // 006C5D8B xor esi, esi
loc_006C5D8D:
    ua = c.ecx; ub = c.esi;
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 006C5D8F mov byte ptr [esp+0x78], 0x03
    if (ua != ub) {  // 006C5D94 jz 0x006C5D9F
        Push(c, c.ecx);  // 006C5D96 push ecx
        CallAt(c, 0x002F5E10, 0x006C5D9C);  // 006C5D97 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006C5D9C add esp, 0x04
    }
    c.eax = R32(c.esp + 0x34u);  // 006C5D9F mov eax, [esp+0x34]
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 006C5DA5 mov byte ptr [esp+0x78], 0x02
    if (ua != ub) {  // 006C5DAA jz 0x006C5DB5
        Push(c, c.eax);  // 006C5DAC push eax
        CallAt(c, 0x002F5E10, 0x006C5DB2);  // 006C5DAD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006C5DB2 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x84u);  // 006C5DB5 mov eax, [esp+0x84]
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 006C5DBE mov byte ptr [esp+0x78], 0x01
    if (ua != ub) {  // 006C5DC3 jz 0x006C5DCE
        Push(c, c.eax);  // 006C5DC5 push eax
        CallAt(c, 0x002F5E10, 0x006C5DCB);  // 006C5DC6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006C5DCB add esp, 0x04
    }
    c.ecx = c.esp + 0x90u;  // 006C5DCE lea ecx, [esp+0x90]
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 006C5DD5 mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x006C5DDF);  // 006C5DDA call 0x0011D640
    c.eax = R32(c.esp + 0x94u);  // 006C5DDF mov eax, [esp+0x94]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 006C5DE8 mov dword ptr [esp+0x78], 0xFFFFFFFF
    if (ua != ub) {  // 006C5DF0 jz 0x006C5DFB
        Push(c, c.eax);  // 006C5DF2 push eax
        CallAt(c, 0x002F5E10, 0x006C5DF8);  // 006C5DF3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006C5DF8 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x70u);  // 006C5DFB mov ecx, [esp+0x70]
    c.edi = Pop(c);  // 006C5DFF pop edi
    c.esi = Pop(c);  // 006C5E00 pop esi
    c.ebp = Pop(c);  // 006C5E01 pop ebp
    W32(c.fs_base, c.ecx);  // 006C5E02 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006C5E09 pop ebx
    c.esp = c.esp + 0x6Cu;  // 006C5E0A add esp, 0x6C
    return Ret(c);  // 006C5E0D ret
}

// BroLvl_omaha_beach_SpawnEngineers (006CA350): calls Scr_GetEntArray ("engineer"), DynArray_Resize, the script interface's GScr_ForceSpawn, ScrCall_SendGameMessageBoldCStr_GELA ("spawning engineers"), the script interface's GScr_SetRefEntByte_ee, DynArray_PushBack, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, DynArray_Resize ("engineer"), the script interface's ScrEnt_SetAnimname, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, DynArray_Resize, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, DynArray_Resize, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, ScrWait_NotifyName ("objective_complete_3"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free (notify hashes 0xFFFFFFFF, 0x42000000); sets to 1 the byte +0x5C of an object it holds (the level object for a notify); threads of BroScr_MagicBulletShield; in an SEH frame, its script strings released
void BroLvl_omaha_beach_SpawnEngineers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006CA350 push 0xFFFFFFFF
    Push(c, 0x35EEB2u);  // 006CA352 push 0x35EEB2
    c.eax = R32(c.fs_base);  // 006CA357 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006CA35D push eax
    W32(c.fs_base, c.esp);  // 006CA35E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 006CA365 sub esp, 0x34
    Push(c, c.ebx);  // 006CA368 push ebx
    Push(c, c.ebp);  // 006CA369 push ebp
    c.ebp = 0u;  // 006CA36A xor ebp, ebp
    Push(c, c.esi);  // 006CA36C push esi
    Push(c, c.edi);  // 006CA36D push edi
    W32(c.esp + 0x20u, c.ebp);  // 006CA36E mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 006CA372 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 006CA376 mov [esp+0x28], ebp
    Push(c, 0x819194u);  // 006CA37A push 0x819194
    c.ecx = c.esp + 0x14u;  // 006CA37F lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.ebp);  // 006CA383 mov [esp+0x50], ebp
    CallAt(c, 0x0011EB50, 0x006CA38C);  // 006CA387 call 0x0011EB50
    Push(c, c.ebp);  // 006CA38C push ebp
    c.ecx = c.esp + 0x24u;  // 006CA38D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006CA391 push ecx
    c.eax = 0xD786B4Cu;  // 006CA392 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006CA397 push eax
    c.edx = c.esp + 0x1Cu;  // 006CA398 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006CA39C push edx
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 006CA39D mov byte ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011F5D0, 0x006CA3A7);  // 006CA3A2 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006CA3A7 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006CA3AA lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 006CA3AE mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x006CA3B8);  // 006CA3B3 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 006CA3B8 mov ecx, [esp+0x28]
    c.eax = 0u;  // 006CA3BC xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006CA3C0 setnle al
    if (c.eax == c.ebp) goto loc_006CA5AB;  // 006CA3C5 jz 0x006CA5AB
    c.ebx = 0u;  // 006CA3CB xor ebx, ebx
    W32(c.esp + 0x10u, c.ebx);  // 006CA3CD mov [esp+0x10], ebx
    c.edi = 0x1u;  // 006CA3D1 mov edi, 0x01
loc_006CA3D6:
    c.eax = c.edi - 0x1u;  // 006CA3D6 lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 006CA3DB jnb 0x006CA3E5
        c.eax = R32(c.esp + 0x20u);  // 006CA3DD mov eax, [esp+0x20]
        c.eax = c.eax + c.ebx;  // 006CA3E1 add eax, ebx
        goto loc_006CA3FA;  // 006CA3E3 jmp 0x006CA3FA
    }
    c.ecx = c.edi + 0x3u;  // 006CA3E5 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 006CA3E8 push ecx
    Push(c, c.edi);  // 006CA3E9 push edi
    c.ecx = c.esp + 0x28u;  // 006CA3EA lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006CA3F3);  // 006CA3EE call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006CA3F3 mov edx, [esp+0x20]
    c.eax = c.ebx + c.edx * 1;  // 006CA3F7 lea eax, [ebx+edx*1]
loc_006CA3FA:
    c.eax = R32(c.eax);  // 006CA3FA mov eax, [eax]
    Push(c, c.ebp);  // 006CA3FC push ebp
    Push(c, c.eax);  // 006CA3FD push eax
    CallAt(c, R32(0x922520u), 0x006CA404);  // 006CA3FE call [0x00922520]
    c.esi = c.eax;  // 006CA404 mov esi, eax
    Push(c, c.esi);  // 006CA406 push esi
    W32(c.esp + 0x24u, c.esi);  // 006CA407 mov [esp+0x24], esi
    CallAt(c, R32(0x922214u), 0x006CA411);  // 006CA40B call [0x00922214]
    c.esp = c.esp + 0xCu;  // 006CA411 add esp, 0x0C
    if (c.eax == 0) goto loc_006CA58D;  // 006CA416 jz 0x006CA58D
    Push(c, 0x819458u);  // 006CA41C push 0x819458
    CallAt(c, 0x006025B0, 0x006CA426);  // 006CA421 call 0x006025B0
    Push(c, c.ebp);  // 006CA426 push ebp
    Push(c, c.esi);  // 006CA427 push esi
    CallAt(c, R32(0x92254Cu), 0x006CA42E);  // 006CA428 call [0x0092254C]
    c.ecx = R32(0x921F94u);  // 006CA42E mov ecx, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 006CA434 add esp, 0x0C
    c.eax = c.esp + 0x18u;  // 006CA437 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006CA43B push eax
    c.ecx = c.ecx + 0x884u;  // 006CA43C add ecx, 0x884
    CallAt(c, 0x00015B50, 0x006CA447);  // 006CA442 call 0x00015B50
    c.eax = R32(0x922EC0u);  // 006CA447 mov eax, [0x00922EC0]
    c.esi = R32(0x921F94u);  // 006CA44C mov esi, [0x00921F94]
    c.ecx = R32(c.esi + 0x88Cu);  // 006CA452 mov ecx, [esi+0x88C]
    LoadSS(c, 0, R32(0x922EACu));  // 006CA458 movss xmm0, dword ptr [0x00922EAC]
    c.esi = c.esi + 0x884u;  // 006CA460 add esi, 0x884
    c.ebp = c.eax;  // 006CA466 mov ebp, eax
    c.ebx = c.eax;  // 006CA468 mov ebx, eax
    W32(c.esp + 0x18u, c.eax);  // 006CA46A mov [esp+0x18], eax
    c.eax = c.edi - 0x1u;  // 006CA46E lea eax, [edi-0x01]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006CA473 movss [esp+0x1C], xmm0
    if (ua >= ub) {  // 006CA479 jb 0x006CA487
        c.ecx = c.edi + 0x3u;  // 006CA47B lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 006CA47E push ecx
        Push(c, c.edi);  // 006CA47F push edi
        c.ecx = c.esi;  // 006CA480 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CA487);  // 006CA482 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006CA487 mov esi, [esi]
    c.esi = c.esi + R32(c.esp + 0x10u);  // 006CA489 add esi, [esp+0x10]
    c.esi = R32(c.esi);  // 006CA48D mov esi, [esi]
    Push(c, 0x1Cu);  // 006CA48F push 0x1C
    CallAt(c, R32(0x922928u), 0x006CA497);  // 006CA491 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CA497 add esp, 0x04
    if (c.eax != 0) {  // 006CA49C jz 0x006CA4C4
        c.edx = R32(c.esp + 0x18u);  // 006CA49E mov edx, [esp+0x18]
        c.ecx = R32(c.esp + 0x1Cu);  // 006CA4A2 mov ecx, [esp+0x1C]
        W32(c.eax, 0x7F49F8u);  // 006CA4A6 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 006CA4AC mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 006CA4B3 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 006CA4B6 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.ecx);  // 006CA4B9 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.ebx);  // 006CA4BC mov [eax+0x14], ebx
        W32(c.eax + 0x18u, c.ebp);  // 006CA4BF mov [eax+0x18], ebp
        goto loc_006CA4C6;  // 006CA4C2 jmp 0x006CA4C6
    }
    c.eax = 0u;  // 006CA4C4 xor eax, eax
loc_006CA4C6:
    Push(c, 0x0u);  // 006CA4C6 push 0x00
    Push(c, c.eax);  // 006CA4C8 push eax
    Push(c, c.esi);  // 006CA4C9 push esi
    Push(c, 0x0u);  // 006CA4CA push 0x00
    Push(c, 0x0u);  // 006CA4CC push 0x00
    Push(c, 0x0u);  // 006CA4CE push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CA4D6);  // 006CA4D0 call [0x0092216C]
    c.esi = R32(0x921F94u);  // 006CA4D6 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x88Cu);  // 006CA4DC mov eax, [esi+0x88C]
    c.esi = c.esi + 0x884u;  // 006CA4E2 add esi, 0x884
    c.ebx = c.edi - 0x1u;  // 006CA4E8 lea ebx, [edi-0x01]
    c.esp = c.esp + 0x18u;  // 006CA4EB add esp, 0x18
    if (c.ebx < c.eax) {  // 006CA4F0 jnb 0x006CA4FC
        c.eax = R32(c.esi);  // 006CA4F2 mov eax, [esi]
        c.ebp = R32(c.esp + 0x10u);  // 006CA4F4 mov ebp, [esp+0x10]
        c.eax = c.eax + c.ebp;  // 006CA4F8 add eax, ebp
        goto loc_006CA512;  // 006CA4FA jmp 0x006CA512
    }
    c.edx = c.edi + 0x3u;  // 006CA4FC lea edx, [edi+0x03]
    Push(c, c.edx);  // 006CA4FF push edx
    Push(c, c.edi);  // 006CA500 push edi
    c.ecx = c.esi;  // 006CA501 mov ecx, esi
    CallAt(c, 0x00015A90, 0x006CA508);  // 006CA503 call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 006CA508 mov ecx, [esp+0x10]
    c.eax = R32(c.esi);  // 006CA50C mov eax, [esi]
    c.eax = c.eax + c.ecx;  // 006CA50E add eax, ecx
    c.ebp = c.ecx;  // 006CA510 mov ebp, ecx
loc_006CA512:
    c.eax = R32(c.eax);  // 006CA512 mov eax, [eax]
    Push(c, 0x42000000u);  // 006CA514 push 0x42000000
    Push(c, c.eax);  // 006CA519 push eax
    CallAt(c, R32(0x922DF4u), 0x006CA520);  // 006CA51A call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 006CA520 add esp, 0x08
    Push(c, 0x819194u);  // 006CA523 push 0x819194
    c.ecx = c.esp + 0x18u;  // 006CA528 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CA531);  // 006CA52C call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006CA531 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x88Cu);  // 006CA537 mov eax, [esi+0x88C]
    c.esi = c.esi + 0x884u;  // 006CA53D add esi, 0x884
    ua = c.ebx; ub = c.eax;
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006CA545 mov byte ptr [esp+0x4C], 0x02
    if (ua >= ub) {  // 006CA54A jb 0x006CA558
        c.ecx = c.edi + 0x3u;  // 006CA54C lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 006CA54F push ecx
        Push(c, c.edi);  // 006CA550 push edi
        c.ecx = c.esi;  // 006CA551 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CA558);  // 006CA553 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006CA558 mov esi, [esi]
    Push(c, c.ecx);  // 006CA55A push ecx
    c.edx = c.esp + 0x18u;  // 006CA55B lea edx, [esp+0x18]
    c.ecx = c.esp;  // 006CA55F mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006CA561 mov [esp+0x1C], esp
    Push(c, c.edx);  // 006CA565 push edx
    c.esi = c.esi + c.ebp;  // 006CA566 add esi, ebp
    CallAt(c, 0x0011D5E0, 0x006CA56D);  // 006CA568 call 0x0011D5E0
    c.eax = R32(c.esi);  // 006CA56D mov eax, [esi]
    Push(c, c.eax);  // 006CA56F push eax
    CallAt(c, R32(0x922C44u), 0x006CA576);  // 006CA570 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006CA576 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006CA579 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 006CA57D mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x006CA587);  // 006CA582 call 0x0011D640
    c.ebx = R32(c.esp + 0x10u);  // 006CA587 mov ebx, [esp+0x10]
    c.ebp = 0u;  // 006CA58B xor ebp, ebp
loc_006CA58D:
    c.ecx = R32(c.esp + 0x28u);  // 006CA58D mov ecx, [esp+0x28]
    c.edi = c.edi + 1u;  // 006CA591 inc edi
    c.ebx = c.ebx + 0x4u;  // 006CA592 add ebx, 0x04
    c.eax = 0u;  // 006CA595 xor eax, eax
    c.edx = c.edi - 0x1u;  // 006CA597 lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006CA59C setl al
    W32(c.esp + 0x10u, c.ebx);  // 006CA59F mov [esp+0x10], ebx
    if (c.eax != c.ebp) goto loc_006CA3D6;  // 006CA5A5 jnz 0x006CA3D6
loc_006CA5AB:
    c.eax = R32(0x921F94u);  // 006CA5AB mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006CA5B2 jz 0x006CA5B9
        c.eax = c.eax + 0x4u;  // 006CA5B4 add eax, 0x04
        goto loc_006CA5BB;  // 006CA5B7 jmp 0x006CA5BB
    }
    c.eax = 0u;  // 006CA5B9 xor eax, eax
loc_006CA5BB:
    c.esi = R32(c.eax);  // 006CA5BB mov esi, [eax]
    Push(c, 0xCu);  // 006CA5BD push 0x0C
    CallAt(c, R32(0x922928u), 0x006CA5C5);  // 006CA5BF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CA5C5 add esp, 0x04
    if (c.eax != c.ebp) {  // 006CA5CA jz 0x006CA5DE
        W32(c.eax, 0x7F5BA0u);  // 006CA5CC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6C68A0u);  // 006CA5D2 mov dword ptr [eax+0x04], 0x6C68A0
        W32(c.eax + 0x8u, c.esi);  // 006CA5D9 mov [eax+0x08], esi
        goto loc_006CA5E0;  // 006CA5DC jmp 0x006CA5E0
    }
    c.eax = 0u;  // 006CA5DE xor eax, eax
loc_006CA5E0:
    Push(c, c.ebp);  // 006CA5E0 push ebp
    Push(c, c.eax);  // 006CA5E1 push eax
    Push(c, c.esi);  // 006CA5E2 push esi
    Push(c, c.ebp);  // 006CA5E3 push ebp
    Push(c, c.ebp);  // 006CA5E4 push ebp
    Push(c, c.ebp);  // 006CA5E5 push ebp
    CallAt(c, R32(0x92216Cu), 0x006CA5EC);  // 006CA5E6 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CA5EC mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CA5F1 add esp, 0x18
    if (c.eax != c.ebp) {  // 006CA5F6 jz 0x006CA5FD
        c.eax = c.eax + 0x4u;  // 006CA5F8 add eax, 0x04
        goto loc_006CA5FF;  // 006CA5FB jmp 0x006CA5FF
    }
    c.eax = 0u;  // 006CA5FD xor eax, eax
loc_006CA5FF:
    c.esi = R32(c.eax);  // 006CA5FF mov esi, [eax]
    Push(c, 0xCu);  // 006CA601 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CA609);  // 006CA603 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CA609 add esp, 0x04
    if (c.eax != c.ebp) {  // 006CA60E jz 0x006CA622
        W32(c.eax, 0x7F5BA0u);  // 006CA610 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6C6BB0u);  // 006CA616 mov dword ptr [eax+0x04], 0x6C6BB0
        W32(c.eax + 0x8u, c.esi);  // 006CA61D mov [eax+0x08], esi
        goto loc_006CA624;  // 006CA620 jmp 0x006CA624
    }
    c.eax = 0u;  // 006CA622 xor eax, eax
loc_006CA624:
    Push(c, c.ebp);  // 006CA624 push ebp
    Push(c, c.eax);  // 006CA625 push eax
    Push(c, c.esi);  // 006CA626 push esi
    Push(c, c.ebp);  // 006CA627 push ebp
    Push(c, c.ebp);  // 006CA628 push ebp
    Push(c, c.ebp);  // 006CA629 push ebp
    CallAt(c, R32(0x92216Cu), 0x006CA630);  // 006CA62A call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CA630 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CA635 add esp, 0x18
    if (c.eax != c.ebp) {  // 006CA63A jz 0x006CA641
        c.eax = c.eax + 0x4u;  // 006CA63C add eax, 0x04
        goto loc_006CA643;  // 006CA63F jmp 0x006CA643
    }
    c.eax = 0u;  // 006CA641 xor eax, eax
loc_006CA643:
    c.esi = R32(c.eax);  // 006CA643 mov esi, [eax]
    Push(c, 0xCu);  // 006CA645 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CA64D);  // 006CA647 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CA64D add esp, 0x04
    if (c.eax != c.ebp) {  // 006CA652 jz 0x006CA666
        W32(c.eax, 0x7F5BA0u);  // 006CA654 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6C74B0u);  // 006CA65A mov dword ptr [eax+0x04], 0x6C74B0
        W32(c.eax + 0x8u, c.esi);  // 006CA661 mov [eax+0x08], esi
        goto loc_006CA668;  // 006CA664 jmp 0x006CA668
    }
    c.eax = 0u;  // 006CA666 xor eax, eax
loc_006CA668:
    Push(c, c.ebp);  // 006CA668 push ebp
    Push(c, c.eax);  // 006CA669 push eax
    Push(c, c.esi);  // 006CA66A push esi
    Push(c, c.ebp);  // 006CA66B push ebp
    Push(c, c.ebp);  // 006CA66C push ebp
    Push(c, c.ebp);  // 006CA66D push ebp
    CallAt(c, R32(0x92216Cu), 0x006CA674);  // 006CA66E call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CA674 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CA679 add esp, 0x18
    if (c.eax != c.ebp) {  // 006CA67E jz 0x006CA685
        c.ecx = c.eax + 0x4u;  // 006CA680 lea ecx, [eax+0x04]
        goto loc_006CA687;  // 006CA683 jmp 0x006CA687
    }
    c.ecx = 0u;  // 006CA685 xor ecx, ecx
loc_006CA687:
    c.eax = 0xC4D4F092u;  // 006CA687 mov eax, 0xC4D4F092
    Push(c, c.eax);  // 006CA68C push eax
    Push(c, c.ecx);  // 006CA68D push ecx
    c.ecx = R32(c.ecx);  // 006CA68E mov ecx, [ecx]
    c.eax = c.esp;  // 006CA690 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006CA692 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 006CA696 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006CA69D);  // 006CA698 call 0x0011E570
    c.esi = R32(0x921F94u);  // 006CA69D mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x88Cu);  // 006CA6A3 mov eax, [esi+0x88C]
    c.esi = c.esi + 0x884u;  // 006CA6A9 add esi, 0x884
    c.esp = c.esp + 0x8u;  // 006CA6AF add esp, 0x08
    ua = c.eax; ub = c.ebp;
    c.edi = 0x1u;  // 006CA6B4 mov edi, 0x01
    if (ua <= ub) {  // 006CA6B9 jnbe 0x006CA6C5
        Push(c, 0x4u);  // 006CA6BB push 0x04
        Push(c, c.edi);  // 006CA6BD push edi
        c.ecx = c.esi;  // 006CA6BE mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CA6C5);  // 006CA6C0 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006CA6C5 mov esi, [esi]
    c.edx = c.esp + 0x1Cu;  // 006CA6C7 lea edx, [esp+0x1C]
    Push(c, 0x7F64F4u);  // 006CA6CB push 0x7F64F4
    Push(c, c.edx);  // 006CA6D0 push edx
    CallAt(c, 0x0011D890, 0x006CA6D6);  // 006CA6D1 call 0x0011D890
    c.eax = R32(c.eax);  // 006CA6D6 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006CA6D8 mov ecx, [esi]
    Push(c, c.eax);  // 006CA6DA push eax
    Push(c, c.ecx);  // 006CA6DB push ecx
    CallAt(c, R32(0x9221A4u), 0x006CA6E2);  // 006CA6DC call [0x009221A4]
    c.esi = R32(0x921F94u);  // 006CA6E2 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x88Cu);  // 006CA6E8 mov eax, [esi+0x88C]
    c.esi = c.esi + 0x884u;  // 006CA6EE add esi, 0x884
    c.esp = c.esp + 0x10u;  // 006CA6F4 add esp, 0x10
    if (c.eax <= c.edi) {  // 006CA6F9 jnbe 0x006CA706
        Push(c, 0x5u);  // 006CA6FB push 0x05
        Push(c, 0x2u);  // 006CA6FD push 0x02
        c.ecx = c.esi;  // 006CA6FF mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CA706);  // 006CA701 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006CA706 mov esi, [esi]
    c.eax = c.esp + 0x1Cu;  // 006CA708 lea eax, [esp+0x1C]
    Push(c, 0x7F64F4u);  // 006CA70C push 0x7F64F4
    Push(c, c.eax);  // 006CA711 push eax
    c.esi = c.esi + 0x4u;  // 006CA712 add esi, 0x04
    CallAt(c, 0x0011D890, 0x006CA71A);  // 006CA715 call 0x0011D890
    c.eax = R32(c.eax);  // 006CA71A mov eax, [eax]
    c.esi = R32(c.esi);  // 006CA71C mov esi, [esi]
    Push(c, c.eax);  // 006CA71E push eax
    Push(c, c.esi);  // 006CA71F push esi
    CallAt(c, R32(0x9221A4u), 0x006CA726);  // 006CA720 call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006CA726 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006CA72B add esp, 0x10
    if (c.eax != c.ebp) {  // 006CA730 jz 0x006CA737
        c.ecx = c.eax + 0x4u;  // 006CA732 lea ecx, [eax+0x04]
        goto loc_006CA739;  // 006CA735 jmp 0x006CA739
    }
    c.ecx = 0u;  // 006CA737 xor ecx, ecx
loc_006CA739:
    Push(c, 0x815CFCu);  // 006CA739 push 0x815CFC
    Push(c, c.ecx);  // 006CA73E push ecx
    c.ecx = R32(c.ecx);  // 006CA73F mov ecx, [ecx]
    c.eax = c.esp;  // 006CA741 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006CA743 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 006CA747 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006CA74E);  // 006CA749 call 0x0011E750
    c.esi = R32(0x921F94u);  // 006CA74E mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x88Cu);  // 006CA754 mov eax, [esi+0x88C]
    c.esi = c.esi + 0x884u;  // 006CA75A add esi, 0x884
    c.esp = c.esp + 0x8u;  // 006CA760 add esp, 0x08
    if (c.eax <= c.ebp) {  // 006CA765 jnbe 0x006CA771
        Push(c, 0x4u);  // 006CA767 push 0x04
        Push(c, c.edi);  // 006CA769 push edi
        c.ecx = c.esi;  // 006CA76A mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CA771);  // 006CA76C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006CA771 mov esi, [esi]
    c.esi = R32(c.esi);  // 006CA773 mov esi, [esi]
    Push(c, c.esi);  // 006CA775 push esi
    CallAt(c, R32(0x922210u), 0x006CA77C);  // 006CA776 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006CA77C add esp, 0x04
    if (c.eax != 0) {  // 006CA781 jz 0x006CA83D
        c.esi = R32(0x921F94u);  // 006CA787 mov esi, [0x00921F94]
        c.eax = R32(c.esi + 0x88Cu);  // 006CA78D mov eax, [esi+0x88C]
        c.esi = c.esi + 0x884u;  // 006CA793 add esi, 0x884
        if (c.eax <= c.ebp) {  // 006CA79B jnbe 0x006CA7A7
            Push(c, 0x4u);  // 006CA79D push 0x04
            Push(c, c.edi);  // 006CA79F push edi
            c.ecx = c.esi;  // 006CA7A0 mov ecx, esi
            CallAt(c, 0x00015A90, 0x006CA7A7);  // 006CA7A2 call 0x00015A90
        }
        c.esi = R32(c.esi);  // 006CA7A7 mov esi, [esi]
        c.edx = R32(c.esi);  // 006CA7A9 mov edx, [esi]
        Push(c, c.edx);  // 006CA7AB push edx
        c.eax = c.esp + 0x3Cu;  // 006CA7AC lea eax, [esp+0x3C]
        Push(c, c.eax);  // 006CA7B0 push eax
        CallAt(c, R32(0x922B20u), 0x006CA7B7);  // 006CA7B1 call [0x00922B20]
        c.ecx = R32(c.eax);  // 006CA7B7 mov ecx, [eax]
        c.esi = R32(0x921F94u);  // 006CA7B9 mov esi, [0x00921F94]
        W32(c.esp + 0x34u, c.ecx);  // 006CA7BF mov [esp+0x34], ecx
        c.edx = R32(c.eax + 0x4u);  // 006CA7C3 mov edx, [eax+0x04]
        W32(c.esp + 0x38u, c.edx);  // 006CA7C6 mov [esp+0x38], edx
        c.eax = R32(c.eax + 0x8u);  // 006CA7CA mov eax, [eax+0x08]
        c.esi = c.esi + 0x884u;  // 006CA7CD add esi, 0x884
        W32(c.esp + 0x3Cu, c.eax);  // 006CA7D3 mov [esp+0x3C], eax
        c.eax = R32(c.esi + 0x8u);  // 006CA7D7 mov eax, [esi+0x08]
        c.esp = c.esp + 0x8u;  // 006CA7DA add esp, 0x08
        if (c.eax <= c.ebp) {  // 006CA7DF jnbe 0x006CA7EB
            Push(c, 0x4u);  // 006CA7E1 push 0x04
            Push(c, c.edi);  // 006CA7E3 push edi
            c.ecx = c.esi;  // 006CA7E4 mov ecx, esi
            CallAt(c, 0x00015A90, 0x006CA7EB);  // 006CA7E6 call 0x00015A90
        }
        c.esi = R32(c.esi);  // 006CA7EB mov esi, [esi]
        c.ecx = R32(c.esi);  // 006CA7ED mov ecx, [esi]
        Push(c, c.ecx);  // 006CA7EF push ecx
        CallAt(c, R32(0x922B90u), 0x006CA7F6);  // 006CA7F0 call [0x00922B90]
        c.esi = R32(0x921F94u);  // 006CA7F6 mov esi, [0x00921F94]
        c.eax = c.eax + 0xAu;  // 006CA7FC add eax, 0x0A
        c.esi = c.esi + 0x884u;  // 006CA7FF add esi, 0x884
        W32(c.esp + 0x20u, c.eax);  // 006CA805 mov [esp+0x20], eax
        c.eax = R32(c.esi + 0x8u);  // 006CA809 mov eax, [esi+0x08]
        c.esp = c.esp + 0x4u;  // 006CA80C add esp, 0x04
        if (c.eax <= c.ebp) {  // 006CA811 jnbe 0x006CA81D
            Push(c, 0x4u);  // 006CA813 push 0x04
            Push(c, c.edi);  // 006CA815 push edi
            c.ecx = c.esi;  // 006CA816 mov ecx, esi
            CallAt(c, 0x00015A90, 0x006CA81D);  // 006CA818 call 0x00015A90
        }
        { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006CA81D fild [esp+0x1C]
        c.esi = R32(c.esi);  // 006CA821 mov esi, [esi]
        c.esi = R32(c.esi);  // 006CA823 mov esi, [esi]
        c.edx = c.esp + 0x2Cu;  // 006CA825 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006CA829 push edx
        FstpF(c, c.esp + 0x20u);  // 006CA82A fstp [esp+0x20]
        c.eax = R32(c.esp + 0x20u);  // 006CA82E mov eax, [esp+0x20]
        Push(c, c.eax);  // 006CA832 push eax
        Push(c, c.esi);  // 006CA833 push esi
        CallAt(c, R32(0x922558u), 0x006CA83A);  // 006CA834 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 006CA83A add esp, 0x0C
    }
    c.esi = R32(0x921F94u);  // 006CA83D mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x88Cu);  // 006CA843 mov eax, [esi+0x88C]
    c.esi = c.esi + 0x884u;  // 006CA849 add esi, 0x884
    if (c.eax <= c.edi) {  // 006CA851 jnbe 0x006CA85E
        Push(c, 0x5u);  // 006CA853 push 0x05
        Push(c, 0x2u);  // 006CA855 push 0x02
        c.ecx = c.esi;  // 006CA857 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CA85E);  // 006CA859 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006CA85E mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 006CA860 add eax, 0x04
    c.eax = R32(c.eax);  // 006CA863 mov eax, [eax]
    Push(c, c.eax);  // 006CA865 push eax
    CallAt(c, R32(0x922210u), 0x006CA86C);  // 006CA866 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006CA86C add esp, 0x04
    if (c.eax != 0) {  // 006CA871 jz 0x006CA93B
        c.esi = R32(0x921F94u);  // 006CA877 mov esi, [0x00921F94]
        c.eax = R32(c.esi + 0x88Cu);  // 006CA87D mov eax, [esi+0x88C]
        c.esi = c.esi + 0x884u;  // 006CA883 add esi, 0x884
        if (c.eax <= c.edi) {  // 006CA88B jnbe 0x006CA898
            Push(c, 0x5u);  // 006CA88D push 0x05
            Push(c, 0x2u);  // 006CA88F push 0x02
            c.ecx = c.esi;  // 006CA891 mov ecx, esi
            CallAt(c, 0x00015A90, 0x006CA898);  // 006CA893 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 006CA898 mov eax, [esi]
        c.ecx = R32(c.eax + 0x4u);  // 006CA89A mov ecx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 006CA89D add eax, 0x04
        Push(c, c.ecx);  // 006CA8A0 push ecx
        c.edx = c.esp + 0x3Cu;  // 006CA8A1 lea edx, [esp+0x3C]
        Push(c, c.edx);  // 006CA8A5 push edx
        CallAt(c, R32(0x922B20u), 0x006CA8AC);  // 006CA8A6 call [0x00922B20]
        c.ecx = R32(c.eax);  // 006CA8AC mov ecx, [eax]
        c.esi = R32(0x921F94u);  // 006CA8AE mov esi, [0x00921F94]
        W32(c.esp + 0x34u, c.ecx);  // 006CA8B4 mov [esp+0x34], ecx
        c.edx = R32(c.eax + 0x4u);  // 006CA8B8 mov edx, [eax+0x04]
        W32(c.esp + 0x38u, c.edx);  // 006CA8BB mov [esp+0x38], edx
        c.eax = R32(c.eax + 0x8u);  // 006CA8BF mov eax, [eax+0x08]
        c.esi = c.esi + 0x884u;  // 006CA8C2 add esi, 0x884
        W32(c.esp + 0x3Cu, c.eax);  // 006CA8C8 mov [esp+0x3C], eax
        c.eax = R32(c.esi + 0x8u);  // 006CA8CC mov eax, [esi+0x08]
        c.esp = c.esp + 0x8u;  // 006CA8CF add esp, 0x08
        if (c.eax <= c.edi) {  // 006CA8D4 jnbe 0x006CA8E1
            Push(c, 0x5u);  // 006CA8D6 push 0x05
            Push(c, 0x2u);  // 006CA8D8 push 0x02
            c.ecx = c.esi;  // 006CA8DA mov ecx, esi
            CallAt(c, 0x00015A90, 0x006CA8E1);  // 006CA8DC call 0x00015A90
        }
        c.eax = R32(c.esi);  // 006CA8E1 mov eax, [esi]
        c.ecx = R32(c.eax + 0x4u);  // 006CA8E3 mov ecx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 006CA8E6 add eax, 0x04
        Push(c, c.ecx);  // 006CA8E9 push ecx
        CallAt(c, R32(0x922B90u), 0x006CA8F0);  // 006CA8EA call [0x00922B90]
        c.esi = R32(0x921F94u);  // 006CA8F0 mov esi, [0x00921F94]
        c.eax = c.eax + 0xAu;  // 006CA8F6 add eax, 0x0A
        c.esi = c.esi + 0x884u;  // 006CA8F9 add esi, 0x884
        W32(c.esp + 0x20u, c.eax);  // 006CA8FF mov [esp+0x20], eax
        c.eax = R32(c.esi + 0x8u);  // 006CA903 mov eax, [esi+0x08]
        c.esp = c.esp + 0x4u;  // 006CA906 add esp, 0x04
        if (c.eax <= c.edi) {  // 006CA90B jnbe 0x006CA918
            Push(c, 0x5u);  // 006CA90D push 0x05
            Push(c, 0x2u);  // 006CA90F push 0x02
            c.ecx = c.esi;  // 006CA911 mov ecx, esi
            CallAt(c, 0x00015A90, 0x006CA918);  // 006CA913 call 0x00015A90
        }
        { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006CA918 fild [esp+0x1C]
        c.eax = R32(c.esi);  // 006CA91C mov eax, [esi]
        c.edx = c.esp + 0x2Cu;  // 006CA91E lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006CA922 push edx
        FstpF(c, c.esp + 0x20u);  // 006CA923 fstp [esp+0x20]
        c.ecx = R32(c.esp + 0x20u);  // 006CA927 mov ecx, [esp+0x20]
        c.eax = c.eax + 0x4u;  // 006CA92B add eax, 0x04
        c.eax = R32(c.eax);  // 006CA92E mov eax, [eax]
        Push(c, c.ecx);  // 006CA930 push ecx
        Push(c, c.eax);  // 006CA931 push eax
        CallAt(c, R32(0x922558u), 0x006CA938);  // 006CA932 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 006CA938 add esp, 0x0C
    }
    c.eax = R32(c.esp + 0x20u);  // 006CA93B mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 006CA941 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 006CA949 jz 0x006CA954
        Push(c, c.eax);  // 006CA94B push eax
        CallAt(c, 0x002F5E10, 0x006CA951);  // 006CA94C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006CA951 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 006CA954 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 006CA958 pop edi
    c.esi = Pop(c);  // 006CA959 pop esi
    c.ebp = Pop(c);  // 006CA95A pop ebp
    W32(c.fs_base, c.ecx);  // 006CA95B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006CA962 pop ebx
    c.esp = c.esp + 0x40u;  // 006CA963 add esp, 0x40
    return Ret(c);  // 006CA966 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00694410) { decomp::BroLvl_omaheach_ObjectiveAddLocalizedWithPosition_ObjectiveCurrent_active(ctx); }
DECOMP_FUNC(006AAF00) { decomp::BroLvl_omaha_beach_Bunker1Explosion(ctx); }
DECOMP_FUNC(006AEAC0) { decomp::BroLvl_omaha_beach_MidTrench(ctx); }
DECOMP_FUNC(006B0EA0) { decomp::BroLvl_omaheach_GetOrigin_Wait_wounded_drone(ctx); }
DECOMP_FUNC(006B0EDD) { decomp::BroLvl_omaheach_Wait_GetOrigin_wounded_drone(ctx); }
DECOMP_FUNC(006B90F0) { decomp::BroLvl_omaha_beach_Building1Squad(ctx); }
DECOMP_FUNC(006BAA38) { decomp::BroLvl_omaheach_DynArray_Resize_Ent_SetFlag20000000_lci(ctx); }
DECOMP_FUNC(006BD8B0) { decomp::BroLvl_omaheach_EndOnString_ScrWait_NotifyName_hit_mines(ctx); }
DECOMP_FUNC(006C0AA0) { decomp::BroLvl_omaha_beach_GunCrewEjecterLoaderPasser(ctx); }
DECOMP_FUNC(006C5760) { decomp::BroLvl_omaheach_ScrIface_Alloc_CreateThread_trigger_multiple(ctx); }
DECOMP_FUNC(006CA350) { decomp::BroLvl_omaha_beach_SpawnEngineers(ctx); }
