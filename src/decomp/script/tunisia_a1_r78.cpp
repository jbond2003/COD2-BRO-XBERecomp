// script / TUNISIA mission section, agent 1 round 78: tunisia level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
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

// BroLvl_tunisia__Event7DestroyKubel_WaitLoop_4B659A (004B659A): a piece of Bro_tunisia3__Event7DestroyKubel (+0x18A); the texts TUN_E07L05_TA2_PanzersHer, TUN_E08L02_TA2_WereClearN, TUN_E08L03_TA1_YouDontHav, TUN_E08L04_TA1_BlackSixTh, TUN_E08L05_CPR_BlueTwoThi; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x92220C; a loop
void BroLvl_tunisia__Event7DestroyKubel_WaitLoop_4B659A(X86Context& c) {
    c.ebx = c.ebx;  // 004B659A lea ebx, [ebx]
loc_004B65A0:
    Push(c, 0x3E99999Au);  // 004B65A0 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x004B65AA);  // 004B65A5 call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004B65AA mov eax, [0x00921D6C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x888u)));  // 004B65AF mov cl, byte ptr [eax+0x888]
    c.esp = c.esp + 0x4u;  // 004B65B5 add esp, 0x04
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004B65A0;  // 004B65BA jz 0x004B65A0
    Push(c, 0x7FD3ECu);  // 004B65BC push 0x7FD3EC
    c.ecx = c.esp + 0xCu;  // 004B65C1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004B65CA);  // 004B65C5 call 0x0011EB50
    c.edx = R32(0x921D88u);  // 004B65CA mov edx, [0x00921D88]
    Push(c, 0x0u);  // 004B65D0 push 0x00
    Push(c, 0xE5CE9D2Bu);  // 004B65D2 push 0xE5CE9D2B
    c.ecx = c.esp + 0x10u;  // 004B65D7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004B65DB push ecx
    Push(c, c.edx);  // 004B65DC push edx
    W32(c.esp + 0x28u, 0x0u);  // 004B65DD mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x92220Cu), 0x004B65EB);  // 004B65E5 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004B65EB or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 004B65EE add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004B65F1 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 004B65F5 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004B65FE);  // 004B65F9 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004B65FE mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004B6605 jz 0x004B660C
        c.ecx = c.eax + 0x4u;  // 004B6607 lea ecx, [eax+0x04]
        goto loc_004B660E;  // 004B660A jmp 0x004B660E
    }
    c.ecx = 0u;  // 004B660C xor ecx, ecx
loc_004B660E:
    c.eax = 0xD3923CC4u;  // 004B660E mov eax, 0xD3923CC4
    Push(c, c.eax);  // 004B6613 push eax
    Push(c, c.ecx);  // 004B6614 push ecx
    c.ecx = R32(c.ecx);  // 004B6615 mov ecx, [ecx]
    c.eax = c.esp;  // 004B6617 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004B6619 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004B661D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004B6624);  // 004B661F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004B6624 add esp, 0x08
    Push(c, 0x7FD3D0u);  // 004B6627 push 0x7FD3D0
    c.ecx = c.esp + 0xCu;  // 004B662C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004B6635);  // 004B6630 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004B6635 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004B663A push 0x00
    Push(c, 0x781B8187u);  // 004B663C push 0x781B8187
    c.edx = c.esp + 0x10u;  // 004B6641 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004B6645 push edx
    Push(c, c.eax);  // 004B6646 push eax
    W32(c.esp + 0x28u, c.ebx);  // 004B6647 mov [esp+0x28], ebx
    CallAt(c, R32(0x92220Cu), 0x004B6651);  // 004B664B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004B6651 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004B6654 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 004B6658 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004B6661);  // 004B665C call 0x0011D640
    c.eax = 0x781B8187u;  // 004B6661 mov eax, 0x781B8187
    Push(c, c.eax);  // 004B6666 push eax
    Push(c, c.ecx);  // 004B6667 push ecx
    c.ecx = R32(0x921D88u);  // 004B6668 mov ecx, [0x00921D88]
    c.eax = c.esp;  // 004B666E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004B6670 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004B6674 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004B667B);  // 004B6676 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004B667B add esp, 0x08
    Push(c, 0x7FD3B4u);  // 004B667E push 0x7FD3B4
    c.ecx = c.esp + 0xCu;  // 004B6683 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004B668C);  // 004B6687 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004B668C mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004B6691 push 0x00
    Push(c, 0xF82516AEu);  // 004B6693 push 0xF82516AE
    c.edx = c.esp + 0x10u;  // 004B6698 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004B669C push edx
    Push(c, c.eax);  // 004B669D push eax
    W32(c.esp + 0x28u, 0x2u);  // 004B669E mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x92220Cu), 0x004B66AC);  // 004B66A6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004B66AC add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004B66AF lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 004B66B3 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004B66BC);  // 004B66B7 call 0x0011D640
    c.eax = 0xF82516AEu;  // 004B66BC mov eax, 0xF82516AE
    Push(c, c.eax);  // 004B66C1 push eax
    Push(c, c.ecx);  // 004B66C2 push ecx
    c.ecx = R32(0x921D88u);  // 004B66C3 mov ecx, [0x00921D88]
    c.eax = c.esp;  // 004B66C9 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004B66CB mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004B66CF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004B66D6);  // 004B66D1 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004B66D6 add esp, 0x08
    Push(c, 0x7FD398u);  // 004B66D9 push 0x7FD398
    c.ecx = c.esp + 0xCu;  // 004B66DE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004B66E7);  // 004B66E2 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004B66E7 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004B66EC push 0x00
    Push(c, 0x77C1B8DEu);  // 004B66EE push 0x77C1B8DE
    c.edx = c.esp + 0x10u;  // 004B66F3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004B66F7 push edx
    Push(c, c.eax);  // 004B66F8 push eax
    W32(c.esp + 0x28u, 0x3u);  // 004B66F9 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x92220Cu), 0x004B6707);  // 004B6701 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004B6707 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004B670A lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 004B670E mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004B6717);  // 004B6712 call 0x0011D640
    c.eax = 0x77C1B8DEu;  // 004B6717 mov eax, 0x77C1B8DE
    Push(c, c.eax);  // 004B671C push eax
    Push(c, c.ecx);  // 004B671D push ecx
    c.ecx = R32(0x921D88u);  // 004B671E mov ecx, [0x00921D88]
    W32(c.esp + 0x10u, c.esp);  // 004B6724 mov [esp+0x10], esp
    c.eax = c.esp;  // 004B6728 mov eax, esp
    W32(c.eax, c.ecx);  // 004B672A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004B6731);  // 004B672C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004B6731 add esp, 0x08
    Push(c, 0x7FD37Cu);  // 004B6734 push 0x7FD37C
    c.ecx = c.esp + 0x10u;  // 004B6739 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004B6742);  // 004B673D call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004B6742 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004B6747 push 0x00
    Push(c, 0xD5D12717u);  // 004B6749 push 0xD5D12717
    c.edx = c.esp + 0x14u;  // 004B674E lea edx, [esp+0x14]
    Push(c, c.edx);  // 004B6752 push edx
    Push(c, c.eax);  // 004B6753 push eax
    W32(c.esp + 0x28u, 0x4u);  // 004B6754 mov dword ptr [esp+0x28], 0x04
    CallAt(c, R32(0x92220Cu), 0x004B6762);  // 004B675C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004B6762 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004B6765 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 004B6769 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004B6772);  // 004B676D call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 004B6772 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 004B6776 pop esi
    W32(c.fs_base, c.ecx);  // 004B6777 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B677E pop ebx
    c.esp = c.esp + 0x14u;  // 004B677F add esp, 0x14
    return Ret(c);  // 004B6782 ret
}

// BroLvl_tunisia__event3_MGWallShot_WaitFrames_4BC470 (004BC470): the texts tunisia2::event3_MGWallShot, event3_mg42_2_guy, event3_mg42_2_gun; calls Scr_HashName, ScriptString_FromText, ScriptString_Release, ScrVec_Call22B20, BroLvl_tunisia_RunOn_4B84F0, Scr_WaitFrames, BroScr_Exploder; the script interface's 0x9221C0, 0x9221C4, 0x922214, 0x922210, 0x922540; an SEH frame
void BroLvl_tunisia__event3_MGWallShot_WaitFrames_4BC470(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BC470 push 0xFFFFFFFF
    Push(c, 0x343B80u);  // 004BC472 push 0x343B80
    c.eax = R32(c.fs_base);  // 004BC477 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BC47D push eax
    W32(c.fs_base, c.esp);  // 004BC47E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004BC485 sub esp, 0x14
    Push(c, c.esi);  // 004BC488 push esi
    Push(c, c.edi);  // 004BC489 push edi
    c.eax = c.esp + 0xCu;  // 004BC48A lea eax, [esp+0x0C]
    Push(c, 0x7FDACCu);  // 004BC48E push 0x7FDACC
    Push(c, c.eax);  // 004BC493 push eax
    CallAt(c, 0x0011D890, 0x004BC499);  // 004BC494 call 0x0011D890
    c.eax = R32(c.eax);  // 004BC499 mov eax, [eax]
    c.ecx = R32(c.esp + 0x34u);  // 004BC49B mov ecx, [esp+0x34]
    Push(c, c.eax);  // 004BC49F push eax
    Push(c, 0xE2A210CFu);  // 004BC4A0 push 0xE2A210CF
    Push(c, c.ecx);  // 004BC4A5 push ecx
    CallAt(c, R32(0x9221C0u), 0x004BC4AC);  // 004BC4A6 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 004BC4AC add esp, 0x14
    Push(c, 0x7FDAB8u);  // 004BC4AF push 0x7FDAB8
    c.ecx = c.esp + 0xCu;  // 004BC4B4 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004BC4BD);  // 004BC4B8 call 0x0011EB50
    Push(c, 0x0u);  // 004BC4BD push 0x00
    Push(c, 0x0u);  // 004BC4BF push 0x00
    Push(c, 0x0u);  // 004BC4C1 push 0x00
    c.edx = c.esp + 0x14u;  // 004BC4C3 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004BC4C7 push 0xD786B4C
    Push(c, c.edx);  // 004BC4CC push edx
    W32(c.esp + 0x38u, 0x0u);  // 004BC4CD mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x004BC4DB);  // 004BC4D5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BC4DB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004BC4DE lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004BC4E2 mov esi, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004BC4E4 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BC4F1);  // 004BC4EC call 0x0011D640
    Push(c, 0x7FDAA4u);  // 004BC4F1 push 0x7FDAA4
    c.ecx = c.esp + 0xCu;  // 004BC4F6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004BC4FF);  // 004BC4FA call 0x0011EB50
    Push(c, 0x0u);  // 004BC4FF push 0x00
    Push(c, 0x0u);  // 004BC501 push 0x00
    Push(c, 0x0u);  // 004BC503 push 0x00
    c.eax = c.esp + 0x14u;  // 004BC505 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004BC509 push 0xD786B4C
    Push(c, c.eax);  // 004BC50E push eax
    W32(c.esp + 0x38u, 0x1u);  // 004BC50F mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x004BC51D);  // 004BC517 call [0x009221C4]
    c.edi = c.eax;  // 004BC51D mov edi, eax
    c.esp = c.esp + 0x14u;  // 004BC51F add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004BC522 lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.edi);  // 004BC526 mov [esp+0x0C], edi
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004BC52A mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BC537);  // 004BC532 call 0x0011D640
    Push(c, c.esi);  // 004BC537 push esi
    CallAt(c, R32(0x922214u), 0x004BC53E);  // 004BC538 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BC53E add esp, 0x04
    if (c.eax == 0) goto loc_004BC595;  // 004BC543 jz 0x004BC595
    Push(c, c.esi);  // 004BC545 push esi
    CallAt(c, R32(0x922210u), 0x004BC54C);  // 004BC546 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BC54C add esp, 0x04
    if (c.eax == 0) goto loc_004BC595;  // 004BC551 jz 0x004BC595
    Push(c, c.edi);  // 004BC553 push edi
    CallAt(c, R32(0x922214u), 0x004BC55A);  // 004BC554 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BC55A add esp, 0x04
    if (c.eax == 0) goto loc_004BC595;  // 004BC55F jz 0x004BC595
    c.ecx = c.esp + 0x10u;  // 004BC561 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004BC565 push ecx
    c.ecx = c.esp + 0x10u;  // 004BC566 lea ecx, [esp+0x10]
    CallAt(c, 0x00119DA0, 0x004BC56F);  // 004BC56A call 0x00119DA0
    c.ecx = R32(c.eax);  // 004BC56F mov ecx, [eax]
    c.esp = c.esp - 0xCu;  // 004BC571 sub esp, 0x0C
    c.edx = c.esp;  // 004BC574 mov edx, esp
    W32(c.edx, c.ecx);  // 004BC576 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004BC578 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004BC57B mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 004BC57E mov [edx+0x04], ecx
    Push(c, c.ecx);  // 004BC581 push ecx
    W32(c.edx + 0x8u, c.eax);  // 004BC582 mov [edx+0x08], eax
    c.eax = c.esp;  // 004BC585 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004BC587 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004BC58B mov [eax], esi
    CallAt(c, 0x004B84F0, 0x004BC592);  // 004BC58D call 0x004B84F0
    c.esp = c.esp + 0x10u;  // 004BC592 add esp, 0x10
loc_004BC595:
    Push(c, 0x0u);  // 004BC595 push 0x00
    CallAt(c, 0x0011E540, 0x004BC59C);  // 004BC597 call 0x0011E540
    c.eax = R32(0x921D6Cu);  // 004BC59C mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004BC5A1 add esp, 0x04
    if (c.eax != 0) {  // 004BC5A6 jz 0x004BC5AD
        c.ecx = c.eax + 0x4u;  // 004BC5A8 lea ecx, [eax+0x04]
        goto loc_004BC5AF;  // 004BC5AB jmp 0x004BC5AF
    }
    c.ecx = 0u;  // 004BC5AD xor ecx, ecx
loc_004BC5AF:
    Push(c, c.ecx);  // 004BC5AF push ecx
    c.eax = c.esp;  // 004BC5B0 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004BC5B2 mov [esp+0x10], esp
    Push(c, c.ecx);  // 004BC5B6 push ecx
    W32(c.eax, 0x12Du);  // 004BC5B7 mov dword ptr [eax], 0x12D
    c.ecx = R32(c.ecx);  // 004BC5BD mov ecx, [ecx]
    c.eax = c.esp;  // 004BC5BF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004BC5C1 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 004BC5C5 mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x004BC5CC);  // 004BC5C7 call 0x001A9BF0
    Push(c, c.edi);  // 004BC5CC push edi
    CallAt(c, R32(0x922214u), 0x004BC5D3);  // 004BC5CD call [0x00922214]
    c.esp = c.esp + 0xCu;  // 004BC5D3 add esp, 0x0C
    if (c.eax != 0) {  // 004BC5D8 jz 0x004BC5E4
        Push(c, c.edi);  // 004BC5DA push edi
        CallAt(c, R32(0x922540u), 0x004BC5E1);  // 004BC5DB call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004BC5E1 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 004BC5E4 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 004BC5E8 pop edi
    W32(c.fs_base, c.ecx);  // 004BC5E9 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004BC5F0 pop esi
    c.esp = c.esp + 0x20u;  // 004BC5F1 add esp, 0x20
    return Ret(c);  // 004BC5F4 ret
}

// BroLvl_tunisia_Event4Stuka_WaitTill_4BCD40 (004BCD40): the texts stuka, event4_stuka, stuka_flying; calls ScriptString_FromText, ScriptString_Release, Mission_Call1529C0_UndefArg, Scr_WaitTill, Scr_StartThread_ent_i_f_f_i_i_i_PROLOGUE; the script interface's 0x922AF0, 0x9222FC, 0x922214, 0x92287C, 0x922880, 0x922888, 0x922540; an SEH frame
void BroLvl_tunisia_Event4Stuka_WaitTill_4BCD40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BCD40 push 0xFFFFFFFF
    Push(c, 0x343C24u);  // 004BCD42 push 0x343C24
    c.eax = R32(c.fs_base);  // 004BCD47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BCD4D push eax
    W32(c.fs_base, c.esp);  // 004BCD4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 004BCD55 sub esp, 0x3C
    Push(c, c.esi);  // 004BCD58 push esi
    Push(c, 0x7F4970u);  // 004BCD59 push 0x7F4970
    c.ecx = c.esp + 0x10u;  // 004BCD5E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BCD67);  // 004BCD62 call 0x0011EB50
    Push(c, 0x7FDBC0u);  // 004BCD67 push 0x7FDBC0
    c.ecx = c.esp + 0xCu;  // 004BCD6C lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0x0u);  // 004BCD70 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011EB50, 0x004BCD7D);  // 004BCD78 call 0x0011EB50
    Push(c, 0x7F8DB8u);  // 004BCD7D push 0x7F8DB8
    c.ecx = c.esp + 0x8u;  // 004BCD82 lea ecx, [esp+0x08]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 004BCD86 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011EB50, 0x004BCD90);  // 004BCD8B call 0x0011EB50
    c.eax = R32(c.esp + 0x54u);  // 004BCD90 mov eax, [esp+0x54]
    c.xmm[0] = X86Xmm{};  // 004BCD94 xorps xmm0, xmm0
    Push(c, c.eax);  // 004BCD97 push eax
    c.ecx = c.esp + 0x38u;  // 004BCD98 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004BCD9C push ecx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 004BCD9D mov byte ptr [esp+0x50], 0x02
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004BCDA2 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004BCDA8 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004BCDAE movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922AF0u), 0x004BCDBA);  // 004BCDB4 call [0x00922AF0]
    c.edx = R32(c.eax);  // 004BCDBA mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 004BCDBC mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 004BCDC0 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 004BCDC3 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 004BCDC7 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 004BCDCA push 0x00
    c.eax = c.esp + 0x28u;  // 004BCDCC lea eax, [esp+0x28]
    Push(c, c.eax);  // 004BCDD0 push eax
    c.ecx = c.esp + 0x38u;  // 004BCDD1 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004BCDD5 push ecx
    W32(c.esp + 0x44u, c.edx);  // 004BCDD6 mov [esp+0x44], edx
    c.edx = c.esp + 0x20u;  // 004BCDDA lea edx, [esp+0x20]
    Push(c, c.edx);  // 004BCDDE push edx
    c.eax = c.esp + 0x20u;  // 004BCDDF lea eax, [esp+0x20]
    Push(c, c.eax);  // 004BCDE3 push eax
    c.ecx = c.esp + 0x20u;  // 004BCDE4 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004BCDE8 push ecx
    CallAt(c, R32(0x9222FCu), 0x004BCDEF);  // 004BCDE9 call [0x009222FC]
    c.esp = c.esp + 0x20u;  // 004BCDEF add esp, 0x20
    c.ecx = c.esp + 0x4u;  // 004BCDF2 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004BCDF6 mov esi, eax
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 004BCDF8 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x004BCE02);  // 004BCDFD call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 004BCE02 lea ecx, [esp+0x08]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 004BCE06 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x004BCE10);  // 004BCE0B call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004BCE10 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 004BCE14 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BCE21);  // 004BCE1C call 0x0011D640
    Push(c, c.ecx);  // 004BCE21 push ecx
    c.eax = c.esp;  // 004BCE22 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004BCE24 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004BCE28 push ecx
    W32(c.eax, 0x4u);  // 004BCE29 mov dword ptr [eax], 0x04
    c.eax = c.esp;  // 004BCE2F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004BCE31 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004BCE35 mov [eax], esi
    CallAt(c, 0x00159CF0, 0x004BCE3C);  // 004BCE37 call 0x00159CF0
    Push(c, c.esi);  // 004BCE3C push esi
    CallAt(c, R32(0x922214u), 0x004BCE43);  // 004BCE3D call [0x00922214]
    c.esp = c.esp + 0xCu;  // 004BCE43 add esp, 0x0C
    if (c.eax == 0) goto loc_004BCF25;  // 004BCE48 jz 0x004BCF25
    if (R32(c.esp + 0x54u) == 0xFFFFFFFFu) goto loc_004BCF25;  // 004BCE53 jz 0x004BCF25
    if (R32(c.esp + 0x58u) == 0xFFFFFFFFu) goto loc_004BCF25;  // 004BCE5E jz 0x004BCF25
    c.edx = c.esp + 0x54u;  // 004BCE64 lea edx, [esp+0x54]
    Push(c, c.edx);  // 004BCE68 push edx
    Push(c, c.esi);  // 004BCE69 push esi
    CallAt(c, R32(0x92287Cu), 0x004BCE70);  // 004BCE6A call [0x0092287C]
    Push(c, c.esi);  // 004BCE70 push esi
    CallAt(c, R32(0x922880u), 0x004BCE77);  // 004BCE71 call [0x00922880]
    c.eax = c.esp + 0x64u;  // 004BCE77 lea eax, [esp+0x64]
    Push(c, c.eax);  // 004BCE7B push eax
    Push(c, c.esi);  // 004BCE7C push esi
    CallAt(c, R32(0x922888u), 0x004BCE83);  // 004BCE7D call [0x00922888]
    c.esp = c.esp + 0x14u;  // 004BCE83 add esp, 0x14
    c.eax = 0x1EAC1477u;  // 004BCE86 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004BCE8B push eax
    Push(c, c.ecx);  // 004BCE8C push ecx
    c.eax = c.esp;  // 004BCE8D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004BCE8F mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004BCE93 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004BCE9A);  // 004BCE95 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004BCE9A add esp, 0x08
    LoadSS(c, 0, R32(0x83EC24u));  // 004BCE9D movss xmm0, dword ptr [0x0083EC24]
    c.ecx = c.esp + 0xCu;  // 004BCEA5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004BCEA9 push ecx
    c.edx = c.esp + 0xCu;  // 004BCEAA lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004BCEAE push edx
    c.eax = c.esp + 0xCu;  // 004BCEAF lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004BCEB3 push eax
    Push(c, 0x922EA4u);  // 004BCEB4 push 0x922EA4
    c.ecx = c.esp + 0x20u;  // 004BCEB9 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004BCEBD push ecx
    c.edx = c.esp + 0x28u;  // 004BCEBE lea edx, [esp+0x28]
    Push(c, c.edx);  // 004BCEC2 push edx
    Push(c, c.ecx);  // 004BCEC3 push ecx
    c.eax = c.esp;  // 004BCEC4 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004BCEC6 mov [esp+0x34], esp
    Push(c, 0x171920u);  // 004BCECA push 0x171920
    Push(c, 0x0u);  // 004BCECF push 0x00
    Push(c, 0x0u);  // 004BCED1 push 0x00
    Push(c, 0x0u);  // 004BCED3 push 0x00
    Push(c, 0x0u);  // 004BCED5 push 0x00
    W32(c.esp + 0x3Cu, 0x19u);  // 004BCED7 mov dword ptr [esp+0x3C], 0x19
    W32(c.esp + 0x38u, 0x32u);  // 004BCEDF mov dword ptr [esp+0x38], 0x32
    W32(c.esp + 0x34u, 0x200u);  // 004BCEE7 mov dword ptr [esp+0x34], 0x200
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004BCEEF movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, 0x4u);  // 004BCEF5 mov dword ptr [esp+0x44], 0x04
    W32(c.eax, c.esi);  // 004BCEFD mov [eax], esi
    CallAt(c, 0x0045B8F0, 0x004BCF04);  // 004BCEFF call 0x0045B8F0
    c.esp = c.esp + 0x30u;  // 004BCF04 add esp, 0x30
    c.eax = 0x485DE552u;  // 004BCF07 mov eax, 0x485DE552
    Push(c, c.eax);  // 004BCF0C push eax
    Push(c, c.ecx);  // 004BCF0D push ecx
    c.eax = c.esp;  // 004BCF0E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004BCF10 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004BCF14 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004BCF1B);  // 004BCF16 call 0x0011E570
    Push(c, c.esi);  // 004BCF1B push esi
    CallAt(c, R32(0x922540u), 0x004BCF22);  // 004BCF1C call [0x00922540]
    c.esp = c.esp + 0xCu;  // 004BCF22 add esp, 0x0C
loc_004BCF25:
    c.ecx = R32(c.esp + 0x40u);  // 004BCF25 mov ecx, [esp+0x40]
    W32(c.fs_base, c.ecx);  // 004BCF29 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004BCF30 pop esi
    c.esp = c.esp + 0x48u;  // 004BCF31 add esp, 0x48
    return Ret(c);  // 004BCF34 ret
}

// BroLvl_tunisia_WaitTill_4BE880 (004BE880): the texts fake_target; calls Scr_WaitTill, ScrField_2E267BEB_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2C28, ScrField_2E267BEB_TUNISIA, ScriptString_Equals, ScriptString_Release, ScrField_7B6F1CB4_TUNISIA; the script interface's 0x922188; an SEH frame
void BroLvl_tunisia_WaitTill_4BE880(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004BE880 push 0xFFFFFFFF
    Push(c, 0x343DFCu);  // 004BE882 push 0x343DFC
    c.eax = R32(c.fs_base);  // 004BE887 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BE88D push eax
    W32(c.fs_base, c.esp);  // 004BE88E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004BE895 sub esp, 0x0C
    Push(c, c.ebx);  // 004BE898 push ebx
    Push(c, c.esi);  // 004BE899 push esi
    Push(c, c.edi);  // 004BE89A push edi
    W32(c.esp + 0xCu, 0x0u);  // 004BE89B mov dword ptr [esp+0x0C], 0x00
    c.edi = R32(c.esp + 0x28u);  // 004BE8A3 mov edi, [esp+0x28]
    Push(c, 0x2F9D0580u);  // 004BE8A7 push 0x2F9D0580
    Push(c, c.edi);  // 004BE8AC push edi
    CallAt(c, R32(0x922188u), 0x004BE8B3);  // 004BE8AD call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004BE8B3 add esp, 0x08
    c.eax = 0x3D70A110u;  // 004BE8B6 mov eax, 0x3D70A110
    Push(c, c.eax);  // 004BE8BB push eax
    Push(c, c.ecx);  // 004BE8BC push ecx
    c.eax = c.esp;  // 004BE8BD mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004BE8BF mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 004BE8C3 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004BE8CA);  // 004BE8C5 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 004BE8CA add esp, 0x04
    c.eax = c.esp;  // 004BE8CD mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004BE8CF mov [esp+0x2C], esp
    c.esi = c.esp + 0x2Cu;  // 004BE8D3 lea esi, [esp+0x2C]
    W32(c.eax, c.edi);  // 004BE8D7 mov [eax], edi
    CallAt(c, 0x004BAD90, 0x004BE8DE);  // 004BE8D9 call 0x004BAD90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004BE8DE mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004BE8E0 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_004BE9EA;  // 004BE8E5 jz 0x004BE9EA
    c.eax = c.esp + 0x14u;  // 004BE8EB lea eax, [esp+0x14]
    Push(c, c.eax);  // 004BE8EF push eax
    Push(c, c.edi);  // 004BE8F0 push edi
    CallAt(c, 0x0011DB20, 0x004BE8F6);  // 004BE8F1 call 0x0011DB20
    c.esi = c.eax;  // 004BE8F6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004BE8F8 add esp, 0x04
    if (c.esi == 0) {  // 004BE8FD jnz 0x004BE904
        c.esi = 0x922E94u;  // 004BE8FF mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 004BE904 push 0x2E267BEB
    c.ecx = c.esi;  // 004BE909 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004BE910);  // 004BE90B call 0x0011DB70
    if (c.eax == 0) {  // 004BE912 jnz 0x004BE921
        Push(c, c.eax);  // 004BE914 push eax
        Push(c, 0x2E267BEBu);  // 004BE915 push 0x2E267BEB
        c.ecx = c.esi;  // 004BE91A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004BE921);  // 004BE91C call 0x0011EA10
    }
    c.ecx = c.eax;  // 004BE921 mov ecx, eax
    CallAt(c, 0x0011A0D0, 0x004BE928);  // 004BE923 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ebx = 0x1u;  // 004BE92B mov ebx, 0x01
    W32(c.esp + 0x20u, 0x0u);  // 004BE930 mov dword ptr [esp+0x20], 0x00
    W32(c.esp + 0xCu, c.ebx);  // 004BE938 mov [esp+0x0C], ebx
    if (ua != ub) {  // 004BE93C jz 0x004BE97F
        c.ecx = c.esp + 0x10u;  // 004BE93E lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004BE942 push ecx
        Push(c, c.ecx);  // 004BE943 push ecx
        c.eax = c.esp;  // 004BE944 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 004BE946 mov [esp+0x30], esp
        W32(c.eax, c.edi);  // 004BE94A mov [eax], edi
        CallAt(c, 0x004BAD40, 0x004BE951);  // 004BE94C call 0x004BAD40
        c.esp = c.esp + 0x4u;  // 004BE951 add esp, 0x04
        c.ecx = c.eax;  // 004BE954 mov ecx, eax
        CallAt(c, 0x0011A0D0, 0x004BE95B);  // 004BE956 call 0x0011A0D0
        W32(c.esp + 0x20u, c.ebx);  // 004BE95B mov [esp+0x20], ebx
        Push(c, 0x7F7958u);  // 004BE95F push 0x7F7958
        c.ebx = 0x3u;  // 004BE964 mov ebx, 0x03
        Push(c, c.eax);  // 004BE969 push eax
        W32(c.esp + 0x14u, c.ebx);  // 004BE96A mov [esp+0x14], ebx
        CallAt(c, 0x0011D7C0, 0x004BE973);  // 004BE96E call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 004BE973 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x28u, uint8_t(0x1u));  // 004BE978 mov byte ptr [esp+0x28], 0x01
        if (ua == 0) goto loc_004BE984;  // 004BE97D jz 0x004BE984
    }
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 004BE97F mov byte ptr [esp+0x28], 0x00
loc_004BE984:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x20u, 0x0u);  // 004BE987 mov dword ptr [esp+0x20], 0x00
    if ((ua & ub) != 0) {  // 004BE98F jz 0x004BE9A1
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 004BE991 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x10u;  // 004BE994 lea ecx, [esp+0x10]
        W32(c.esp + 0xCu, c.ebx);  // 004BE998 mov [esp+0x0C], ebx
        CallAt(c, 0x0011D640, 0x004BE9A1);  // 004BE99C call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004BE9A4 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if ((ua & ub) != 0) {  // 004BE9AC jz 0x004BE9B7
        c.ecx = c.esp + 0x14u;  // 004BE9AE lea ecx, [esp+0x14]
        CallAt(c, 0x0011D640, 0x004BE9B7);  // 004BE9B2 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x28u)));  // 004BE9B7 mov al, byte ptr [esp+0x28]
    if ((c.eax & 0xFF) != 0) {  // 004BE9BD jz 0x004BE9D6
        c.eax = 0x36CA8C2Cu;  // 004BE9BF mov eax, 0x36CA8C2C
        Push(c, c.eax);  // 004BE9C4 push eax
        Push(c, c.ecx);  // 004BE9C5 push ecx
        c.eax = c.esp;  // 004BE9C6 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 004BE9C8 mov [esp+0x30], esp
        W32(c.eax, c.edi);  // 004BE9CC mov [eax], edi
        CallAt(c, 0x0011E570, 0x004BE9D3);  // 004BE9CE call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004BE9D3 add esp, 0x08
    }
    Push(c, c.ecx);  // 004BE9D6 push ecx
    c.eax = c.esp;  // 004BE9D7 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004BE9D9 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 004BE9DD mov [eax], edi
    CallAt(c, 0x004BAED0, 0x004BE9E4);  // 004BE9DF call 0x004BAED0
    c.esp = c.esp + 0x4u;  // 004BE9E4 add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 004BE9E7 mov byte ptr [eax], 0x01
loc_004BE9EA:
    c.ecx = R32(c.esp + 0x18u);  // 004BE9EA mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 004BE9EE pop edi
    c.esi = Pop(c);  // 004BE9EF pop esi
    W32(c.fs_base, c.ecx);  // 004BE9F0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004BE9F7 pop ebx
    c.esp = c.esp + 0x18u;  // 004BE9F8 add esp, 0x18
    return Ret(c);  // 004BE9FB ret
}

// BroLvl_tunisia_WaitTillLoop_4BEA00 (004BEA00): the texts tankgod; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitTill; the script interface's 0x922B90, 0x922B94, 0x922210, 0x9222DC, 0x922B20, 0x922558; a loop
void BroLvl_tunisia_WaitTillLoop_4BEA00(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 004BEA00 sub esp, 0x18
    Push(c, c.ebx);  // 004BEA03 push ebx
    Push(c, c.ebp);  // 004BEA04 push ebp
    Push(c, c.esi);  // 004BEA05 push esi
    Push(c, c.edi);  // 004BEA06 push edi
    c.edi = R32(c.esp + 0x30u);  // 004BEA07 mov edi, [esp+0x30]
    Push(c, c.edi);  // 004BEA0B push edi
    CallAt(c, R32(0x922B90u), 0x004BEA12);  // 004BEA0C call [0x00922B90]
    Push(c, c.edi);  // 004BEA12 push edi
    c.ebx = c.eax;  // 004BEA13 mov ebx, eax
    CallAt(c, 0x0011DB20, 0x004BEA1A);  // 004BEA15 call 0x0011DB20
    c.esi = c.eax;  // 004BEA1A mov esi, eax
    c.esp = c.esp + 0x8u;  // 004BEA1C add esp, 0x08
    if (c.esi == 0) {  // 004BEA21 jnz 0x004BEA28
        c.esi = 0x922E94u;  // 004BEA23 mov esi, 0x922E94
    }
    Push(c, 0xD1FFDC84u);  // 004BEA28 push 0xD1FFDC84
    c.ecx = c.esi;  // 004BEA2D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004BEA34);  // 004BEA2F call 0x0011DB70
    if (c.eax == 0) {  // 004BEA36 jnz 0x004BEA4A
        c.eax = R32(0x922EC0u);  // 004BEA38 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004BEA3D push eax
        Push(c, 0xD1FFDC84u);  // 004BEA3E push 0xD1FFDC84
        c.ecx = c.esi;  // 004BEA43 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004BEA4A);  // 004BEA45 call 0x0011EA10
    }
    W32(c.eax, c.ebx);  // 004BEA4A mov [eax], ebx
    c.ebx = R32(c.esp + 0x2Cu);  // 004BEA4C mov ebx, [esp+0x2C]
    Push(c, 0x1388u);  // 004BEA50 push 0x1388
    Push(c, c.ebx);  // 004BEA55 push ebx
    CallAt(c, R32(0x922B94u), 0x004BEA5C);  // 004BEA56 call [0x00922B94]
    Push(c, c.ebx);  // 004BEA5C push ebx
    CallAt(c, R32(0x922210u), 0x004BEA63);  // 004BEA5D call [0x00922210]
    c.esp = c.esp + 0xCu;  // 004BEA63 add esp, 0x0C
    if (c.eax == 0) goto loc_004BEB75;  // 004BEA68 jz 0x004BEB75
    c.ebp = 0xCE270885u;  // 004BEA6E mov ebp, 0xCE270885
loc_004BEA73:
    Push(c, c.ebp);  // 004BEA73 push ebp
    Push(c, c.ecx);  // 004BEA74 push ecx
    c.eax = c.esp;  // 004BEA75 mov eax, esp
    W32(c.eax, c.edi);  // 004BEA77 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004BEA7E);  // 004BEA79 call 0x0011E570
    Push(c, 0x7FDEB8u);  // 004BEA7E push 0x7FDEB8
    CallAt(c, R32(0x9222DCu), 0x004BEA89);  // 004BEA83 call [0x009222DC]
    c.esp = c.esp + 0xCu;  // 004BEA89 add esp, 0x0C
    if (c.eax == 0x1u) {  // 004BEA8F jnz 0x004BEA98
        Push(c, 0x186A0u);  // 004BEA91 push 0x186A0
        goto loc_004BEAF4;  // 004BEA96 jmp 0x004BEAF4
    }
    Push(c, 0x7FDEB8u);  // 004BEA98 push 0x7FDEB8
    CallAt(c, R32(0x9222DCu), 0x004BEAA3);  // 004BEA9D call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 004BEAA3 add esp, 0x04
    if (c.eax != 0) goto loc_004BEAFE;  // 004BEAA8 jnz 0x004BEAFE
    Push(c, c.edi);  // 004BEAAA push edi
    CallAt(c, R32(0x922B90u), 0x004BEAB1);  // 004BEAAB call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004BEAB1 add esp, 0x04
    if (int32_t(c.eax) <= int32_t(0xC350u)) goto loc_004BEAFE;  // 004BEAB9 jle 0x004BEAFE
    Push(c, c.edi);  // 004BEABB push edi
    CallAt(c, 0x0011DB20, 0x004BEAC1);  // 004BEABC call 0x0011DB20
    c.esi = c.eax;  // 004BEAC1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004BEAC3 add esp, 0x04
    if (c.esi == 0) {  // 004BEAC8 jnz 0x004BEACF
        c.esi = 0x922E94u;  // 004BEACA mov esi, 0x922E94
    }
    Push(c, 0xD1FFDC84u);  // 004BEACF push 0xD1FFDC84
    c.ecx = c.esi;  // 004BEAD4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004BEADB);  // 004BEAD6 call 0x0011DB70
    if (c.eax == 0) {  // 004BEADD jnz 0x004BEAF1
        c.eax = R32(0x922EC0u);  // 004BEADF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004BEAE4 push eax
        Push(c, 0xD1FFDC84u);  // 004BEAE5 push 0xD1FFDC84
        c.ecx = c.esi;  // 004BEAEA mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004BEAF1);  // 004BEAEC call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 004BEAF1 mov eax, [eax]
    Push(c, c.eax);  // 004BEAF3 push eax
loc_004BEAF4:
    Push(c, c.edi);  // 004BEAF4 push edi
    CallAt(c, R32(0x922B94u), 0x004BEAFB);  // 004BEAF5 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 004BEAFB add esp, 0x08
loc_004BEAFE:
    Push(c, c.edi);  // 004BEAFE push edi
    CallAt(c, R32(0x922B90u), 0x004BEB05);  // 004BEAFF call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004BEB05 add esp, 0x04
    if (int32_t(c.eax) <= 0) {  // 004BEB0A jnle 0x004BEB54
        c.ecx = c.esp + 0x1Cu;  // 004BEB0C lea ecx, [esp+0x1C]
        Push(c, c.ebx);  // 004BEB10 push ebx
        Push(c, c.ecx);  // 004BEB11 push ecx
        CallAt(c, R32(0x922B20u), 0x004BEB18);  // 004BEB12 call [0x00922B20]
        c.edx = R32(c.eax);  // 004BEB18 mov edx, [eax]
        W32(c.esp + 0x18u, c.edx);  // 004BEB1A mov [esp+0x18], edx
        c.ecx = R32(c.eax + 0x4u);  // 004BEB1E mov ecx, [eax+0x04]
        W32(c.esp + 0x1Cu, c.ecx);  // 004BEB21 mov [esp+0x1C], ecx
        c.edx = R32(c.eax + 0x8u);  // 004BEB25 mov edx, [eax+0x08]
        Push(c, c.ebx);  // 004BEB28 push ebx
        W32(c.esp + 0x24u, c.edx);  // 004BEB29 mov [esp+0x24], edx
        CallAt(c, R32(0x922B90u), 0x004BEB33);  // 004BEB2D call [0x00922B90]
        c.esp = c.esp + 0xCu;  // 004BEB33 add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 004BEB36 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004BEB3A push ecx
        c.eax = c.eax + 0x32u;  // 004BEB3B add eax, 0x32
        Push(c, c.ecx);  // 004BEB3E push ecx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 004BEB3F cvtsi2ss xmm0, eax
        W32(c.esp, c.xmm[0].u[0]);  // 004BEB43 movss [esp], xmm0
        Push(c, c.ebx);  // 004BEB48 push ebx
        CallAt(c, R32(0x922558u), 0x004BEB4F);  // 004BEB49 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 004BEB4F add esp, 0x0C
        goto loc_004BEB63;  // 004BEB52 jmp 0x004BEB63
    }
    Push(c, 0x1388u);  // 004BEB54 push 0x1388
    Push(c, c.ebx);  // 004BEB59 push ebx
    CallAt(c, R32(0x922B94u), 0x004BEB60);  // 004BEB5A call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 004BEB60 add esp, 0x08
loc_004BEB63:
    Push(c, c.ebx);  // 004BEB63 push ebx
    CallAt(c, R32(0x922210u), 0x004BEB6A);  // 004BEB64 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BEB6A add esp, 0x04
    if (c.eax != 0) goto loc_004BEA73;  // 004BEB6F jnz 0x004BEA73
loc_004BEB75:
    c.edi = Pop(c);  // 004BEB75 pop edi
    c.esi = Pop(c);  // 004BEB76 pop esi
    c.ebp = Pop(c);  // 004BEB77 pop ebp
    c.ebx = Pop(c);  // 004BEB78 pop ebx
    c.esp = c.esp + 0x18u;  // 004BEB79 add esp, 0x18
    return Ret(c);  // 004BEB7C ret
}

// BroLvl_tunisia_StopSpawning_WaitTillLoop_4C0190 (004C0190): the texts stop_spawning, _guy, targetname; calls Scr_EndOnString, ScrHandle_GetString2B50, ScriptString_ConcatText, ScriptString_Copy, ScriptString_Release, ScriptString_FromText, ScrHandle_GetString2B48, AeThreadFunctor4_ent_str_str_i_TUNISIA_Ctor, Scr_WaitTill, Scr_Wait; the script interface's 0x922520, 0x922C1C, 0x922D6C, 0x922928, 0x92216C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_tunisia_StopSpawning_WaitTillLoop_4C0190(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C0190 push 0xFFFFFFFF
    Push(c, 0x343F83u);  // 004C0192 push 0x343F83
    c.eax = R32(c.fs_base);  // 004C0197 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C019D push eax
    W32(c.fs_base, c.esp);  // 004C019E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004C01A5 sub esp, 0x1C
    Push(c, c.ebx);  // 004C01A8 push ebx
    Push(c, c.ebp);  // 004C01A9 push ebp
    Push(c, c.esi);  // 004C01AA push esi
    Push(c, c.edi);  // 004C01AB push edi
    Push(c, 0x7FDFF0u);  // 004C01AC push 0x7FDFF0
    Push(c, c.ecx);  // 004C01B1 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 004C01B2 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 004C01B6 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004C01B8 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 004C01BC mov [eax], ecx
    CallAt(c, 0x0011D930, 0x004C01C3);  // 004C01BE call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004C01C3 add esp, 0x08
    W32(c.esp + 0x18u, 0x5u);  // 004C01C6 mov dword ptr [esp+0x18], 0x05
    c.ebx = 0u;  // 004C01CE xor ebx, ebx
loc_004C01D0:
    c.edx = R32(c.esp + 0x3Cu);  // 004C01D0 mov edx, [esp+0x3C]
    Push(c, c.ebx);  // 004C01D4 push ebx
    Push(c, c.edx);  // 004C01D5 push edx
    CallAt(c, R32(0x922520u), 0x004C01DC);  // 004C01D6 call [0x00922520]
    c.esi = c.eax;  // 004C01DC mov esi, eax
    c.esp = c.esp + 0x8u;  // 004C01DE add esp, 0x08
    c.eax = c.esp + 0x14u;  // 004C01E1 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004C01E5 push eax
    c.ecx = c.esp + 0x40u;  // 004C01E6 lea ecx, [esp+0x40]
    CallAt(c, 0x00119EF0, 0x004C01EF);  // 004C01EA call 0x00119EF0
    Push(c, 0x7FCFE4u);  // 004C01EF push 0x7FCFE4
    Push(c, c.eax);  // 004C01F4 push eax
    c.ecx = c.esp + 0x18u;  // 004C01F5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C01F9 push ecx
    W32(c.esp + 0x40u, c.ebx);  // 004C01FA mov [esp+0x40], ebx
    CallAt(c, 0x0011EEC0, 0x004C0203);  // 004C01FE call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 004C0203 add esp, 0x08
    c.ecx = c.esp;  // 004C0206 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004C0208 mov [esp+0x20], esp
    Push(c, c.eax);  // 004C020C push eax
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 004C020D mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D5E0, 0x004C0217);  // 004C0212 call 0x0011D5E0
    Push(c, c.esi);  // 004C0217 push esi
    CallAt(c, R32(0x922C1Cu), 0x004C021E);  // 004C0218 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 004C021E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004C0221 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 004C0225 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x004C022E);  // 004C0229 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004C022E lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 004C0232 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C023F);  // 004C023A call 0x0011D640
    Push(c, 0x29Au);  // 004C023F push 0x29A
    Push(c, c.esi);  // 004C0244 push esi
    CallAt(c, R32(0x922D6Cu), 0x004C024B);  // 004C0245 call [0x00922D6C]
    c.esp = c.esp + 0x8u;  // 004C024B add esp, 0x08
    Push(c, 0x82DDA8u);  // 004C024E push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 004C0253 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004C025C);  // 004C0257 call 0x0011EB50
    c.edi = c.eax;  // 004C025C mov edi, eax
    c.edx = c.esp + 0x20u;  // 004C025E lea edx, [esp+0x20]
    Push(c, c.edx);  // 004C0262 push edx
    c.ecx = c.esp + 0x40u;  // 004C0263 lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, 0x2u);  // 004C0267 mov dword ptr [esp+0x38], 0x02
    CallAt(c, 0x00119E50, 0x004C0274);  // 004C026F call 0x00119E50
    c.ebp = c.eax;  // 004C0274 mov ebp, eax
    Push(c, 0x18u);  // 004C0276 push 0x18
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 004C0278 mov byte ptr [esp+0x38], 0x03
    W32(c.esp + 0x20u, c.esi);  // 004C027D mov [esp+0x20], esi
    CallAt(c, R32(0x922928u), 0x004C0287);  // 004C0281 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004C0287 add esp, 0x04
    W32(c.esp + 0x28u, c.eax);  // 004C028A mov [esp+0x28], eax
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 004C0290 mov byte ptr [esp+0x34], 0x04
    if (ua != ub) {  // 004C0295 jz 0x004C02B1
        c.ecx = c.esp + 0x18u;  // 004C0297 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 004C029B push ecx
        Push(c, c.edi);  // 004C029C push edi
        Push(c, c.ebp);  // 004C029D push ebp
        c.edx = c.esp + 0x28u;  // 004C029E lea edx, [esp+0x28]
        Push(c, c.edx);  // 004C02A2 push edx
        Push(c, 0x4BED20u);  // 004C02A3 push 0x4BED20
        c.ecx = c.eax;  // 004C02A8 mov ecx, eax
        CallAt(c, 0x004E9320, 0x004C02AF);  // 004C02AA call 0x004E9320
        goto loc_004C02B3;  // 004C02AF jmp 0x004C02B3
    }
    c.eax = 0u;  // 004C02B1 xor eax, eax
loc_004C02B3:
    Push(c, c.ebx);  // 004C02B3 push ebx
    Push(c, c.eax);  // 004C02B4 push eax
    Push(c, c.esi);  // 004C02B5 push esi
    Push(c, c.ebx);  // 004C02B6 push ebx
    Push(c, c.ebx);  // 004C02B7 push ebx
    Push(c, c.ebx);  // 004C02B8 push ebx
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 004C02B9 mov byte ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x92216Cu), 0x004C02C4);  // 004C02BE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004C02C4 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 004C02C7 lea ecx, [esp+0x20]
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 004C02CB mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D640, 0x004C02D5);  // 004C02D0 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 004C02D5 lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 004C02D9 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C02E6);  // 004C02E1 call 0x0011D640
    c.eax = 0x6730AE8u;  // 004C02E6 mov eax, 0x6730AE8
    Push(c, c.eax);  // 004C02EB push eax
    Push(c, c.ecx);  // 004C02EC push ecx
    c.eax = c.esp;  // 004C02ED mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004C02EF mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 004C02F3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004C02FA);  // 004C02F5 call 0x0011E570
    c.eax = R32(c.esp + 0x48u);  // 004C02FA mov eax, [esp+0x48]
    Push(c, c.eax);  // 004C02FE push eax
    CallAt(c, 0x0011E4F0, 0x004C0304);  // 004C02FF call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004C0304 add esp, 0x0C
    goto loc_004C01D0;  // 004C0307 jmp 0x004C01D0
}

// BroLvl_tunisia_WaitLoop_4CB7C0 (004CB7C0): a piece of FUN_004cb620 (+0x1A0); the texts death, reached_end_node; calls Scr_EndOnString, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, ScrField_hc904bb71_IsDefined, ScrField_Default_C904BB71, ScrField_IsSet_147BEB00, ScrField_h147beb00, Scr_Wait, BroLvl_tunisia_SetupArrayFieldA22FA6BA; the script interface's 0x922B38, 0x922890, 0x922894; a loop; no return of its own (runs on or jumps on)
void BroLvl_tunisia_WaitLoop_4CB7C0(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ecx);  // 004CB7C0 push ecx
    Push(c, c.ebx);  // 004CB7C1 push ebx
    Push(c, c.esi);  // 004CB7C2 push esi
    c.esi = R32(c.esp + 0x10u);  // 004CB7C3 mov esi, [esp+0x10]
    Push(c, c.edi);  // 004CB7C7 push edi
    Push(c, 0x831F60u);  // 004CB7C8 push 0x831F60
    Push(c, c.ecx);  // 004CB7CD push ecx
    c.eax = c.esp;  // 004CB7CE mov eax, esp
    SetLow8(c.ebx, 0u);  // 004CB7D0 xor bl, bl
    W32(c.eax, c.esi);  // 004CB7D2 mov [eax], esi
    CallAt(c, 0x0011D930, 0x004CB7D9);  // 004CB7D4 call 0x0011D930
    Push(c, c.esi);  // 004CB7D9 push esi
    CallAt(c, 0x0011DB20, 0x004CB7DF);  // 004CB7DA call 0x0011DB20
    c.edi = c.eax;  // 004CB7DF mov edi, eax
    c.esp = c.esp + 0xCu;  // 004CB7E1 add esp, 0x0C
    if (c.edi == 0) {  // 004CB7E6 jnz 0x004CB7ED
        c.edi = 0x922E94u;  // 004CB7E8 mov edi, 0x922E94
    }
    Push(c, 0xD510F90Eu);  // 004CB7ED push 0xD510F90E
    c.ecx = c.edi;  // 004CB7F2 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004CB7F9);  // 004CB7F4 call 0x0011DB70
    if (c.eax == 0) {  // 004CB7FB jnz 0x004CB812
        W32(c.esp + 0x14u, c.eax);  // 004CB7FD mov [esp+0x14], eax
        c.eax = c.esp + 0x14u;  // 004CB801 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004CB805 push eax
        Push(c, 0xD510F90Eu);  // 004CB806 push 0xD510F90E
        c.ecx = c.edi;  // 004CB80B mov ecx, edi
        CallAt(c, 0x00458E10, 0x004CB812);  // 004CB80D call 0x00458E10
    }
    c.ecx = R32(0x922E84u);  // 004CB812 mov ecx, [0x00922E84]
    Push(c, c.ecx);  // 004CB818 push ecx
    W32(c.eax, c.ecx);  // 004CB819 mov [eax], ecx
    c.eax = c.esp;  // 004CB81B mov eax, esp
    c.edx = c.esp + 0x18u;  // 004CB81D lea edx, [esp+0x18]
    Push(c, c.edx);  // 004CB821 push edx
    W32(c.eax, c.esi);  // 004CB822 mov [eax], esi
    CallAt(c, 0x0012E510, 0x004CB829);  // 004CB824 call 0x0012E510
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CB829 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004CB82B add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 004CB830 jz 0x004CB845
        Push(c, c.ecx);  // 004CB832 push ecx
        c.eax = c.esp;  // 004CB833 mov eax, esp
        W32(c.eax, c.esi);  // 004CB835 mov [eax], esi
        CallAt(c, 0x0012E4D0, 0x004CB83C);  // 004CB837 call 0x0012E4D0
        c.ecx = R32(c.eax);  // 004CB83C mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 004CB83E add esp, 0x04
        if (c.ecx != 0) goto loc_004CB857;  // 004CB843 jnz 0x004CB857
    }
    Push(c, 0x83ABFCu);  // 004CB845 push 0x83ABFC
    Push(c, c.ecx);  // 004CB84A push ecx
    c.eax = c.esp;  // 004CB84B mov eax, esp
    W32(c.eax, c.esi);  // 004CB84D mov [eax], esi
    CallAt(c, 0x0011D930, 0x004CB854);  // 004CB84F call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004CB854 add esp, 0x08
loc_004CB857:
    Push(c, c.ecx);  // 004CB857 push ecx
    c.eax = c.esp;  // 004CB858 mov eax, esp
    W32(c.eax, c.esi);  // 004CB85A mov [eax], esi
    c.eax = c.esp + 0x18u;  // 004CB85C lea eax, [esp+0x18]
    Push(c, c.eax);  // 004CB860 push eax
    CallAt(c, 0x0012DA50, 0x004CB866);  // 004CB861 call 0x0012DA50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CB866 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004CB868 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_004CB891;  // 004CB86D jz 0x004CB891
    Push(c, c.ecx);  // 004CB86F push ecx
    c.eax = c.esp;  // 004CB870 mov eax, esp
    W32(c.eax, c.esi);  // 004CB872 mov [eax], esi
    CallAt(c, 0x0012DA10, 0x004CB879);  // 004CB874 call 0x0012DA10
    c.ecx = R32(c.eax);  // 004CB879 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004CB87B add esp, 0x04
    if (c.ecx != 0) goto loc_004CB891;  // 004CB880 jnz 0x004CB891
    Push(c, 0x3F800000u);  // 004CB882 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004CB88C);  // 004CB887 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CB88C add esp, 0x04
    goto loc_004CB857;  // 004CB88F jmp 0x004CB857
loc_004CB891:
    c.ecx = R32(0x921D6Cu);  // 004CB891 mov ecx, [0x00921D6C]
    c.ecx = c.ecx + 0x4E0u;  // 004CB897 add ecx, 0x4E0
    Push(c, c.ecx);  // 004CB89D push ecx
    Push(c, c.ecx);  // 004CB89E push ecx
    c.eax = c.esp;  // 004CB89F mov eax, esp
    c.edx = c.esp + 0x14u;  // 004CB8A1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004CB8A5 push edx
    W32(c.eax, c.esi);  // 004CB8A6 mov [eax], esi
    CallAt(c, 0x004C99D0, 0x004CB8AD);  // 004CB8A8 call 0x004C99D0
    c.edi = R32(c.eax);  // 004CB8AD mov edi, [eax]
    c.esp = c.esp + 0xCu;  // 004CB8AF add esp, 0x0C
    if (c.edi != 0x1u) {  // 004CB8B5 jz 0x004CB8BC
        if (c.edi != 0x2u) goto loc_004CB925;  // 004CB8BA jnz 0x004CB925
    }
    Push(c, c.esi);  // 004CB8BC push esi
    CallAt(c, R32(0x922B38u), 0x004CB8C3);  // 004CB8BD call [0x00922B38]
    x87_push(c, double(F(0x83EAFCu)));  // 004CB8C3 fld [0x0083EAFC]
    c.esp = c.esp + 0x4u;  // 004CB8C9 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004CB8CC fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004CB8CE fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 004CB8D0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004CB955;  // 004CB8D4 jnp 0x004CB955
    if (c.edi == 0x2u) {  // 004CB8D9 jnz 0x004CB900
        Push(c, 0x420C0000u);  // 004CB8DB push 0x420C0000
        Push(c, 0x0u);  // 004CB8E0 push 0x00
        Push(c, c.esi);  // 004CB8E2 push esi
        CallAt(c, R32(0x922890u), 0x004CB8E9);  // 004CB8E3 call [0x00922890]
        c.esp = c.esp + 0xCu;  // 004CB8E9 add esp, 0x0C
        Push(c, 0x3DCCCCCDu);  // 004CB8EC push 0x3DCCCCCD
        SetLow8(c.ebx, 0x1u);  // 004CB8F1 mov bl, 0x01
        CallAt(c, 0x0011E4F0, 0x004CB8F8);  // 004CB8F3 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004CB8F8 add esp, 0x04
        goto loc_004CB857;  // 004CB8FB jmp 0x004CB857
    }
    Push(c, 0x47C35000u);  // 004CB900 push 0x47C35000
    Push(c, 0x0u);  // 004CB905 push 0x00
    Push(c, c.esi);  // 004CB907 push esi
    CallAt(c, R32(0x922890u), 0x004CB90E);  // 004CB908 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 004CB90E add esp, 0x0C
    Push(c, 0x3DCCCCCDu);  // 004CB911 push 0x3DCCCCCD
    SetLow8(c.ebx, 0x1u);  // 004CB916 mov bl, 0x01
    CallAt(c, 0x0011E4F0, 0x004CB91D);  // 004CB918 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CB91D add esp, 0x04
    goto loc_004CB857;  // 004CB920 jmp 0x004CB857
loc_004CB925:
    Push(c, c.esi);  // 004CB925 push esi
    CallAt(c, R32(0x922B38u), 0x004CB92C);  // 004CB926 call [0x00922B38]
    x87_push(c, double(F(0x83EAFCu)));  // 004CB92C fld [0x0083EAFC]
    c.esp = c.esp + 0x4u;  // 004CB932 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004CB935 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004CB937 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 004CB939 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004CB955;  // 004CB93D jp 0x004CB955
    if ((c.ebx & 0xFF) != 0x1u) goto loc_004CB955;  // 004CB942 jnz 0x004CB955
    Push(c, 0x40A00000u);  // 004CB944 push 0x40A00000
    Push(c, c.esi);  // 004CB949 push esi
    CallAt(c, R32(0x922894u), 0x004CB950);  // 004CB94A call [0x00922894]
    c.esp = c.esp + 0x8u;  // 004CB950 add esp, 0x08
    SetLow8(c.ebx, 0u);  // 004CB953 xor bl, bl
loc_004CB955:
    Push(c, 0x3DCCCCCDu);  // 004CB955 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004CB95F);  // 004CB95A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CB95F add esp, 0x04
    goto loc_004CB857;  // 004CB962 jmp 0x004CB857
}

// BroLvl_tunisia_Event5WaitHere_RunOn_4CDCF0 (004CDCF0): the texts targetname, event5_waithere_a, event5_waithere_b, event5_waithere_c; calls ScriptString_FromText, ScriptString_Release, BroLvl_tunisia_FlakDeath, BroLvl_tunisia_Event3TankWait; the script interface's 0x9221D0, 0x92297C, 0x922214, 0x922210; an SEH frame
void BroLvl_tunisia_Event5WaitHere_RunOn_4CDCF0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004CDCF0 push 0xFFFFFFFF
    Push(c, 0x344E2Au);  // 004CDCF2 push 0x344E2A
    c.eax = R32(c.fs_base);  // 004CDCF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004CDCFD push eax
    W32(c.fs_base, c.esp);  // 004CDCFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004CDD05 sub esp, 0x10
    Push(c, c.ebp);  // 004CDD08 push ebp
    Push(c, c.esi);  // 004CDD09 push esi
    Push(c, c.edi);  // 004CDD0A push edi
    Push(c, 0x82DDA8u);  // 004CDD0B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004CDD10 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CDD19);  // 004CDD14 call 0x0011EB50
    Push(c, 0x7FEBECu);  // 004CDD19 push 0x7FEBEC
    c.ecx = c.esp + 0x10u;  // 004CDD1E lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, 0x0u);  // 004CDD22 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x004CDD2F);  // 004CDD2A call 0x0011EB50
    Push(c, 0x0u);  // 004CDD2F push 0x00
    Push(c, 0x0u);  // 004CDD31 push 0x00
    c.eax = c.esp + 0x18u;  // 004CDD33 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004CDD37 push eax
    c.ecx = c.esp + 0x18u;  // 004CDD38 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004CDD3C push ecx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004CDD3D mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221D0u), 0x004CDD48);  // 004CDD42 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004CDD48 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004CDD4B lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 004CDD4F mov esi, eax
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 004CDD51 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x004CDD5B);  // 004CDD56 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004CDD5B lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004CDD5F mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CDD6C);  // 004CDD67 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004CDD6C push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004CDD71 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004CDD7A);  // 004CDD75 call 0x0011EB50
    Push(c, 0x7FEBD8u);  // 004CDD7A push 0x7FEBD8
    c.ecx = c.esp + 0x14u;  // 004CDD7F lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, 0x2u);  // 004CDD83 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011EB50, 0x004CDD90);  // 004CDD8B call 0x0011EB50
    Push(c, 0x0u);  // 004CDD90 push 0x00
    Push(c, 0x0u);  // 004CDD92 push 0x00
    c.edx = c.esp + 0x14u;  // 004CDD94 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004CDD98 push edx
    c.eax = c.esp + 0x1Cu;  // 004CDD99 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004CDD9D push eax
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 004CDD9E mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221D0u), 0x004CDDA9);  // 004CDDA3 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004CDDA9 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004CDDAC lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004CDDB0 mov edi, eax
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 004CDDB2 mov byte ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D640, 0x004CDDBC);  // 004CDDB7 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004CDDBC lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004CDDC0 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CDDCD);  // 004CDDC8 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004CDDCD push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004CDDD2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004CDDDB);  // 004CDDD6 call 0x0011EB50
    Push(c, 0x7FEBC4u);  // 004CDDDB push 0x7FEBC4
    c.ecx = c.esp + 0x18u;  // 004CDDE0 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0x4u);  // 004CDDE4 mov dword ptr [esp+0x28], 0x04
    CallAt(c, 0x0011EB50, 0x004CDDF1);  // 004CDDEC call 0x0011EB50
    Push(c, 0x0u);  // 004CDDF1 push 0x00
    Push(c, 0x0u);  // 004CDDF3 push 0x00
    c.ecx = c.esp + 0x20u;  // 004CDDF5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004CDDF9 push ecx
    c.edx = c.esp + 0x20u;  // 004CDDFA lea edx, [esp+0x20]
    Push(c, c.edx);  // 004CDDFE push edx
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 004CDDFF mov byte ptr [esp+0x34], 0x05
    CallAt(c, R32(0x9221D0u), 0x004CDE0A);  // 004CDE04 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004CDE0A add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004CDE0D lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 004CDE11 mov ebp, eax
    W8(c.esp + 0x24u, uint8_t(0x4u));  // 004CDE13 mov byte ptr [esp+0x24], 0x04
    CallAt(c, 0x0011D640, 0x004CDE1D);  // 004CDE18 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004CDE1D lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004CDE21 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CDE2E);  // 004CDE29 call 0x0011D640
    if (c.esi == 0xFFFFFFFFu) goto loc_004CDEC4;  // 004CDE31 jz 0x004CDEC4
    if (c.edi == 0xFFFFFFFFu) goto loc_004CDEC4;  // 004CDE3A jz 0x004CDEC4
    if (c.ebp == 0xFFFFFFFFu) goto loc_004CDEC4;  // 004CDE43 jz 0x004CDEC4
    Push(c, 0x2u);  // 004CDE45 push 0x02
    Push(c, 0x37FF641Au);  // 004CDE47 push 0x37FF641A
    Push(c, c.esi);  // 004CDE4C push esi
    CallAt(c, R32(0x92297Cu), 0x004CDE53);  // 004CDE4D call [0x0092297C]
    Push(c, 0x2u);  // 004CDE53 push 0x02
    Push(c, 0x37FF641Au);  // 004CDE55 push 0x37FF641A
    Push(c, c.edi);  // 004CDE5A push edi
    CallAt(c, R32(0x92297Cu), 0x004CDE61);  // 004CDE5B call [0x0092297C]
    Push(c, 0x2u);  // 004CDE61 push 0x02
    Push(c, 0x37FF641Au);  // 004CDE63 push 0x37FF641A
    Push(c, c.ebp);  // 004CDE68 push ebp
    CallAt(c, R32(0x92297Cu), 0x004CDE6F);  // 004CDE69 call [0x0092297C]
    c.eax = R32(0x921D6Cu);  // 004CDE6F mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x8F4u);  // 004CDE74 mov ecx, [eax+0x8F4]
    Push(c, c.ecx);  // 004CDE7A push ecx
    CallAt(c, R32(0x922214u), 0x004CDE81);  // 004CDE7B call [0x00922214]
    c.esp = c.esp + 0x28u;  // 004CDE81 add esp, 0x28
    if (c.eax == 0) goto loc_004CDEBF;  // 004CDE86 jz 0x004CDEBF
    c.edx = R32(0x921D6Cu);  // 004CDE88 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x8F4u);  // 004CDE8E mov eax, [edx+0x8F4]
    Push(c, c.eax);  // 004CDE94 push eax
    CallAt(c, R32(0x922210u), 0x004CDE9B);  // 004CDE95 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CDE9B add esp, 0x04
    if (c.eax == 0) goto loc_004CDEBF;  // 004CDEA0 jz 0x004CDEBF
    Push(c, c.ecx);  // 004CDEA2 push ecx
    c.ecx = R32(0x921D6Cu);  // 004CDEA3 mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x8F4u);  // 004CDEA9 mov edx, [ecx+0x8F4]
    c.eax = c.esp;  // 004CDEAF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004CDEB1 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 004CDEB5 mov [eax], edx
    CallAt(c, 0x004CADD0, 0x004CDEBC);  // 004CDEB7 call 0x004CADD0
    c.esp = c.esp + 0x4u;  // 004CDEBC add esp, 0x04
loc_004CDEBF:
    CallAt(c, 0x004BC0C0, 0x004CDEC4);  // 004CDEBF call 0x004BC0C0
loc_004CDEC4:
    c.ecx = R32(c.esp + 0x1Cu);  // 004CDEC4 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 004CDEC8 pop edi
    c.esi = Pop(c);  // 004CDEC9 pop esi
    W32(c.fs_base, c.ecx);  // 004CDECA mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 004CDED1 pop ebp
    c.esp = c.esp + 0x1Cu;  // 004CDED2 add esp, 0x1C
    return Ret(c);  // 004CDED5 ret
}

// BroLvl_tunisia_WaitFramesLoop_4DCD10 (004DCD10): calls Scr_WaitFrames, BroLvl_tunisia_EntFlagD4D42A1D, ScrField_D4D42A1D_TUNISIA, Scr_WaitTill, ScriptString_Copy, BroLvl_tunisia_MuzzleFlashShot, Scr_Wait, FUN_004dc3f0; the script interface's 0x922188, 0x9221A4, 0x9228CC, 0x922B94, 0x922210; a loop
void BroLvl_tunisia_WaitFramesLoop_4DCD10(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 004DCD10 sub esp, 0x1C
    Push(c, c.ebx);  // 004DCD13 push ebx
    Push(c, c.ebp);  // 004DCD14 push ebp
    Push(c, c.esi);  // 004DCD15 push esi
    Push(c, c.edi);  // 004DCD16 push edi
    c.edi = R32(c.esp + 0x30u);  // 004DCD17 mov edi, [esp+0x30]
    Push(c, 0x6730AE8u);  // 004DCD1B push 0x6730AE8
    Push(c, c.edi);  // 004DCD20 push edi
    CallAt(c, R32(0x922188u), 0x004DCD27);  // 004DCD21 call [0x00922188]
    Push(c, 0xA79D83C5u);  // 004DCD27 push 0xA79D83C5
    Push(c, c.edi);  // 004DCD2C push edi
    CallAt(c, R32(0x922188u), 0x004DCD33);  // 004DCD2D call [0x00922188]
    Push(c, 0xBC55CF1Eu);  // 004DCD33 push 0xBC55CF1E
    Push(c, c.edi);  // 004DCD38 push edi
    CallAt(c, R32(0x9221A4u), 0x004DCD3F);  // 004DCD39 call [0x009221A4]
    Push(c, 0x0u);  // 004DCD3F push 0x00
    CallAt(c, 0x0011E540, 0x004DCD46);  // 004DCD41 call 0x0011E540
    Push(c, 0xBC55CF1Eu);  // 004DCD46 push 0xBC55CF1E
    Push(c, c.edi);  // 004DCD4B push edi
    CallAt(c, R32(0x922188u), 0x004DCD52);  // 004DCD4C call [0x00922188]
    c.esp = c.esp + 0x20u;  // 004DCD52 add esp, 0x20
    c.eax = c.esp;  // 004DCD55 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004DCD57 mov [esp+0x34], esp
    c.esi = c.esp + 0x34u;  // 004DCD5B lea esi, [esp+0x34]
    W32(c.eax, c.edi);  // 004DCD5F mov [eax], edi
    CallAt(c, 0x004BAB20, 0x004DCD66);  // 004DCD61 call 0x004BAB20
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004DCD66 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004DCD68 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_004DCD95;  // 004DCD6D jz 0x004DCD95
    Push(c, c.ecx);  // 004DCD6F push ecx
    c.eax = c.esp;  // 004DCD70 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004DCD72 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 004DCD76 mov [eax], edi
    CallAt(c, 0x004BAAD0, 0x004DCD7D);  // 004DCD78 call 0x004BAAD0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004DCD7D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004DCD7F add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_004DCD95;  // 004DCD84 jz 0x004DCD95
    Push(c, 0xA79D83C5u);  // 004DCD86 push 0xA79D83C5
    Push(c, c.edi);  // 004DCD8B push edi
    CallAt(c, R32(0x9221A4u), 0x004DCD92);  // 004DCD8C call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004DCD92 add esp, 0x08
loc_004DCD95:
    c.xmm[0] = X86Xmm{};  // 004DCD95 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83ECD8u));  // 004DCD98 movss xmm1, dword ptr [0x0083ECD8]
    c.esi = R32(c.esp + 0x34u);  // 004DCDA0 mov esi, [esp+0x34]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004DCDA4 movss [esp+0x14], xmm0
    c.ebp = R32(c.esp + 0x14u);  // 004DCDAA mov ebp, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004DCDAE movss [esp+0x18], xmm0
    c.ebx = R32(c.esp + 0x18u);  // 004DCDB4 mov ebx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 004DCDB8 movss [esp+0x1C], xmm1
    goto loc_004DCDC3;  // 004DCDBE jmp 0x004DCDC3
loc_004DCDC0:
    c.xmm[0] = X86Xmm{};  // 004DCDC0 xorps xmm0, xmm0
loc_004DCDC3:
    c.eax = c.esp + 0x20u;  // 004DCDC3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004DCDC7 push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004DCDC8 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004DCDCE movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 004DCDD4 movss xmm0, dword ptr [0x0083ECD8]
    Push(c, c.esi);  // 004DCDDC push esi
    Push(c, c.edi);  // 004DCDDD push edi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004DCDDE movss [esp+0x34], xmm0
    CallAt(c, R32(0x9228CCu), 0x004DCDEA);  // 004DCDE4 call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 004DCDEA add esp, 0x0C
    c.eax = 0x3D70A110u;  // 004DCDED mov eax, 0x3D70A110
    Push(c, c.eax);  // 004DCDF2 push eax
    Push(c, c.ecx);  // 004DCDF3 push ecx
    c.eax = c.esp;  // 004DCDF4 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004DCDF6 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 004DCDFA mov [eax], edi
    CallAt(c, 0x0011E570, 0x004DCE01);  // 004DCDFC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DCE01 add esp, 0x08
loc_004DCE04:
    c.edx = R32(c.esp + 0x1Cu);  // 004DCE04 mov edx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 004DCE08 sub esp, 0x0C
    c.ecx = c.esp;  // 004DCE0B mov ecx, esp
    W32(c.ecx, c.ebp);  // 004DCE0D mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebx);  // 004DCE0F mov [ecx+0x04], ebx
    Push(c, c.ecx);  // 004DCE12 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 004DCE13 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 004DCE16 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 004DCE18 mov [esp+0x44], esp
    Push(c, 0x922E90u);  // 004DCE1C push 0x922E90
    CallAt(c, 0x0011D5E0, 0x004DCE26);  // 004DCE21 call 0x0011D5E0
    Push(c, c.ecx);  // 004DCE26 push ecx
    c.eax = c.esp;  // 004DCE27 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 004DCE29 mov [esp+0x48], esp
    Push(c, c.ecx);  // 004DCE2D push ecx
    W32(c.eax, c.esi);  // 004DCE2E mov [eax], esi
    c.eax = c.esp;  // 004DCE30 mov eax, esp
    W32(c.eax, c.edi);  // 004DCE32 mov [eax], edi
    c.eax = c.esp + 0x48u;  // 004DCE34 lea eax, [esp+0x48]
    W32(c.esp + 0x4Cu, c.esp);  // 004DCE38 mov [esp+0x4C], esp
    Push(c, c.eax);  // 004DCE3C push eax
    CallAt(c, 0x004B69F0, 0x004DCE42);  // 004DCE3D call 0x004B69F0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004DCE42 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 004DCE44 add esp, 0x1C
    if ((c.ecx & 0xFF) == 0) {  // 004DCE49 jnz 0x004DCE5A
        Push(c, 0x3F800000u);  // 004DCE4B push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x004DCE55);  // 004DCE50 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004DCE55 add esp, 0x04
        goto loc_004DCE04;  // 004DCE58 jmp 0x004DCE04
    }
    Push(c, 0x1u);  // 004DCE5A push 0x01
    Push(c, c.esi);  // 004DCE5C push esi
    CallAt(c, R32(0x922B94u), 0x004DCE63);  // 004DCE5D call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 004DCE63 add esp, 0x04
    c.eax = c.esp;  // 004DCE66 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004DCE68 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004DCE6C push ecx
    W32(c.eax, c.esi);  // 004DCE6D mov [eax], esi
    c.eax = c.esp;  // 004DCE6F mov eax, esp
    c.ecx = c.esp + 0x3Cu;  // 004DCE71 lea ecx, [esp+0x3C]
    W32(c.esp + 0x18u, c.esp);  // 004DCE75 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004DCE79 push ecx
    W32(c.eax, c.edi);  // 004DCE7A mov [eax], edi
    CallAt(c, 0x004DC3F0, 0x004DCE81);  // 004DCE7C call 0x004DC3F0
    c.esp = c.esp + 0xCu;  // 004DCE81 add esp, 0x0C
    c.eax = 0x6EE43305u;  // 004DCE84 mov eax, 0x6EE43305
    Push(c, c.eax);  // 004DCE89 push eax
    Push(c, c.ecx);  // 004DCE8A push ecx
    c.eax = c.esp;  // 004DCE8B mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004DCE8D mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 004DCE91 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004DCE98);  // 004DCE93 call 0x0011E570
    Push(c, c.esi);  // 004DCE98 push esi
    CallAt(c, R32(0x922210u), 0x004DCE9F);  // 004DCE99 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 004DCE9F add esp, 0x0C
    if (c.eax != 0) goto loc_004DCDC0;  // 004DCEA4 jnz 0x004DCDC0
    c.edi = Pop(c);  // 004DCEAA pop edi
    c.esi = Pop(c);  // 004DCEAB pop esi
    c.ebp = Pop(c);  // 004DCEAC pop ebp
    c.ebx = Pop(c);  // 004DCEAD pop ebx
    c.esp = c.esp + 0x1Cu;  // 004DCEAE add esp, 0x1C
    return Ret(c);  // 004DCEB1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B659A) { decomp::BroLvl_tunisia__Event7DestroyKubel_WaitLoop_4B659A(ctx); }
DECOMP_FUNC(004BC470) { decomp::BroLvl_tunisia__event3_MGWallShot_WaitFrames_4BC470(ctx); }
DECOMP_FUNC(004BCD40) { decomp::BroLvl_tunisia_Event4Stuka_WaitTill_4BCD40(ctx); }
DECOMP_FUNC(004BE880) { decomp::BroLvl_tunisia_WaitTill_4BE880(ctx); }
DECOMP_FUNC(004BEA00) { decomp::BroLvl_tunisia_WaitTillLoop_4BEA00(ctx); }
DECOMP_FUNC(004C0190) { decomp::BroLvl_tunisia_StopSpawning_WaitTillLoop_4C0190(ctx); }
DECOMP_FUNC(004CB7C0) { decomp::BroLvl_tunisia_WaitLoop_4CB7C0(ctx); }
DECOMP_FUNC(004CDCF0) { decomp::BroLvl_tunisia_Event5WaitHere_RunOn_4CDCF0(ctx); }
DECOMP_FUNC(004DCD10) { decomp::BroLvl_tunisia_WaitFramesLoop_4DCD10(ctx); }
