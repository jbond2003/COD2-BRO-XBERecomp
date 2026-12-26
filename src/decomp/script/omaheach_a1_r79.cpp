// script / OMAHEACH mission section, agent 1 round 79: omaheach level script functions (one per code shape; the functions of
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

// BroLvl_omaha_beach_WaitTill_6953D0 (006953D0): the texts script_origin, rocket_generic; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, Mission_StartThread13D650, Scr_WaitTill; the script interface's 0x922B20, 0x9222F0, 0x9221DC, 0x92226C, 0x922428, 0x922444, 0x922540; an SEH frame
void BroLvl_omaha_beach_WaitTill_6953D0(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 006953D0 push 0xFFFFFFFF
    Push(c, 0x35B95Au);  // 006953D2 push 0x35B95A
    c.eax = R32(c.fs_base);  // 006953D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006953DD push eax
    W32(c.fs_base, c.esp);  // 006953DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 006953E5 sub esp, 0x4C
    Push(c, c.esi);  // 006953E8 push esi
    Push(c, 0x83AB88u);  // 006953E9 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 006953EE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006953F7);  // 006953F2 call 0x0011EB50
    c.eax = R32(c.esp + 0x60u);  // 006953F7 mov eax, [esp+0x60]
    Push(c, c.eax);  // 006953FB push eax
    c.ecx = c.esp + 0x18u;  // 006953FC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00695400 push ecx
    W32(c.esp + 0x60u, 0x0u);  // 00695401 mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x922B20u), 0x0069540F);  // 00695409 call [0x00922B20]
    c.edx = R32(c.eax);  // 0069540F mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 00695411 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 00695415 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 00695418 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 0069541C mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0069541F push 0x00
    c.eax = c.esp + 0x14u;  // 00695421 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00695425 push eax
    c.ecx = c.esp + 0x14u;  // 00695426 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0069542A push ecx
    W32(c.esp + 0x24u, c.edx);  // 0069542B mov [esp+0x24], edx
    CallAt(c, R32(0x9222F0u), 0x00695435);  // 0069542F call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00695435 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00695438 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0069543C mov esi, eax
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0069543E mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069544B);  // 00695446 call 0x0011D640
    Push(c, 0x815DC0u);  // 0069544B push 0x815DC0
    c.ecx = c.esp + 0x8u;  // 00695450 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00695459);  // 00695454 call 0x0011EB50
    Push(c, 0x0u);  // 00695459 push 0x00
    Push(c, 0x0u);  // 0069545B push 0x00
    Push(c, 0x75C3B1BCu);  // 0069545D push 0x75C3B1BC
    c.edx = c.esp + 0x10u;  // 00695462 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00695466 push edx
    Push(c, c.esi);  // 00695467 push esi
    W32(c.esp + 0x6Cu, 0x1u);  // 00695468 mov dword ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x9221DCu), 0x00695476);  // 00695470 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00695476 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00695479 lea ecx, [esp+0x04]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0069547D mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069548A);  // 00695485 call 0x0011D640
    c.eax = c.esp + 0x2Cu;  // 0069548A lea eax, [esp+0x2C]
    Push(c, c.esi);  // 0069548E push esi
    Push(c, c.eax);  // 0069548F push eax
    CallAt(c, R32(0x922B20u), 0x00695496);  // 00695490 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00695496 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 00695498 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069549C mov edx, [eax+0x04]
    c.ecx = R32(0x921FA8u);  // 0069549F mov ecx, [0x00921FA8]
    W32(c.esp + 0x14u, c.edx);  // 006954A5 mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 006954A9 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006954AC push ecx
    c.edx = c.esp + 0x44u;  // 006954AD lea edx, [esp+0x44]
    Push(c, c.edx);  // 006954B1 push edx
    W32(c.esp + 0x20u, c.eax);  // 006954B2 mov [esp+0x20], eax
    CallAt(c, R32(0x922B20u), 0x006954BC);  // 006954B6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006954BC mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 006954BE mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 006954C2 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 006954C5 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 006954C9 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x18u;  // 006954CC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006954D0 push ecx
    c.edx = c.esp + 0x28u;  // 006954D1 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006954D5 push edx
    W32(c.esp + 0x34u, c.eax);  // 006954D6 mov [esp+0x34], eax
    CallAt(c, R32(0x92226Cu), 0x006954E0);  // 006954DA call [0x0092226C]
    x87_push(c, double(F(0x815D58u)));  // 006954E0 fld [0x00815D58]
    c.esp = c.esp + 0x18u;  // 006954E6 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006954E9 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006954EB fstp st0
    if (da > db) {  // 006954ED jbe 0x00695558
        Push(c, c.ecx);  // 006954EF push ecx
        c.ecx = c.esp;  // 006954F0 mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 006954F2 mov [esp+0x08], esp
        Push(c, 0x922E90u);  // 006954F6 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x00695500);  // 006954FB call 0x0011D5E0
        Push(c, c.ecx);  // 00695500 push ecx
        c.eax = c.esp;  // 00695501 mov eax, esp
        W32(c.eax, 0x1u);  // 00695503 mov dword ptr [eax], 0x01
        W32(c.esp + 0xCu, c.esp);  // 00695509 mov [esp+0x0C], esp
        Push(c, c.ecx);  // 0069550D push ecx
        c.eax = c.esp;  // 0069550E mov eax, esp
        W32(c.eax, 0x5u);  // 00695510 mov dword ptr [eax], 0x05
        W32(c.esp + 0x10u, c.esp);  // 00695516 mov [esp+0x10], esp
        Push(c, c.ecx);  // 0069551A push ecx
        c.eax = c.esp;  // 0069551B mov eax, esp
        W32(c.eax, 0xAu);  // 0069551D mov dword ptr [eax], 0x0A
        W32(c.esp + 0x14u, c.esp);  // 00695523 mov [esp+0x14], esp
        Push(c, c.ecx);  // 00695527 push ecx
        c.eax = c.esp;  // 00695528 mov eax, esp
        W32(c.eax, 0x28u);  // 0069552A mov dword ptr [eax], 0x28
        W32(c.esp + 0x18u, c.esp);  // 00695530 mov [esp+0x18], esp
        Push(c, c.ecx);  // 00695534 push ecx
        c.eax = c.esp;  // 00695535 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00695537 mov [esp+0x1C], esp
        Push(c, c.ecx);  // 0069553B push ecx
        W32(c.eax, 0x3u);  // 0069553C mov dword ptr [eax], 0x03
        c.ecx = R32(0x921FA8u);  // 00695542 mov ecx, [0x00921FA8]
        c.eax = c.esp;  // 00695548 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 0069554A mov [esp+0x20], esp
        W32(c.eax, c.ecx);  // 0069554E mov [eax], ecx
        CallAt(c, 0x00145000, 0x00695555);  // 00695550 call 0x00145000
        c.esp = c.esp + 0x1Cu;  // 00695555 add esp, 0x1C
    }
    c.edx = c.esp + 0x38u;  // 00695558 lea edx, [esp+0x38]
    Push(c, c.esi);  // 0069555C push esi
    Push(c, c.edx);  // 0069555D push edx
    CallAt(c, R32(0x922B20u), 0x00695564);  // 0069555E call [0x00922B20]
    c.ecx = R32(c.eax);  // 00695564 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00695566 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069556A mov edx, [eax+0x04]
    Push(c, 0x42C80000u);  // 0069556D push 0x42C80000
    Push(c, 0x43960000u);  // 00695572 push 0x43960000
    W32(c.esp + 0x28u, c.edx);  // 00695577 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0069557B mov eax, [eax+0x08]
    c.ecx = c.esp + 0x24u;  // 0069557E lea ecx, [esp+0x24]
    Push(c, 0x43400000u);  // 00695582 push 0x43400000
    Push(c, c.ecx);  // 00695587 push ecx
    W32(c.esp + 0x34u, c.eax);  // 00695588 mov [esp+0x34], eax
    CallAt(c, R32(0x922428u), 0x00695592);  // 0069558C call [0x00922428]
    c.edx = c.esp + 0x5Cu;  // 00695592 lea edx, [esp+0x5C]
    Push(c, c.esi);  // 00695596 push esi
    Push(c, c.edx);  // 00695597 push edx
    CallAt(c, R32(0x922B20u), 0x0069559E);  // 00695598 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069559E mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 006955A0 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 006955A4 mov edx, [eax+0x04]
    Push(c, 0x44200000u);  // 006955A7 push 0x44200000
    c.ecx = c.esp + 0x44u;  // 006955AC lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006955B0 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 006955B1 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 006955B5 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 006955B8 push 0x40000000
    Push(c, 0x3E800000u);  // 006955BD push 0x3E800000
    W32(c.esp + 0x58u, c.eax);  // 006955C2 mov [esp+0x58], eax
    CallAt(c, R32(0x922444u), 0x006955CC);  // 006955C6 call [0x00922444]
    c.esp = c.esp + 0x30u;  // 006955CC add esp, 0x30
    c.eax = 0x75C3B1BCu;  // 006955CF mov eax, 0x75C3B1BC
    Push(c, c.eax);  // 006955D4 push eax
    Push(c, c.ecx);  // 006955D5 push ecx
    c.eax = c.esp;  // 006955D6 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006955D8 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006955DC mov [eax], esi
    CallAt(c, 0x0011E570, 0x006955E3);  // 006955DE call 0x0011E570
    Push(c, c.esi);  // 006955E3 push esi
    CallAt(c, R32(0x922540u), 0x006955EA);  // 006955E4 call [0x00922540]
    c.ecx = R32(c.esp + 0x5Cu);  // 006955EA mov ecx, [esp+0x5C]
    c.esp = c.esp + 0xCu;  // 006955EE add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 006955F1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006955F8 pop esi
    c.esp = c.esp + 0x58u;  // 006955F9 add esp, 0x58
    return Ret(c);  // 006955FC ret
}

// BroLvl_omaha_beach_WaitNotifyLoop_6965F0 (006965F0): a piece of FUN_006964d0 (+0x120); the texts player_boat_done, player_is_ads, fieldglasses_overlay_fog, r_znear, player_is_not_ads; calls Scr_EndOnString, ScrWait_NotifyName, Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x92248C, 0x922A48, 0x922A50, 0x922A78, 0x922A58, 0x92290C, 0x9228EC, 0x9222E4, 0x92291C; a loop; an SEH frame
void BroLvl_omaha_beach_WaitNotifyLoop_6965F0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006965F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006965F6 push 0xFFFFFFFF
    Push(c, 0x35BAD6u);  // 006965F8 push 0x35BAD6
    Push(c, c.eax);  // 006965FD push eax
    c.eax = R32(0x921F94u);  // 006965FE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 00696603 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0069660A sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 0069660F push esi
    if (ua != 0) {  // 00696610 jz 0x00696617
        c.ecx = c.eax + 0x4u;  // 00696612 lea ecx, [eax+0x04]
        goto loc_00696619;  // 00696615 jmp 0x00696619
    }
    c.ecx = 0u;  // 00696617 xor ecx, ecx
loc_00696619:
    Push(c, 0x815F04u);  // 00696619 push 0x815F04
    Push(c, c.ecx);  // 0069661E push ecx
    c.ecx = R32(c.ecx);  // 0069661F mov ecx, [ecx]
    c.eax = c.esp;  // 00696621 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00696623 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00696627 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0069662E);  // 00696629 call 0x0011D930
    c.edx = c.esp + 0xCu;  // 0069662E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00696632 push edx
    CallAt(c, R32(0x92248Cu), 0x00696639);  // 00696633 call [0x0092248C]
    c.eax = R32(c.eax);  // 00696639 mov eax, [eax]
    c.ecx = R32(0x921F94u);  // 0069663B mov ecx, [0x00921F94]
    W32(c.ecx + 0xA84u, c.eax);  // 00696641 mov [ecx+0xA84], eax
    c.edx = R32(0x921F94u);  // 00696647 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0xA84u);  // 0069664D mov eax, [edx+0xA84]
    Push(c, 0x0u);  // 00696653 push 0x00
    Push(c, c.eax);  // 00696655 push eax
    CallAt(c, R32(0x922A48u), 0x0069665C);  // 00696656 call [0x00922A48]
    c.ecx = R32(0x921F94u);  // 0069665C mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0xA84u);  // 00696662 mov edx, [ecx+0xA84]
    Push(c, 0x0u);  // 00696668 push 0x00
    Push(c, c.edx);  // 0069666A push edx
    CallAt(c, R32(0x922A50u), 0x00696671);  // 0069666B call [0x00922A50]
    c.eax = R32(0x921F94u);  // 00696671 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0xA84u);  // 00696676 mov ecx, [eax+0xA84]
    Push(c, 0x0u);  // 0069667C push 0x00
    Push(c, c.ecx);  // 0069667E push ecx
    CallAt(c, R32(0x922A78u), 0x00696685);  // 0069667F call [0x00922A78]
    c.edx = R32(0x921F94u);  // 00696685 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0xA84u);  // 0069668B mov eax, [edx+0xA84]
    Push(c, 0x0u);  // 00696691 push 0x00
    Push(c, c.eax);  // 00696693 push eax
    CallAt(c, R32(0x922A58u), 0x0069669A);  // 00696694 call [0x00922A58]
    c.ecx = R32(0x921F94u);  // 0069669A mov ecx, [0x00921F94]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xA1Cu)));  // 006966A0 mov al, byte ptr [ecx+0xA1C]
    c.esp = c.esp + 0x2Cu;  // 006966A6 add esp, 0x2C
    if ((c.eax & 0xFF) == 0) goto loc_00696807;  // 006966AB jz 0x00696807
    c.esi = c.esi | 0xFFFFFFFFu;  // 006966B1 or esi, 0xFFFFFFFF
loc_006966B4:
    Push(c, 0x80EFECu);  // 006966B4 push 0x80EFEC
    Push(c, c.ecx);  // 006966B9 push ecx
    c.ecx = R32(c.ecx + 0x4u);  // 006966BA mov ecx, [ecx+0x04]
    c.eax = c.esp;  // 006966BD mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006966BF mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006966C3 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006966CA);  // 006966C5 call 0x0011E750
    Push(c, 0x3F800000u);  // 006966CA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006966D4);  // 006966CF call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006966D4 mov eax, [0x00921F94]
    c.eax = c.eax + 0xA84u;  // 006966D9 add eax, 0xA84
    Push(c, 0x41C80000u);  // 006966DE push 0x41C80000
    Push(c, c.eax);  // 006966E3 push eax
    CallAt(c, R32(0x92290Cu), 0x006966EA);  // 006966E4 call [0x0092290C]
    c.edx = R32(0x921F94u);  // 006966EA mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0xA84u);  // 006966F0 mov eax, [edx+0xA84]
    Push(c, 0xFFu);  // 006966F6 push 0xFF
    Push(c, c.eax);  // 006966FB push eax
    CallAt(c, R32(0x922A78u), 0x00696702);  // 006966FC call [0x00922A78]
    c.esp = c.esp + 0x1Cu;  // 00696702 add esp, 0x1C
    Push(c, 0x815EE8u);  // 00696705 push 0x815EE8
    c.ecx = c.esp + 0x8u;  // 0069670A lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00696713);  // 0069670E call 0x0011EB50
    c.eax = R32(0x921F94u);  // 00696713 mov eax, [0x00921F94]
    Push(c, 0x1E0u);  // 00696718 push 0x1E0
    Push(c, 0x280u);  // 0069671D push 0x280
    c.ecx = c.esp + 0xCu;  // 00696722 lea ecx, [esp+0x0C]
    c.eax = c.eax + 0xA84u;  // 00696726 add eax, 0xA84
    Push(c, c.ecx);  // 0069672B push ecx
    Push(c, c.eax);  // 0069672C push eax
    W32(c.esp + 0x28u, 0x0u);  // 0069672D mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9228ECu), 0x0069673B);  // 00696735 call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 0069673B add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0069673E lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 00696742 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0069674B);  // 00696746 call 0x0011D640
    Push(c, 0x815EE4u);  // 0069674B push 0x815EE4
    Push(c, 0x83C35Cu);  // 00696750 push 0x83C35C
    CallAt(c, R32(0x9222E4u), 0x0069675B);  // 00696755 call [0x009222E4]
    c.eax = R32(0x921F94u);  // 0069675B mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 00696760 add esp, 0x08
    if (c.eax != 0) {  // 00696765 jz 0x0069676C
        c.ecx = c.eax + 0x4u;  // 00696767 lea ecx, [eax+0x04]
        goto loc_0069676E;  // 0069676A jmp 0x0069676E
    }
    c.ecx = 0u;  // 0069676C xor ecx, ecx
loc_0069676E:
    c.edx = R32(c.ecx);  // 0069676E mov edx, [ecx]
    Push(c, 0x80EFD8u);  // 00696770 push 0x80EFD8
    Push(c, c.ecx);  // 00696775 push ecx
    c.eax = c.esp;  // 00696776 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00696778 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0069677C mov [eax], edx
    CallAt(c, 0x0011E750, 0x00696783);  // 0069677E call 0x0011E750
    c.eax = R32(0x921F94u);  // 00696783 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0xA84u);  // 00696788 mov ecx, [eax+0xA84]
    Push(c, 0x0u);  // 0069678E push 0x00
    Push(c, c.ecx);  // 00696790 push ecx
    CallAt(c, R32(0x922A78u), 0x00696797);  // 00696791 call [0x00922A78]
    c.esp = c.esp + 0x10u;  // 00696797 add esp, 0x10
    Push(c, 0x815EE8u);  // 0069679A push 0x815EE8
    c.ecx = c.esp + 0xCu;  // 0069679F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006967A8);  // 006967A3 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006967A8 mov eax, [0x00921F94]
    Push(c, 0x1E0u);  // 006967AD push 0x1E0
    Push(c, 0x280u);  // 006967B2 push 0x280
    c.edx = c.esp + 0x10u;  // 006967B7 lea edx, [esp+0x10]
    c.eax = c.eax + 0xA84u;  // 006967BB add eax, 0xA84
    Push(c, c.edx);  // 006967C0 push edx
    Push(c, c.eax);  // 006967C1 push eax
    W32(c.esp + 0x28u, 0x1u);  // 006967C2 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9228ECu), 0x006967D0);  // 006967CA call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 006967D0 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006967D3 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 006967D7 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006967E0);  // 006967DB call 0x0011D640
    Push(c, 0x839724u);  // 006967E0 push 0x839724
    Push(c, 0x83C35Cu);  // 006967E5 push 0x83C35C
    CallAt(c, R32(0x9222E4u), 0x006967F0);  // 006967EA call [0x009222E4]
    c.ecx = R32(0x921F94u);  // 006967F0 mov ecx, [0x00921F94]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xA1Cu)));  // 006967F6 mov al, byte ptr [ecx+0xA1C]
    c.esp = c.esp + 0x8u;  // 006967FC add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_006966B4;  // 00696801 jnz 0x006966B4
loc_00696807:
    c.ecx = c.ecx + 0xA84u;  // 00696807 add ecx, 0xA84
    Push(c, c.ecx);  // 0069680D push ecx
    CallAt(c, R32(0x92291Cu), 0x00696814);  // 0069680E call [0x0092291C]
    c.ecx = R32(c.esp + 0x14u);  // 00696814 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00696818 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 0069681B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00696822 pop esi
    c.esp = c.esp + 0x18u;  // 00696823 add esp, 0x18
    return Ret(c);  // 00696826 ret
}

// BroLvl_omaha_beach_GrenadeGuy88Plume_WaitLoop_69C380 (0069C380): the texts node_grenade_guy_target, stand, origin_2nd_88_plume; calls ScriptString_FromRep, ScriptString_FromText, BroLvl_omaheach_Call, Scr_Wait, ScriptString_Equals, Mission_CallPickTeamParams2_Undef, ScriptString_Release, BroLvl_omaheach_EndOn_DoDamage; the script interface's 0x922188, 0x922D14, 0x922234, 0x922600, 0x9221C4, 0x922B20, 0x922D24; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_GrenadeGuy88Plume_WaitLoop_69C380(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 0069C380 push 0xFFFFFFFF
    Push(c, 0x35C1B4u);  // 0069C382 push 0x35C1B4
    c.eax = R32(c.fs_base);  // 0069C387 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069C38D push eax
    W32(c.fs_base, c.esp);  // 0069C38E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x74u;  // 0069C395 sub esp, 0x74
    Push(c, c.ebp);  // 0069C398 push ebp
    Push(c, c.esi);  // 0069C399 push esi
    c.esi = R32(c.esp + 0x90u);  // 0069C39A mov esi, [esp+0x90]
    Push(c, c.edi);  // 0069C3A1 push edi
    Push(c, 0x6730AE8u);  // 0069C3A2 push 0x6730AE8
    Push(c, c.esi);  // 0069C3A7 push esi
    CallAt(c, R32(0x922188u), 0x0069C3AE);  // 0069C3A8 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0069C3AE add esp, 0x08
    Push(c, 0x0u);  // 0069C3B1 push 0x00
    c.ecx = c.esp + 0x10u;  // 0069C3B3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5D0, 0x0069C3BC);  // 0069C3B7 call 0x0011D5D0
    Push(c, 0x1u);  // 0069C3BC push 0x01
    Push(c, c.esi);  // 0069C3BE push esi
    W32(c.esp + 0x90u, 0x0u);  // 0069C3BF mov dword ptr [esp+0x90], 0x00
    CallAt(c, R32(0x922D14u), 0x0069C3D0);  // 0069C3CA call [0x00922D14]
    c.esp = c.esp + 0x4u;  // 0069C3D0 add esp, 0x04
    c.ecx = c.esp;  // 0069C3D3 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0069C3D5 mov [esp+0x1C], esp
    Push(c, 0x81680Cu);  // 0069C3D9 push 0x81680C
    CallAt(c, 0x0011EB50, 0x0069C3E3);  // 0069C3DE call 0x0011EB50
    Push(c, c.ecx);  // 0069C3E3 push ecx
    c.eax = c.esp;  // 0069C3E4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0069C3E6 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0069C3EA mov [eax], esi
    CallAt(c, 0x0069C070, 0x0069C3F1);  // 0069C3EC call 0x0069C070
    c.eax = R32(0x921F94u);  // 0069C3F1 mov eax, [0x00921F94]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x974u)));  // 0069C3F6 mov cl, byte ptr [eax+0x974]
    c.esp = c.esp + 0x8u;  // 0069C3FC add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_0069C62B;  // 0069C401 jnz 0x0069C62B
    goto loc_0069C410;  // 0069C407 jmp 0x0069C410
loc_0069C410:
    Push(c, 0x9u);  // 0069C410 push 0x09
    Push(c, 0x6u);  // 0069C412 push 0x06
    CallAt(c, R32(0x922234u), 0x0069C41A);  // 0069C414 call [0x00922234]
    c.esp = c.esp + 0x4u;  // 0069C41A add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0069C41D cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0069C421 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0069C42B);  // 0069C426 call 0x0011E4F0
    c.ecx = R32(0x921F94u);  // 0069C42B mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x7F8u);  // 0069C431 mov eax, [ecx+0x7F8]
    c.edx = c.esp + 0x10u;  // 0069C437 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0069C43B push edx
    Push(c, c.eax);  // 0069C43C push eax
    CallAt(c, R32(0x922600u), 0x0069C443);  // 0069C43D call [0x00922600]
    c.eax = c.esp + 0x18u;  // 0069C443 lea eax, [esp+0x18]
    Push(c, 0x83680Cu);  // 0069C447 push 0x83680C
    Push(c, c.eax);  // 0069C44C push eax
    CallAt(c, 0x0011D7C0, 0x0069C452);  // 0069C44D call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 0069C452 add esp, 0x14
    if ((c.eax & 0xFF) != 0) {  // 0069C457 jz 0x0069C557
        Push(c, 0xD2u);  // 0069C45D push 0xD2
        Push(c, 0xFFFFFF2Eu);  // 0069C462 push 0xFFFFFF2E
        CallAt(c, R32(0x922234u), 0x0069C46D);  // 0069C467 call [0x00922234]
        Push(c, 0xB4u);  // 0069C46D push 0xB4
        Push(c, 0xFFFFFF2Eu);  // 0069C472 push 0xFFFFFF2E
        c.edi = c.eax;  // 0069C477 mov edi, eax
        CallAt(c, R32(0x922234u), 0x0069C47F);  // 0069C479 call [0x00922234]
        c.esp = c.esp + 0x10u;  // 0069C47F add esp, 0x10
        Push(c, 0x8167F8u);  // 0069C482 push 0x8167F8
        c.ecx = c.esp + 0x14u;  // 0069C487 lea ecx, [esp+0x14]
        c.ebp = c.eax;  // 0069C48B mov ebp, eax
        CallAt(c, 0x0011EB50, 0x0069C492);  // 0069C48D call 0x0011EB50
        Push(c, 0x0u);  // 0069C492 push 0x00
        Push(c, 0x0u);  // 0069C494 push 0x00
        Push(c, 0x0u);  // 0069C496 push 0x00
        c.xmm[0].f[0] = float(int32_t(c.ebp));  // 0069C498 cvtsi2ss xmm0, ebp
        c.ecx = c.esp + 0x1Cu;  // 0069C49C lea ecx, [esp+0x1C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0069C4A0 movss [esp+0x20], xmm0
        Push(c, 0xD786B4Cu);  // 0069C4A6 push 0xD786B4C
        c.xmm[0].f[0] = float(int32_t(c.edi));  // 0069C4AB cvtsi2ss xmm0, edi
        Push(c, c.ecx);  // 0069C4AF push ecx
        W8(c.esp + 0x9Cu, uint8_t(0x1u));  // 0069C4B0 mov byte ptr [esp+0x9C], 0x01
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0069C4B8 movss [esp+0x64], xmm0
        CallAt(c, R32(0x9221C4u), 0x0069C4C4);  // 0069C4BE call [0x009221C4]
        Push(c, c.eax);  // 0069C4C4 push eax
        c.edx = c.esp + 0x80u;  // 0069C4C5 lea edx, [esp+0x80]
        Push(c, c.edx);  // 0069C4CC push edx
        CallAt(c, R32(0x922B20u), 0x0069C4D3);  // 0069C4CD call [0x00922B20]
        c.ecx = R32(c.eax);  // 0069C4D3 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0069C4D5 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0069C4D8 mov eax, [eax+0x08]
        W32(c.esp + 0x3Cu, c.ecx);  // 0069C4DB mov [esp+0x3C], ecx
        LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 0069C4DF movss xmm2, dword ptr [esp+0x3C]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x6Cu));  // 0069C4E5 addss xmm2, [esp+0x6C]
        W32(c.esp + 0x40u, c.edx);  // 0069C4EB mov [esp+0x40], edx
        LoadSS(c, 0, R32(c.esp + 0x40u));  // 0069C4EF movss xmm0, dword ptr [esp+0x40]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 0069C4F5 addss xmm0, [esp+0x30]
        c.esp = c.esp + 0x10u;  // 0069C4FB add esp, 0x10
        W32(c.esp + 0x34u, c.eax);  // 0069C4FE mov [esp+0x34], eax
        LoadSS(c, 1, R32(c.esp + 0x34u));  // 0069C502 movss xmm1, dword ptr [esp+0x34]
        W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 0069C508 movss [esp+0x38], xmm2
        c.edx = R32(c.esp + 0x38u);  // 0069C50E mov edx, [esp+0x38]
        c.ecx = c.esp;  // 0069C512 mov ecx, esp
        W32(c.ecx, c.edx);  // 0069C514 mov [ecx], edx
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0069C516 movss [esp+0x3C], xmm0
        c.eax = R32(c.esp + 0x3Cu);  // 0069C51C mov eax, [esp+0x3C]
        W32(c.ecx + 0x4u, c.eax);  // 0069C520 mov [ecx+0x04], eax
        Push(c, c.ecx);  // 0069C523 push ecx
        W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0069C524 movss [esp+0x44], xmm1
        c.edx = R32(c.esp + 0x44u);  // 0069C52A mov edx, [esp+0x44]
        c.eax = c.esp;  // 0069C52E mov eax, esp
        W32(c.ecx + 0x8u, c.edx);  // 0069C530 mov [ecx+0x08], edx
        W32(c.esp + 0x2Cu, c.esp);  // 0069C533 mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 0069C537 mov [eax], esi
        CallAt(c, 0x00148C90, 0x0069C53E);  // 0069C539 call 0x00148C90
        c.esp = c.esp + 0x10u;  // 0069C53E add esp, 0x10
        c.ecx = c.esp + 0x10u;  // 0069C541 lea ecx, [esp+0x10]
        W8(c.esp + 0x88u, uint8_t(0x0u));  // 0069C545 mov byte ptr [esp+0x88], 0x00
        CallAt(c, 0x0011D640, 0x0069C552);  // 0069C54D call 0x0011D640
        goto loc_0069C617;  // 0069C552 jmp 0x0069C617
    }
    Push(c, 0x82u);  // 0069C557 push 0x82
    Push(c, 0xFFFFFF7Eu);  // 0069C55C push 0xFFFFFF7E
    CallAt(c, R32(0x922234u), 0x0069C567);  // 0069C561 call [0x00922234]
    Push(c, 0x8Cu);  // 0069C567 push 0x8C
    Push(c, 0xFFFFFF74u);  // 0069C56C push 0xFFFFFF74
    c.edi = c.eax;  // 0069C571 mov edi, eax
    CallAt(c, R32(0x922234u), 0x0069C579);  // 0069C573 call [0x00922234]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0069C579 cvtsi2ss xmm0, eax
    c.eax = R32(0x921FA8u);  // 0069C57D mov eax, [0x00921FA8]
    Push(c, c.eax);  // 0069C582 push eax
    c.ecx = c.esp + 0x88u;  // 0069C583 lea ecx, [esp+0x88]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0069C58A movss [esp+0x2C], xmm0
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0069C590 cvtsi2ss xmm0, edi
    Push(c, c.ecx);  // 0069C594 push ecx
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0069C595 movss [esp+0x74], xmm0
    CallAt(c, R32(0x922B20u), 0x0069C5A1);  // 0069C59B call [0x00922B20]
    c.edx = R32(c.eax);  // 0069C5A1 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0069C5A3 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 0069C5A6 mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 0069C5AA mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 0069C5AD movss xmm2, dword ptr [esp+0x50]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x74u));  // 0069C5B3 addss xmm2, [esp+0x74]
    W32(c.esp + 0x54u, c.ecx);  // 0069C5B9 mov [esp+0x54], ecx
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 0069C5BD movss xmm1, dword ptr [esp+0x54]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x30u));  // 0069C5C3 addss xmm1, [esp+0x30]
    W32(c.esp + 0x58u, c.edx);  // 0069C5C9 mov [esp+0x58], edx
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0069C5CD movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EE38u));  // 0069C5D3 addss xmm0, [0x0083EE38]
    c.esp = c.esp + 0xCu;  // 0069C5DB add esp, 0x0C
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 0069C5DE movss [esp+0x50], xmm2
    c.ecx = R32(c.esp + 0x50u);  // 0069C5E4 mov ecx, [esp+0x50]
    c.eax = c.esp;  // 0069C5E8 mov eax, esp
    W32(c.eax, c.ecx);  // 0069C5EA mov [eax], ecx
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0069C5EC movss [esp+0x54], xmm1
    c.edx = R32(c.esp + 0x54u);  // 0069C5F2 mov edx, [esp+0x54]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0069C5F6 movss [esp+0x58], xmm0
    c.ecx = R32(c.esp + 0x58u);  // 0069C5FC mov ecx, [esp+0x58]
    W32(c.eax + 0x4u, c.edx);  // 0069C600 mov [eax+0x04], edx
    Push(c, c.ecx);  // 0069C603 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0069C604 mov [eax+0x08], ecx
    c.eax = c.esp;  // 0069C607 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0069C609 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 0069C60D mov [eax], esi
    CallAt(c, 0x00148C90, 0x0069C614);  // 0069C60F call 0x00148C90
    c.esp = c.esp + 0x10u;  // 0069C614 add esp, 0x10
loc_0069C617:
    c.edx = R32(0x921F94u);  // 0069C617 mov edx, [0x00921F94]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x974u)));  // 0069C61D mov al, byte ptr [edx+0x974]
    if ((c.eax & 0xFF) == 0) goto loc_0069C410;  // 0069C625 jz 0x0069C410
loc_0069C62B:
    Push(c, 0x0u);  // 0069C62B push 0x00
    Push(c, c.esi);  // 0069C62D push esi
    CallAt(c, R32(0x922D14u), 0x0069C634);  // 0069C62E call [0x00922D14]
    Push(c, 0x0u);  // 0069C634 push 0x00
    Push(c, c.esi);  // 0069C636 push esi
    CallAt(c, R32(0x922D24u), 0x0069C63D);  // 0069C637 call [0x00922D24]
    c.esp = c.esp + 0xCu;  // 0069C63D add esp, 0x0C
    c.eax = c.esp;  // 0069C640 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0069C642 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0069C646 mov [eax], esi
    CallAt(c, 0x006980F0, 0x0069C64D);  // 0069C648 call 0x006980F0
    x86_trap(c, 0x69C64D, "int3"); } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // 0069C64D int3
}

// BroLvl_omaha_beach_PlayShellIncoming_Wait_69D010 (0069D010): the texts interior, shell_incoming_muffled, shell_incoming; calls ScrField_ambient_IsDefined, ScrIface_Jump9E8, Wad_Call52BD10, ScriptString_Equals, ScriptString_Release, ScriptString_FromText, Scr_Wait; the script interface's 0x92222C, 0x9221DC; an SEH frame
void BroLvl_omaha_beach_PlayShellIncoming_Wait_69D010(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0069D010 push 0xFFFFFFFF
    Push(c, 0x35C314u);  // 0069D012 push 0x35C314
    c.eax = R32(c.fs_base);  // 0069D017 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069D01D push eax
    W32(c.fs_base, c.esp);  // 0069D01E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0069D025 sub esp, 0x08
    Push(c, c.ebx);  // 0069D028 push ebx
    Push(c, c.esi);  // 0069D029 push esi
    W32(c.esp + 0x8u, 0x0u);  // 0069D02A mov dword ptr [esp+0x08], 0x00
    c.eax = R32(0x922EC0u);  // 0069D032 mov eax, [0x00922EC0]
    Push(c, c.edi);  // 0069D037 push edi
    c.edi = R32(c.esp + 0x28u);  // 0069D038 mov edi, [esp+0x28]
    if (c.edi == c.eax) {  // 0069D03E jnz 0x0069D04E
        Push(c, 0x3u);  // 0069D040 push 0x03
        CallAt(c, R32(0x92222Cu), 0x0069D048);  // 0069D042 call [0x0092222C]
        c.edi = c.eax;  // 0069D048 mov edi, eax
        c.esp = c.esp + 0x4u;  // 0069D04A add esp, 0x04
        c.edi = c.edi + 1u;  // 0069D04D inc edi
    }
    c.ecx = R32(0x921F94u);  // 0069D04E mov ecx, [0x00921F94]
    if (c.ecx != 0) {  // 0069D056 jz 0x0069D05D
        c.ecx = c.ecx + 0x4u;  // 0069D058 add ecx, 0x04
        goto loc_0069D05F;  // 0069D05B jmp 0x0069D05F
    }
    c.ecx = 0u;  // 0069D05D xor ecx, ecx
loc_0069D05F:
    Push(c, c.ecx);  // 0069D05F push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0069D060 mov [esp+0x2C], esp
    c.ecx = R32(c.ecx);  // 0069D064 mov ecx, [ecx]
    c.eax = c.esp;  // 0069D066 mov eax, esp
    c.edx = c.esp + 0x2Cu;  // 0069D068 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0069D06C push edx
    W32(c.eax, c.ecx);  // 0069D06D mov [eax], ecx
    CallAt(c, 0x00191A30, 0x0069D074);  // 0069D06F call 0x00191A30
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0069D074 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0069D076 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0069D0CA;  // 0069D07B jz 0x0069D0CA
    c.eax = R32(0x921F94u);  // 0069D07D mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x4u);  // 0069D082 mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 0069D085 push ecx
    CallAt(c, 0x0011DB20, 0x0069D08B);  // 0069D086 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0069D08B add esp, 0x04
    if (c.eax == 0) {  // 0069D090 jnz 0x0069D097
        c.eax = 0x922E94u;  // 0069D092 mov eax, 0x922E94
    }
    c.edx = c.esp + 0x10u;  // 0069D097 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0069D09B push edx
    c.ecx = c.eax + 0xCu;  // 0069D09C lea ecx, [eax+0x0C]
    CallAt(c, 0x0011CDA0, 0x0069D0A4);  // 0069D09F call 0x0011CDA0
    Push(c, 0x816A4Cu);  // 0069D0A4 push 0x816A4C
    Push(c, c.eax);  // 0069D0A9 push eax
    W32(c.esp + 0x24u, 0x0u);  // 0069D0AA mov dword ptr [esp+0x24], 0x00
    W32(c.esp + 0x14u, 0x1u);  // 0069D0B2 mov dword ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D7C0, 0x0069D0BF);  // 0069D0BA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0069D0BF add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0069D0CA;  // 0069D0C4 jz 0x0069D0CA
    SetLow8(c.ebx, 0x1u);  // 0069D0C6 mov bl, 0x01
    goto loc_0069D0CC;  // 0069D0C8 jmp 0x0069D0CC
loc_0069D0CA:
    SetLow8(c.ebx, 0u);  // 0069D0CA xor bl, bl
loc_0069D0CC:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xCu)));  // 0069D0CC mov al, byte ptr [esp+0x0C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0069D0D0 or esi, 0xFFFFFFFF
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.esp + 0x1Cu, c.esi);  // 0069D0D5 mov [esp+0x1C], esi
    if ((ua & ub) != 0) {  // 0069D0D9 jz 0x0069D0E4
        c.ecx = c.esp + 0x10u;  // 0069D0DB lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x0069D0E4);  // 0069D0DF call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) {  // 0069D0E6 jz 0x0069D193
        c.ecx = c.esp + 0x28u;  // 0069D0EC lea ecx, [esp+0x28]
        Push(c, 0x816A58u);  // 0069D0F0 push 0x816A58
        CallAt(c, 0x0011EB50, 0x0069D0FA);  // 0069D0F5 call 0x0011EB50
        if (c.edi == 0x1u) {  // 0069D0FD jnz 0x0069D133
            c.ecx = R32(c.esp + 0x24u);  // 0069D0FF mov ecx, [esp+0x24]
            Push(c, 0x0u);  // 0069D103 push 0x00
            Push(c, 0x0u);  // 0069D105 push 0x00
            Push(c, 0x0u);  // 0069D107 push 0x00
            c.eax = c.esp + 0x34u;  // 0069D109 lea eax, [esp+0x34]
            Push(c, c.eax);  // 0069D10D push eax
            Push(c, c.ecx);  // 0069D10E push ecx
            W32(c.esp + 0x30u, c.edi);  // 0069D10F mov [esp+0x30], edi
            CallAt(c, R32(0x9221DCu), 0x0069D119);  // 0069D113 call [0x009221DC]
            c.esp = c.esp + 0x14u;  // 0069D119 add esp, 0x14
            c.ecx = c.esp + 0x28u;  // 0069D11C lea ecx, [esp+0x28]
            W32(c.esp + 0x1Cu, c.esi);  // 0069D120 mov [esp+0x1C], esi
            CallAt(c, 0x0011D640, 0x0069D129);  // 0069D124 call 0x0011D640
            Push(c, 0x3F51EB86u);  // 0069D129 push 0x3F51EB86
            goto loc_0069D25A;  // 0069D12E jmp 0x0069D25A
        }
        if (c.edi == 0x2u) {  // 0069D136 jnz 0x0069D16C
            c.eax = R32(c.esp + 0x24u);  // 0069D138 mov eax, [esp+0x24]
            Push(c, 0x0u);  // 0069D13C push 0x00
            Push(c, 0x0u);  // 0069D13E push 0x00
            Push(c, 0x0u);  // 0069D140 push 0x00
            c.edx = c.esp + 0x34u;  // 0069D142 lea edx, [esp+0x34]
            Push(c, c.edx);  // 0069D146 push edx
            Push(c, c.eax);  // 0069D147 push eax
            W32(c.esp + 0x30u, c.edi);  // 0069D148 mov [esp+0x30], edi
            CallAt(c, R32(0x9221DCu), 0x0069D152);  // 0069D14C call [0x009221DC]
            c.esp = c.esp + 0x14u;  // 0069D152 add esp, 0x14
            c.ecx = c.esp + 0x28u;  // 0069D155 lea ecx, [esp+0x28]
            W32(c.esp + 0x1Cu, c.esi);  // 0069D159 mov [esp+0x1C], esi
            CallAt(c, 0x0011D640, 0x0069D162);  // 0069D15D call 0x0011D640
            Push(c, 0x3ED70A3Eu);  // 0069D162 push 0x3ED70A3E
            goto loc_0069D25A;  // 0069D167 jmp 0x0069D25A
        }
        c.edx = R32(c.esp + 0x24u);  // 0069D16C mov edx, [esp+0x24]
        Push(c, 0x0u);  // 0069D170 push 0x00
        Push(c, 0x0u);  // 0069D172 push 0x00
        Push(c, 0x0u);  // 0069D174 push 0x00
        c.ecx = c.esp + 0x34u;  // 0069D176 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0069D17A push ecx
        Push(c, c.edx);  // 0069D17B push edx
        W32(c.esp + 0x30u, 0x3u);  // 0069D17C mov dword ptr [esp+0x30], 0x03
        CallAt(c, R32(0x9221DCu), 0x0069D18A);  // 0069D184 call [0x009221DC]
        c.ecx = c.esp + 0x3Cu;  // 0069D18A lea ecx, [esp+0x3C]
        goto loc_0069D249;  // 0069D18E jmp 0x0069D249
    }
    ua = c.edi; ub = 0x1u;
    Push(c, 0x816454u);  // 0069D196 push 0x816454
    if (ua == ub) {  // 0069D19B jnz 0x0069D1DB
        c.ecx = c.esp + 0x2Cu;  // 0069D19D lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x0069D1A6);  // 0069D1A1 call 0x0011EB50
        c.ecx = R32(c.esp + 0x24u);  // 0069D1A6 mov ecx, [esp+0x24]
        Push(c, 0x0u);  // 0069D1AA push 0x00
        Push(c, 0x0u);  // 0069D1AC push 0x00
        Push(c, 0x0u);  // 0069D1AE push 0x00
        c.eax = c.esp + 0x34u;  // 0069D1B0 lea eax, [esp+0x34]
        Push(c, c.eax);  // 0069D1B4 push eax
        Push(c, c.ecx);  // 0069D1B5 push ecx
        W32(c.esp + 0x30u, 0x4u);  // 0069D1B6 mov dword ptr [esp+0x30], 0x04
        CallAt(c, R32(0x9221DCu), 0x0069D1C4);  // 0069D1BE call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0069D1C4 add esp, 0x14
        c.ecx = c.esp + 0x28u;  // 0069D1C7 lea ecx, [esp+0x28]
        W32(c.esp + 0x1Cu, c.esi);  // 0069D1CB mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0069D1D4);  // 0069D1CF call 0x0011D640
        Push(c, 0x3F51EB86u);  // 0069D1D4 push 0x3F51EB86
        goto loc_0069D25A;  // 0069D1D9 jmp 0x0069D25A
    }
    if (c.edi == 0x2u) {  // 0069D1DE jnz 0x0069D21E
        c.ecx = c.esp + 0x2Cu;  // 0069D1E0 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x0069D1E9);  // 0069D1E4 call 0x0011EB50
        c.eax = R32(c.esp + 0x24u);  // 0069D1E9 mov eax, [esp+0x24]
        Push(c, 0x0u);  // 0069D1ED push 0x00
        Push(c, 0x0u);  // 0069D1EF push 0x00
        Push(c, 0x0u);  // 0069D1F1 push 0x00
        c.edx = c.esp + 0x34u;  // 0069D1F3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0069D1F7 push edx
        Push(c, c.eax);  // 0069D1F8 push eax
        W32(c.esp + 0x30u, 0x5u);  // 0069D1F9 mov dword ptr [esp+0x30], 0x05
        CallAt(c, R32(0x9221DCu), 0x0069D207);  // 0069D201 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0069D207 add esp, 0x14
        c.ecx = c.esp + 0x28u;  // 0069D20A lea ecx, [esp+0x28]
        W32(c.esp + 0x1Cu, c.esi);  // 0069D20E mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0069D217);  // 0069D212 call 0x0011D640
        Push(c, 0x3ED70A3Eu);  // 0069D217 push 0x3ED70A3E
        goto loc_0069D25A;  // 0069D21C jmp 0x0069D25A
    }
    c.ecx = c.esp + 0x10u;  // 0069D21E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069D227);  // 0069D222 call 0x0011EB50
    c.edx = R32(c.esp + 0x24u);  // 0069D227 mov edx, [esp+0x24]
    Push(c, 0x0u);  // 0069D22B push 0x00
    Push(c, 0x0u);  // 0069D22D push 0x00
    Push(c, 0x0u);  // 0069D22F push 0x00
    c.ecx = c.esp + 0x18u;  // 0069D231 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0069D235 push ecx
    Push(c, c.edx);  // 0069D236 push edx
    W32(c.esp + 0x30u, 0x6u);  // 0069D237 mov dword ptr [esp+0x30], 0x06
    CallAt(c, R32(0x9221DCu), 0x0069D245);  // 0069D23F call [0x009221DC]
    c.ecx = c.esp + 0x20u;  // 0069D245 lea ecx, [esp+0x20]
loc_0069D249:
    c.esp = c.esp + 0x14u;  // 0069D249 add esp, 0x14
    W32(c.esp + 0x1Cu, c.esi);  // 0069D24C mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0069D255);  // 0069D250 call 0x0011D640
    Push(c, 0x3FA66666u);  // 0069D255 push 0x3FA66666
loc_0069D25A:
    CallAt(c, 0x0011E4F0, 0x0069D25F);  // 0069D25A call 0x0011E4F0
    c.ecx = R32(c.esp + 0x18u);  // 0069D25F mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 0069D263 add esp, 0x04
    c.edi = Pop(c);  // 0069D266 pop edi
    c.esi = Pop(c);  // 0069D267 pop esi
    W32(c.fs_base, c.ecx);  // 0069D268 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069D26F pop ebx
    c.esp = c.esp + 0x14u;  // 0069D270 add esp, 0x14
    return Ret(c);  // 0069D273 ret
}

// BroLvl_omaha_beach_AboveBarricadeEnemies_WaitLoop_6A0F40 (006A0F40): a piece of BroLvl_omaha_beach_AboveBarricadeEnemies (+0x1E0); the texts objective_complete_5, barricade_dust, dust_ceiling_lg, dust_ceiling_md, dust_ceiling_sm; calls Scr_EndOnString, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, ScriptString_FromRep, ScriptString_SetText, DynArray_Resize, Scr_Wait; the script interface's 0x92222C, 0x922B20, 0x922268, 0x9221DC, 0x922230; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_AboveBarricadeEnemies_WaitLoop_6A0F40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 006A0F40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006A0F46 push 0xFFFFFFFF
    Push(c, 0x35C756u);  // 006A0F48 push 0x35C756
    Push(c, c.eax);  // 006A0F4D push eax
    c.eax = R32(0x921F94u);  // 006A0F4E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006A0F53 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 006A0F5A sub esp, 0x44
    Push(c, c.ebx);  // 006A0F5D push ebx
    Push(c, c.ebp);  // 006A0F5E push ebp
    c.ebx = 0u;  // 006A0F5F xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 006A0F63 push esi
    Push(c, c.edi);  // 006A0F64 push edi
    if (ua != ub) {  // 006A0F65 jz 0x006A0F6C
        c.ecx = c.eax + 0x4u;  // 006A0F67 lea ecx, [eax+0x04]
        goto loc_006A0F6E;  // 006A0F6A jmp 0x006A0F6E
    }
    c.ecx = 0u;  // 006A0F6C xor ecx, ecx
loc_006A0F6E:
    Push(c, 0x815CC4u);  // 006A0F6E push 0x815CC4
    Push(c, c.ecx);  // 006A0F73 push ecx
    c.ecx = R32(c.ecx);  // 006A0F74 mov ecx, [ecx]
    c.eax = c.esp;  // 006A0F76 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006A0F78 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006A0F7C mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006A0F83);  // 006A0F7E call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006A0F83 add esp, 0x08
    W32(c.esp + 0x18u, c.ebx);  // 006A0F86 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006A0F8A mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006A0F8E mov [esp+0x20], ebx
    Push(c, 0x816F10u);  // 006A0F92 push 0x816F10
    c.ecx = c.esp + 0x18u;  // 006A0F97 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.ebx);  // 006A0F9B mov [esp+0x60], ebx
    CallAt(c, 0x0011EB50, 0x006A0FA4);  // 006A0F9F call 0x0011EB50
    Push(c, c.ebx);  // 006A0FA4 push ebx
    c.edx = c.esp + 0x1Cu;  // 006A0FA5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006A0FA9 push edx
    c.eax = 0xD786B4Cu;  // 006A0FAA mov eax, 0xD786B4C
    Push(c, c.eax);  // 006A0FAF push eax
    c.eax = c.esp + 0x20u;  // 006A0FB0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006A0FB4 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 006A0FB5 mov byte ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011F5D0, 0x006A0FBF);  // 006A0FBA call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A0FBF add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006A0FC2 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 006A0FC6 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x006A0FCF);  // 006A0FCA call 0x0011D640
    Push(c, c.ebx);  // 006A0FCF push ebx
    c.ecx = c.esp + 0x14u;  // 006A0FD0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x006A0FD9);  // 006A0FD4 call 0x0011D5D0
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 006A0FD9 mov byte ptr [esp+0x5C], 0x02
    c.edi = c.edi;  // 006A0FDE mov edi, edi
loc_006A0FE0:
    if (int32_t(R32(c.esp + 0x20u)) <= int32_t(c.ebx)) goto loc_006A1131;  // 006A0FE4 jle 0x006A1131
    c.edi = 0u;  // 006A0FEA xor edi, edi
    c.esi = 0x1u;  // 006A0FEC mov esi, 0x01
loc_006A0FF1:
    Push(c, 0x2u);  // 006A0FF1 push 0x02
    CallAt(c, R32(0x92222Cu), 0x006A0FF9);  // 006A0FF3 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 006A0FF9 add esp, 0x04
    if (c.eax == c.ebx) {  // 006A0FFE jnz 0x006A1007
        Push(c, 0x7F6134u);  // 006A1000 push 0x7F6134
        goto loc_006A1018;  // 006A1005 jmp 0x006A1018
    }
    if (c.eax == 0x1u) {  // 006A100A jnz 0x006A1013
        Push(c, 0x7F6124u);  // 006A100C push 0x7F6124
        goto loc_006A1018;  // 006A1011 jmp 0x006A1018
    }
    Push(c, 0x7F6114u);  // 006A1013 push 0x7F6114
loc_006A1018:
    c.ecx = c.esp + 0x14u;  // 006A1018 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x006A1021);  // 006A101C call 0x0011DD20
    c.eax = R32(c.esp + 0x20u);  // 006A1021 mov eax, [esp+0x20]
    c.ebp = c.esi - 0x1u;  // 006A1025 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 006A102A jnb 0x006A1035
        c.ecx = R32(c.esp + 0x18u);  // 006A102C mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 006A1030 lea eax, [edi+ecx*1]
        goto loc_006A1049;  // 006A1033 jmp 0x006A1049
    }
    c.edx = c.esi + 0x3u;  // 006A1035 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A1038 push edx
    Push(c, c.esi);  // 006A1039 push esi
    c.ecx = c.esp + 0x20u;  // 006A103A lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A1043);  // 006A103E call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006A1043 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 006A1047 add eax, edi
loc_006A1049:
    c.ecx = R32(c.eax);  // 006A1049 mov ecx, [eax]
    Push(c, c.ecx);  // 006A104B push ecx
    c.edx = c.esp + 0x40u;  // 006A104C lea edx, [esp+0x40]
    Push(c, c.edx);  // 006A1050 push edx
    CallAt(c, R32(0x922B20u), 0x006A1057);  // 006A1051 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A1057 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 006A1059 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006A105D mov edx, [eax+0x04]
    c.ecx = R32(0x921F94u);  // 006A1060 mov ecx, [0x00921F94]
    W32(c.esp + 0x30u, c.edx);  // 006A1066 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 006A106A mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.eax);  // 006A106D mov [esp+0x34], eax
    c.edx = R32(c.ecx + 0x7F8u);  // 006A1071 mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 006A1077 push edx
    c.eax = c.esp + 0x54u;  // 006A1078 lea eax, [esp+0x54]
    Push(c, c.eax);  // 006A107C push eax
    CallAt(c, R32(0x922B20u), 0x006A1083);  // 006A107D call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A1083 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 006A1085 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 006A1089 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 006A108C mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 006A1090 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 006A1093 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006A1097 push ecx
    c.edx = c.esp + 0x44u;  // 006A1098 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006A109C push edx
    W32(c.esp + 0x50u, c.eax);  // 006A109D mov [esp+0x50], eax
    CallAt(c, R32(0x922268u), 0x006A10A7);  // 006A10A1 call [0x00922268]
    x87_push(c, double(F(0x83EBF4u)));  // 006A10A7 fld [0x0083EBF4]
    c.esp = c.esp + 0x18u;  // 006A10AD add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006A10B0 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006A10B2 fstp st0
    if (da > db) {  // 006A10B4 jbe 0x006A10BD
        c.eax = 0x1u;  // 006A10B6 mov eax, 0x01
        goto loc_006A10BF;  // 006A10BB jmp 0x006A10BF
    }
    c.eax = 0u;  // 006A10BD xor eax, eax
loc_006A10BF:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006A10BF cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006A10CA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006A111E;  // 006A10CE jnp 0x006A111E
    if (c.ebp < R32(c.esp + 0x20u)) {  // 006A10D4 jnb 0x006A10DE
        c.eax = R32(c.esp + 0x18u);  // 006A10D6 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 006A10DA add eax, edi
        goto loc_006A10F3;  // 006A10DC jmp 0x006A10F3
    }
    c.ecx = c.esi + 0x3u;  // 006A10DE lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A10E1 push ecx
    Push(c, c.esi);  // 006A10E2 push esi
    c.ecx = c.esp + 0x20u;  // 006A10E3 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A10EC);  // 006A10E7 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 006A10EC mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 006A10F0 lea eax, [edi+edx*1]
loc_006A10F3:
    c.edx = R32(c.eax);  // 006A10F3 mov edx, [eax]
    Push(c, c.ebx);  // 006A10F5 push ebx
    Push(c, c.ebx);  // 006A10F6 push ebx
    Push(c, c.ebx);  // 006A10F7 push ebx
    c.ecx = c.esp + 0x1Cu;  // 006A10F8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006A10FC push ecx
    Push(c, c.edx);  // 006A10FD push edx
    CallAt(c, R32(0x9221DCu), 0x006A1104);  // 006A10FE call [0x009221DC]
    Push(c, 0x3F000000u);  // 006A1104 push 0x3F000000
    CallAt(c, R32(0x922230u), 0x006A110F);  // 006A1109 call [0x00922230]
    FstpF(c, c.esp + 0x14u);  // 006A110F fstp [esp+0x14]
    c.esp = c.esp + 0x14u;  // 006A1113 add esp, 0x14
    CallAt(c, 0x0011E4F0, 0x006A111B);  // 006A1116 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006A111B add esp, 0x04
loc_006A111E:
    c.ecx = R32(c.esp + 0x20u);  // 006A111E mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 006A1122 inc esi
    c.eax = c.esi - 0x1u;  // 006A1123 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006A1126 add edi, 0x04
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_006A0FF1;  // 006A112B jl 0x006A0FF1
loc_006A1131:
    Push(c, 0x3F800000u);  // 006A1131 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006A113B);  // 006A1136 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006A113B add esp, 0x04
    goto loc_006A0FE0;  // 006A113E jmp 0x006A0FE0
}

// BroLvl_omaha_beach_EndMortarGrenade_WaitLoop_6A1150 (006A1150): the texts grenade, end_mortar; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_Wait, DynArray_Resize, Scr_HashName; the script interface's 0x922188, 0x922B20, 0x92226C, 0x9225D4, 0x922DF4, 0x922D14, 0x92268C, 0x9221A4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_EndMortarGrenade_WaitLoop_6A1150(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 006A1150 push 0xFFFFFFFF
    Push(c, 0x35C770u);  // 006A1152 push 0x35C770
    c.eax = R32(c.fs_base);  // 006A1157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A115D push eax
    W32(c.fs_base, c.esp);  // 006A115E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 006A1165 sub esp, 0x48
    Push(c, c.ebx);  // 006A1168 push ebx
    c.ebx = R32(c.esp + 0x5Cu);  // 006A1169 mov ebx, [esp+0x5C]
    Push(c, c.ebp);  // 006A116D push ebp
    Push(c, c.esi);  // 006A116E push esi
    Push(c, c.edi);  // 006A116F push edi
    Push(c, 0x1CC41165u);  // 006A1170 push 0x1CC41165
    Push(c, c.ebx);  // 006A1175 push ebx
    CallAt(c, R32(0x922188u), 0x006A117C);  // 006A1176 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006A117C add esp, 0x08
    c.ebp = 0u;  // 006A117F xor ebp, ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 006A1181 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 006A1185 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 006A1189 mov [esp+0x24], ebp
    LoadSS(c, 0, R32(0x816F20u));  // 006A118D movss xmm0, dword ptr [0x00816F20]
    c.esi = R32(c.esp + 0x70u);  // 006A1195 mov esi, [esp+0x70]
    c.edi = R32(c.esp + 0x6Cu);  // 006A1199 mov edi, [esp+0x6C]
    W32(c.esp + 0x60u, c.ebp);  // 006A119D mov [esp+0x60], ebp
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006A11A1 movss [esp+0x10], xmm0
    goto loc_006A11B0;  // 006A11A7 jmp 0x006A11B0
loc_006A11B0:
    Push(c, 0x82B690u);  // 006A11B0 push 0x82B690
    c.ecx = c.esp + 0x6Cu;  // 006A11B5 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x006A11BE);  // 006A11B9 call 0x0011EB50
    Push(c, c.ebp);  // 006A11BE push ebp
    c.eax = c.esp + 0x20u;  // 006A11BF lea eax, [esp+0x20]
    Push(c, c.eax);  // 006A11C3 push eax
    c.eax = 0xA106E9BDu;  // 006A11C4 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006A11C9 push eax
    c.ecx = c.esp + 0x74u;  // 006A11CA lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 006A11CE push ecx
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 006A11CF mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011F5D0, 0x006A11D9);  // 006A11D4 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A11D9 add esp, 0x10
    c.ecx = c.esp + 0x68u;  // 006A11DC lea ecx, [esp+0x68]
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 006A11E0 mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x0011D640, 0x006A11EA);  // 006A11E5 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 006A11EA mov eax, [esp+0x24]
    if (c.eax == c.ebp) {  // 006A11F0 jnz 0x006A1201
        Push(c, 0x3F000000u);  // 006A11F2 push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x006A11FC);  // 006A11F7 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006A11FC add esp, 0x04
        goto loc_006A11B0;  // 006A11FF jmp 0x006A11B0
    }
    if (int32_t(c.eax) <= 0) goto loc_006A135D;  // 006A1203 jle 0x006A135D
    c.edx = R32(c.esp + 0x10u);  // 006A1209 mov edx, [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 006A120D mov [esp+0x14], edx
loc_006A1211:
    c.eax = c.esp + 0x40u;  // 006A1211 lea eax, [esp+0x40]
    Push(c, c.ebx);  // 006A1215 push ebx
    Push(c, c.eax);  // 006A1216 push eax
    CallAt(c, R32(0x922B20u), 0x006A121D);  // 006A1217 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A121D mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 006A121F mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 006A1223 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 006A1226 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 006A122A mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.eax);  // 006A122D mov [esp+0x38], eax
    c.eax = R32(c.esp + 0x2Cu);  // 006A1231 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 006A1235 add esp, 0x08
    if (c.ebp < c.eax) {  // 006A123A jnb 0x006A1245
        c.ecx = R32(c.esp + 0x1Cu);  // 006A123C mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.ebp * 4;  // 006A1240 lea eax, [ecx+ebp*4]
        goto loc_006A125D;  // 006A1243 jmp 0x006A125D
    }
    c.eax = c.ebp + 0x1u;  // 006A1245 lea eax, [ebp+0x01]
    c.edx = c.eax + 0x3u;  // 006A1248 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006A124B push edx
    Push(c, c.eax);  // 006A124C push eax
    c.ecx = c.esp + 0x24u;  // 006A124D lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006A1256);  // 006A1251 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006A1256 mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebp * 4;  // 006A125A lea eax, [eax+ebp*4]
loc_006A125D:
    c.ecx = R32(c.eax);  // 006A125D mov ecx, [eax]
    Push(c, c.ecx);  // 006A125F push ecx
    c.edx = c.esp + 0x50u;  // 006A1260 lea edx, [esp+0x50]
    Push(c, c.edx);  // 006A1264 push edx
    CallAt(c, R32(0x922B20u), 0x006A126B);  // 006A1265 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A126B mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 006A126D mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006A1271 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 006A1274 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 006A1278 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 006A127B lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006A127F push ecx
    c.edx = c.esp + 0x40u;  // 006A1280 lea edx, [esp+0x40]
    Push(c, c.edx);  // 006A1284 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 006A1285 mov [esp+0x4C], eax
    CallAt(c, R32(0x92226Cu), 0x006A128F);  // 006A1289 call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x24u)));  // 006A128F fld [esp+0x24]
    c.esp = c.esp + 0x10u;  // 006A1293 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006A1296 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006A1298 fstp st0
    if (da > db) {  // 006A129A jbe 0x006A12A3
        c.eax = 0x1u;  // 006A129C mov eax, 0x01
        goto loc_006A12A5;  // 006A12A1 jmp 0x006A12A5
    }
    c.eax = 0u;  // 006A12A3 xor eax, eax
loc_006A12A5:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006A12A5 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006A12B0 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006A12B4 jnp 0x006A1350
        c.eax = R32(0x8CF300u);  // 006A12BA mov eax, [0x008CF300]
        Push(c, 0x3E4CCCCDu);  // 006A12BF push 0x3E4CCCCD
        Push(c, c.eax);  // 006A12C4 push eax
        Push(c, c.edi);  // 006A12C5 push edi
        CallAt(c, R32(0x9225D4u), 0x006A12CC);  // 006A12C6 call [0x009225D4]
        c.ecx = R32(0x8CF300u);  // 006A12CC mov ecx, [0x008CF300]
        Push(c, 0x3E4CCCCDu);  // 006A12D2 push 0x3E4CCCCD
        Push(c, c.ecx);  // 006A12D7 push ecx
        Push(c, c.esi);  // 006A12D8 push esi
        CallAt(c, R32(0x9225D4u), 0x006A12DF);  // 006A12D9 call [0x009225D4]
        Push(c, 0x43000000u);  // 006A12DF push 0x43000000
        Push(c, c.edi);  // 006A12E4 push edi
        CallAt(c, R32(0x922DF4u), 0x006A12EB);  // 006A12E5 call [0x00922DF4]
        Push(c, 0x43000000u);  // 006A12EB push 0x43000000
        Push(c, c.esi);  // 006A12F0 push esi
        CallAt(c, R32(0x922DF4u), 0x006A12F7);  // 006A12F1 call [0x00922DF4]
        Push(c, 0x0u);  // 006A12F7 push 0x00
        Push(c, c.edi);  // 006A12F9 push edi
        CallAt(c, R32(0x922D14u), 0x006A1300);  // 006A12FA call [0x00922D14]
        Push(c, 0x0u);  // 006A1300 push 0x00
        Push(c, c.esi);  // 006A1302 push esi
        CallAt(c, R32(0x922D14u), 0x006A1309);  // 006A1303 call [0x00922D14]
        c.edx = R32(0x921F94u);  // 006A1309 mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0x7F8u);  // 006A130F mov eax, [edx+0x7F8]
        Push(c, c.eax);  // 006A1315 push eax
        Push(c, c.edi);  // 006A1316 push edi
        CallAt(c, R32(0x92268Cu), 0x006A131D);  // 006A1317 call [0x0092268C]
        c.ecx = R32(0x921F94u);  // 006A131D mov ecx, [0x00921F94]
        c.edx = R32(c.ecx + 0x7F8u);  // 006A1323 mov edx, [ecx+0x7F8]
        c.esp = c.esp + 0x40u;  // 006A1329 add esp, 0x40
        Push(c, c.edx);  // 006A132C push edx
        Push(c, c.esi);  // 006A132D push esi
        CallAt(c, R32(0x92268Cu), 0x006A1334);  // 006A132E call [0x0092268C]
        c.eax = c.esp + 0x20u;  // 006A1334 lea eax, [esp+0x20]
        Push(c, 0x815DB4u);  // 006A1338 push 0x815DB4
        Push(c, c.eax);  // 006A133D push eax
        CallAt(c, 0x0011D890, 0x006A1343);  // 006A133E call 0x0011D890
        c.ecx = R32(c.eax);  // 006A1343 mov ecx, [eax]
        Push(c, c.ecx);  // 006A1345 push ecx
        Push(c, c.ebx);  // 006A1346 push ebx
        CallAt(c, R32(0x9221A4u), 0x006A134D);  // 006A1347 call [0x009221A4]
        c.esp = c.esp + 0x18u;  // 006A134D add esp, 0x18
    }
    c.eax = R32(c.esp + 0x24u);  // 006A1350 mov eax, [esp+0x24]
    c.ebp = c.ebp + 1u;  // 006A1354 inc ebp
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_006A1211;  // 006A1357 jl 0x006A1211
loc_006A135D:
    Push(c, 0x3F000000u);  // 006A135D push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006A1367);  // 006A1362 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006A1367 add esp, 0x04
    c.ebp = 0u;  // 006A136A xor ebp, ebp
    goto loc_006A11B0;  // 006A136C jmp 0x006A11B0
}

// BroLvl_omaha_beach_Event8bHedgerowFlank_WaitNotifyLoop_6A2A00 (006A2A00): the texts near_flank, trigger, ***EVENT 8b - HEDGEROWS/FLANK***, flank_done, axis; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, ScrCall_SendGameMessageBoldCStr_LIBEATOR, Scr_Wait, Scr_HashName, DynArray_Resize, Scr_Free; the script interface's 0x9221C4, 0x9221A4, 0x922540, 0x9223D0; a loop; an SEH frame
void BroLvl_omaha_beach_Event8bHedgerowFlank_WaitNotifyLoop_6A2A00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A2A00 push 0xFFFFFFFF
    Push(c, 0x35C8E0u);  // 006A2A02 push 0x35C8E0
    c.eax = R32(c.fs_base);  // 006A2A07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A2A0D push eax
    W32(c.fs_base, c.esp);  // 006A2A0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006A2A15 sub esp, 0x14
    Push(c, c.ebp);  // 006A2A18 push ebp
    Push(c, c.esi);  // 006A2A19 push esi
    Push(c, c.edi);  // 006A2A1A push edi
    Push(c, 0x81705Cu);  // 006A2A1B push 0x81705C
    c.ecx = c.esp + 0x10u;  // 006A2A20 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006A2A29);  // 006A2A24 call 0x0011EB50
    c.ebp = 0u;  // 006A2A29 xor ebp, ebp
    Push(c, c.ebp);  // 006A2A2B push ebp
    Push(c, c.ebp);  // 006A2A2C push ebp
    Push(c, c.ebp);  // 006A2A2D push ebp
    c.eax = c.esp + 0x18u;  // 006A2A2E lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006A2A32 push 0xD786B4C
    Push(c, c.eax);  // 006A2A37 push eax
    W32(c.esp + 0x3Cu, c.ebp);  // 006A2A38 mov [esp+0x3C], ebp
    CallAt(c, R32(0x9221C4u), 0x006A2A42);  // 006A2A3C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A2A42 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006A2A45 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 006A2A49 mov esi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006A2A4B mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A2A58);  // 006A2A53 call 0x0011D640
    Push(c, 0x83AA58u);  // 006A2A58 push 0x83AA58
    Push(c, c.ecx);  // 006A2A5D push ecx
    c.eax = c.esp;  // 006A2A5E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006A2A60 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 006A2A64 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006A2A6B);  // 006A2A66 call 0x0011E750
    Push(c, 0x817038u);  // 006A2A6B push 0x817038
    CallAt(c, 0x005B45B0, 0x006A2A75);  // 006A2A70 call 0x005B45B0
    Push(c, 0x40400000u);  // 006A2A75 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006A2A7F);  // 006A2A7A call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006A2A7F mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006A2A84 add esp, 0x10
    if (c.eax != c.ebp) {  // 006A2A89 jz 0x006A2A90
        c.esi = c.eax + 0x4u;  // 006A2A8B lea esi, [eax+0x04]
        goto loc_006A2A92;  // 006A2A8E jmp 0x006A2A92
    }
    c.esi = 0u;  // 006A2A90 xor esi, esi
loc_006A2A92:
    c.ecx = c.esp + 0xCu;  // 006A2A92 lea ecx, [esp+0x0C]
    Push(c, 0x81702Cu);  // 006A2A96 push 0x81702C
    Push(c, c.ecx);  // 006A2A9B push ecx
    CallAt(c, 0x0011D890, 0x006A2AA1);  // 006A2A9C call 0x0011D890
    c.eax = R32(c.eax);  // 006A2AA1 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006A2AA3 mov ecx, [esi]
    Push(c, c.eax);  // 006A2AA5 push eax
    Push(c, c.ecx);  // 006A2AA6 push ecx
    CallAt(c, R32(0x9221A4u), 0x006A2AAD);  // 006A2AA7 call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006A2AAD mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0xA44u);  // 006A2AB2 mov ecx, [eax+0xA44]
    c.edx = 0u;  // 006A2AB8 xor edx, edx
    c.esp = c.esp + 0x10u;  // 006A2ABA add esp, 0x10
    c.esi = 0u;  // 006A2ABD xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006A2AC1 setnle dl
    c.ecx = c.edx;  // 006A2AC4 mov ecx, edx
    if (c.ecx == c.ebp) goto loc_006A2B1B;  // 006A2AC8 jz 0x006A2B1B
    c.ebx = c.ebx;  // 006A2ACA lea ebx, [ebx]
loc_006A2AD0:
    c.edi = c.eax + 0xA3Cu;  // 006A2AD0 lea edi, [eax+0xA3C]
    if (c.esi < R32(c.edi + 0x8u)) {  // 006A2AD9 jnb 0x006A2AE2
        c.eax = R32(c.edi);  // 006A2ADB mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 006A2ADD lea eax, [eax+esi*4]
        goto loc_006A2AF6;  // 006A2AE0 jmp 0x006A2AF6
    }
    c.eax = c.esi + 0x1u;  // 006A2AE2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006A2AE5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006A2AE8 push ecx
    Push(c, c.eax);  // 006A2AE9 push eax
    c.ecx = c.edi;  // 006A2AEA mov ecx, edi
    CallAt(c, 0x00015A90, 0x006A2AF1);  // 006A2AEC call 0x00015A90
    c.edx = R32(c.edi);  // 006A2AF1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 006A2AF3 lea eax, [edx+esi*4]
loc_006A2AF6:
    c.eax = R32(c.eax);  // 006A2AF6 mov eax, [eax]
    Push(c, c.eax);  // 006A2AF8 push eax
    CallAt(c, R32(0x922540u), 0x006A2AFF);  // 006A2AF9 call [0x00922540]
    c.eax = R32(0x921F94u);  // 006A2AFF mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0xA44u);  // 006A2B04 mov ecx, [eax+0xA44]
    c.esp = c.esp + 0x4u;  // 006A2B0A add esp, 0x04
    c.edx = 0u;  // 006A2B0D xor edx, edx
    c.esi = c.esi + 1u;  // 006A2B0F inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006A2B12 setl dl
    c.ecx = c.edx;  // 006A2B15 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_006A2AD0;  // 006A2B19 jnz 0x006A2AD0
loc_006A2B1B:
    W32(c.esp + 0x14u, c.ebp);  // 006A2B1B mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 006A2B1F mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 006A2B23 mov [esp+0x1C], ebp
    Push(c, 0x83208Cu);  // 006A2B27 push 0x83208C
    c.ecx = c.esp + 0x14u;  // 006A2B2C lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, 0x1u);  // 006A2B30 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011EB50, 0x006A2B3D);  // 006A2B38 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 006A2B3D lea eax, [esp+0x10]
    Push(c, c.eax);  // 006A2B41 push eax
    c.ecx = c.esp + 0x18u;  // 006A2B42 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006A2B46 push ecx
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 006A2B47 mov byte ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9223D0u), 0x006A2B52);  // 006A2B4C call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 006A2B52 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006A2B55 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 006A2B59 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D640, 0x006A2B63);  // 006A2B5E call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 006A2B63 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 006A2B67 xor eax, eax
    c.esi = 0u;  // 006A2B69 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006A2B6D setnle al
    if (c.eax == c.ebp) goto loc_006A2BAC;  // 006A2B72 jz 0x006A2BAC
loc_006A2B74:
    if (c.esi >= c.ecx) {  // 006A2B76 jb 0x006A2B89
        c.eax = c.esi + 0x1u;  // 006A2B78 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006A2B7B lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006A2B7E push ecx
        Push(c, c.eax);  // 006A2B7F push eax
        c.ecx = c.esp + 0x1Cu;  // 006A2B80 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x006A2B89);  // 006A2B84 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 006A2B89 mov edx, [esp+0x14]
    c.eax = c.edx + c.esi * 4;  // 006A2B8D lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 006A2B90 mov eax, [eax]
    Push(c, c.eax);  // 006A2B92 push eax
    CallAt(c, R32(0x922540u), 0x006A2B99);  // 006A2B93 call [0x00922540]
    c.ecx = R32(c.esp + 0x20u);  // 006A2B99 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 006A2B9D add esp, 0x04
    c.esi = c.esi + 1u;  // 006A2BA0 inc esi
    c.eax = 0u;  // 006A2BA1 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006A2BA5 setl al
    if (c.eax != c.ebp) goto loc_006A2B74;  // 006A2BAA jnz 0x006A2B74
loc_006A2BAC:
    c.eax = R32(c.esp + 0x14u);  // 006A2BAC mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006A2BB2 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 006A2BBA jz 0x006A2BC5
        Push(c, c.eax);  // 006A2BBC push eax
        CallAt(c, 0x002F5E10, 0x006A2BC2);  // 006A2BBD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A2BC2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 006A2BC5 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 006A2BC9 pop edi
    c.esi = Pop(c);  // 006A2BCA pop esi
    W32(c.fs_base, c.ecx);  // 006A2BCB mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 006A2BD2 pop ebp
    c.esp = c.esp + 0x20u;  // 006A2BD3 add esp, 0x20
    return Ret(c);  // 006A2BD6 ret
}

// BroLvl_omaha_beach_NearSchool_WaitNotifyLoop_6A43F0 (006A43F0): the texts near_school, trigger, area_courtyard, axis; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, DynArray_Resize, Scr_Wait, Scr_Free; the script interface's 0x9221C4, 0x9223D0, 0x922210, 0x922530, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_omaha_beach_NearSchool_WaitNotifyLoop_6A43F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A43F0 push 0xFFFFFFFF
    Push(c, 0x35CAACu);  // 006A43F2 push 0x35CAAC
    c.eax = R32(c.fs_base);  // 006A43F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A43FD push eax
    W32(c.fs_base, c.esp);  // 006A43FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006A4405 sub esp, 0x14
    Push(c, c.ebx);  // 006A4408 push ebx
    Push(c, c.ebp);  // 006A4409 push ebp
    Push(c, c.esi);  // 006A440A push esi
    Push(c, c.edi);  // 006A440B push edi
    Push(c, 0x817278u);  // 006A440C push 0x817278
    c.ecx = c.esp + 0x14u;  // 006A4411 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A441A);  // 006A4415 call 0x0011EB50
    c.ebp = 0u;  // 006A441A xor ebp, ebp
    Push(c, c.ebp);  // 006A441C push ebp
    Push(c, c.ebp);  // 006A441D push ebp
    Push(c, c.ebp);  // 006A441E push ebp
    c.eax = c.esp + 0x1Cu;  // 006A441F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006A4423 push 0xD786B4C
    Push(c, c.eax);  // 006A4428 push eax
    W32(c.esp + 0x40u, c.ebp);  // 006A4429 mov [esp+0x40], ebp
    CallAt(c, R32(0x9221C4u), 0x006A4433);  // 006A442D call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006A4433 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006A4436 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006A4439 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006A443D mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 006A443F mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006A4448);  // 006A4443 call 0x0011D640
    Push(c, 0x83AA58u);  // 006A4448 push 0x83AA58
    Push(c, c.ecx);  // 006A444D push ecx
    c.eax = c.esp;  // 006A444E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006A4450 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 006A4454 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006A445B);  // 006A4456 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006A445B add esp, 0x08
    Push(c, 0x817268u);  // 006A445E push 0x817268
    c.ecx = c.esp + 0x14u;  // 006A4463 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A446C);  // 006A4467 call 0x0011EB50
    Push(c, c.ebp);  // 006A446C push ebp
    Push(c, c.ebp);  // 006A446D push ebp
    Push(c, c.ebp);  // 006A446E push ebp
    c.ecx = c.esp + 0x1Cu;  // 006A446F lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006A4473 push 0xD786B4C
    Push(c, c.ecx);  // 006A4478 push ecx
    W32(c.esp + 0x40u, 0x1u);  // 006A4479 mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221C4u), 0x006A4487);  // 006A4481 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A4487 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006A448A lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 006A448E mov [esp+0x14], eax
    W32(c.esp + 0x2Cu, c.edi);  // 006A4492 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006A449B);  // 006A4496 call 0x0011D640
    W32(c.esp + 0x18u, c.ebp);  // 006A449B mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 006A449F mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 006A44A3 mov [esp+0x20], ebp
    c.ebx = 0x2u;  // 006A44A7 mov ebx, 0x02
    Push(c, 0x83208Cu);  // 006A44AC push 0x83208C
    c.ecx = c.esp + 0x14u;  // 006A44B1 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.ebx);  // 006A44B5 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x006A44BE);  // 006A44B9 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 006A44BE lea edx, [esp+0x10]
    Push(c, c.edx);  // 006A44C2 push edx
    c.eax = c.esp + 0x1Cu;  // 006A44C3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006A44C7 push eax
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 006A44C8 mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9223D0u), 0x006A44D3);  // 006A44CD call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 006A44D3 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006A44D6 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006A44DA mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006A44E3);  // 006A44DE call 0x0011D640
loc_006A44E3:
    c.ecx = R32(c.esp + 0x20u);  // 006A44E3 mov ecx, [esp+0x20]
    c.eax = 0u;  // 006A44E7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006A44EB setnle al
    W32(c.esp + 0x10u, c.ebp);  // 006A44EE mov [esp+0x10], ebp
    if (c.eax == c.ebp) goto loc_006A45A3;  // 006A44F4 jz 0x006A45A3
    c.edi = 0u;  // 006A44FA xor edi, edi
    c.esi = 0x1u;  // 006A44FC mov esi, 0x01
loc_006A4501:
    c.ebx = c.esi - 0x1u;  // 006A4501 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 006A4506 jnb 0x006A4511
        c.ecx = R32(c.esp + 0x18u);  // 006A4508 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 006A450C lea eax, [edi+ecx*1]
        goto loc_006A4525;  // 006A450F jmp 0x006A4525
    }
    c.edx = c.esi + 0x3u;  // 006A4511 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A4514 push edx
    Push(c, c.esi);  // 006A4515 push esi
    c.ecx = c.esp + 0x20u;  // 006A4516 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A451F);  // 006A451A call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006A451F mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 006A4523 add eax, edi
loc_006A4525:
    c.eax = R32(c.eax);  // 006A4525 mov eax, [eax]
    Push(c, c.eax);  // 006A4527 push eax
    CallAt(c, R32(0x922210u), 0x006A452E);  // 006A4528 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006A452E add esp, 0x04
    if (c.eax == 0) goto loc_006A4571;  // 006A4533 jz 0x006A4571
    if (c.ebx < R32(c.esp + 0x20u)) {  // 006A4539 jnb 0x006A4544
        c.ecx = R32(c.esp + 0x18u);  // 006A453B mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 006A453F lea eax, [edi+ecx*1]
        goto loc_006A4558;  // 006A4542 jmp 0x006A4558
    }
    c.edx = c.esi + 0x3u;  // 006A4544 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A4547 push edx
    Push(c, c.esi);  // 006A4548 push esi
    c.ecx = c.esp + 0x20u;  // 006A4549 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A4552);  // 006A454D call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006A4552 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 006A4556 add eax, edi
loc_006A4558:
    c.ecx = R32(c.esp + 0x14u);  // 006A4558 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 006A455C mov eax, [eax]
    Push(c, c.ecx);  // 006A455E push ecx
    Push(c, c.eax);  // 006A455F push eax
    CallAt(c, R32(0x922530u), 0x006A4566);  // 006A4560 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 006A4566 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006A4571;  // 006A456B jz 0x006A4571
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 006A456D inc [esp+0x10]
loc_006A4571:
    c.ecx = R32(c.esp + 0x20u);  // 006A4571 mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 006A4575 inc esi
    c.eax = 0u;  // 006A4576 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006A4578 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006A457B lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006A4580 setl al
    if (c.eax != c.ebp) goto loc_006A4501;  // 006A4585 jnz 0x006A4501
    if (R32(c.esp + 0x10u) == c.ebp) goto loc_006A45A3;  // 006A458F jz 0x006A45A3
    Push(c, 0x3F800000u);  // 006A4591 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006A459B);  // 006A4596 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006A459B add esp, 0x04
    goto loc_006A44E3;  // 006A459E jmp 0x006A44E3
loc_006A45A3:
    c.eax = R32(0x921F94u);  // 006A45A3 mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006A45AA jz 0x006A45B1
        c.eax = c.eax + 0x4u;  // 006A45AC add eax, 0x04
        goto loc_006A45B3;  // 006A45AF jmp 0x006A45B3
    }
    c.eax = 0u;  // 006A45B1 xor eax, eax
loc_006A45B3:
    c.esi = R32(c.eax);  // 006A45B3 mov esi, [eax]
    Push(c, 0xCu);  // 006A45B5 push 0x0C
    CallAt(c, R32(0x922928u), 0x006A45BD);  // 006A45B7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A45BD add esp, 0x04
    if (c.eax != c.ebp) {  // 006A45C2 jz 0x006A45D6
        W32(c.eax, 0x7F5BA0u);  // 006A45C4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x695B40u);  // 006A45CA mov dword ptr [eax+0x04], 0x695B40
        W32(c.eax + 0x8u, c.esi);  // 006A45D1 mov [eax+0x08], esi
        goto loc_006A45D8;  // 006A45D4 jmp 0x006A45D8
    }
    c.eax = 0u;  // 006A45D6 xor eax, eax
loc_006A45D8:
    Push(c, c.ebp);  // 006A45D8 push ebp
    Push(c, c.eax);  // 006A45D9 push eax
    Push(c, c.esi);  // 006A45DA push esi
    Push(c, c.ebp);  // 006A45DB push ebp
    Push(c, c.ebp);  // 006A45DC push ebp
    Push(c, c.ebp);  // 006A45DD push ebp
    CallAt(c, R32(0x92216Cu), 0x006A45E4);  // 006A45DE call [0x0092216C]
    c.eax = R32(c.esp + 0x30u);  // 006A45E4 mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 006A45E8 add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006A45ED mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 006A45F5 jz 0x006A4600
        Push(c, c.eax);  // 006A45F7 push eax
        CallAt(c, 0x002F5E10, 0x006A45FD);  // 006A45F8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A45FD add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 006A4600 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 006A4604 pop edi
    c.esi = Pop(c);  // 006A4605 pop esi
    c.ebp = Pop(c);  // 006A4606 pop ebp
    W32(c.fs_base, c.ecx);  // 006A4607 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A460E pop ebx
    c.esp = c.esp + 0x20u;  // 006A460F add esp, 0x20
    return Ret(c);  // 006A4612 ret
}

// BroLvl_omaha_beach_CenterGuys_WaitTill_6A9660 (006A9660): the texts trigger_center_guys, center_guy_1, center_guy_2, finished spawning, node_center_1, node_center_2, bunker_lower_guy; calls ScriptString_FromText, Scr_WaitTill, ScriptString_Release, ScrWait_NotifyName, Scr_StartThread_ent_str_PROLOGUE; the script interface's 0x9221C4, 0x922520, 0x922D24, 0x922DF4; an SEH frame
void BroLvl_omaha_beach_CenterGuys_WaitTill_6A9660(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006A9660 push 0xFFFFFFFF
    Push(c, 0x35D150u);  // 006A9662 push 0x35D150
    c.eax = R32(c.fs_base);  // 006A9667 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A966D push eax
    W32(c.fs_base, c.esp);  // 006A966E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006A9675 sub esp, 0x0C
    Push(c, c.ebx);  // 006A9678 push ebx
    Push(c, c.esi);  // 006A9679 push esi
    Push(c, c.edi);  // 006A967A push edi
    Push(c, 0x817690u);  // 006A967B push 0x817690
    c.ecx = c.esp + 0x10u;  // 006A9680 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006A9689);  // 006A9684 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 006A9689 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006A968E push eax
    Push(c, c.ecx);  // 006A968F push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 006A9690 mov [esp+0x1C], esp
    c.esi = c.esp;  // 006A9694 mov esi, esp
    Push(c, 0x0u);  // 006A9696 push 0x00
    Push(c, 0x0u);  // 006A9698 push 0x00
    Push(c, 0x0u);  // 006A969A push 0x00
    c.eax = c.esp + 0x20u;  // 006A969C lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006A96A0 push 0xD786B4C
    Push(c, c.eax);  // 006A96A5 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 006A96A6 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006A96B4);  // 006A96AE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A96B4 add esp, 0x14
    W32(c.esi, c.eax);  // 006A96B7 mov [esi], eax
    CallAt(c, 0x0011E570, 0x006A96BE);  // 006A96B9 call 0x0011E570
    c.edi = c.edi | 0xFFFFFFFFu;  // 006A96BE or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 006A96C1 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 006A96C4 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.edi);  // 006A96C8 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x006A96D1);  // 006A96CC call 0x0011D640
    Push(c, 0x817680u);  // 006A96D1 push 0x817680
    c.ecx = c.esp + 0x10u;  // 006A96D6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006A96DF);  // 006A96DA call 0x0011EB50
    Push(c, 0x0u);  // 006A96DF push 0x00
    Push(c, 0x0u);  // 006A96E1 push 0x00
    Push(c, 0x0u);  // 006A96E3 push 0x00
    c.ecx = c.esp + 0x18u;  // 006A96E5 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006A96E9 push 0xD786B4C
    Push(c, c.ecx);  // 006A96EE push ecx
    W32(c.esp + 0x34u, 0x1u);  // 006A96EF mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x006A96FD);  // 006A96F7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A96FD add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006A9700 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 006A9704 mov esi, eax
    W32(c.esp + 0x20u, c.edi);  // 006A9706 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x006A970F);  // 006A970A call 0x0011D640
    Push(c, 0x817670u);  // 006A970F push 0x817670
    c.ecx = c.esp + 0x10u;  // 006A9714 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006A971D);  // 006A9718 call 0x0011EB50
    Push(c, 0x0u);  // 006A971D push 0x00
    Push(c, 0x0u);  // 006A971F push 0x00
    Push(c, 0x0u);  // 006A9721 push 0x00
    c.edx = c.esp + 0x18u;  // 006A9723 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006A9727 push 0xD786B4C
    Push(c, c.edx);  // 006A972C push edx
    W32(c.esp + 0x34u, 0x2u);  // 006A972D mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221C4u), 0x006A973B);  // 006A9735 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A973B add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006A973E lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 006A9742 mov ebx, eax
    W32(c.esp + 0x20u, c.edi);  // 006A9744 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x006A974D);  // 006A9748 call 0x0011D640
    Push(c, 0x0u);  // 006A974D push 0x00
    Push(c, c.esi);  // 006A974F push esi
    CallAt(c, R32(0x922520u), 0x006A9756);  // 006A9750 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006A9756 add esp, 0x08
    Push(c, 0x7F6000u);  // 006A9759 push 0x7F6000
    Push(c, c.ecx);  // 006A975E push ecx
    c.esi = c.eax;  // 006A975F mov esi, eax
    c.eax = c.esp;  // 006A9761 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006A9763 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 006A9767 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006A976E);  // 006A9769 call 0x0011E750
    Push(c, 0x0u);  // 006A976E push 0x00
    Push(c, c.esi);  // 006A9770 push esi
    CallAt(c, R32(0x922D24u), 0x006A9777);  // 006A9771 call [0x00922D24]
    c.esp = c.esp + 0x10u;  // 006A9777 add esp, 0x10
    Push(c, 0x817660u);  // 006A977A push 0x817660
    c.ecx = c.esp + 0x10u;  // 006A977F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006A9788);  // 006A9783 call 0x0011EB50
    Push(c, c.eax);  // 006A9788 push eax
    Push(c, c.ecx);  // 006A9789 push ecx
    c.eax = c.esp;  // 006A978A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006A978C mov [esp+0x1C], esp
    Push(c, 0x69C070u);  // 006A9790 push 0x69C070
    Push(c, 0x0u);  // 006A9795 push 0x00
    Push(c, 0x0u);  // 006A9797 push 0x00
    Push(c, 0x0u);  // 006A9799 push 0x00
    Push(c, 0x0u);  // 006A979B push 0x00
    W32(c.esp + 0x3Cu, 0x3u);  // 006A979D mov dword ptr [esp+0x3C], 0x03
    W32(c.eax, c.esi);  // 006A97A5 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x006A97AC);  // 006A97A7 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006A97AC add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 006A97AF lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.edi);  // 006A97B3 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x006A97BC);  // 006A97B7 call 0x0011D640
    Push(c, 0x0u);  // 006A97BC push 0x00
    Push(c, c.ebx);  // 006A97BE push ebx
    CallAt(c, R32(0x922520u), 0x006A97C5);  // 006A97BF call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006A97C5 add esp, 0x08
    Push(c, 0x7F6000u);  // 006A97C8 push 0x7F6000
    Push(c, c.ecx);  // 006A97CD push ecx
    c.esi = c.eax;  // 006A97CE mov esi, eax
    c.eax = c.esp;  // 006A97D0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006A97D2 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 006A97D6 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006A97DD);  // 006A97D8 call 0x0011E750
    Push(c, 0x0u);  // 006A97DD push 0x00
    Push(c, c.esi);  // 006A97DF push esi
    CallAt(c, R32(0x922D24u), 0x006A97E6);  // 006A97E0 call [0x00922D24]
    c.esp = c.esp + 0x10u;  // 006A97E6 add esp, 0x10
    Push(c, 0x817650u);  // 006A97E9 push 0x817650
    c.ecx = c.esp + 0x10u;  // 006A97EE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006A97F7);  // 006A97F2 call 0x0011EB50
    Push(c, c.eax);  // 006A97F7 push eax
    Push(c, c.ecx);  // 006A97F8 push ecx
    c.eax = c.esp;  // 006A97F9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006A97FB mov [esp+0x1C], esp
    Push(c, 0x69C070u);  // 006A97FF push 0x69C070
    Push(c, 0x0u);  // 006A9804 push 0x00
    Push(c, 0x0u);  // 006A9806 push 0x00
    Push(c, 0x0u);  // 006A9808 push 0x00
    Push(c, 0x0u);  // 006A980A push 0x00
    W32(c.esp + 0x3Cu, 0x4u);  // 006A980C mov dword ptr [esp+0x3C], 0x04
    W32(c.eax, c.esi);  // 006A9814 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x006A981B);  // 006A9816 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006A981B add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 006A981E lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.edi);  // 006A9822 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x006A982B);  // 006A9826 call 0x0011D640
    Push(c, 0x81763Cu);  // 006A982B push 0x81763C
    c.ecx = c.esp + 0x14u;  // 006A9830 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A9839);  // 006A9834 call 0x0011EB50
    Push(c, 0x0u);  // 006A9839 push 0x00
    Push(c, 0x0u);  // 006A983B push 0x00
    Push(c, 0x0u);  // 006A983D push 0x00
    c.eax = c.esp + 0x1Cu;  // 006A983F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006A9843 push 0xD786B4C
    Push(c, c.eax);  // 006A9848 push eax
    W32(c.esp + 0x34u, 0x5u);  // 006A9849 mov dword ptr [esp+0x34], 0x05
    CallAt(c, R32(0x9221C4u), 0x006A9857);  // 006A9851 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A9857 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006A985A lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006A985E mov esi, eax
    W32(c.esp + 0x20u, c.edi);  // 006A9860 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x006A9869);  // 006A9864 call 0x0011D640
    Push(c, 0x0u);  // 006A9869 push 0x00
    Push(c, c.esi);  // 006A986B push esi
    CallAt(c, R32(0x922520u), 0x006A9872);  // 006A986C call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006A9872 add esp, 0x08
    Push(c, 0x7F6000u);  // 006A9875 push 0x7F6000
    Push(c, c.ecx);  // 006A987A push ecx
    c.esi = c.eax;  // 006A987B mov esi, eax
    c.eax = c.esp;  // 006A987D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006A987F mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 006A9883 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006A988A);  // 006A9885 call 0x0011E750
    Push(c, 0x40C00000u);  // 006A988A push 0x40C00000
    Push(c, c.esi);  // 006A988F push esi
    CallAt(c, R32(0x922DF4u), 0x006A9896);  // 006A9890 call [0x00922DF4]
    c.ecx = R32(c.esp + 0x28u);  // 006A9896 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 006A989A add esp, 0x10
    c.edi = Pop(c);  // 006A989D pop edi
    c.esi = Pop(c);  // 006A989E pop esi
    W32(c.fs_base, c.ecx);  // 006A989F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A98A6 pop ebx
    c.esp = c.esp + 0x18u;  // 006A98A7 add esp, 0x18
    return Ret(c);  // 006A98AA ret
}

// BroLvl_omaha_beach_HoleGuys_WaitNotify_6A98B0 (006A98B0): the texts hole_guy_1, hole_guy_2, hole_guy_3, finished spawning, node_hole_1, node_hole_2, node_hole_3; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_StartThread_ent_str_PROLOGUE, Scr_StartThread_ent_str_f_ORAN_4B0950; the script interface's 0x9221C4, 0x922520; an SEH frame
void BroLvl_omaha_beach_HoleGuys_WaitNotify_6A98B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006A98B0 push 0xFFFFFFFF
    Push(c, 0x35D18Au);  // 006A98B2 push 0x35D18A
    c.eax = R32(c.fs_base);  // 006A98B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A98BD push eax
    W32(c.fs_base, c.esp);  // 006A98BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006A98C5 sub esp, 0x0C
    Push(c, c.ebx);  // 006A98C8 push ebx
    Push(c, c.ebp);  // 006A98C9 push ebp
    Push(c, c.esi);  // 006A98CA push esi
    Push(c, c.edi);  // 006A98CB push edi
    Push(c, 0x8176E0u);  // 006A98CC push 0x8176E0
    c.ecx = c.esp + 0x14u;  // 006A98D1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A98DA);  // 006A98D5 call 0x0011EB50
    Push(c, 0x0u);  // 006A98DA push 0x00
    Push(c, 0x0u);  // 006A98DC push 0x00
    Push(c, 0x0u);  // 006A98DE push 0x00
    c.eax = c.esp + 0x1Cu;  // 006A98E0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006A98E4 push 0xD786B4C
    Push(c, c.eax);  // 006A98E9 push eax
    W32(c.esp + 0x38u, 0x0u);  // 006A98EA mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x006A98F8);  // 006A98F2 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006A98F8 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006A98FB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006A98FE lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006A9902 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 006A9904 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006A990D);  // 006A9908 call 0x0011D640
    Push(c, 0x8176D4u);  // 006A990D push 0x8176D4
    c.ecx = c.esp + 0x14u;  // 006A9912 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A991B);  // 006A9916 call 0x0011EB50
    Push(c, 0x0u);  // 006A991B push 0x00
    Push(c, 0x0u);  // 006A991D push 0x00
    Push(c, 0x0u);  // 006A991F push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006A9921 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006A9925 push 0xD786B4C
    Push(c, c.ecx);  // 006A992A push ecx
    W32(c.esp + 0x38u, 0x1u);  // 006A992B mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x006A9939);  // 006A9933 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A9939 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006A993C lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006A9940 mov ebx, eax
    W32(c.esp + 0x24u, c.edi);  // 006A9942 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006A994B);  // 006A9946 call 0x0011D640
    Push(c, 0x8176C8u);  // 006A994B push 0x8176C8
    c.ecx = c.esp + 0x14u;  // 006A9950 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A9959);  // 006A9954 call 0x0011EB50
    Push(c, 0x0u);  // 006A9959 push 0x00
    Push(c, 0x0u);  // 006A995B push 0x00
    Push(c, 0x0u);  // 006A995D push 0x00
    c.edx = c.esp + 0x1Cu;  // 006A995F lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006A9963 push 0xD786B4C
    Push(c, c.edx);  // 006A9968 push edx
    W32(c.esp + 0x38u, 0x2u);  // 006A9969 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x006A9977);  // 006A9971 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A9977 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006A997A lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006A997E mov ebp, eax
    W32(c.esp + 0x24u, c.edi);  // 006A9980 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006A9989);  // 006A9984 call 0x0011D640
    Push(c, 0x0u);  // 006A9989 push 0x00
    Push(c, c.esi);  // 006A998B push esi
    CallAt(c, R32(0x922520u), 0x006A9992);  // 006A998C call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006A9992 add esp, 0x08
    Push(c, 0x7F6000u);  // 006A9995 push 0x7F6000
    Push(c, c.ecx);  // 006A999A push ecx
    c.esi = c.eax;  // 006A999B mov esi, eax
    c.eax = c.esp;  // 006A999D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006A999F mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006A99A3 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006A99AA);  // 006A99A5 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006A99AA add esp, 0x08
    Push(c, 0x8176BCu);  // 006A99AD push 0x8176BC
    c.ecx = c.esp + 0x14u;  // 006A99B2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A99BB);  // 006A99B6 call 0x0011EB50
    Push(c, c.eax);  // 006A99BB push eax
    Push(c, c.ecx);  // 006A99BC push ecx
    c.eax = c.esp;  // 006A99BD mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006A99BF mov [esp+0x20], esp
    Push(c, 0x69C070u);  // 006A99C3 push 0x69C070
    Push(c, 0x0u);  // 006A99C8 push 0x00
    W32(c.esp + 0x34u, 0x3u);  // 006A99CA mov dword ptr [esp+0x34], 0x03
    W32(c.eax, c.esi);  // 006A99D2 mov [eax], esi
    Push(c, 0x0u);  // 006A99D4 push 0x00
    Push(c, 0x0u);  // 006A99D6 push 0x00
    Push(c, 0x0u);  // 006A99D8 push 0x00
    CallAt(c, 0x0045A7C0, 0x006A99DF);  // 006A99DA call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006A99DF add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 006A99E2 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 006A99E6 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006A99EF);  // 006A99EA call 0x0011D640
    Push(c, 0x0u);  // 006A99EF push 0x00
    Push(c, c.ebx);  // 006A99F1 push ebx
    CallAt(c, R32(0x922520u), 0x006A99F8);  // 006A99F2 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006A99F8 add esp, 0x08
    Push(c, 0x7F6000u);  // 006A99FB push 0x7F6000
    Push(c, c.ecx);  // 006A9A00 push ecx
    c.esi = c.eax;  // 006A9A01 mov esi, eax
    c.eax = c.esp;  // 006A9A03 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006A9A05 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006A9A09 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006A9A10);  // 006A9A0B call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006A9A10 add esp, 0x08
    Push(c, 0x8176B0u);  // 006A9A13 push 0x8176B0
    c.ecx = c.esp + 0x14u;  // 006A9A18 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A9A21);  // 006A9A1C call 0x0011EB50
    Push(c, c.eax);  // 006A9A21 push eax
    Push(c, c.ecx);  // 006A9A22 push ecx
    c.eax = c.esp;  // 006A9A23 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006A9A25 mov [esp+0x20], esp
    Push(c, 0x69C070u);  // 006A9A29 push 0x69C070
    Push(c, 0x0u);  // 006A9A2E push 0x00
    Push(c, 0x0u);  // 006A9A30 push 0x00
    Push(c, 0x0u);  // 006A9A32 push 0x00
    c.ebx = 0x4u;  // 006A9A34 mov ebx, 0x04
    Push(c, 0x0u);  // 006A9A39 push 0x00
    W32(c.esp + 0x40u, c.ebx);  // 006A9A3B mov [esp+0x40], ebx
    W32(c.eax, c.esi);  // 006A9A3F mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x006A9A46);  // 006A9A41 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006A9A46 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 006A9A49 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 006A9A4D mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006A9A56);  // 006A9A51 call 0x0011D640
    Push(c, 0x0u);  // 006A9A56 push 0x00
    Push(c, c.ebp);  // 006A9A58 push ebp
    CallAt(c, R32(0x922520u), 0x006A9A5F);  // 006A9A59 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006A9A5F add esp, 0x08
    Push(c, 0x7F6000u);  // 006A9A62 push 0x7F6000
    Push(c, c.ecx);  // 006A9A67 push ecx
    c.esi = c.eax;  // 006A9A68 mov esi, eax
    c.eax = c.esp;  // 006A9A6A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006A9A6C mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006A9A70 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006A9A77);  // 006A9A72 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006A9A77 add esp, 0x08
    Push(c, 0x8176A4u);  // 006A9A7A push 0x8176A4
    c.ecx = c.esp + 0x18u;  // 006A9A7F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006A9A88);  // 006A9A83 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 006A9A88 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006A9A8C push ecx
    Push(c, c.eax);  // 006A9A8D push eax
    Push(c, c.ecx);  // 006A9A8E push ecx
    c.eax = c.esp;  // 006A9A8F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006A9A91 mov [esp+0x24], esp
    Push(c, 0x6974F0u);  // 006A9A95 push 0x6974F0
    Push(c, 0x0u);  // 006A9A9A push 0x00
    Push(c, 0x0u);  // 006A9A9C push 0x00
    Push(c, 0x0u);  // 006A9A9E push 0x00
    Push(c, 0x0u);  // 006A9AA0 push 0x00
    W32(c.esp + 0x44u, 0x5u);  // 006A9AA2 mov dword ptr [esp+0x44], 0x05
    W32(c.esp + 0x30u, c.ebx);  // 006A9AAA mov [esp+0x30], ebx
    W32(c.eax, c.esi);  // 006A9AAE mov [eax], esi
    CallAt(c, 0x004B0950, 0x006A9AB5);  // 006A9AB0 call 0x004B0950
    c.esp = c.esp + 0x20u;  // 006A9AB5 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 006A9AB8 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edi);  // 006A9ABC mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006A9AC5);  // 006A9AC0 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 006A9AC5 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 006A9AC9 pop edi
    c.esi = Pop(c);  // 006A9ACA pop esi
    c.ebp = Pop(c);  // 006A9ACB pop ebp
    W32(c.fs_base, c.ecx);  // 006A9ACC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A9AD3 pop ebx
    c.esp = c.esp + 0x18u;  // 006A9AD4 add esp, 0x18
    return Ret(c);  // 006A9AD7 ret
}

// BroLvl_omaha_beach_Wait_6ADAE0 (006ADAE0): a piece of FUN_006ad9d0 (+0x110); the texts building_1_squad_2_done, building_1_squad_2, building_2_squad_done, building_2_squad; calls ScriptString_FromText, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO, ScriptString_Release, Scr_Wait; the script interface's 0x922230, 0x922928, 0x92216C; an SEH frame
void BroLvl_omaha_beach_Wait_6ADAE0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006ADAE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006ADAE6 push 0xFFFFFFFF
    Push(c, 0x35D68Au);  // 006ADAE8 push 0x35D68A
    Push(c, c.eax);  // 006ADAED push eax
    c.eax = R32(0x921F94u);  // 006ADAEE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006ADAF3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 006ADAFA sub esp, 0x18
    W32(c.eax + 0x9B8u, 0x6925F0u);  // 006ADAFD mov dword ptr [eax+0x9B8], 0x6925F0
    c.ecx = R32(0x921F94u);  // 006ADB07 mov ecx, [0x00921F94]
    Push(c, c.esi);  // 006ADB0D push esi
    Push(c, c.edi);  // 006ADB0E push edi
    W32(c.ecx + 0xA5Cu, 0x698320u);  // 006ADB0F mov dword ptr [ecx+0xA5C], 0x698320
    c.edi = R32(0x921F94u);  // 006ADB19 mov edi, [0x00921F94]
    if (c.edi != 0) {  // 006ADB21 jz 0x006ADB28
        c.edi = c.edi + 0x4u;  // 006ADB23 add edi, 0x04
        goto loc_006ADB2A;  // 006ADB26 jmp 0x006ADB2A
    }
    c.edi = 0u;  // 006ADB28 xor edi, edi
loc_006ADB2A:
    Push(c, 0x817B10u);  // 006ADB2A push 0x817B10
    c.ecx = c.esp + 0x1Cu;  // 006ADB2F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006ADB38);  // 006ADB33 call 0x0011EB50
    c.esi = c.eax;  // 006ADB38 mov esi, eax
    Push(c, 0x817AFCu);  // 006ADB3A push 0x817AFC
    c.ecx = c.esp + 0x18u;  // 006ADB3F lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x0u);  // 006ADB43 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011EB50, 0x006ADB50);  // 006ADB4B call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006ADB50 mov edx, [0x00921F94]
    LoadSS(c, 0, R32(0x83EB24u));  // 006ADB56 movss xmm0, dword ptr [0x0083EB24]
    c.ecx = 0x1u;  // 006ADB5E mov ecx, 0x01
    c.edx = c.edx + 0x9B8u;  // 006ADB63 add edx, 0x9B8
    Push(c, c.edx);  // 006ADB69 push edx
    W8(c.esp + 0x2Cu, uint8_t((c.ecx & 0xFF)));  // 006ADB6A mov byte ptr [esp+0x2C], cl
    W32(c.esp + 0x10u, c.ecx);  // 006ADB6E mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.ecx);  // 006ADB72 mov [esp+0x14], ecx
    c.ecx = c.esp + 0xCu;  // 006ADB76 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006ADB7A push ecx
    Push(c, c.esi);  // 006ADB7B push esi
    c.edx = c.esp + 0x18u;  // 006ADB7C lea edx, [esp+0x18]
    Push(c, c.edx);  // 006ADB80 push edx
    c.edx = R32(c.edi);  // 006ADB81 mov edx, [edi]
    c.ecx = c.esp + 0x20u;  // 006ADB83 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006ADB87 push ecx
    Push(c, c.eax);  // 006ADB88 push eax
    Push(c, c.ecx);  // 006ADB89 push ecx
    c.eax = c.esp;  // 006ADB8A mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006ADB8C mov [esp+0x38], esp
    Push(c, 0x14C5A0u);  // 006ADB90 push 0x14C5A0
    Push(c, 0x0u);  // 006ADB95 push 0x00
    Push(c, 0x0u);  // 006ADB97 push 0x00
    Push(c, 0x0u);  // 006ADB99 push 0x00
    Push(c, 0x0u);  // 006ADB9B push 0x00
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006ADB9D movss [esp+0x38], xmm0
    W32(c.eax, c.edx);  // 006ADBA3 mov [eax], edx
    CallAt(c, 0x00660320, 0x006ADBAA);  // 006ADBA5 call 0x00660320
    c.esp = c.esp + 0x30u;  // 006ADBAA add esp, 0x30
    c.ecx = c.esp + 0x14u;  // 006ADBAD lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 006ADBB1 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x006ADBBB);  // 006ADBB6 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006ADBBB lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006ADBBF mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006ADBCC);  // 006ADBC7 call 0x0011D640
    Push(c, 0x3FC00000u);  // 006ADBCC push 0x3FC00000
    CallAt(c, R32(0x922230u), 0x006ADBD7);  // 006ADBD1 call [0x00922230]
    FstpF(c, c.esp);  // 006ADBD7 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x006ADBDF);  // 006ADBDA call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006ADBDF mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006ADBE4 add esp, 0x04
    if (c.eax != 0) {  // 006ADBE9 jz 0x006ADBF0
        c.edi = c.eax + 0x4u;  // 006ADBEB lea edi, [eax+0x04]
        goto loc_006ADBF2;  // 006ADBEE jmp 0x006ADBF2
    }
    c.edi = 0u;  // 006ADBF0 xor edi, edi
loc_006ADBF2:
    Push(c, 0x817AE4u);  // 006ADBF2 push 0x817AE4
    c.ecx = c.esp + 0xCu;  // 006ADBF7 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006ADC00);  // 006ADBFB call 0x0011EB50
    c.esi = c.eax;  // 006ADC00 mov esi, eax
    Push(c, 0x817AD0u);  // 006ADC02 push 0x817AD0
    c.ecx = c.esp + 0x10u;  // 006ADC07 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, 0x2u);  // 006ADC0B mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011EB50, 0x006ADC18);  // 006ADC13 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB24u));  // 006ADC18 movss xmm0, dword ptr [0x0083EB24]
    c.ecx = 0x3u;  // 006ADC20 mov ecx, 0x03
    W8(c.esp + 0x28u, uint8_t((c.ecx & 0xFF)));  // 006ADC25 mov byte ptr [esp+0x28], cl
    W32(c.esp + 0x14u, c.ecx);  // 006ADC29 mov [esp+0x14], ecx
    c.ecx = R32(0x921F94u);  // 006ADC2D mov ecx, [0x00921F94]
    c.ecx = c.ecx + 0x9B8u;  // 006ADC33 add ecx, 0x9B8
    Push(c, c.ecx);  // 006ADC39 push ecx
    c.edx = c.esp + 0x1Cu;  // 006ADC3A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006ADC3E push edx
    Push(c, c.esi);  // 006ADC3F push esi
    c.ecx = c.esp + 0x20u;  // 006ADC40 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006ADC44 push ecx
    c.edx = c.esp + 0x20u;  // 006ADC45 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006ADC49 push edx
    Push(c, c.eax);  // 006ADC4A push eax
    Push(c, c.ecx);  // 006ADC4B push ecx
    c.ecx = R32(c.edi);  // 006ADC4C mov ecx, [edi]
    c.eax = c.esp;  // 006ADC4E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006ADC50 mov [esp+0x38], esp
    Push(c, 0x14C5A0u);  // 006ADC54 push 0x14C5A0
    Push(c, 0x0u);  // 006ADC59 push 0x00
    Push(c, 0x0u);  // 006ADC5B push 0x00
    Push(c, 0x0u);  // 006ADC5D push 0x00
    Push(c, 0x0u);  // 006ADC5F push 0x00
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006ADC61 movss [esp+0x48], xmm0
    W32(c.esp + 0x40u, 0x2u);  // 006ADC67 mov dword ptr [esp+0x40], 0x02
    W32(c.eax, c.ecx);  // 006ADC6F mov [eax], ecx
    CallAt(c, 0x00660320, 0x006ADC76);  // 006ADC71 call 0x00660320
    c.esp = c.esp + 0x30u;  // 006ADC76 add esp, 0x30
    c.ecx = c.esp + 0xCu;  // 006ADC79 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 006ADC7D mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D640, 0x006ADC87);  // 006ADC82 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 006ADC87 lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006ADC8B mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006ADC98);  // 006ADC93 call 0x0011D640
    Push(c, 0x3FC00000u);  // 006ADC98 push 0x3FC00000
    CallAt(c, R32(0x922230u), 0x006ADCA3);  // 006ADC9D call [0x00922230]
    FstpF(c, c.esp);  // 006ADCA3 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x006ADCAB);  // 006ADCA6 call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006ADCAB mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006ADCB0 add esp, 0x04
    if (c.eax != 0) {  // 006ADCB5 jz 0x006ADCBC
        c.eax = c.eax + 0x4u;  // 006ADCB7 add eax, 0x04
        goto loc_006ADCBE;  // 006ADCBA jmp 0x006ADCBE
    }
    c.eax = 0u;  // 006ADCBC xor eax, eax
loc_006ADCBE:
    c.esi = R32(c.eax);  // 006ADCBE mov esi, [eax]
    Push(c, 0xCu);  // 006ADCC0 push 0x0C
    CallAt(c, R32(0x922928u), 0x006ADCC8);  // 006ADCC2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006ADCC8 add esp, 0x04
    if (c.eax != 0) {  // 006ADCCD jz 0x006ADCE1
        W32(c.eax, 0x7F5BA0u);  // 006ADCCF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69C650u);  // 006ADCD5 mov dword ptr [eax+0x04], 0x69C650
        W32(c.eax + 0x8u, c.esi);  // 006ADCDC mov [eax+0x08], esi
        goto loc_006ADCE3;  // 006ADCDF jmp 0x006ADCE3
    }
    c.eax = 0u;  // 006ADCE1 xor eax, eax
loc_006ADCE3:
    Push(c, 0x0u);  // 006ADCE3 push 0x00
    Push(c, c.eax);  // 006ADCE5 push eax
    Push(c, c.esi);  // 006ADCE6 push esi
    Push(c, 0x0u);  // 006ADCE7 push 0x00
    Push(c, 0x0u);  // 006ADCE9 push 0x00
    Push(c, 0x0u);  // 006ADCEB push 0x00
    CallAt(c, R32(0x92216Cu), 0x006ADCF3);  // 006ADCED call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 006ADCF3 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 006ADCF7 add esp, 0x18
    c.edi = Pop(c);  // 006ADCFA pop edi
    W32(c.fs_base, c.ecx);  // 006ADCFB mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006ADD02 pop esi
    c.esp = c.esp + 0x24u;  // 006ADD03 add esp, 0x24
    return Ret(c);  // 006ADD06 ret
}

// BroLvl_omaha_beach_StaircaseGuys_WaitTill_6ADD10 (006ADD10): the texts trigger_staircase_guys, staircase_guy_low, staircase_guy_high, finished spawning, omaha_depot::StaircaseGuyLowDeath, omaha_depot::StaircaseGuyHighDeath, node_building_1_staircase; calls ScriptString_FromText, Scr_WaitTill, ScriptString_Release, ScrWait_NotifyName, Scr_HashName, Scr_WaitTillArgs, BroLvl_omaheach_SetGoalNodeByTargetname; the script interface's 0x9221C4, 0x922520, 0x9221BC; an SEH frame
void BroLvl_omaha_beach_StaircaseGuys_WaitTill_6ADD10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006ADD10 push 0xFFFFFFFF
    Push(c, 0x35D6B4u);  // 006ADD12 push 0x35D6B4
    c.eax = R32(c.fs_base);  // 006ADD17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006ADD1D push eax
    W32(c.fs_base, c.esp);  // 006ADD1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006ADD25 sub esp, 0x14
    Push(c, c.ebx);  // 006ADD28 push ebx
    c.ebx = 0u;  // 006ADD29 xor ebx, ebx
    Push(c, c.esi);  // 006ADD2B push esi
    Push(c, c.edi);  // 006ADD2C push edi
    W32(c.esp + 0x14u, c.ebx);  // 006ADD2D mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006ADD31 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006ADD35 mov [esp+0x1C], ebx
    Push(c, 0x817B6Cu);  // 006ADD39 push 0x817B6C
    c.ecx = c.esp + 0x10u;  // 006ADD3E lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebx);  // 006ADD42 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x006ADD4B);  // 006ADD46 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 006ADD4B mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006ADD50 push eax
    Push(c, c.ecx);  // 006ADD51 push ecx
    W32(c.esp + 0x18u, c.esp);  // 006ADD52 mov [esp+0x18], esp
    c.esi = c.esp;  // 006ADD56 mov esi, esp
    Push(c, c.ebx);  // 006ADD58 push ebx
    Push(c, c.ebx);  // 006ADD59 push ebx
    Push(c, c.ebx);  // 006ADD5A push ebx
    c.eax = c.esp + 0x20u;  // 006ADD5B lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006ADD5F push 0xD786B4C
    Push(c, c.eax);  // 006ADD64 push eax
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 006ADD65 mov byte ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221C4u), 0x006ADD70);  // 006ADD6A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006ADD70 add esp, 0x14
    W32(c.esi, c.eax);  // 006ADD73 mov [esi], eax
    CallAt(c, 0x0011E570, 0x006ADD7A);  // 006ADD75 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006ADD7A add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 006ADD7D lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 006ADD81 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x006ADD8A);  // 006ADD85 call 0x0011D640
    Push(c, 0x817B58u);  // 006ADD8A push 0x817B58
    c.ecx = c.esp + 0x10u;  // 006ADD8F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006ADD98);  // 006ADD93 call 0x0011EB50
    Push(c, c.ebx);  // 006ADD98 push ebx
    Push(c, c.ebx);  // 006ADD99 push ebx
    Push(c, c.ebx);  // 006ADD9A push ebx
    c.ecx = c.esp + 0x18u;  // 006ADD9B lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006ADD9F push 0xD786B4C
    Push(c, c.ecx);  // 006ADDA4 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 006ADDA5 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006ADDB0);  // 006ADDAA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006ADDB0 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006ADDB3 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 006ADDB7 mov esi, eax
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 006ADDB9 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x006ADDC2);  // 006ADDBD call 0x0011D640
    Push(c, 0x817B44u);  // 006ADDC2 push 0x817B44
    c.ecx = c.esp + 0x10u;  // 006ADDC7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006ADDD0);  // 006ADDCB call 0x0011EB50
    Push(c, c.ebx);  // 006ADDD0 push ebx
    Push(c, c.ebx);  // 006ADDD1 push ebx
    Push(c, c.ebx);  // 006ADDD2 push ebx
    c.edx = c.esp + 0x18u;  // 006ADDD3 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006ADDD7 push 0xD786B4C
    Push(c, c.edx);  // 006ADDDC push edx
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 006ADDDD mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221C4u), 0x006ADDE8);  // 006ADDE2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006ADDE8 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006ADDEB lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 006ADDEF mov edi, eax
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 006ADDF1 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x006ADDFA);  // 006ADDF5 call 0x0011D640
    Push(c, c.ebx);  // 006ADDFA push ebx
    Push(c, c.esi);  // 006ADDFB push esi
    CallAt(c, R32(0x922520u), 0x006ADE02);  // 006ADDFC call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006ADE02 add esp, 0x08
    Push(c, 0x7F6000u);  // 006ADE05 push 0x7F6000
    Push(c, c.ecx);  // 006ADE0A push ecx
    c.esi = c.eax;  // 006ADE0B mov esi, eax
    c.eax = c.esp;  // 006ADE0D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006ADE0F mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006ADE13 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006ADE1A);  // 006ADE15 call 0x0011E750
    Push(c, 0x816180u);  // 006ADE1A push 0x816180
    c.eax = c.esp + 0x1Cu;  // 006ADE1F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006ADE23 push eax
    CallAt(c, 0x0011D890, 0x006ADE29);  // 006ADE24 call 0x0011D890
    c.eax = R32(c.eax);  // 006ADE29 mov eax, [eax]
    Push(c, c.eax);  // 006ADE2B push eax
    Push(c, 0x6730AE8u);  // 006ADE2C push 0x6730AE8
    Push(c, c.esi);  // 006ADE31 push esi
    CallAt(c, R32(0x9221BCu), 0x006ADE38);  // 006ADE32 call [0x009221BC]
    Push(c, c.ebx);  // 006ADE38 push ebx
    Push(c, c.edi);  // 006ADE39 push edi
    CallAt(c, R32(0x922520u), 0x006ADE40);  // 006ADE3A call [0x00922520]
    c.esp = c.esp + 0x24u;  // 006ADE40 add esp, 0x24
    Push(c, 0x7F6000u);  // 006ADE43 push 0x7F6000
    Push(c, c.ecx);  // 006ADE48 push ecx
    c.esi = c.eax;  // 006ADE49 mov esi, eax
    c.eax = c.esp;  // 006ADE4B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006ADE4D mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006ADE51 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006ADE58);  // 006ADE53 call 0x0011E750
    c.ecx = c.esp + 0x18u;  // 006ADE58 lea ecx, [esp+0x18]
    Push(c, 0x8161A4u);  // 006ADE5C push 0x8161A4
    Push(c, c.ecx);  // 006ADE61 push ecx
    CallAt(c, 0x0011D890, 0x006ADE67);  // 006ADE62 call 0x0011D890
    c.eax = R32(c.eax);  // 006ADE67 mov eax, [eax]
    Push(c, c.eax);  // 006ADE69 push eax
    Push(c, 0x6730AE8u);  // 006ADE6A push 0x6730AE8
    Push(c, c.esi);  // 006ADE6F push esi
    CallAt(c, R32(0x9221BCu), 0x006ADE76);  // 006ADE70 call [0x009221BC]
    c.eax = R32(0x921F94u);  // 006ADE76 mov eax, [0x00921F94]
    c.esp = c.esp + 0x1Cu;  // 006ADE7B add esp, 0x1C
    if (c.eax != c.ebx) {  // 006ADE80 jz 0x006ADE87
        c.edx = c.eax + 0x4u;  // 006ADE82 lea edx, [eax+0x04]
        goto loc_006ADE89;  // 006ADE85 jmp 0x006ADE89
    }
    c.edx = 0u;  // 006ADE87 xor edx, edx
loc_006ADE89:
    Push(c, c.ecx);  // 006ADE89 push ecx
    c.eax = c.esp;  // 006ADE8A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006ADE8C mov [esp+0x14], esp
    Push(c, c.ecx);  // 006ADE90 push ecx
    W32(c.eax, c.ebx);  // 006ADE91 mov [eax], ebx
    c.eax = c.esp;  // 006ADE93 mov eax, esp
    W32(c.eax, c.ebx);  // 006ADE95 mov [eax], ebx
    c.edx = R32(c.edx);  // 006ADE97 mov edx, [edx]
    W32(c.esp + 0x18u, c.esp);  // 006ADE99 mov [esp+0x18], esp
    c.eax = 0x9C4E472Cu;  // 006ADE9D mov eax, 0x9C4E472C
    Push(c, c.eax);  // 006ADEA2 push eax
    c.ecx = 0xE78FF69Eu;  // 006ADEA3 mov ecx, 0xE78FF69E
    Push(c, c.ecx);  // 006ADEA8 push ecx
    Push(c, c.ecx);  // 006ADEA9 push ecx
    c.eax = c.esp;  // 006ADEAA mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006ADEAC mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 006ADEB0 mov [eax], edx
    CallAt(c, 0x0011E650, 0x006ADEB7);  // 006ADEB2 call 0x0011E650
    c.esp = c.esp + 0x10u;  // 006ADEB7 add esp, 0x10
    c.ecx = c.esp;  // 006ADEBA mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006ADEBC mov [esp+0x14], esp
    Push(c, 0x817B28u);  // 006ADEC0 push 0x817B28
    CallAt(c, 0x0011EB50, 0x006ADECA);  // 006ADEC5 call 0x0011EB50
    CallAt(c, 0x00692D20, 0x006ADECF);  // 006ADECA call 0x00692D20
    c.ecx = R32(c.esp + 0x24u);  // 006ADECF mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 006ADED3 add esp, 0x04
    c.edi = Pop(c);  // 006ADED6 pop edi
    c.esi = Pop(c);  // 006ADED7 pop esi
    W32(c.fs_base, c.ecx);  // 006ADED8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006ADEDF pop ebx
    c.esp = c.esp + 0x20u;  // 006ADEE0 add esp, 0x20
    return Ret(c);  // 006ADEE3 ret
}

// BroLvl_omaha_beach_WaitNotify_6B3B20 (006B3B20): a piece of FUN_006b39e0 (+0x140); the texts No Target!, player_on_done, targetname; calls ScrHandle_GetString2B48, ScriptString_Release, ScriptString_FromRep, ScriptString_FromText, Scr_StartThread_ent_vec_str_vec_str_str_OMAHEACH, ScrWait_NotifyName, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x9221D0, 0x92287C, 0x922880, 0x922928, 0x92216C; an SEH frame
void BroLvl_omaha_beach_WaitNotify_6B3B20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006B3B20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006B3B26 push 0xFFFFFFFF
    Push(c, 0x35DD1Fu);  // 006B3B28 push 0x35DD1F
    Push(c, c.eax);  // 006B3B2D push eax
    W32(c.fs_base, c.esp);  // 006B3B2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006B3B35 sub esp, 0x2C
    Push(c, c.ebx);  // 006B3B38 push ebx
    Push(c, c.ebp);  // 006B3B39 push ebp
    Push(c, c.esi);  // 006B3B3A push esi
    Push(c, c.edi);  // 006B3B3B push edi
    c.eax = c.esp + 0x10u;  // 006B3B3C lea eax, [esp+0x10]
    Push(c, c.eax);  // 006B3B40 push eax
    c.ecx = c.esp + 0x50u;  // 006B3B41 lea ecx, [esp+0x50]
    CallAt(c, 0x00119E50, 0x006B3B4A);  // 006B3B45 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 006B3B4D lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 006B3B51 setz bl
    CallAt(c, 0x0011D640, 0x006B3B59);  // 006B3B54 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.edi = R32(c.esp + 0x4Cu);  // 006B3B5B mov edi, [esp+0x4C]
    if (ua != 0) {  // 006B3B5F jz 0x006B3C2E
        Push(c, 0x0u);  // 006B3B65 push 0x00
        c.ecx = c.esp + 0x20u;  // 006B3B67 lea ecx, [esp+0x20]
        CallAt(c, 0x0011D5D0, 0x006B3B70);  // 006B3B6B call 0x0011D5D0
        c.esi = c.eax;  // 006B3B70 mov esi, eax
        Push(c, 0x0u);  // 006B3B72 push 0x00
        c.ecx = c.esp + 0x1Cu;  // 006B3B74 lea ecx, [esp+0x1C]
        W32(c.esp + 0x48u, 0x0u);  // 006B3B78 mov dword ptr [esp+0x48], 0x00
        CallAt(c, 0x0011D5D0, 0x006B3B85);  // 006B3B80 call 0x0011D5D0
        c.ebp = c.eax;  // 006B3B85 mov ebp, eax
        SetLow8(c.ebx, 0x1u);  // 006B3B87 mov bl, 0x01
        Push(c, 0x818350u);  // 006B3B89 push 0x818350
        c.ecx = c.esp + 0x14u;  // 006B3B8E lea ecx, [esp+0x14]
        W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 006B3B92 mov byte ptr [esp+0x48], bl
        CallAt(c, 0x0011EB50, 0x006B3B9B);  // 006B3B96 call 0x0011EB50
        LoadSS(c, 0, R32(0x83EB20u));  // 006B3B9B movss xmm0, dword ptr [0x0083EB20]
        Push(c, c.esi);  // 006B3BA3 push esi
        Push(c, c.ebp);  // 006B3BA4 push ebp
        c.ecx = c.esp + 0x2Cu;  // 006B3BA5 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006B3BA9 push ecx
        Push(c, c.eax);  // 006B3BAA push eax
        c.edx = c.esp + 0x40u;  // 006B3BAB lea edx, [esp+0x40]
        Push(c, c.edx);  // 006B3BAF push edx
        Push(c, c.ecx);  // 006B3BB0 push ecx
        c.eax = c.esp;  // 006B3BB1 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 006B3BB3 mov [esp+0x38], esp
        Push(c, 0x6924A0u);  // 006B3BB7 push 0x6924A0
        Push(c, 0x0u);  // 006B3BBC push 0x00
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006B3BBE movss [esp+0x44], xmm0
        c.xmm[0] = X86Xmm{};  // 006B3BC4 xorps xmm0, xmm0
        Push(c, 0x0u);  // 006B3BC7 push 0x00
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006B3BC9 movss [esp+0x4C], xmm0
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006B3BCF movss [esp+0x50], xmm0
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006B3BD5 movss [esp+0x54], xmm0
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006B3BDB movss [esp+0x58], xmm0
        LoadSS(c, 0, R32(0x83EB90u));  // 006B3BE1 movss xmm0, dword ptr [0x0083EB90]
        Push(c, 0x0u);  // 006B3BE9 push 0x00
        Push(c, 0x0u);  // 006B3BEB push 0x00
        W8(c.esp + 0x70u, uint8_t(0x2u));  // 006B3BED mov byte ptr [esp+0x70], 0x02
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 006B3BF2 movss [esp+0x64], xmm0
        W32(c.eax, c.edi);  // 006B3BF8 mov [eax], edi
        CallAt(c, 0x006D11B0, 0x006B3BFF);  // 006B3BFA call 0x006D11B0
        c.esp = c.esp + 0x2Cu;  // 006B3BFF add esp, 0x2C
        c.ecx = c.esp + 0x10u;  // 006B3C02 lea ecx, [esp+0x10]
        W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006B3C06 mov byte ptr [esp+0x44], bl
        CallAt(c, 0x0011D640, 0x006B3C0F);  // 006B3C0A call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 006B3C0F lea ecx, [esp+0x18]
        W8(c.esp + 0x44u, uint8_t(0x0u));  // 006B3C13 mov byte ptr [esp+0x44], 0x00
        CallAt(c, 0x0011D640, 0x006B3C1D);  // 006B3C18 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 006B3C1D lea ecx, [esp+0x1C]
        W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 006B3C21 mov dword ptr [esp+0x44], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006B3C2E);  // 006B3C29 call 0x0011D640
    }
    c.ecx = R32(0x921F94u);  // 006B3C2E mov ecx, [0x00921F94]
    if (c.ecx != 0) {  // 006B3C36 jz 0x006B3C3D
        c.ecx = c.ecx + 0x4u;  // 006B3C38 add ecx, 0x04
        goto loc_006B3C3F;  // 006B3C3B jmp 0x006B3C3F
    }
    c.ecx = 0u;  // 006B3C3D xor ecx, ecx
loc_006B3C3F:
    Push(c, 0x818340u);  // 006B3C3F push 0x818340
    Push(c, c.ecx);  // 006B3C44 push ecx
    c.ecx = R32(c.ecx);  // 006B3C45 mov ecx, [ecx]
    c.eax = c.esp;  // 006B3C47 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B3C49 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B3C4D mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006B3C54);  // 006B3C4F call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006B3C54 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006B3C57 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006B3C5C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B3C65);  // 006B3C60 call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 006B3C65 lea edx, [esp+0x1C]
    c.ebx = 0x3u;  // 006B3C69 mov ebx, 0x03
    Push(c, c.edx);  // 006B3C6E push edx
    c.ecx = c.esp + 0x50u;  // 006B3C6F lea ecx, [esp+0x50]
    W32(c.esp + 0x48u, c.ebx);  // 006B3C73 mov [esp+0x48], ebx
    CallAt(c, 0x00119E50, 0x006B3C7C);  // 006B3C77 call 0x00119E50
    Push(c, 0x0u);  // 006B3C7C push 0x00
    Push(c, 0x0u);  // 006B3C7E push 0x00
    c.ecx = c.esp + 0x18u;  // 006B3C80 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006B3C84 push ecx
    Push(c, c.eax);  // 006B3C85 push eax
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 006B3C86 mov byte ptr [esp+0x54], 0x04
    CallAt(c, R32(0x9221D0u), 0x006B3C91);  // 006B3C8B call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006B3C91 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 006B3C94 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 006B3C98 mov [esp+0x14], eax
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006B3C9C mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x006B3CA5);  // 006B3CA0 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006B3CA5 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 006B3CA9 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B3CB6);  // 006B3CB1 call 0x0011D640
    Push(c, c.edi);  // 006B3CB6 push edi
    CallAt(c, 0x0011DB20, 0x006B3CBC);  // 006B3CB7 call 0x0011DB20
    c.esi = c.eax;  // 006B3CBC mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B3CBE add esp, 0x04
    if (c.esi == 0) {  // 006B3CC3 jnz 0x006B3CCA
        c.esi = 0x922E94u;  // 006B3CC5 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 006B3CCA push 0xFD2768EA
    c.ecx = c.esi;  // 006B3CCF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B3CD6);  // 006B3CD1 call 0x0011DB70
    if (c.eax == 0) {  // 006B3CD8 jnz 0x006B3CE8
        Push(c, 0xFFFFFFFFu);  // 006B3CDA push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 006B3CDC push 0xFD2768EA
        c.ecx = c.esi;  // 006B3CE1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006B3CE8);  // 006B3CE3 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x14u);  // 006B3CE8 mov edx, [esp+0x14]
    W32(c.eax, c.edx);  // 006B3CEC mov [eax], edx
    c.eax = c.esp + 0x14u;  // 006B3CEE lea eax, [esp+0x14]
    Push(c, c.eax);  // 006B3CF2 push eax
    Push(c, c.edi);  // 006B3CF3 push edi
    CallAt(c, R32(0x92287Cu), 0x006B3CFA);  // 006B3CF4 call [0x0092287C]
    Push(c, c.edi);  // 006B3CFA push edi
    CallAt(c, R32(0x922880u), 0x006B3D01);  // 006B3CFB call [0x00922880]
    SetLow8(c.ebx, uint32_t(R8(0x922ED0u)));  // 006B3D01 mov bl, byte ptr [0x00922ED0]
    Push(c, 0x10u);  // 006B3D07 push 0x10
    CallAt(c, R32(0x922928u), 0x006B3D0F);  // 006B3D09 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 006B3D0F add esp, 0x10
    if (c.eax != 0) {  // 006B3D14 jz 0x006B3D2B
        W32(c.eax, 0x7F4ADCu);  // 006B3D16 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x6A7C40u);  // 006B3D1C mov dword ptr [eax+0x04], 0x6A7C40
        W32(c.eax + 0x8u, c.edi);  // 006B3D23 mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 006B3D26 mov byte ptr [eax+0x0C], bl
        goto loc_006B3D2D;  // 006B3D29 jmp 0x006B3D2D
    }
    c.eax = 0u;  // 006B3D2B xor eax, eax
loc_006B3D2D:
    Push(c, 0x0u);  // 006B3D2D push 0x00
    Push(c, c.eax);  // 006B3D2F push eax
    Push(c, c.edi);  // 006B3D30 push edi
    Push(c, 0x0u);  // 006B3D31 push 0x00
    Push(c, 0x0u);  // 006B3D33 push 0x00
    Push(c, 0x0u);  // 006B3D35 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B3D3D);  // 006B3D37 call [0x0092216C]
    c.ecx = R32(c.esp + 0x54u);  // 006B3D3D mov ecx, [esp+0x54]
    c.esp = c.esp + 0x18u;  // 006B3D41 add esp, 0x18
    c.edi = Pop(c);  // 006B3D44 pop edi
    c.esi = Pop(c);  // 006B3D45 pop esi
    c.ebp = Pop(c);  // 006B3D46 pop ebp
    W32(c.fs_base, c.ecx);  // 006B3D47 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B3D4E pop ebx
    c.esp = c.esp + 0x38u;  // 006B3D4F add esp, 0x38
    return Ret(c);  // 006B3D52 ret
}

// BroLvl_omaha_beach_Building5Panzers_WaitNotify_6B4240 (006B4240): the texts origin_panzer_2_target, origin_grenade_target, building_5_panzer_1, building_5_panzer_2, finished spawning, node_building_5_panzer_1, node_building_5_panzer_2, SQD_SMI_SIT_12_Panzerschr; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_StartThread_ent_str_f_OMAHEACH, Scr_Wait; the script interface's 0x9221C4, 0x922520, 0x92220C; an SEH frame
void BroLvl_omaha_beach_Building5Panzers_WaitNotify_6B4240(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006B4240 push 0xFFFFFFFF
    Push(c, 0x35DDE3u);  // 006B4242 push 0x35DDE3
    c.eax = R32(c.fs_base);  // 006B4247 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B424D push eax
    W32(c.fs_base, c.esp);  // 006B424E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006B4255 sub esp, 0x14
    Push(c, c.ebx);  // 006B4258 push ebx
    Push(c, c.esi);  // 006B4259 push esi
    Push(c, c.edi);  // 006B425A push edi
    Push(c, 0x8183F0u);  // 006B425B push 0x8183F0
    c.ecx = c.esp + 0x10u;  // 006B4260 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006B4269);  // 006B4264 call 0x0011EB50
    Push(c, 0x0u);  // 006B4269 push 0x00
    Push(c, 0x0u);  // 006B426B push 0x00
    Push(c, 0x0u);  // 006B426D push 0x00
    c.eax = c.esp + 0x18u;  // 006B426F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006B4273 push 0xD786B4C
    Push(c, c.eax);  // 006B4278 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 006B4279 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006B4287);  // 006B4281 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006B4287 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006B428A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006B428D lea ecx, [esp+0x0C]
    W32(c.esp + 0x14u, c.eax);  // 006B4291 mov [esp+0x14], eax
    W32(c.esp + 0x28u, c.esi);  // 006B4295 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x006B429E);  // 006B4299 call 0x0011D640
    Push(c, 0x8183D8u);  // 006B429E push 0x8183D8
    c.ecx = c.esp + 0x10u;  // 006B42A3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006B42AC);  // 006B42A7 call 0x0011EB50
    Push(c, 0x0u);  // 006B42AC push 0x00
    Push(c, 0x0u);  // 006B42AE push 0x00
    Push(c, 0x0u);  // 006B42B0 push 0x00
    c.ecx = c.esp + 0x18u;  // 006B42B2 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006B42B6 push 0xD786B4C
    Push(c, c.ecx);  // 006B42BB push ecx
    W32(c.esp + 0x3Cu, 0x1u);  // 006B42BC mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221C4u), 0x006B42CA);  // 006B42C4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B42CA add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006B42CD lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 006B42D1 mov [esp+0x18], eax
    W32(c.esp + 0x28u, c.esi);  // 006B42D5 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x006B42DE);  // 006B42D9 call 0x0011D640
    Push(c, 0x8183C4u);  // 006B42DE push 0x8183C4
    c.ecx = c.esp + 0x10u;  // 006B42E3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006B42EC);  // 006B42E7 call 0x0011EB50
    Push(c, 0x0u);  // 006B42EC push 0x00
    Push(c, 0x0u);  // 006B42EE push 0x00
    Push(c, 0x0u);  // 006B42F0 push 0x00
    c.edx = c.esp + 0x18u;  // 006B42F2 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006B42F6 push 0xD786B4C
    Push(c, c.edx);  // 006B42FB push edx
    W32(c.esp + 0x3Cu, 0x2u);  // 006B42FC mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006B430A);  // 006B4304 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B430A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006B430D lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 006B4311 mov edi, eax
    W32(c.esp + 0x28u, c.esi);  // 006B4313 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x006B431C);  // 006B4317 call 0x0011D640
    Push(c, 0x8183B0u);  // 006B431C push 0x8183B0
    c.ecx = c.esp + 0x10u;  // 006B4321 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006B432A);  // 006B4325 call 0x0011EB50
    Push(c, 0x0u);  // 006B432A push 0x00
    Push(c, 0x0u);  // 006B432C push 0x00
    Push(c, 0x0u);  // 006B432E push 0x00
    c.eax = c.esp + 0x18u;  // 006B4330 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006B4334 push 0xD786B4C
    Push(c, c.eax);  // 006B4339 push eax
    W32(c.esp + 0x3Cu, 0x3u);  // 006B433A mov dword ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221C4u), 0x006B4348);  // 006B4342 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B4348 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006B434B lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 006B434F mov ebx, eax
    W32(c.esp + 0x28u, c.esi);  // 006B4351 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x006B435A);  // 006B4355 call 0x0011D640
    Push(c, 0x0u);  // 006B435A push 0x00
    Push(c, c.edi);  // 006B435C push edi
    CallAt(c, R32(0x922520u), 0x006B4363);  // 006B435D call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006B4363 add esp, 0x08
    Push(c, 0x7F6000u);  // 006B4366 push 0x7F6000
    Push(c, c.ecx);  // 006B436B push ecx
    c.edi = c.eax;  // 006B436C mov edi, eax
    W32(c.esp + 0x14u, c.esp);  // 006B436E mov [esp+0x14], esp
    c.eax = c.esp;  // 006B4372 mov eax, esp
    W32(c.eax, c.edi);  // 006B4374 mov [eax], edi
    CallAt(c, 0x0011E750, 0x006B437B);  // 006B4376 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006B437B add esp, 0x08
    Push(c, 0x818394u);  // 006B437E push 0x818394
    c.ecx = c.esp + 0x10u;  // 006B4383 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006B438C);  // 006B4387 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 006B438C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006B4390 push ecx
    Push(c, c.eax);  // 006B4391 push eax
    Push(c, c.ecx);  // 006B4392 push ecx
    c.eax = c.esp;  // 006B4393 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B4395 mov [esp+0x28], esp
    Push(c, 0x6AA6C0u);  // 006B4399 push 0x6AA6C0
    Push(c, 0x0u);  // 006B439E push 0x00
    Push(c, 0x0u);  // 006B43A0 push 0x00
    Push(c, 0x0u);  // 006B43A2 push 0x00
    Push(c, 0x0u);  // 006B43A4 push 0x00
    W32(c.esp + 0x48u, 0x4u);  // 006B43A6 mov dword ptr [esp+0x48], 0x04
    W32(c.eax, c.edi);  // 006B43AE mov [eax], edi
    CallAt(c, 0x006D1250, 0x006B43B5);  // 006B43B0 call 0x006D1250
    c.esp = c.esp + 0x20u;  // 006B43B5 add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 006B43B8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.esi);  // 006B43BC mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x006B43C5);  // 006B43C0 call 0x0011D640
    Push(c, 0x0u);  // 006B43C5 push 0x00
    Push(c, c.ebx);  // 006B43C7 push ebx
    CallAt(c, R32(0x922520u), 0x006B43CE);  // 006B43C8 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006B43CE add esp, 0x08
    Push(c, 0x7F6000u);  // 006B43D1 push 0x7F6000
    Push(c, c.ecx);  // 006B43D6 push ecx
    c.edi = c.eax;  // 006B43D7 mov edi, eax
    c.eax = c.esp;  // 006B43D9 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006B43DB mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 006B43DF mov [eax], edi
    CallAt(c, 0x0011E750, 0x006B43E6);  // 006B43E1 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006B43E6 add esp, 0x08
    Push(c, 0x818378u);  // 006B43E9 push 0x818378
    c.ecx = c.esp + 0x18u;  // 006B43EE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B43F7);  // 006B43F2 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 006B43F7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B43FB push edx
    Push(c, c.eax);  // 006B43FC push eax
    Push(c, c.ecx);  // 006B43FD push ecx
    c.eax = c.esp;  // 006B43FE mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B4400 mov [esp+0x28], esp
    Push(c, 0x6AA6C0u);  // 006B4404 push 0x6AA6C0
    Push(c, 0x0u);  // 006B4409 push 0x00
    Push(c, 0x0u);  // 006B440B push 0x00
    Push(c, 0x0u);  // 006B440D push 0x00
    Push(c, 0x0u);  // 006B440F push 0x00
    W32(c.esp + 0x48u, 0x5u);  // 006B4411 mov dword ptr [esp+0x48], 0x05
    W32(c.eax, c.edi);  // 006B4419 mov [eax], edi
    CallAt(c, 0x006D1250, 0x006B4420);  // 006B441B call 0x006D1250
    c.esp = c.esp + 0x20u;  // 006B4420 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 006B4423 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.esi);  // 006B4427 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x006B4430);  // 006B442B call 0x0011D640
    Push(c, 0x402CCCCDu);  // 006B4430 push 0x402CCCCD
    CallAt(c, 0x0011E4F0, 0x006B443A);  // 006B4435 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006B443A add esp, 0x04
    Push(c, 0x81835Cu);  // 006B443D push 0x81835C
    c.ecx = c.esp + 0x14u;  // 006B4442 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B444B);  // 006B4446 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006B444B mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x968u);  // 006B4450 mov eax, [eax+0x968]
    Push(c, 0x0u);  // 006B4456 push 0x00
    Push(c, 0x0u);  // 006B4458 push 0x00
    c.ecx = c.esp + 0x18u;  // 006B445A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006B445E push ecx
    Push(c, c.eax);  // 006B445F push eax
    W32(c.esp + 0x38u, 0x6u);  // 006B4460 mov dword ptr [esp+0x38], 0x06
    CallAt(c, R32(0x92220Cu), 0x006B446E);  // 006B4468 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006B446E add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006B4471 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 006B4475 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x006B447E);  // 006B4479 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 006B447E mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 006B4482 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 006B4489 pop edi
    c.esi = Pop(c);  // 006B448A pop esi
    c.ebx = Pop(c);  // 006B448B pop ebx
    c.esp = c.esp + 0x20u;  // 006B448C add esp, 0x20
    return Ret(c);  // 006B448F ret
}

// BroLvl_omaha_beach_SkipToWarehouse_WaitOnObjectLoop_6B5440 (006B5440): the texts targetname, warehouse_skip, warehouse, objective_complete_; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, BroLvl_omaheach_EntVecThreads, BroScr_GetFriendlyChainNode, ScrString_AppendInt, Scr_HashScriptString, Scr_WaitFrames; the script interface's 0x922540, 0x9221CC, 0x922AB8, 0x9227F4, 0x92249C, 0x922618, 0x9221A4; a loop; an SEH frame
void BroLvl_omaha_beach_SkipToWarehouse_WaitOnObjectLoop_6B5440(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006B5440 push 0xFFFFFFFF
    Push(c, 0x35DEF9u);  // 006B5442 push 0x35DEF9
    c.eax = R32(c.fs_base);  // 006B5447 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B544D push eax
    W32(c.fs_base, c.esp);  // 006B544E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006B5455 sub esp, 0x2C
    c.eax = R32(0x921F94u);  // 006B5458 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x840u);  // 006B545D mov eax, [eax+0x840]
    Push(c, c.esi);  // 006B5463 push esi
    Push(c, c.edi);  // 006B5464 push edi
    Push(c, c.eax);  // 006B5465 push eax
    CallAt(c, R32(0x922540u), 0x006B546C);  // 006B5466 call [0x00922540]
    c.ecx = R32(0x921F94u);  // 006B546C mov ecx, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006B5472 add esp, 0x04
    W32(c.ecx + 0x844u, 0x5u);  // 006B5475 mov dword ptr [ecx+0x844], 0x05
    Push(c, 0x82DDA8u);  // 006B547F push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 006B5484 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006B548D);  // 006B5488 call 0x0011EB50
    Push(c, 0x8184D4u);  // 006B548D push 0x8184D4
    c.ecx = c.esp + 0xCu;  // 006B5492 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, 0x0u);  // 006B5496 mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011EB50, 0x006B54A3);  // 006B549E call 0x0011EB50
    Push(c, 0x0u);  // 006B54A3 push 0x00
    Push(c, 0x0u);  // 006B54A5 push 0x00
    c.edx = c.esp + 0x14u;  // 006B54A7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006B54AB push edx
    c.eax = c.esp + 0x14u;  // 006B54AC lea eax, [esp+0x14]
    Push(c, c.eax);  // 006B54B0 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 006B54B1 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221CCu), 0x006B54BC);  // 006B54B6 call [0x009221CC]
    c.esi = c.eax;  // 006B54BC mov esi, eax
    c.esp = c.esp + 0x10u;  // 006B54BE add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 006B54C4 jnz 0x006B54C8
        c.esi = 0u;  // 006B54C6 xor esi, esi
    }
    c.ecx = c.esp + 0x8u;  // 006B54C8 lea ecx, [esp+0x08]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 006B54CC mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x006B54D6);  // 006B54D1 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006B54D6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 006B54DA mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B54E7);  // 006B54E2 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 006B54E7 lea ecx, [esp+0x28]
    Push(c, c.esi);  // 006B54EB push esi
    Push(c, c.ecx);  // 006B54EC push ecx
    CallAt(c, R32(0x922AB8u), 0x006B54F3);  // 006B54ED call [0x00922AB8]
    c.edx = R32(c.eax);  // 006B54F3 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 006B54F5 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 006B54F9 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 006B54FC mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 006B5500 mov edx, [eax+0x08]
    c.ecx = R32(0x921FA8u);  // 006B5503 mov ecx, [0x00921FA8]
    c.eax = c.esp + 0x24u;  // 006B5509 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006B550D push eax
    Push(c, c.ecx);  // 006B550E push ecx
    W32(c.esp + 0x34u, c.edx);  // 006B550F mov [esp+0x34], edx
    CallAt(c, R32(0x9227F4u), 0x006B5519);  // 006B5513 call [0x009227F4]
    c.edx = c.esp + 0x38u;  // 006B5519 lea edx, [esp+0x38]
    Push(c, c.esi);  // 006B551D push esi
    Push(c, c.edx);  // 006B551E push edx
    CallAt(c, R32(0x922AB8u), 0x006B5525);  // 006B551F call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006B5525 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B5527 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B552A mov eax, [eax+0x08]
    Push(c, c.eax);  // 006B552D push eax
    Push(c, c.edx);  // 006B552E push edx
    Push(c, c.ecx);  // 006B552F push ecx
    CallAt(c, R32(0x92249Cu), 0x006B5536);  // 006B5530 call [0x0092249C]
    Push(c, c.eax);  // 006B5536 push eax
    CallAt(c, 0x0011E780, 0x006B553C);  // 006B5537 call 0x0011E780
    c.eax = c.esp + 0x50u;  // 006B553C lea eax, [esp+0x50]
    Push(c, c.esi);  // 006B5540 push esi
    Push(c, c.eax);  // 006B5541 push eax
    CallAt(c, R32(0x922AB8u), 0x006B5548);  // 006B5542 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006B5548 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B554A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B554D mov eax, [eax+0x08]
    c.xmm[0] = X86Xmm{};  // 006B5550 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83F01Cu));  // 006B5553 movss xmm1, dword ptr [0x0083F01C]
    c.esp = c.esp + 0x2Cu;  // 006B555B add esp, 0x2C
    c.esi = c.esp;  // 006B555E mov esi, esp
    W8(c.esi, uint8_t(0x0u));  // 006B5560 mov byte ptr [esi], 0x00
    W32(c.esp + 0x10u, c.esp);  // 006B5563 mov [esp+0x10], esp
    c.esp = c.esp - 0xCu;  // 006B5567 sub esp, 0x0C
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B556A movss [esp+0x2C], xmm0
    c.edi = R32(c.esp + 0x2Cu);  // 006B5570 mov edi, [esp+0x2C]
    c.esi = c.esp;  // 006B5574 mov esi, esp
    W32(c.esi, c.edi);  // 006B5576 mov [esi], edi
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 006B5578 movss [esp+0x30], xmm1
    c.edi = R32(c.esp + 0x30u);  // 006B557E mov edi, [esp+0x30]
    W32(c.esi + 0x4u, c.edi);  // 006B5582 mov [esi+0x04], edi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006B5585 movss [esp+0x34], xmm0
    c.edi = R32(c.esp + 0x34u);  // 006B558B mov edi, [esp+0x34]
    W32(c.esi + 0x8u, c.edi);  // 006B558F mov [esi+0x08], edi
    c.esp = c.esp - 0xCu;  // 006B5592 sub esp, 0x0C
    c.esi = c.esp;  // 006B5595 mov esi, esp
    W32(c.esi, c.ecx);  // 006B5597 mov [esi], ecx
    W32(c.esi + 0x4u, c.edx);  // 006B5599 mov [esi+0x04], edx
    W32(c.esi + 0x8u, c.eax);  // 006B559C mov [esi+0x08], eax
    CallAt(c, 0x006B0C20, 0x006B55A4);  // 006B559F call 0x006B0C20
    c.esp = c.esp + 0x18u;  // 006B55A4 add esp, 0x18
    c.ecx = c.esp;  // 006B55A7 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B55A9 mov [esp+0x10], esp
    Push(c, 0x8184C8u);  // 006B55AD push 0x8184C8
    CallAt(c, 0x0011EB50, 0x006B55B7);  // 006B55B2 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 006B55B7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006B55BB push ecx
    CallAt(c, 0x001AA3B0, 0x006B55C1);  // 006B55BC call 0x001AA3B0
    c.edx = R32(0x921F94u);  // 006B55C1 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 006B55C7 mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x18u;  // 006B55CD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006B55D1 push ecx
    Push(c, c.eax);  // 006B55D2 push eax
    CallAt(c, R32(0x922618u), 0x006B55D9);  // 006B55D3 call [0x00922618]
    c.esp = c.esp + 0x10u;  // 006B55D9 add esp, 0x10
    c.esi = 0x1u;  // 006B55DC mov esi, 0x01
loc_006B55E1:
    c.eax = R32(0x921F94u);  // 006B55E1 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B55E8 jz 0x006B55EF
        c.edi = c.eax + 0x4u;  // 006B55EA lea edi, [eax+0x04]
        goto loc_006B55F1;  // 006B55ED jmp 0x006B55F1
    }
    c.edi = 0u;  // 006B55EF xor edi, edi
loc_006B55F1:
    Push(c, c.esi);  // 006B55F1 push esi
    c.edx = c.esp + 0x18u;  // 006B55F2 lea edx, [esp+0x18]
    Push(c, 0x8184ACu);  // 006B55F6 push 0x8184AC
    Push(c, c.edx);  // 006B55FB push edx
    CallAt(c, 0x0011A7D0, 0x006B5601);  // 006B55FC call 0x0011A7D0
    Push(c, c.eax);  // 006B5601 push eax
    c.eax = c.esp + 0x28u;  // 006B5602 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006B5606 push eax
    W32(c.esp + 0x50u, 0x2u);  // 006B5607 mov dword ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D8B0, 0x006B5614);  // 006B560F call 0x0011D8B0
    c.eax = R32(c.eax);  // 006B5614 mov eax, [eax]
    c.ecx = R32(c.edi);  // 006B5616 mov ecx, [edi]
    Push(c, c.eax);  // 006B5618 push eax
    Push(c, c.ecx);  // 006B5619 push ecx
    CallAt(c, R32(0x9221A4u), 0x006B5620);  // 006B561A call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 006B5620 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 006B5623 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 006B5627 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B5634);  // 006B562F call 0x0011D640
    Push(c, 0x0u);  // 006B5634 push 0x00
    CallAt(c, 0x0011E540, 0x006B563B);  // 006B5636 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 006B563B add esp, 0x04
    c.esi = c.esi + 1u;  // 006B563E inc esi
    if (int32_t(c.esi) < int32_t(0x7u)) goto loc_006B55E1;  // 006B5642 jl 0x006B55E1
    c.ecx = R32(c.esp + 0x34u);  // 006B5644 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 006B5648 pop edi
    W32(c.fs_base, c.ecx);  // 006B5649 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006B5650 pop esi
    c.esp = c.esp + 0x38u;  // 006B5651 add esp, 0x38
    return Ret(c);  // 006B5654 ret
}

// BroLvl_omaha_beach_BloomfieldMortar_Wait_6BD5F0 (006BD5F0): the texts OMA_E07L04f_HAW_Takeoutth, targetname, node_bloomfield_mortar, BAN_BLO_Howdoyalikethat, first_bunker_chain_node; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_WaitTill, BroLvl_omaha_beach_First88MortarThrow, BroLvl_omaheach_SetGoalNodeByTargetname; the script interface's 0x92220C, 0x9221CC, 0x922688, 0x9221A4, 0x922928, 0x92216C; an SEH frame
void BroLvl_omaha_beach_BloomfieldMortar_Wait_6BD5F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006BD5F0 push 0xFFFFFFFF
    Push(c, 0x35E76Bu);  // 006BD5F2 push 0x35E76B
    c.eax = R32(c.fs_base);  // 006BD5F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006BD5FD push eax
    W32(c.fs_base, c.esp);  // 006BD5FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006BD605 sub esp, 0x0C
    Push(c, c.esi);  // 006BD608 push esi
    Push(c, 0x818B20u);  // 006BD609 push 0x818B20
    c.ecx = c.esp + 0x8u;  // 006BD60E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006BD617);  // 006BD612 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006BD617 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 006BD61C mov eax, [eax+0x8A0]
    Push(c, 0x0u);  // 006BD622 push 0x00
    Push(c, 0x0u);  // 006BD624 push 0x00
    c.ecx = c.esp + 0xCu;  // 006BD626 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006BD62A push ecx
    Push(c, c.eax);  // 006BD62B push eax
    W32(c.esp + 0x28u, 0x0u);  // 006BD62C mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x92220Cu), 0x006BD63A);  // 006BD634 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006BD63A or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006BD63D add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006BD640 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 006BD644 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006BD64D);  // 006BD648 call 0x0011D640
    Push(c, 0x40000000u);  // 006BD64D push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006BD657);  // 006BD652 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006BD657 add esp, 0x04
    Push(c, 0x82DDA8u);  // 006BD65A push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 006BD65F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006BD668);  // 006BD663 call 0x0011EB50
    Push(c, 0x816168u);  // 006BD668 push 0x816168
    c.ecx = c.esp + 0xCu;  // 006BD66D lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0x1u);  // 006BD671 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011EB50, 0x006BD67E);  // 006BD679 call 0x0011EB50
    Push(c, 0x0u);  // 006BD67E push 0x00
    Push(c, 0x0u);  // 006BD680 push 0x00
    c.edx = c.esp + 0x14u;  // 006BD682 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006BD686 push edx
    c.eax = c.esp + 0x14u;  // 006BD687 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006BD68B push eax
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 006BD68C mov byte ptr [esp+0x28], 0x02
    CallAt(c, R32(0x9221CCu), 0x006BD697);  // 006BD691 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006BD697 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x4u, c.eax);  // 006BD69C mov [esp+0x04], eax
    if (ua == ub) {  // 006BD6A0 jnz 0x006BD6AA
        W32(c.esp + 0x4u, 0x0u);  // 006BD6A2 mov dword ptr [esp+0x04], 0x00
    }
    c.ecx = R32(0x921F94u);  // 006BD6AA mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x854u);  // 006BD6B0 mov eax, [ecx+0x854]
    c.edx = c.esp + 0x4u;  // 006BD6B6 lea edx, [esp+0x04]
    Push(c, c.edx);  // 006BD6BA push edx
    Push(c, c.eax);  // 006BD6BB push eax
    CallAt(c, R32(0x922688u), 0x006BD6C2);  // 006BD6BC call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006BD6C2 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006BD6C5 lea ecx, [esp+0x08]
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 006BD6C9 mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D640, 0x006BD6D3);  // 006BD6CE call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006BD6D3 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 006BD6D7 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006BD6E0);  // 006BD6DB call 0x0011D640
    c.eax = 0x32304Cu;  // 006BD6E0 mov eax, 0x32304C
    Push(c, c.eax);  // 006BD6E5 push eax
    Push(c, c.ecx);  // 006BD6E6 push ecx
    c.ecx = R32(0x921F94u);  // 006BD6E7 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x854u);  // 006BD6ED mov edx, [ecx+0x854]
    c.eax = c.esp;  // 006BD6F3 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006BD6F5 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006BD6F9 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006BD700);  // 006BD6FB call 0x0011E570
    c.eax = R32(0x921F94u);  // 006BD700 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006BD705 add esp, 0x08
    if (c.eax != 0) {  // 006BD70A jz 0x006BD711
        c.ecx = c.eax + 0x4u;  // 006BD70C lea ecx, [eax+0x04]
        goto loc_006BD713;  // 006BD70F jmp 0x006BD713
    }
    c.ecx = 0u;  // 006BD711 xor ecx, ecx
loc_006BD713:
    Push(c, c.ecx);  // 006BD713 push ecx
    c.ecx = R32(c.ecx);  // 006BD714 mov ecx, [ecx]
    c.eax = c.esp;  // 006BD716 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006BD718 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 006BD71C mov [eax], ecx
    CallAt(c, 0x006ADEF0, 0x006BD723);  // 006BD71E call 0x006ADEF0
    c.edx = R32(c.esp + 0x24u);  // 006BD723 mov edx, [esp+0x24]
    Push(c, 0x88BD964Fu);  // 006BD727 push 0x88BD964F
    Push(c, c.edx);  // 006BD72C push edx
    CallAt(c, R32(0x9221A4u), 0x006BD733);  // 006BD72D call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 006BD733 add esp, 0x0C
    Push(c, 0x811FB0u);  // 006BD736 push 0x811FB0
    c.ecx = c.esp + 0x10u;  // 006BD73B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006BD744);  // 006BD73F call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006BD744 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 006BD749 mov eax, [eax+0x8A0]
    Push(c, 0x0u);  // 006BD74F push 0x00
    Push(c, 0x0u);  // 006BD751 push 0x00
    c.ecx = c.esp + 0x14u;  // 006BD753 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006BD757 push ecx
    Push(c, c.eax);  // 006BD758 push eax
    W32(c.esp + 0x28u, 0x3u);  // 006BD759 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x92220Cu), 0x006BD767);  // 006BD761 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006BD767 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006BD76A lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 006BD76E mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x006BD777);  // 006BD772 call 0x0011D640
    Push(c, c.ecx);  // 006BD777 push ecx
    c.ecx = c.esp;  // 006BD778 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006BD77A mov [esp+0x10], esp
    Push(c, 0x818B08u);  // 006BD77E push 0x818B08
    CallAt(c, 0x0011EB50, 0x006BD788);  // 006BD783 call 0x0011EB50
    CallAt(c, 0x00692D20, 0x006BD78D);  // 006BD788 call 0x00692D20
    c.eax = R32(0x921F94u);  // 006BD78D mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006BD792 add esp, 0x04
    if (c.eax != 0) {  // 006BD797 jz 0x006BD79E
        c.eax = c.eax + 0x4u;  // 006BD799 add eax, 0x04
        goto loc_006BD7A0;  // 006BD79C jmp 0x006BD7A0
    }
    c.eax = 0u;  // 006BD79E xor eax, eax
loc_006BD7A0:
    c.esi = R32(c.eax);  // 006BD7A0 mov esi, [eax]
    Push(c, 0xCu);  // 006BD7A2 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BD7AA);  // 006BD7A4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BD7AA add esp, 0x04
    if (c.eax != 0) {  // 006BD7AF jz 0x006BD7C3
        W32(c.eax, 0x7F5BA0u);  // 006BD7B1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6BCEC0u);  // 006BD7B7 mov dword ptr [eax+0x04], 0x6BCEC0
        W32(c.eax + 0x8u, c.esi);  // 006BD7BE mov [eax+0x08], esi
        goto loc_006BD7C5;  // 006BD7C1 jmp 0x006BD7C5
    }
    c.eax = 0u;  // 006BD7C3 xor eax, eax
loc_006BD7C5:
    Push(c, 0x0u);  // 006BD7C5 push 0x00
    Push(c, c.eax);  // 006BD7C7 push eax
    Push(c, c.esi);  // 006BD7C8 push esi
    Push(c, 0x0u);  // 006BD7C9 push 0x00
    Push(c, 0x0u);  // 006BD7CB push 0x00
    Push(c, 0x0u);  // 006BD7CD push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BD7D5);  // 006BD7CF call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006BD7D5 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006BD7DA add esp, 0x18
    if (c.eax != 0) {  // 006BD7DF jz 0x006BD7E6
        c.eax = c.eax + 0x4u;  // 006BD7E1 add eax, 0x04
        goto loc_006BD7E8;  // 006BD7E4 jmp 0x006BD7E8
    }
    c.eax = 0u;  // 006BD7E6 xor eax, eax
loc_006BD7E8:
    c.esi = R32(c.eax);  // 006BD7E8 mov esi, [eax]
    Push(c, 0xCu);  // 006BD7EA push 0x0C
    CallAt(c, R32(0x922928u), 0x006BD7F2);  // 006BD7EC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BD7F2 add esp, 0x04
    if (c.eax != 0) {  // 006BD7F7 jz 0x006BD80B
        W32(c.eax, 0x7F5BA0u);  // 006BD7F9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x698DB0u);  // 006BD7FF mov dword ptr [eax+0x04], 0x698DB0
        W32(c.eax + 0x8u, c.esi);  // 006BD806 mov [eax+0x08], esi
        goto loc_006BD80D;  // 006BD809 jmp 0x006BD80D
    }
    c.eax = 0u;  // 006BD80B xor eax, eax
loc_006BD80D:
    Push(c, 0x0u);  // 006BD80D push 0x00
    Push(c, c.eax);  // 006BD80F push eax
    Push(c, c.esi);  // 006BD810 push esi
    Push(c, 0x0u);  // 006BD811 push 0x00
    Push(c, 0x0u);  // 006BD813 push 0x00
    Push(c, 0x0u);  // 006BD815 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BD81D);  // 006BD817 call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 006BD81D mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 006BD821 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 006BD824 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006BD82B pop esi
    c.esp = c.esp + 0x18u;  // 006BD82C add esp, 0x18
    return Ret(c);  // 006BD82F ret
}

// BroLvl_omaha_beach_BeachArtilleryDirt_Wait_6C3E70 (006C3E70): the texts omaha_artillery_dirt, beach; calls Scr_Wait, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, Scr_GetArgStrings, Scr_HashName, Scr_StartThread_ent_arrent_str_i_f_f_b_OMAHEACH, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_omaha_beach_BeachArtilleryDirt_Wait_6C3E70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006C3E70 push 0xFFFFFFFF
    Push(c, 0x35E9EAu);  // 006C3E72 push 0x35E9EA
    c.eax = R32(c.fs_base);  // 006C3E77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C3E7D push eax
    W32(c.fs_base, c.esp);  // 006C3E7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006C3E85 sub esp, 0x28
    Push(c, c.ebx);  // 006C3E88 push ebx
    Push(c, c.esi);  // 006C3E89 push esi
    Push(c, c.edi);  // 006C3E8A push edi
    Push(c, 0x3F800000u);  // 006C3E8B push 0x3F800000
    W32(c.esp + 0x40u, 0x1u);  // 006C3E90 mov dword ptr [esp+0x40], 0x01
    CallAt(c, 0x0011E4F0, 0x006C3E9D);  // 006C3E98 call 0x0011E4F0
    c.esi = R32(0x921F94u);  // 006C3E9D mov esi, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006C3EA3 add esp, 0x04
    c.eax = c.esp + 0xCu;  // 006C3EA6 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C3EAA push eax
    c.ecx = c.esp + 0x14u;  // 006C3EAB lea ecx, [esp+0x14]
    c.esi = c.esi + 0x8DCu;  // 006C3EAF add esi, 0x8DC
    Push(c, c.ecx);  // 006C3EB5 push ecx
    c.edi = 0x6130808u;  // 006C3EB6 mov edi, 0x6130808
    c.ecx = c.esi;  // 006C3EBB mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 006C3EBD mov [esp+0x14], edi
    CallAt(c, 0x0045E6D0, 0x006C3EC6);  // 006C3EC1 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006C3EC6 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 006C3EC9 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 006C3ECF jnz 0x006C3EF2
        c.edx = R32(0x922EC0u);  // 006C3ED1 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x20u;  // 006C3ED7 lea eax, [esp+0x20]
        Push(c, c.eax);  // 006C3EDB push eax
        c.ecx = c.esp + 0x1Cu;  // 006C3EDC lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 006C3EE0 push ecx
        c.ecx = c.esi;  // 006C3EE1 mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 006C3EE3 mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.edx);  // 006C3EE7 mov [esp+0x2C], edx
        CallAt(c, 0x004608A0, 0x006C3EF0);  // 006C3EEB call 0x004608A0
        c.eax = R32(c.eax);  // 006C3EF0 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x5u);  // 006C3EF2 mov dword ptr [eax+0x0C], 0x05
    c.esi = R32(0x921F94u);  // 006C3EF9 mov esi, [0x00921F94]
    c.edx = c.esp + 0x10u;  // 006C3EFF lea edx, [esp+0x10]
    Push(c, c.edx);  // 006C3F03 push edx
    c.eax = c.esp + 0x10u;  // 006C3F04 lea eax, [esp+0x10]
    c.esi = c.esi + 0x938u;  // 006C3F08 add esi, 0x938
    Push(c, c.eax);  // 006C3F0E push eax
    c.ecx = c.esi;  // 006C3F0F mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006C3F11 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006C3F1A);  // 006C3F15 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006C3F1A mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006C3F1D mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006C3F23 jnz 0x006C3F46
        c.ecx = R32(0x922EC0u);  // 006C3F25 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x20u;  // 006C3F2B lea edx, [esp+0x20]
        Push(c, c.edx);  // 006C3F2F push edx
        c.eax = c.esp + 0x1Cu;  // 006C3F30 lea eax, [esp+0x1C]
        W32(c.esp + 0x28u, c.ecx);  // 006C3F34 mov [esp+0x28], ecx
        Push(c, c.eax);  // 006C3F38 push eax
        c.ecx = c.esi;  // 006C3F39 mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 006C3F3B mov [esp+0x28], edi
        CallAt(c, 0x004608A0, 0x006C3F44);  // 006C3F3F call 0x004608A0
        c.eax = R32(c.eax);  // 006C3F44 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0xAu);  // 006C3F46 mov dword ptr [eax+0x0C], 0x0A
    c.esi = R32(0x921F94u);  // 006C3F4D mov esi, [0x00921F94]
    c.ecx = c.esp + 0x10u;  // 006C3F53 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006C3F57 push ecx
    c.edx = c.esp + 0x10u;  // 006C3F58 lea edx, [esp+0x10]
    c.esi = c.esi + 0x858u;  // 006C3F5C add esi, 0x858
    Push(c, c.edx);  // 006C3F62 push edx
    c.ecx = c.esi;  // 006C3F63 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006C3F65 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006C3F6E);  // 006C3F69 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006C3F6E mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006C3F71 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006C3F77 jnz 0x006C3F99
        c.eax = R32(0x922EC0u);  // 006C3F79 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x20u;  // 006C3F7E lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 006C3F82 push ecx
        c.edx = c.esp + 0x1Cu;  // 006C3F83 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 006C3F87 push edx
        c.ecx = c.esi;  // 006C3F88 mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 006C3F8A mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.eax);  // 006C3F8E mov [esp+0x2C], eax
        CallAt(c, 0x004608A0, 0x006C3F97);  // 006C3F92 call 0x004608A0
        c.eax = R32(c.eax);  // 006C3F97 mov eax, [eax]
    }
    c.ebx = 0u;  // 006C3F99 xor ebx, ebx
    W32(c.eax + 0xCu, c.ebx);  // 006C3F9B mov [eax+0x0C], ebx
    c.ecx = R32(0x921F94u);  // 006C3F9E mov ecx, [0x00921F94]
    Push(c, 0x818600u);  // 006C3FA4 push 0x818600
    c.eax = c.esp + 0x14u;  // 006C3FA9 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006C3FAD push eax
    c.ecx = c.ecx + 0x984u;  // 006C3FAE add ecx, 0x984
    W32(c.esp + 0x18u, c.edi);  // 006C3FB4 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x006C3FBD);  // 006C3FB8 call 0x00461120
    c.ecx = c.eax;  // 006C3FBD mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C3FC4);  // 006C3FBF call 0x0011DD20
    W32(c.esp + 0x28u, c.ebx);  // 006C3FC4 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 006C3FC8 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 006C3FCC mov [esp+0x30], ebx
    Push(c, c.ebx);  // 006C3FD0 push ebx
    c.ecx = c.esp + 0x2Cu;  // 006C3FD1 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006C3FD5 push ecx
    c.eax = 0xD786B4Cu;  // 006C3FD6 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006C3FDB push eax
    c.edx = c.esp + 0x54u;  // 006C3FDC lea edx, [esp+0x54]
    Push(c, c.edx);  // 006C3FE0 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006C3FE1 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011F5D0, 0x006C3FEB);  // 006C3FE6 call 0x0011F5D0
    c.eax = R32(0x921F94u);  // 006C3FEB mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006C3FF0 add esp, 0x10
    if (c.eax != c.ebx) {  // 006C3FF5 jz 0x006C3FFC
        c.esi = c.eax + 0x4u;  // 006C3FF7 lea esi, [eax+0x04]
        goto loc_006C3FFE;  // 006C3FFA jmp 0x006C3FFE
    }
    c.esi = 0u;  // 006C3FFC xor esi, esi
loc_006C3FFE:
    LoadSS(c, 0, R32(0x83ECC8u));  // 006C3FFE movss xmm0, dword ptr [0x0083ECC8]
    c.eax = c.esp + 0x10u;  // 006C4006 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006C400A push eax
    c.ecx = c.esp + 0x1Cu;  // 006C400B lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006C400F movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x83F27Cu));  // 006C4015 movss xmm0, dword ptr [0x0083F27C]
    Push(c, 0x818CA4u);  // 006C401D push 0x818CA4
    Push(c, c.ecx);  // 006C4022 push ecx
    W32(c.esp + 0x1Cu, c.ebx);  // 006C4023 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006C4027 movss [esp+0x20], xmm0
    CallAt(c, 0x0011D890, 0x006C4032);  // 006C402D call 0x0011D890
    c.esp = c.esp + 0x8u;  // 006C4032 add esp, 0x08
    Push(c, c.eax);  // 006C4035 push eax
    c.edx = c.esp + 0x54u;  // 006C4036 lea edx, [esp+0x54]
    Push(c, c.edx);  // 006C403A push edx
    c.eax = c.esp + 0x18u;  // 006C403B lea eax, [esp+0x18]
    Push(c, c.eax);  // 006C403F push eax
    c.ecx = c.esp + 0x24u;  // 006C4040 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006C4044 push ecx
    c.edx = c.esp + 0x3Cu;  // 006C4045 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006C4049 push edx
    Push(c, c.ecx);  // 006C404A push ecx
    c.ecx = R32(c.esi);  // 006C404B mov ecx, [esi]
    c.eax = c.esp;  // 006C404D mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006C404F mov [esp+0x3C], esp
    Push(c, 0x6C3800u);  // 006C4053 push 0x6C3800
    Push(c, c.ebx);  // 006C4058 push ebx
    Push(c, c.ebx);  // 006C4059 push ebx
    Push(c, c.ebx);  // 006C405A push ebx
    Push(c, c.ebx);  // 006C405B push ebx
    W32(c.eax, c.ecx);  // 006C405C mov [eax], ecx
    CallAt(c, 0x006D19F0, 0x006C4063);  // 006C405E call 0x006D19F0
    c.eax = R32(c.esp + 0x58u);  // 006C4063 mov eax, [esp+0x58]
    c.esp = c.esp + 0x30u;  // 006C4067 add esp, 0x30
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 006C406C mov byte ptr [esp+0x3C], 0x01
    if (ua != ub) {  // 006C4071 jz 0x006C407C
        Push(c, c.eax);  // 006C4073 push eax
        CallAt(c, 0x002F5E10, 0x006C4079);  // 006C4074 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006C4079 add esp, 0x04
    }
    c.ecx = c.esp + 0x48u;  // 006C407C lea ecx, [esp+0x48]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006C4080 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006C4089);  // 006C4084 call 0x0011D640
    c.ecx = c.esp + 0x4Cu;  // 006C4089 lea ecx, [esp+0x4C]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 006C408D mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006C409A);  // 006C4095 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 006C409A mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 006C409E pop edi
    c.esi = Pop(c);  // 006C409F pop esi
    W32(c.fs_base, c.ecx);  // 006C40A0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006C40A7 pop ebx
    c.esp = c.esp + 0x34u;  // 006C40A8 add esp, 0x34
    return Ret(c);  // 006C40AB ret
}

// BroLvl_omaha_beach_RunOn_6CEBB0 (006CEBB0): the texts checkpoint; calls ScrValue_GetString22D8, Scr_HashScriptString, ScriptString_Release, ScrThread_StartFunctor168, Scr_AddThreadImport; the script interface's 0x922928, 0x92216C, 0x922324; an SEH frame
void BroLvl_omaha_beach_RunOn_6CEBB0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006CEBB0 push 0xFFFFFFFF
    Push(c, 0x35F256u);  // 006CEBB2 push 0x35F256
    c.eax = R32(c.fs_base);  // 006CEBB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006CEBBD push eax
    W32(c.fs_base, c.esp);  // 006CEBBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006CEBC5 sub esp, 0x08
    Push(c, c.esi);  // 006CEBC8 push esi
    c.eax = c.esp + 0x4u;  // 006CEBC9 lea eax, [esp+0x04]
    Push(c, 0x8353B8u);  // 006CEBCD push 0x8353B8
    Push(c, c.eax);  // 006CEBD2 push eax
    CallAt(c, 0x0011A6B0, 0x006CEBD8);  // 006CEBD3 call 0x0011A6B0
    Push(c, c.eax);  // 006CEBD8 push eax
    c.ecx = c.esp + 0x14u;  // 006CEBD9 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006CEBDD push ecx
    W32(c.esp + 0x24u, 0x0u);  // 006CEBDE mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D8B0, 0x006CEBEB);  // 006CEBE6 call 0x0011D8B0
    c.esp = c.esp + 0x10u;  // 006CEBEB add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006CEBEE lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006CEBF2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006CEBFF);  // 006CEBFA call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CEBFF mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006CEC06 jz 0x006CEC0D
        c.eax = c.eax + 0x4u;  // 006CEC08 add eax, 0x04
        goto loc_006CEC0F;  // 006CEC0B jmp 0x006CEC0F
    }
    c.eax = 0u;  // 006CEC0D xor eax, eax
loc_006CEC0F:
    c.esi = R32(c.eax);  // 006CEC0F mov esi, [eax]
    Push(c, 0xCu);  // 006CEC11 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CEC19);  // 006CEC13 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CEC19 add esp, 0x04
    if (c.eax != 0) {  // 006CEC1E jz 0x006CEC32
        W32(c.eax, 0x7F5BA0u);  // 006CEC20 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x694410u);  // 006CEC26 mov dword ptr [eax+0x04], 0x694410
        W32(c.eax + 0x8u, c.esi);  // 006CEC2D mov [eax+0x08], esi
        goto loc_006CEC34;  // 006CEC30 jmp 0x006CEC34
    }
    c.eax = 0u;  // 006CEC32 xor eax, eax
loc_006CEC34:
    Push(c, 0x0u);  // 006CEC34 push 0x00
    Push(c, c.eax);  // 006CEC36 push eax
    Push(c, c.esi);  // 006CEC37 push esi
    Push(c, 0x0u);  // 006CEC38 push 0x00
    Push(c, 0x0u);  // 006CEC3A push 0x00
    Push(c, 0x0u);  // 006CEC3C push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CEC44);  // 006CEC3E call [0x0092216C]
    c.eax = R32(c.esp + 0x20u);  // 006CEC44 mov eax, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 006CEC48 add esp, 0x18
    if (c.eax == 0x1BC09u) {  // 006CEC50 jnz 0x006CEC8B
        c.edx = R32(0x921F94u);  // 006CEC52 mov edx, [0x00921F94]
        W32(c.edx + 0x844u, 0x1u);  // 006CEC58 mov dword ptr [edx+0x844], 0x01
        c.eax = R32(0x921F94u);  // 006CEC62 mov eax, [0x00921F94]
        c.esi = R32(c.eax + 0x4u);  // 006CEC67 mov esi, [eax+0x04]
        Push(c, 0xCu);  // 006CEC6A push 0x0C
        CallAt(c, R32(0x922928u), 0x006CEC72);  // 006CEC6C call [0x00922928]
        c.esp = c.esp + 0x4u;  // 006CEC72 add esp, 0x04
        if (c.eax == 0) goto loc_006CECCC;  // 006CEC77 jz 0x006CECCC
        W32(c.eax, 0x7F5BA0u);  // 006CEC79 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x694BC0u);  // 006CEC7F mov dword ptr [eax+0x04], 0x694BC0
        W32(c.eax + 0x8u, c.esi);  // 006CEC86 mov [eax+0x08], esi
        goto loc_006CECCE;  // 006CEC89 jmp 0x006CECCE
    }
    if (c.eax != 0x6130808u) goto loc_006CECE3;  // 006CEC90 jnz 0x006CECE3
    c.ecx = R32(0x921F94u);  // 006CEC92 mov ecx, [0x00921F94]
    W32(c.ecx + 0x844u, 0x2u);  // 006CEC98 mov dword ptr [ecx+0x844], 0x02
    c.edx = R32(0x921F94u);  // 006CECA2 mov edx, [0x00921F94]
    c.esi = R32(c.edx + 0x4u);  // 006CECA8 mov esi, [edx+0x04]
    Push(c, 0xCu);  // 006CECAB push 0x0C
    CallAt(c, R32(0x922928u), 0x006CECB3);  // 006CECAD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CECB3 add esp, 0x04
    if (c.eax == 0) goto loc_006CECCC;  // 006CECB8 jz 0x006CECCC
    W32(c.eax, 0x7F5BA0u);  // 006CECBA mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x6CDC60u);  // 006CECC0 mov dword ptr [eax+0x04], 0x6CDC60
    W32(c.eax + 0x8u, c.esi);  // 006CECC7 mov [eax+0x08], esi
    goto loc_006CECCE;  // 006CECCA jmp 0x006CECCE
loc_006CECCC:
    c.eax = 0u;  // 006CECCC xor eax, eax
loc_006CECCE:
    Push(c, 0x0u);  // 006CECCE push 0x00
    Push(c, c.eax);  // 006CECD0 push eax
    Push(c, c.esi);  // 006CECD1 push esi
    Push(c, 0x0u);  // 006CECD2 push 0x00
    Push(c, 0x0u);  // 006CECD4 push 0x00
    Push(c, 0x0u);  // 006CECD6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CECDE);  // 006CECD8 call [0x0092216C]
    goto loc_006CEDA4;  // 006CECDE jmp 0x006CEDA4
loc_006CECE3:
    if (c.eax == 0x33C457u) {  // 006CECE8 jnz 0x006CED0A
        c.eax = R32(0x921F94u);  // 006CECEA mov eax, [0x00921F94]
        Push(c, c.ecx);  // 006CECEF push ecx
        W32(c.eax + 0x844u, 0x3u);  // 006CECF0 mov dword ptr [eax+0x844], 0x03
        W32(c.esp + 0x8u, c.esp);  // 006CECFA mov [esp+0x08], esp
        c.eax = c.esp;  // 006CECFE mov eax, esp
        Push(c, 0x6B4F80u);  // 006CED00 push 0x6B4F80
        goto loc_006CED8C;  // 006CED05 jmp 0x006CED8C
    }
    if (c.eax == 0x62A069F1u) {  // 006CED0F jnz 0x006CED2E
        c.eax = R32(0x921F94u);  // 006CED11 mov eax, [0x00921F94]
        Push(c, c.ecx);  // 006CED16 push ecx
        W32(c.eax + 0x844u, 0x4u);  // 006CED17 mov dword ptr [eax+0x844], 0x04
        W32(c.esp + 0x8u, c.esp);  // 006CED21 mov [esp+0x08], esp
        c.eax = c.esp;  // 006CED25 mov eax, esp
        Push(c, 0x6C4F60u);  // 006CED27 push 0x6C4F60
        goto loc_006CED8C;  // 006CED2C jmp 0x006CED8C
    }
    if (c.eax == 0x6CD41A2Bu) {  // 006CED33 jnz 0x006CED6A
        c.eax = R32(0x921F94u);  // 006CED35 mov eax, [0x00921F94]
        Push(c, c.ecx);  // 006CED3A push ecx
        W32(c.eax + 0x844u, 0x5u);  // 006CED3B mov dword ptr [eax+0x844], 0x05
        c.ecx = R32(0x921F94u);  // 006CED45 mov ecx, [0x00921F94]
        c.edx = R32(c.ecx + 0x4u);  // 006CED4B mov edx, [ecx+0x04]
        c.eax = c.esp;  // 006CED4E mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 006CED50 mov [esp+0x08], esp
        Push(c, 0x6B5140u);  // 006CED54 push 0x6B5140
        Push(c, 0x0u);  // 006CED59 push 0x00
        Push(c, 0x0u);  // 006CED5B push 0x00
        Push(c, 0x0u);  // 006CED5D push 0x00
        Push(c, 0x0u);  // 006CED5F push 0x00
        W32(c.eax, c.edx);  // 006CED61 mov [eax], edx
        CallAt(c, 0x0011B4D0, 0x006CED68);  // 006CED63 call 0x0011B4D0
        goto loc_006CEDA4;  // 006CED68 jmp 0x006CEDA4
    }
    if (c.eax != 0x6734D94u) goto loc_006CEDA7;  // 006CED6F jnz 0x006CEDA7
    c.eax = R32(0x921F94u);  // 006CED71 mov eax, [0x00921F94]
    Push(c, c.ecx);  // 006CED76 push ecx
    W32(c.eax + 0x844u, 0x6u);  // 006CED77 mov dword ptr [eax+0x844], 0x06
    W32(c.esp + 0x8u, c.esp);  // 006CED81 mov [esp+0x08], esp
    c.eax = c.esp;  // 006CED85 mov eax, esp
    Push(c, 0x6B5660u);  // 006CED87 push 0x6B5660
loc_006CED8C:
    c.ecx = R32(0x921F94u);  // 006CED8C mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x4u);  // 006CED92 mov edx, [ecx+0x04]
    Push(c, 0x0u);  // 006CED95 push 0x00
    Push(c, 0x0u);  // 006CED97 push 0x00
    Push(c, 0x0u);  // 006CED99 push 0x00
    Push(c, 0x0u);  // 006CED9B push 0x00
    W32(c.eax, c.edx);  // 006CED9D mov [eax], edx
    CallAt(c, 0x0011A910, 0x006CEDA4);  // 006CED9F call 0x0011A910
loc_006CEDA4:
    c.esp = c.esp + 0x18u;  // 006CEDA4 add esp, 0x18
loc_006CEDA7:
    c.eax = R32(0x921F94u);  // 006CEDA7 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x844u);  // 006CEDAC mov ecx, [eax+0x844]
    if (int32_t(c.ecx) > 0) {  // 006CEDB4 jle 0x006CEDBC
        CallAt(c, R32(0x922324u), 0x006CEDBC);  // 006CEDB6 call [0x00922324]
    }
    c.ecx = R32(c.esp + 0xCu);  // 006CEDBC mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006CEDC0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006CEDC7 pop esi
    c.esp = c.esp + 0x14u;  // 006CEDC8 add esp, 0x14
    return Ret(c);  // 006CEDCB ret
}

// BroLvl_omaheach_WaitTillLoop_6C0560 (006C0560): calls ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptKeyTable_Find, KeyTable_Set, ScriptKeyTable_GetString, Scr_WaitTill; the script interface's 0x922188, 0x92222C, 0x922620, 0x92261C, 0x9224C0; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_tunisia_WaitTillLoop_4DBE60, 0x004DBE60, of TUNISIA)
void BroLvl_omaheach_WaitTillLoop_6C0560(X86Context& c) {
    c.esp = c.esp - 0x58u;  // 006C0560 sub esp, 0x58
    Push(c, c.ebx);  // 006C0563 push ebx
    Push(c, c.ebp);  // 006C0564 push ebp
    Push(c, c.esi);  // 006C0565 push esi
    c.esi = R32(c.esp + 0x68u);  // 006C0566 mov esi, [esp+0x68]
    Push(c, c.edi);  // 006C056A push edi
    Push(c, 0x6730AE8u);  // 006C056B push 0x6730AE8
    Push(c, c.esi);  // 006C0570 push esi
    CallAt(c, R32(0x922188u), 0x006C0577);  // 006C0571 call [0x00922188]
    c.eax = R32(c.esp + 0x78u);  // 006C0577 mov eax, [esp+0x78]
    Push(c, 0xA79D83C5u);  // 006C057B push 0xA79D83C5
    Push(c, c.eax);  // 006C0580 push eax
    CallAt(c, R32(0x922188u), 0x006C0587);  // 006C0581 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 006C0587 add esp, 0x10
    c.ebx = c.ebx;  // 006C058A lea ebx, [ebx]
loc_006C0590:
    Push(c, 0x64u);  // 006C0590 push 0x64
    CallAt(c, R32(0x92222Cu), 0x006C0598);  // 006C0592 call [0x0092222C]
    c.ecx = 0u;  // 006C0598 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) <= int32_t(0x5Fu)) ? 1u : 0u);  // 006C059D setle cl
    Push(c, c.esi);  // 006C05A0 push esi
    c.ecx = c.ecx - 1u;  // 006C05A1 dec ecx
    c.ecx = c.ecx & 0xEF103E23u;  // 006C05A2 and ecx, 0xEF103E23
    c.ecx = c.ecx + 0x351DE5u;  // 006C05A8 add ecx, 0x351DE5
    c.ebp = c.ecx;  // 006C05AE mov ebp, ecx
    W32(c.esp + 0x18u, c.ebp);  // 006C05B0 mov [esp+0x18], ebp
    CallAt(c, 0x0011DB20, 0x006C05B9);  // 006C05B4 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 006C05B9 add esp, 0x08
    if (c.eax == 0) {  // 006C05BE jnz 0x006C05C5
        c.eax = 0x922E94u;  // 006C05C0 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 006C05C5 push 0xCBA2ABE2
    c.ecx = c.eax;  // 006C05CA mov ecx, eax
    CallAt(c, 0x004E9B30, 0x006C05D1);  // 006C05CC call 0x004E9B30
    c.edi = c.eax;  // 006C05D1 mov edi, eax
    c.edx = c.esp + 0x10u;  // 006C05D3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006C05D7 push edx
    c.eax = c.esp + 0x70u;  // 006C05D8 lea eax, [esp+0x70]
    Push(c, c.eax);  // 006C05DC push eax
    c.ecx = c.edi;  // 006C05DD mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x006C05E4);  // 006C05DF call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 006C05E4 mov eax, [edi+0x08]
    c.ebx = R32(c.esp + 0x6Cu);  // 006C05E7 mov ebx, [esp+0x6C]
    if (c.ebx == c.eax) {  // 006C05ED jnz 0x006C0612
        c.ecx = c.esp + 0x18u;  // 006C05EF lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 006C05F3 push ecx
        c.edx = c.esp + 0x2Cu;  // 006C05F4 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 006C05F8 push edx
        c.ecx = c.edi;  // 006C05F9 mov ecx, edi
        W32(c.esp + 0x20u, c.ebp);  // 006C05FB mov [esp+0x20], ebp
        W32(c.esp + 0x24u, 0x0u);  // 006C05FF mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x006C060C);  // 006C0607 call 0x004608A0
        c.ebx = R32(c.eax);  // 006C060C mov ebx, [eax]
        W32(c.esp + 0x6Cu, c.ebx);  // 006C060E mov [esp+0x6C], ebx
    }
    Push(c, c.esi);  // 006C0612 push esi
    CallAt(c, 0x0011DB20, 0x006C0618);  // 006C0613 call 0x0011DB20
    c.edi = c.eax;  // 006C0618 mov edi, eax
    c.esp = c.esp + 0x4u;  // 006C061A add esp, 0x04
    if (c.edi == 0) {  // 006C061F jnz 0x006C0626
        c.edi = 0x922E94u;  // 006C0621 mov edi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 006C0626 push 0x9AF3E4C4
    c.ecx = c.edi;  // 006C062B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006C0632);  // 006C062D call 0x0011DB70
    if (c.eax == 0) {  // 006C0634 jnz 0x006C0643
        Push(c, c.eax);  // 006C0636 push eax
        Push(c, 0x9AF3E4C4u);  // 006C0637 push 0x9AF3E4C4
        c.ecx = c.edi;  // 006C063C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006C0643);  // 006C063E call 0x0011EA10
    }
    c.ecx = R32(c.ebx + 0xCu);  // 006C0643 mov ecx, [ebx+0x0C]
    Push(c, c.esi);  // 006C0646 push esi
    W32(c.eax, c.ecx);  // 006C0647 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x006C064E);  // 006C0649 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C064E add esp, 0x04
    if (c.eax == 0) {  // 006C0653 jnz 0x006C065A
        c.eax = 0x922E94u;  // 006C0655 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 006C065A push 0x1B231515
    c.ecx = c.eax;  // 006C065F mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006C0666);  // 006C0661 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 006C0666 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x70u);  // 006C066E mov edi, [esp+0x70]
    Push(c, c.eax);  // 006C0672 push eax
    c.edx = c.esp + 0x3Cu;  // 006C0673 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006C0677 push edx
    Push(c, c.edi);  // 006C0678 push edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006C0679 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006C067F movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006C0685 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x006C0691);  // 006C068B call [0x00922620]
    c.eax = R32(c.esp + 0x44u);  // 006C0691 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 006C0695 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 006C0699 mov edx, [esp+0x4C]
    Push(c, c.esi);  // 006C069D push esi
    W32(c.esp + 0x60u, c.eax);  // 006C069E mov [esp+0x60], eax
    W32(c.esp + 0x64u, c.ecx);  // 006C06A2 mov [esp+0x64], ecx
    W32(c.esp + 0x68u, c.edx);  // 006C06A6 mov [esp+0x68], edx
    CallAt(c, 0x0011DB20, 0x006C06AF);  // 006C06AA call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 006C06AF add esp, 0x10
    if (c.eax == 0) {  // 006C06B4 jnz 0x006C06BB
        c.eax = 0x922E94u;  // 006C06B6 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 006C06BB push 0x1B231515
    c.ecx = c.eax;  // 006C06C0 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006C06C7);  // 006C06C2 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 006C06C7 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 006C06CF push eax
    c.eax = c.esp + 0x48u;  // 006C06D0 lea eax, [esp+0x48]
    Push(c, c.eax);  // 006C06D4 push eax
    Push(c, c.edi);  // 006C06D5 push edi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006C06D6 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006C06DC movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006C06E2 movss [esp+0x58], xmm0
    CallAt(c, R32(0x92261Cu), 0x006C06EE);  // 006C06E8 call [0x0092261C]
    c.ecx = R32(c.esp + 0x50u);  // 006C06EE mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 006C06F2 mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 006C06F6 mov eax, [esp+0x58]
    Push(c, c.esi);  // 006C06FA push esi
    W32(c.esp + 0x6Cu, c.ecx);  // 006C06FB mov [esp+0x6C], ecx
    W32(c.esp + 0x70u, c.edx);  // 006C06FF mov [esp+0x70], edx
    W32(c.esp + 0x74u, c.eax);  // 006C0703 mov [esp+0x74], eax
    CallAt(c, 0x0011DB20, 0x006C070C);  // 006C0707 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 006C070C add esp, 0x10
    if (c.eax == 0) {  // 006C0711 jnz 0x006C0718
        c.eax = 0x922E94u;  // 006C0713 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 006C0718 push 0xCBA2ABE2
    c.ecx = c.eax;  // 006C071D mov ecx, eax
    CallAt(c, 0x004E9B30, 0x006C0724);  // 006C071F call 0x004E9B30
    c.ecx = c.esp + 0x10u;  // 006C0724 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006C0728 push ecx
    c.edi = c.eax;  // 006C0729 mov edi, eax
    c.edx = c.esp + 0x18u;  // 006C072B lea edx, [esp+0x18]
    Push(c, c.edx);  // 006C072F push edx
    c.ecx = c.edi;  // 006C0730 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x006C0737);  // 006C0732 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 006C0737 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 006C073A mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 006C0740 jnz 0x006C0765
        c.eax = c.esp + 0x20u;  // 006C0742 lea eax, [esp+0x20]
        Push(c, c.eax);  // 006C0746 push eax
        c.ecx = c.esp + 0x34u;  // 006C0747 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 006C074B push ecx
        c.ecx = c.edi;  // 006C074C mov ecx, edi
        W32(c.esp + 0x28u, c.ebp);  // 006C074E mov [esp+0x28], ebp
        W32(c.esp + 0x2Cu, 0x0u);  // 006C0752 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x006C075F);  // 006C075A call 0x004608A0
        c.eax = R32(c.eax);  // 006C075F mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 006C0761 mov [esp+0x14], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 006C0765 mov eax, [eax+0x0C]
    Push(c, c.eax);  // 006C0768 push eax
    c.edx = c.esp + 0x54u;  // 006C0769 lea edx, [esp+0x54]
    Push(c, c.edx);  // 006C076D push edx
    c.eax = c.esp + 0x64u;  // 006C076E lea eax, [esp+0x64]
    Push(c, c.eax);  // 006C0772 push eax
    Push(c, 0x54E3B2B6u);  // 006C0773 push 0x54E3B2B6
    Push(c, c.esi);  // 006C0778 push esi
    CallAt(c, R32(0x9224C0u), 0x006C077F);  // 006C0779 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 006C077F add esp, 0x14
    c.eax = 0x54E3B2B6u;  // 006C0782 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 006C0787 push eax
    Push(c, c.ecx);  // 006C0788 push ecx
    c.eax = c.esp;  // 006C0789 mov eax, esp
    W32(c.eax, c.esi);  // 006C078B mov [eax], esi
    CallAt(c, 0x0011E570, 0x006C0792);  // 006C078D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006C0792 add esp, 0x08
    goto loc_006C0590;  // 006C0795 jmp 0x006C0590
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006953D0) { decomp::BroLvl_omaha_beach_WaitTill_6953D0(ctx); }
DECOMP_FUNC(006965F0) { decomp::BroLvl_omaha_beach_WaitNotifyLoop_6965F0(ctx); }
DECOMP_FUNC(0069C380) { decomp::BroLvl_omaha_beach_GrenadeGuy88Plume_WaitLoop_69C380(ctx); }
DECOMP_FUNC(0069D010) { decomp::BroLvl_omaha_beach_PlayShellIncoming_Wait_69D010(ctx); }
DECOMP_FUNC(006A0F40) { decomp::BroLvl_omaha_beach_AboveBarricadeEnemies_WaitLoop_6A0F40(ctx); }
DECOMP_FUNC(006A1150) { decomp::BroLvl_omaha_beach_EndMortarGrenade_WaitLoop_6A1150(ctx); }
DECOMP_FUNC(006A2A00) { decomp::BroLvl_omaha_beach_Event8bHedgerowFlank_WaitNotifyLoop_6A2A00(ctx); }
DECOMP_FUNC(006A43F0) { decomp::BroLvl_omaha_beach_NearSchool_WaitNotifyLoop_6A43F0(ctx); }
DECOMP_FUNC(006A9660) { decomp::BroLvl_omaha_beach_CenterGuys_WaitTill_6A9660(ctx); }
DECOMP_FUNC(006A98B0) { decomp::BroLvl_omaha_beach_HoleGuys_WaitNotify_6A98B0(ctx); }
DECOMP_FUNC(006ADAE0) { decomp::BroLvl_omaha_beach_Wait_6ADAE0(ctx); }
DECOMP_FUNC(006ADD10) { decomp::BroLvl_omaha_beach_StaircaseGuys_WaitTill_6ADD10(ctx); }
DECOMP_FUNC(006B3B20) { decomp::BroLvl_omaha_beach_WaitNotify_6B3B20(ctx); }
DECOMP_FUNC(006B4240) { decomp::BroLvl_omaha_beach_Building5Panzers_WaitNotify_6B4240(ctx); }
DECOMP_FUNC(006B5440) { decomp::BroLvl_omaha_beach_SkipToWarehouse_WaitOnObjectLoop_6B5440(ctx); }
DECOMP_FUNC(006BD5F0) { decomp::BroLvl_omaha_beach_BloomfieldMortar_Wait_6BD5F0(ctx); }
DECOMP_FUNC(006C3E70) { decomp::BroLvl_omaha_beach_BeachArtilleryDirt_Wait_6C3E70(ctx); }
DECOMP_FUNC(006CEBB0) { decomp::BroLvl_omaha_beach_RunOn_6CEBB0(ctx); }
DECOMP_FUNC(006C0560) { decomp::BroLvl_omaheach_WaitTillLoop_6C0560(ctx); }
