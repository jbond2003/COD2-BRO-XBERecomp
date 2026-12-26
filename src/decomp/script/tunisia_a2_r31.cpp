// script / TUNISIA mission section, agent 2 round 31: tunisia level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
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
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_tunisia_TankjackGuys (004C1480): calls the script interface's GScr_GetEntArray ("tankjack_guy1_spawner"), the script interface's GScr_ForceSpawn, the script interface's GScr_GetEntArray ("tankjack_guy2_spawner"), the script interface's GScr_ForceSpawn, the script interface's GScr_GetEntArray ("tankjack_guy3_spawner"), the script interface's GScr_ForceSpawn, the script interface's GScr_GetEntArray ("tankjack_guy4_spawner"), the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetGroupname ("tankjack_guys") (4 times), the script interface's ScrActor_SetInt_1328 (4 times), Scr_StartThread_ent_str_f_f_TUNISIA ("targetname", "tankjack_crates_dest"), Scr_StartThread_ent_str_f_f_TUNISIA ("targetname", "tankjack_dest3"), Scr_StartThread_ent_str_f_f_TUNISIA ("targetname", "tankjack_dest1"), Scr_StartThread_ent_str_f_f_TUNISIA ("targetname", "tankjack_dest2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_tunisia_TankjackGuys(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C1480 push 0xFFFFFFFF
    Push(c, 0x3440F3u);  // 004C1482 push 0x3440F3
    c.eax = R32(c.fs_base);  // 004C1487 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C148D push eax
    W32(c.fs_base, c.esp);  // 004C148E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004C1495 sub esp, 0x14
    Push(c, c.ebx);  // 004C1498 push ebx
    Push(c, c.ebp);  // 004C1499 push ebp
    Push(c, c.esi);  // 004C149A push esi
    Push(c, c.edi);  // 004C149B push edi
    Push(c, 0x7FE168u);  // 004C149C push 0x7FE168
    c.ecx = c.esp + 0x14u;  // 004C14A1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C14AA);  // 004C14A5 call 0x0011EB50
    Push(c, 0x0u);  // 004C14AA push 0x00
    Push(c, 0x0u);  // 004C14AC push 0x00
    Push(c, 0x0u);  // 004C14AE push 0x00
    c.eax = c.esp + 0x1Cu;  // 004C14B0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004C14B4 push 0xD786B4C
    Push(c, c.eax);  // 004C14B9 push eax
    W32(c.esp + 0x40u, 0x0u);  // 004C14BA mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x004C14C8);  // 004C14C2 call [0x009221C4]
    Push(c, 0x0u);  // 004C14C8 push 0x00
    Push(c, c.eax);  // 004C14CA push eax
    CallAt(c, R32(0x922520u), 0x004C14D1);  // 004C14CB call [0x00922520]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004C14D1 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 004C14D4 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 004C14D7 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004C14DB mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 004C14DD mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x004C14E6);  // 004C14E1 call 0x0011D640
    Push(c, 0x7FE150u);  // 004C14E6 push 0x7FE150
    c.ecx = c.esp + 0x14u;  // 004C14EB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C14F4);  // 004C14EF call 0x0011EB50
    Push(c, 0x0u);  // 004C14F4 push 0x00
    Push(c, 0x0u);  // 004C14F6 push 0x00
    Push(c, 0x0u);  // 004C14F8 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004C14FA lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004C14FE push 0xD786B4C
    Push(c, c.ecx);  // 004C1503 push ecx
    W32(c.esp + 0x40u, 0x1u);  // 004C1504 mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221C4u), 0x004C1512);  // 004C150C call [0x009221C4]
    Push(c, 0x0u);  // 004C1512 push 0x00
    Push(c, c.eax);  // 004C1514 push eax
    CallAt(c, R32(0x922520u), 0x004C151B);  // 004C1515 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004C151B add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 004C151E lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 004C1522 mov ebp, eax
    W32(c.esp + 0x2Cu, c.esi);  // 004C1524 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x004C152D);  // 004C1528 call 0x0011D640
    Push(c, 0x7FE138u);  // 004C152D push 0x7FE138
    c.ecx = c.esp + 0x14u;  // 004C1532 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C153B);  // 004C1536 call 0x0011EB50
    Push(c, 0x0u);  // 004C153B push 0x00
    Push(c, 0x0u);  // 004C153D push 0x00
    Push(c, 0x0u);  // 004C153F push 0x00
    c.edx = c.esp + 0x1Cu;  // 004C1541 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004C1545 push 0xD786B4C
    Push(c, c.edx);  // 004C154A push edx
    W32(c.esp + 0x40u, 0x2u);  // 004C154B mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221C4u), 0x004C1559);  // 004C1553 call [0x009221C4]
    Push(c, 0x0u);  // 004C1559 push 0x00
    Push(c, c.eax);  // 004C155B push eax
    CallAt(c, R32(0x922520u), 0x004C1562);  // 004C155C call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004C1562 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 004C1565 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 004C1569 mov ebx, eax
    W32(c.esp + 0x2Cu, c.esi);  // 004C156B mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x004C1574);  // 004C156F call 0x0011D640
    Push(c, 0x7FE120u);  // 004C1574 push 0x7FE120
    c.ecx = c.esp + 0x18u;  // 004C1579 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004C1582);  // 004C157D call 0x0011EB50
    Push(c, 0x0u);  // 004C1582 push 0x00
    Push(c, 0x0u);  // 004C1584 push 0x00
    Push(c, 0x0u);  // 004C1586 push 0x00
    c.eax = c.esp + 0x20u;  // 004C1588 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004C158C push 0xD786B4C
    Push(c, c.eax);  // 004C1591 push eax
    W32(c.esp + 0x40u, 0x3u);  // 004C1592 mov dword ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221C4u), 0x004C15A0);  // 004C159A call [0x009221C4]
    Push(c, 0x0u);  // 004C15A0 push 0x00
    Push(c, c.eax);  // 004C15A2 push eax
    CallAt(c, R32(0x922520u), 0x004C15A9);  // 004C15A3 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004C15A9 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 004C15AC lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 004C15B0 mov [esp+0x10], eax
    W32(c.esp + 0x2Cu, c.esi);  // 004C15B4 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x004C15BD);  // 004C15B8 call 0x0011D640
    Push(c, 0x7FE110u);  // 004C15BD push 0x7FE110
    c.ecx = c.esp + 0x18u;  // 004C15C2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004C15CB);  // 004C15C6 call 0x0011EB50
    Push(c, c.ecx);  // 004C15CB push ecx
    c.edx = c.esp + 0x18u;  // 004C15CC lea edx, [esp+0x18]
    c.ecx = c.esp;  // 004C15D0 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004C15D2 mov [esp+0x24], esp
    Push(c, c.edx);  // 004C15D6 push edx
    W32(c.esp + 0x34u, 0x4u);  // 004C15D7 mov dword ptr [esp+0x34], 0x04
    CallAt(c, 0x0011D5E0, 0x004C15E4);  // 004C15DF call 0x0011D5E0
    Push(c, c.edi);  // 004C15E4 push edi
    CallAt(c, R32(0x922C1Cu), 0x004C15EB);  // 004C15E5 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 004C15EB add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004C15EE lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.esi);  // 004C15F2 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x004C15FB);  // 004C15F6 call 0x0011D640
    Push(c, 0x7FE110u);  // 004C15FB push 0x7FE110
    c.ecx = c.esp + 0x18u;  // 004C1600 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004C1609);  // 004C1604 call 0x0011EB50
    Push(c, c.ecx);  // 004C1609 push ecx
    c.eax = c.esp + 0x18u;  // 004C160A lea eax, [esp+0x18]
    c.ecx = c.esp;  // 004C160E mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004C1610 mov [esp+0x24], esp
    Push(c, c.eax);  // 004C1614 push eax
    W32(c.esp + 0x34u, 0x5u);  // 004C1615 mov dword ptr [esp+0x34], 0x05
    CallAt(c, 0x0011D5E0, 0x004C1622);  // 004C161D call 0x0011D5E0
    Push(c, c.ebp);  // 004C1622 push ebp
    CallAt(c, R32(0x922C1Cu), 0x004C1629);  // 004C1623 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 004C1629 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004C162C lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.esi);  // 004C1630 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x004C1639);  // 004C1634 call 0x0011D640
    Push(c, 0x7FE110u);  // 004C1639 push 0x7FE110
    c.ecx = c.esp + 0x18u;  // 004C163E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004C1647);  // 004C1642 call 0x0011EB50
    Push(c, c.ecx);  // 004C1647 push ecx
    c.edx = c.esp + 0x18u;  // 004C1648 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 004C164C mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004C164E mov [esp+0x24], esp
    Push(c, c.edx);  // 004C1652 push edx
    W32(c.esp + 0x34u, 0x6u);  // 004C1653 mov dword ptr [esp+0x34], 0x06
    CallAt(c, 0x0011D5E0, 0x004C1660);  // 004C165B call 0x0011D5E0
    Push(c, c.ebx);  // 004C1660 push ebx
    CallAt(c, R32(0x922C1Cu), 0x004C1667);  // 004C1661 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 004C1667 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004C166A lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.esi);  // 004C166E mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x004C1677);  // 004C1672 call 0x0011D640
    Push(c, 0x7FE110u);  // 004C1677 push 0x7FE110
    c.ecx = c.esp + 0x18u;  // 004C167C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004C1685);  // 004C1680 call 0x0011EB50
    Push(c, c.ecx);  // 004C1685 push ecx
    c.eax = c.esp + 0x18u;  // 004C1686 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 004C168A mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004C168C mov [esp+0x24], esp
    Push(c, c.eax);  // 004C1690 push eax
    W32(c.esp + 0x34u, 0x7u);  // 004C1691 mov dword ptr [esp+0x34], 0x07
    CallAt(c, 0x0011D5E0, 0x004C169E);  // 004C1699 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x14u);  // 004C169E mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 004C16A2 push ecx
    CallAt(c, R32(0x922C1Cu), 0x004C16A9);  // 004C16A3 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 004C16A9 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004C16AC lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.esi);  // 004C16B0 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x004C16B9);  // 004C16B4 call 0x0011D640
    Push(c, 0x7A69u);  // 004C16B9 push 0x7A69
    Push(c, c.edi);  // 004C16BE push edi
    CallAt(c, R32(0x922D6Cu), 0x004C16C5);  // 004C16BF call [0x00922D6C]
    Push(c, 0x7A69u);  // 004C16C5 push 0x7A69
    Push(c, c.ebp);  // 004C16CA push ebp
    CallAt(c, R32(0x922D6Cu), 0x004C16D1);  // 004C16CB call [0x00922D6C]
    Push(c, 0x7A69u);  // 004C16D1 push 0x7A69
    Push(c, c.ebx);  // 004C16D6 push ebx
    CallAt(c, R32(0x922D6Cu), 0x004C16DD);  // 004C16D7 call [0x00922D6C]
    c.edx = R32(c.esp + 0x28u);  // 004C16DD mov edx, [esp+0x28]
    Push(c, 0x7A69u);  // 004C16E1 push 0x7A69
    Push(c, c.edx);  // 004C16E6 push edx
    CallAt(c, R32(0x922D6Cu), 0x004C16ED);  // 004C16E7 call [0x00922D6C]
    c.esp = c.esp + 0x20u;  // 004C16ED add esp, 0x20
    Push(c, 0x82DDA8u);  // 004C16F0 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 004C16F5 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004C16FE);  // 004C16F9 call 0x0011EB50
    W32(c.esp + 0x18u, c.eax);  // 004C16FE mov [esp+0x18], eax
    Push(c, 0x7FE0F8u);  // 004C1702 push 0x7FE0F8
    c.ecx = c.esp + 0x20u;  // 004C1707 lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, 0x8u);  // 004C170B mov dword ptr [esp+0x30], 0x08
    CallAt(c, 0x0011EB50, 0x004C1718);  // 004C1713 call 0x0011EB50
    c.edx = R32(c.esp + 0x18u);  // 004C1718 mov edx, [esp+0x18]
    c.ecx = c.esp + 0x14u;  // 004C171C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004C1720 push ecx
    Push(c, c.edx);  // 004C1721 push edx
    Push(c, c.eax);  // 004C1722 push eax
    Push(c, c.ecx);  // 004C1723 push ecx
    c.eax = c.esp;  // 004C1724 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004C1726 mov [esp+0x28], esp
    Push(c, 0x4BED20u);  // 004C172A push 0x4BED20
    Push(c, 0x0u);  // 004C172F push 0x00
    Push(c, 0x0u);  // 004C1731 push 0x00
    Push(c, 0x0u);  // 004C1733 push 0x00
    Push(c, 0x0u);  // 004C1735 push 0x00
    W8(c.esp + 0x50u, uint8_t(0x9u));  // 004C1737 mov byte ptr [esp+0x50], 0x09
    W32(c.esp + 0x38u, 0x5u);  // 004C173C mov dword ptr [esp+0x38], 0x05
    W32(c.eax, c.edi);  // 004C1744 mov [eax], edi
    CallAt(c, 0x004E9500, 0x004C174B);  // 004C1746 call 0x004E9500
    c.esp = c.esp + 0x24u;  // 004C174B add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 004C174E lea ecx, [esp+0x1C]
    W8(c.esp + 0x2Cu, uint8_t(0x8u));  // 004C1752 mov byte ptr [esp+0x2C], 0x08
    CallAt(c, 0x0011D640, 0x004C175C);  // 004C1757 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 004C175C lea ecx, [esp+0x20]
    W32(c.esp + 0x2Cu, c.esi);  // 004C1760 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x004C1769);  // 004C1764 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C1769 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004C176E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004C1777);  // 004C1772 call 0x0011EB50
    c.edi = c.eax;  // 004C1777 mov edi, eax
    Push(c, 0x7FE0E8u);  // 004C1779 push 0x7FE0E8
    c.ecx = c.esp + 0x20u;  // 004C177E lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, 0xAu);  // 004C1782 mov dword ptr [esp+0x30], 0x0A
    CallAt(c, 0x0011EB50, 0x004C178F);  // 004C178A call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 004C178F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004C1793 push ecx
    Push(c, c.edi);  // 004C1794 push edi
    Push(c, c.eax);  // 004C1795 push eax
    Push(c, c.ecx);  // 004C1796 push ecx
    c.eax = c.esp;  // 004C1797 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004C1799 mov [esp+0x24], esp
    Push(c, 0x4BED20u);  // 004C179D push 0x4BED20
    Push(c, 0x0u);  // 004C17A2 push 0x00
    Push(c, 0x0u);  // 004C17A4 push 0x00
    Push(c, 0x0u);  // 004C17A6 push 0x00
    Push(c, 0x0u);  // 004C17A8 push 0x00
    W8(c.esp + 0x50u, uint8_t(0xBu));  // 004C17AA mov byte ptr [esp+0x50], 0x0B
    W32(c.esp + 0x44u, 0x5u);  // 004C17AF mov dword ptr [esp+0x44], 0x05
    W32(c.eax, c.ebp);  // 004C17B7 mov [eax], ebp
    CallAt(c, 0x004E9500, 0x004C17BE);  // 004C17B9 call 0x004E9500
    c.esp = c.esp + 0x24u;  // 004C17BE add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 004C17C1 lea ecx, [esp+0x1C]
    W8(c.esp + 0x2Cu, uint8_t(0xAu));  // 004C17C5 mov byte ptr [esp+0x2C], 0x0A
    CallAt(c, 0x0011D640, 0x004C17CF);  // 004C17CA call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004C17CF lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.esi);  // 004C17D3 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x004C17DC);  // 004C17D7 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C17DC push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004C17E1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004C17EA);  // 004C17E5 call 0x0011EB50
    c.edi = c.eax;  // 004C17EA mov edi, eax
    W32(c.esp + 0x2Cu, 0xCu);  // 004C17EC mov dword ptr [esp+0x2C], 0x0C
    Push(c, 0x7FE0D8u);  // 004C17F4 push 0x7FE0D8
    c.ecx = c.esp + 0x20u;  // 004C17F9 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004C1802);  // 004C17FD call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 004C1802 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004C1806 push edx
    Push(c, c.edi);  // 004C1807 push edi
    Push(c, c.eax);  // 004C1808 push eax
    Push(c, c.ecx);  // 004C1809 push ecx
    c.eax = c.esp;  // 004C180A mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004C180C mov [esp+0x24], esp
    Push(c, 0x4BED20u);  // 004C1810 push 0x4BED20
    Push(c, 0x0u);  // 004C1815 push 0x00
    Push(c, 0x0u);  // 004C1817 push 0x00
    Push(c, 0x0u);  // 004C1819 push 0x00
    c.ebp = 0x5u;  // 004C181B mov ebp, 0x05
    Push(c, 0x0u);  // 004C1820 push 0x00
    W8(c.esp + 0x50u, uint8_t(0xDu));  // 004C1822 mov byte ptr [esp+0x50], 0x0D
    W32(c.esp + 0x44u, c.ebp);  // 004C1827 mov [esp+0x44], ebp
    W32(c.eax, c.ebx);  // 004C182B mov [eax], ebx
    CallAt(c, 0x004E9500, 0x004C1832);  // 004C182D call 0x004E9500
    c.esp = c.esp + 0x24u;  // 004C1832 add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 004C1835 lea ecx, [esp+0x1C]
    W8(c.esp + 0x2Cu, uint8_t(0xCu));  // 004C1839 mov byte ptr [esp+0x2C], 0x0C
    CallAt(c, 0x0011D640, 0x004C1843);  // 004C183E call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004C1843 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.esi);  // 004C1847 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x004C1850);  // 004C184B call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C1850 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004C1855 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004C185E);  // 004C1859 call 0x0011EB50
    c.edi = c.eax;  // 004C185E mov edi, eax
    c.ebx = 0xEu;  // 004C1860 mov ebx, 0x0E
    Push(c, 0x7FE0C8u);  // 004C1865 push 0x7FE0C8
    c.ecx = c.esp + 0x20u;  // 004C186A lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.ebx);  // 004C186E mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x004C1877);  // 004C1872 call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 004C1877 mov edx, [esp+0x10]
    c.ecx = c.esp + 0x20u;  // 004C187B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004C187F push ecx
    Push(c, c.edi);  // 004C1880 push edi
    Push(c, c.eax);  // 004C1881 push eax
    Push(c, c.ecx);  // 004C1882 push ecx
    c.eax = c.esp;  // 004C1883 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004C1885 mov [esp+0x24], esp
    Push(c, 0x4BED20u);  // 004C1889 push 0x4BED20
    Push(c, 0x0u);  // 004C188E push 0x00
    Push(c, 0x0u);  // 004C1890 push 0x00
    Push(c, 0x0u);  // 004C1892 push 0x00
    Push(c, 0x0u);  // 004C1894 push 0x00
    W8(c.esp + 0x50u, uint8_t(0xFu));  // 004C1896 mov byte ptr [esp+0x50], 0x0F
    W32(c.esp + 0x44u, c.ebp);  // 004C189B mov [esp+0x44], ebp
    W32(c.eax, c.edx);  // 004C189F mov [eax], edx
    CallAt(c, 0x004E9500, 0x004C18A6);  // 004C18A1 call 0x004E9500
    c.esp = c.esp + 0x24u;  // 004C18A6 add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 004C18A9 lea ecx, [esp+0x1C]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004C18AD mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004C18B6);  // 004C18B1 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004C18B6 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.esi);  // 004C18BA mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x004C18C3);  // 004C18BE call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004C18C3 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004C18CA jz 0x004C18D1
        c.eax = c.eax + 0x4u;  // 004C18CC add eax, 0x04
        goto loc_004C18D3;  // 004C18CF jmp 0x004C18D3
    }
    c.eax = 0u;  // 004C18D1 xor eax, eax
loc_004C18D3:
    c.esi = R32(c.eax);  // 004C18D3 mov esi, [eax]
    Push(c, 0x10u);  // 004C18D5 push 0x10
    CallAt(c, R32(0x922928u), 0x004C18DD);  // 004C18D7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004C18DD add esp, 0x04
    if (c.eax != 0) {  // 004C18E2 jz 0x004C18FD
        W32(c.eax, 0x7F4A1Cu);  // 004C18E4 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x4B8C70u);  // 004C18EA mov dword ptr [eax+0x04], 0x4B8C70
        W32(c.eax + 0x8u, c.esi);  // 004C18F1 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2AF8u);  // 004C18F4 mov dword ptr [eax+0x0C], 0x2AF8
        goto loc_004C18FF;  // 004C18FB jmp 0x004C18FF
    }
    c.eax = 0u;  // 004C18FD xor eax, eax
loc_004C18FF:
    Push(c, 0x0u);  // 004C18FF push 0x00
    Push(c, c.eax);  // 004C1901 push eax
    Push(c, c.esi);  // 004C1902 push esi
    Push(c, 0x0u);  // 004C1903 push 0x00
    Push(c, 0x0u);  // 004C1905 push 0x00
    Push(c, 0x0u);  // 004C1907 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C190F);  // 004C1909 call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 004C190F mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 004C1913 add esp, 0x18
    c.edi = Pop(c);  // 004C1916 pop edi
    c.esi = Pop(c);  // 004C1917 pop esi
    c.ebp = Pop(c);  // 004C1918 pop ebp
    W32(c.fs_base, c.ecx);  // 004C1919 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C1920 pop ebx
    c.esp = c.esp + 0x20u;  // 004C1921 add esp, 0x20
    return Ret(c);  // 004C1924 ret
}

// BroLvl_tunisia_GetOrigin_Distance (004C6AA0): calls the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, ScrField_Slot_9ECCE58A, PtrVector_Assign_PROLOGUE_45C270, ScrField_Slot_B0996BDC, DynArray_Resize (2 times), ScrField_Slot_B0996BDC, DynArray_Resize (4 times), the script interface's ScrEnt_GetOrigin, the script interface's Scr_VectorNormalize, the script interface's Scr_VectorDot, Scr_Free, ScrField_Default_8C05EF86, ScrField_Default_CD84C908, ScrField_Default_8C05EF86, Scr_Free; in an SEH frame, its script strings released
void BroLvl_tunisia_GetOrigin_Distance(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 004C6AA0 push 0xFFFFFFFF
    Push(c, 0x34470Fu);  // 004C6AA2 push 0x34470F
    c.eax = R32(c.fs_base);  // 004C6AA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C6AAD push eax
    W32(c.fs_base, c.esp);  // 004C6AAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 004C6AB5 sub esp, 0x6C
    Push(c, c.ebx);  // 004C6AB8 push ebx
    Push(c, c.ebp);  // 004C6AB9 push ebp
    Push(c, c.esi);  // 004C6ABA push esi
    c.esi = R32(c.esp + 0x90u);  // 004C6ABB mov esi, [esp+0x90]
    Push(c, c.edi);  // 004C6AC2 push edi
    c.eax = c.esp + 0x40u;  // 004C6AC3 lea eax, [esp+0x40]
    Push(c, c.esi);  // 004C6AC7 push esi
    Push(c, c.eax);  // 004C6AC8 push eax
    CallAt(c, R32(0x922B20u), 0x004C6ACF);  // 004C6AC9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C6ACF mov ecx, [eax]
    c.ebp = R32(c.esp + 0xA0u);  // 004C6AD1 mov ebp, [esp+0xA0]
    W32(c.esp + 0x30u, c.ecx);  // 004C6AD8 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C6ADC mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 004C6ADF mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 004C6AE3 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 004C6AE6 lea ecx, [esp+0x48]
    Push(c, c.ebp);  // 004C6AEA push ebp
    Push(c, c.ecx);  // 004C6AEB push ecx
    W32(c.esp + 0x40u, c.eax);  // 004C6AEC mov [esp+0x40], eax
    CallAt(c, R32(0x922B20u), 0x004C6AF6);  // 004C6AF0 call [0x00922B20]
    c.edx = R32(c.eax);  // 004C6AF6 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 004C6AF8 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004C6AFC mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 004C6AFF mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 004C6B03 mov edx, [eax+0x08]
    c.eax = c.esp + 0x2Cu;  // 004C6B06 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004C6B0A push eax
    c.ecx = c.esp + 0x3Cu;  // 004C6B0B lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004C6B0F push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 004C6B10 mov [esp+0x3C], edx
    CallAt(c, R32(0x922268u), 0x004C6B1A);  // 004C6B14 call [0x00922268]
    c.edx = R32(0x921D6Cu);  // 004C6B1A mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x6ECu);  // 004C6B20 mov eax, [edx+0x6EC]
    c.esp = c.esp + 0x18u;  // 004C6B26 add esp, 0x18
    ua = c.ebp; ub = c.eax;
    FstpF(c, c.esp + 0x98u);  // 004C6B2B fstp [esp+0x98]
    if (ua == ub) {  // 004C6B32 jnz 0x004C6B4E
        LoadSS(c, 0, R32(c.esp + 0x9Cu));  // 004C6B34 movss xmm0, dword ptr [esp+0x9C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7FE770u));  // 004C6B3D mulss xmm0, [0x007FE770]
        W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 004C6B45 movss [esp+0x9C], xmm0
    }
    c.eax = R32(c.esp + 0x9Cu);  // 004C6B4E mov eax, [esp+0x9C]
    c.ecx = R32(c.esp + 0x98u);  // 004C6B55 mov ecx, [esp+0x98]
    W32(c.esp + 0x9Cu, c.eax);  // 004C6B5C mov [esp+0x9C], eax
    LoadSS(c, 0, R32(c.esp + 0x9Cu));  // 004C6B63 movss xmm0, dword ptr [esp+0x9C]
    W32(c.esp + 0x98u, c.ecx);  // 004C6B6C mov [esp+0x98], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x98u)) {  // 004C6B7B jbe 0x004C6B84
        c.eax = 0x1u;  // 004C6B7D mov eax, 0x01
        goto loc_004C6B86;  // 004C6B82 jmp 0x004C6B86
    }
    c.eax = 0u;  // 004C6B84 xor eax, eax
loc_004C6B86:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004C6B86 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004C6B91 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004C6E1D;  // 004C6B95 jnp 0x004C6E1D
    if (c.esi == c.ebp) goto loc_004C6E1D;  // 004C6B9D jz 0x004C6E1D
    c.edx = c.esp + 0x70u;  // 004C6BA3 lea edx, [esp+0x70]
    Push(c, c.esi);  // 004C6BA7 push esi
    Push(c, c.edx);  // 004C6BA8 push edx
    CallAt(c, R32(0x922BA0u), 0x004C6BAF);  // 004C6BA9 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004C6BAF mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 004C6BB1 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x48u, c.ecx);  // 004C6BB9 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C6BBD mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 004C6BC0 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 004C6BC4 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 004C6BC7 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 004C6BCB push ecx
    c.edx = c.esp + 0x1Cu;  // 004C6BCC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004C6BD0 push edx
    W32(c.esp + 0x58u, c.eax);  // 004C6BD1 mov [esp+0x58], eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004C6BD5 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004C6BDB movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004C6BE1 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922290u), 0x004C6BED);  // 004C6BE7 call [0x00922290]
    c.eax = R32(c.esp + 0x20u);  // 004C6BED mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 004C6BF1 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 004C6BF5 mov edx, [esp+0x28]
    c.edi = 0u;  // 004C6BF9 xor edi, edi
    W32(c.esp + 0x74u, c.eax);  // 004C6BFB mov [esp+0x74], eax
    W32(c.esp + 0x78u, c.ecx);  // 004C6BFF mov [esp+0x78], ecx
    W32(c.esp + 0x7Cu, c.edx);  // 004C6C03 mov [esp+0x7C], edx
    W32(c.esp + 0x20u, c.edi);  // 004C6C07 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 004C6C0B mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 004C6C0F mov [esp+0x28], edi
    c.esp = c.esp + 0xCu;  // 004C6C13 add esp, 0x0C
    c.eax = c.esp;  // 004C6C16 mov eax, esp
    W32(c.esp + 0x88u, c.edi);  // 004C6C18 mov [esp+0x88], edi
    W32(c.esp + 0xA0u, c.esp);  // 004C6C1F mov [esp+0xA0], esp
    W32(c.eax, c.ebp);  // 004C6C26 mov [eax], ebp
    CallAt(c, 0x00146E20, 0x004C6C2D);  // 004C6C28 call 0x00146E20
    c.esp = c.esp + 0x4u;  // 004C6C2D add esp, 0x04
    Push(c, c.eax);  // 004C6C30 push eax
    c.ecx = c.esp + 0x14u;  // 004C6C31 lea ecx, [esp+0x14]
    CallAt(c, 0x0045C270, 0x004C6C3A);  // 004C6C35 call 0x0045C270
    Push(c, c.ecx);  // 004C6C3A push ecx
    c.eax = c.esp;  // 004C6C3B mov eax, esp
    W32(c.esp + 0xA0u, c.esp);  // 004C6C3D mov [esp+0xA0], esp
    W32(c.eax, c.ebp);  // 004C6C44 mov [eax], ebp
    CallAt(c, 0x00146F60, 0x004C6C4B);  // 004C6C46 call 0x00146F60
    c.esi = c.eax;  // 004C6C4B mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 004C6C4D mov eax, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 004C6C50 add esp, 0x04
    if (c.eax <= c.edi) {  // 004C6C55 jnbe 0x004C6C62
        Push(c, 0x4u);  // 004C6C57 push 0x04
        Push(c, 0x1u);  // 004C6C59 push 0x01
        c.ecx = c.esi;  // 004C6C5B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C6C62);  // 004C6C5D call 0x00015A90
    }
    c.ebx = R32(c.esp + 0x18u);  // 004C6C62 mov ebx, [esp+0x18]
    ua = c.ebx; ub = 0x5u;
    c.esi = R32(c.esi);  // 004C6C69 mov esi, [esi]
    if (ua <= ub) {  // 004C6C6B jnbe 0x004C6C7E
        Push(c, 0x9u);  // 004C6C6D push 0x09
        Push(c, 0x6u);  // 004C6C6F push 0x06
        c.ecx = c.esp + 0x18u;  // 004C6C71 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x004C6C7A);  // 004C6C75 call 0x00015A90
        c.ebx = R32(c.esp + 0x18u);  // 004C6C7A mov ebx, [esp+0x18]
    }
    c.eax = R32(c.esi);  // 004C6C7E mov eax, [esi]
    c.edi = R32(c.esp + 0x10u);  // 004C6C80 mov edi, [esp+0x10]
    Push(c, c.ecx);  // 004C6C84 push ecx
    W32(c.edi + 0x14u, c.eax);  // 004C6C85 mov [edi+0x14], eax
    c.eax = c.esp;  // 004C6C88 mov eax, esp
    W32(c.esp + 0xA0u, c.esp);  // 004C6C8A mov [esp+0xA0], esp
    W32(c.eax, c.ebp);  // 004C6C91 mov [eax], ebp
    CallAt(c, 0x00146F60, 0x004C6C98);  // 004C6C93 call 0x00146F60
    c.esi = c.eax;  // 004C6C98 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 004C6C9A mov eax, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 004C6C9D add esp, 0x04
    if (c.eax <= 0x1u) {  // 004C6CA3 jnbe 0x004C6CB0
        Push(c, 0x5u);  // 004C6CA5 push 0x05
        Push(c, 0x2u);  // 004C6CA7 push 0x02
        c.ecx = c.esi;  // 004C6CA9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C6CB0);  // 004C6CAB call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C6CB0 mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 004C6CB2 add esi, 0x04
    if (c.ebx <= 0x6u) {  // 004C6CB8 jnbe 0x004C6CCF
        Push(c, 0xAu);  // 004C6CBA push 0x0A
        Push(c, 0x7u);  // 004C6CBC push 0x07
        c.ecx = c.esp + 0x18u;  // 004C6CBE lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x004C6CC7);  // 004C6CC2 call 0x00015A90
        c.edi = R32(c.esp + 0x10u);  // 004C6CC7 mov edi, [esp+0x10]
        c.ebx = R32(c.esp + 0x18u);  // 004C6CCB mov ebx, [esp+0x18]
    }
    ua = c.ebx; ub = 0x7u;
    c.ecx = R32(c.esi);  // 004C6CD2 mov ecx, [esi]
    W32(c.edi + 0x18u, c.ecx);  // 004C6CD4 mov [edi+0x18], ecx
    if (ua <= ub) {  // 004C6CD7 jnbe 0x004C6CEE
        Push(c, 0xBu);  // 004C6CD9 push 0x0B
        Push(c, 0x8u);  // 004C6CDB push 0x08
        c.ecx = c.esp + 0x18u;  // 004C6CDD lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x004C6CE6);  // 004C6CE1 call 0x00015A90
        c.edi = R32(c.esp + 0x10u);  // 004C6CE6 mov edi, [esp+0x10]
        c.ebx = R32(c.esp + 0x18u);  // 004C6CEA mov ebx, [esp+0x18]
    }
    c.eax = 0u;  // 004C6CEE xor eax, eax
    c.esi = 0u;  // 004C6CF0 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 004C6CF4 setnle al
    W32(c.edi + 0x1Cu, c.ebp);  // 004C6CF7 mov [edi+0x1C], ebp
    if (c.eax == 0) goto loc_004C6E05;  // 004C6CFC jz 0x004C6E05
loc_004C6D02:
    if (c.esi >= c.ebx) {  // 004C6D04 jb 0x004C6D1F
        c.eax = c.esi + 0x1u;  // 004C6D06 lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 004C6D09 lea edx, [eax+0x03]
        Push(c, c.edx);  // 004C6D0C push edx
        Push(c, c.eax);  // 004C6D0D push eax
        c.ecx = c.esp + 0x18u;  // 004C6D0E lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x004C6D17);  // 004C6D12 call 0x00015A90
        c.edi = R32(c.esp + 0x10u);  // 004C6D17 mov edi, [esp+0x10]
        c.ebx = R32(c.esp + 0x18u);  // 004C6D1B mov ebx, [esp+0x18]
    }
    c.eax = R32(c.edi + c.esi * 4);  // 004C6D1F mov eax, [edi+esi*4]
    Push(c, c.eax);  // 004C6D22 push eax
    c.ecx = c.esp + 0x74u;  // 004C6D23 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 004C6D27 push ecx
    CallAt(c, R32(0x922B20u), 0x004C6D2E);  // 004C6D28 call [0x00922B20]
    c.edx = R32(c.eax);  // 004C6D2E mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 004C6D30 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 004C6D34 mov ecx, [eax+0x04]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 004C6D37 movss xmm2, dword ptr [esp+0x24]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x30u);  // 004C6D3D subss xmm2, [esp+0x30]
    W32(c.esp + 0x28u, c.ecx);  // 004C6D43 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 004C6D47 mov edx, [eax+0x08]
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 004C6D4A movss xmm1, dword ptr [esp+0x28]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x34u);  // 004C6D50 subss xmm1, [esp+0x34]
    W32(c.esp + 0x2Cu, c.edx);  // 004C6D56 mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 004C6D5A movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 004C6D60 subss xmm0, [esp+0x38]
    c.eax = c.esp + 0x54u;  // 004C6D66 lea eax, [esp+0x54]
    Push(c, c.eax);  // 004C6D6A push eax
    c.ecx = c.esp + 0x40u;  // 004C6D6B lea ecx, [esp+0x40]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004C6D6F movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004C6D75 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 004C6D7D push ecx
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 004C6D7E movss [esp+0x5C], xmm2
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 004C6D84 movss [esp+0x60], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004C6D8A movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004C6D90 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004C6D96 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922280u), 0x004C6DA2);  // 004C6D9C call [0x00922280]
    c.edx = R32(c.esp + 0x44u);  // 004C6DA2 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 004C6DA6 mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x4Cu);  // 004C6DAA mov ecx, [esp+0x4C]
    W32(c.esp + 0x68u, c.edx);  // 004C6DAE mov [esp+0x68], edx
    c.edx = c.esp + 0x68u;  // 004C6DB2 lea edx, [esp+0x68]
    W32(c.esp + 0x6Cu, c.eax);  // 004C6DB6 mov [esp+0x6C], eax
    Push(c, c.edx);  // 004C6DBA push edx
    c.eax = c.esp + 0x78u;  // 004C6DBB lea eax, [esp+0x78]
    Push(c, c.eax);  // 004C6DBF push eax
    W32(c.esp + 0x78u, c.ecx);  // 004C6DC0 mov [esp+0x78], ecx
    CallAt(c, R32(0x92227Cu), 0x004C6DCA);  // 004C6DC4 call [0x0092227C]
    x87_push(c, double(F(0x7FE76Cu)));  // 004C6DCA fld [0x007FE76C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004C6DD0 fxch st1
    c.esp = c.esp + 0x18u;  // 004C6DD2 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004C6DD5 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004C6DD7 fstp st0
    if (da > db) {  // 004C6DD9 jbe 0x004C6DE2
        c.eax = 0x1u;  // 004C6DDB mov eax, 0x01
        goto loc_004C6DE4;  // 004C6DE0 jmp 0x004C6DE4
    }
    c.eax = 0u;  // 004C6DE2 xor eax, eax
loc_004C6DE4:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004C6DE4 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004C6DEF lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004C6E74;  // 004C6DF3 jp 0x004C6E74
    c.esi = c.esi + 1u;  // 004C6DF5 inc esi
    c.eax = 0u;  // 004C6DF6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 004C6DFA setl al
    if (c.eax != 0) goto loc_004C6D02;  // 004C6DFF jnz 0x004C6D02
loc_004C6E05:
    ua = c.edi;
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 004C6E07 mov dword ptr [esp+0x84], 0xFFFFFFFF
    if (ua == 0) goto loc_004C6E1D;  // 004C6E12 jz 0x004C6E1D
    Push(c, c.edi);  // 004C6E14 push edi
    CallAt(c, 0x002F5E10, 0x004C6E1A);  // 004C6E15 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004C6E1A add esp, 0x04
loc_004C6E1D:
    c.esi = R32(c.esp + 0x90u);  // 004C6E1D mov esi, [esp+0x90]
    Push(c, c.ecx);  // 004C6E24 push ecx
    c.eax = c.esp;  // 004C6E25 mov eax, esp
    W32(c.esp + 0xA0u, c.esp);  // 004C6E27 mov [esp+0xA0], esp
    W32(c.eax, c.esi);  // 004C6E2E mov [eax], esi
    CallAt(c, 0x0012DEA0, 0x004C6E35);  // 004C6E30 call 0x0012DEA0
    W32(c.eax, 0x0u);  // 004C6E35 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 004C6E3B mov eax, esp
    W32(c.esp + 0xA0u, c.esp);  // 004C6E3D mov [esp+0xA0], esp
    W32(c.eax, c.esi);  // 004C6E44 mov [eax], esi
    CallAt(c, 0x0012EE70, 0x004C6E4B);  // 004C6E46 call 0x0012EE70
    W32(c.eax, 0x0u);  // 004C6E4B mov dword ptr [eax], 0x00
    c.eax = R32(c.esp + 0x90u);  // 004C6E51 mov eax, [esp+0x90]
    c.esp = c.esp + 0x4u;  // 004C6E58 add esp, 0x04
    W32(c.eax, 0x0u);  // 004C6E5B mov dword ptr [eax], 0x00
    c.ecx = R32(c.esp + 0x7Cu);  // 004C6E61 mov ecx, [esp+0x7C]
    W32(c.fs_base, c.ecx);  // 004C6E65 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 004C6E6C pop edi
    c.esi = Pop(c);  // 004C6E6D pop esi
    c.ebp = Pop(c);  // 004C6E6E pop ebp
    c.ebx = Pop(c);  // 004C6E6F pop ebx
    c.esp = c.esp + 0x78u;  // 004C6E70 add esp, 0x78
    return Ret(c);  // 004C6E73 ret
loc_004C6E74:
    Push(c, c.ecx);  // 004C6E74 push ecx
    c.ecx = R32(c.esp + 0x94u);  // 004C6E75 mov ecx, [esp+0x94]
    c.eax = c.esp;  // 004C6E7C mov eax, esp
    W32(c.esp + 0xA0u, c.esp);  // 004C6E7E mov [esp+0xA0], esp
    W32(c.eax, c.ecx);  // 004C6E85 mov [eax], ecx
    CallAt(c, 0x0012DEA0, 0x004C6E8C);  // 004C6E87 call 0x0012DEA0
    W32(c.eax, 0x1u);  // 004C6E8C mov dword ptr [eax], 0x01
    c.edx = R32(0x921D6Cu);  // 004C6E92 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x6ECu);  // 004C6E98 mov eax, [edx+0x6EC]
    Push(c, c.eax);  // 004C6E9E push eax
    CallAt(c, R32(0x922214u), 0x004C6EA5);  // 004C6E9F call [0x00922214]
    c.esp = c.esp + 0x8u;  // 004C6EA5 add esp, 0x08
    if (c.eax == 0) goto loc_004C6EC9;  // 004C6EAA jz 0x004C6EC9
    c.ecx = R32(0x921D6Cu);  // 004C6EAC mov ecx, [0x00921D6C]
    if (R32(c.ecx + 0x6ECu) != c.ebp) goto loc_004C6EC9;  // 004C6EB8 jnz 0x004C6EC9
    c.esi = R32(c.esp + 0x8Cu);  // 004C6EBA mov esi, [esp+0x8C]
    W32(c.esi, 0x2u);  // 004C6EC1 mov dword ptr [esi], 0x02
    goto loc_004C6ED6;  // 004C6EC7 jmp 0x004C6ED6
loc_004C6EC9:
    c.esi = R32(c.esp + 0x8Cu);  // 004C6EC9 mov esi, [esp+0x8C]
    W32(c.esi, 0x1u);  // 004C6ED0 mov dword ptr [esi], 0x01
loc_004C6ED6:
    ua = c.edi;
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 004C6ED8 mov dword ptr [esp+0x84], 0xFFFFFFFF
    if (ua != 0) {  // 004C6EE3 jz 0x004C6EEE
        Push(c, c.edi);  // 004C6EE5 push edi
        CallAt(c, 0x002F5E10, 0x004C6EEB);  // 004C6EE6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C6EEB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x7Cu);  // 004C6EEE mov ecx, [esp+0x7C]
    c.edi = Pop(c);  // 004C6EF2 pop edi
    c.eax = c.esi;  // 004C6EF3 mov eax, esi
    c.esi = Pop(c);  // 004C6EF5 pop esi
    c.ebp = Pop(c);  // 004C6EF6 pop ebp
    W32(c.fs_base, c.ecx);  // 004C6EF7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C6EFE pop ebx
    c.esp = c.esp + 0x78u;  // 004C6EFF add esp, 0x78
    return Ret(c);  // 004C6F02 ret
}

// BroLvl_tunisia_ReinforcementStuarts (004D61F0): calls DynArray_Resize (2 times), the script interface's GScr_IsAlive, the script interface's GScr_GetVehicleNode ("targetname"), the script interface's ScrVehNode_GetOrigin ("stuart_tunisia", "v_stuart", "friendlytank_"), the script interface's GScr_SpawnVehicle, DynArray_Resize (2 times), ScrIface_Jump9E8, ScriptKeyTable_Set, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrEnt_SetHealth, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Set, DynArray_Resize, the script interface's GScr_Vehicle_AttachPath, DynArray_Resize, the script interface's GScr_Vehicle_StartPath; sets to 1 the byte +0x5C of an object it holds (the level object for a notify); threads of BroScr_TankInit_8, BroLvl_tunisia_TurretThink; in an SEH frame, its script strings released
void BroLvl_tunisia_ReinforcementStuarts(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004D61F0 push 0xFFFFFFFF
    Push(c, 0x3453C9u);  // 004D61F2 push 0x3453C9
    c.eax = R32(c.fs_base);  // 004D61F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004D61FD push eax
    W32(c.fs_base, c.esp);  // 004D61FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 004D6205 sub esp, 0x34
    Push(c, c.ebx);  // 004D6208 push ebx
    Push(c, c.ebp);  // 004D6209 push ebp
    Push(c, c.esi);  // 004D620A push esi
    Push(c, c.edi);  // 004D620B push edi
    c.ebp = R32(0x921D6Cu);  // 004D620C mov ebp, [0x00921D6C]
    c.esi = R32(c.esp + 0x54u);  // 004D6212 mov esi, [esp+0x54]
    c.eax = R32(c.ebp + 0x914u);  // 004D6216 mov eax, [ebp+0x914]
    c.ebp = c.ebp + 0x90Cu;  // 004D621C add ebp, 0x90C
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x4Cu, 0x0u);  // 004D6224 mov dword ptr [esp+0x4C], 0x00
    if (ua >= ub) {  // 004D622C jb 0x004D623D
        c.eax = c.esi + 0x4u;  // 004D622E lea eax, [esi+0x04]
        Push(c, c.eax);  // 004D6231 push eax
        c.ecx = c.esi + 0x1u;  // 004D6232 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 004D6235 push ecx
        c.ecx = c.ebp;  // 004D6236 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D623D);  // 004D6238 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D623D mov eax, [ebp]
    c.edi = c.esi * 4;  // 004D6240 lea edi, [esi*4]
    c.edx = R32(c.eax + c.edi * 1);  // 004D6247 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D624A add eax, edi
    Push(c, c.edx);  // 004D624C push edx
    CallAt(c, R32(0x922214u), 0x004D6253);  // 004D624D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D6253 add esp, 0x04
    if (c.eax != 0) {  // 004D6258 jz 0x004D6298
        c.ebp = R32(0x921D6Cu);  // 004D625A mov ebp, [0x00921D6C]
        c.eax = R32(c.ebp + 0x914u);  // 004D6260 mov eax, [ebp+0x914]
        c.ebp = c.ebp + 0x90Cu;  // 004D6266 add ebp, 0x90C
        if (c.esi >= c.eax) {  // 004D626E jb 0x004D627F
            c.eax = c.esi + 0x4u;  // 004D6270 lea eax, [esi+0x04]
            Push(c, c.eax);  // 004D6273 push eax
            c.ecx = c.esi + 0x1u;  // 004D6274 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 004D6277 push ecx
            c.ecx = c.ebp;  // 004D6278 mov ecx, ebp
            CallAt(c, 0x00015A90, 0x004D627F);  // 004D627A call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 004D627F mov eax, [ebp]
        c.eax = c.eax + c.edi;  // 004D6282 add eax, edi
        c.eax = R32(c.eax);  // 004D6284 mov eax, [eax]
        Push(c, c.eax);  // 004D6286 push eax
        CallAt(c, R32(0x922210u), 0x004D628D);  // 004D6287 call [0x00922210]
        c.esp = c.esp + 0x4u;  // 004D628D add esp, 0x04
        if (c.eax != 0) goto loc_004D67C5;  // 004D6292 jnz 0x004D67C5
    }
    Push(c, 0x82DDA8u);  // 004D6298 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004D629D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004D62A6);  // 004D62A1 call 0x0011EB50
    Push(c, 0x0u);  // 004D62A6 push 0x00
    Push(c, 0x0u);  // 004D62A8 push 0x00
    c.edx = c.esp + 0x18u;  // 004D62AA lea edx, [esp+0x18]
    Push(c, c.edx);  // 004D62AE push edx
    c.eax = c.esp + 0x64u;  // 004D62AF lea eax, [esp+0x64]
    Push(c, c.eax);  // 004D62B3 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 004D62B4 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221D0u), 0x004D62BF);  // 004D62B9 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004D62BF add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004D62C2 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.eax);  // 004D62C6 mov [esp+0x54], eax
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 004D62CA mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x004D62D4);  // 004D62CF call 0x0011D640
    c.ecx = R32(c.esp + 0x54u);  // 004D62D4 mov ecx, [esp+0x54]
    c.eax = c.eax | 0xFFFFFFFFu;  // 004D62D8 or eax, 0xFFFFFFFF
    if (c.ecx == c.eax) {  // 004D62DD jnz 0x004D62E8
        W32(c.esp + 0x4Cu, c.eax);  // 004D62DF mov [esp+0x4C], eax
        goto loc_004D67CD;  // 004D62E3 jmp 0x004D67CD
    }
    Push(c, 0x7FEC0Cu);  // 004D62E8 push 0x7FEC0C
    c.ecx = c.esp + 0x1Cu;  // 004D62ED lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004D62F6);  // 004D62F1 call 0x0011EB50
    Push(c, 0x7FF18Cu);  // 004D62F6 push 0x7FF18C
    c.ecx = c.esp + 0x18u;  // 004D62FB lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 004D62FF mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011EB50, 0x004D6309);  // 004D6304 call 0x0011EB50
    c.eax = c.esi + 0x1u;  // 004D6309 lea eax, [esi+0x01]
    Push(c, c.eax);  // 004D630C push eax
    c.ecx = c.esp + 0x20u;  // 004D630D lea ecx, [esp+0x20]
    Push(c, 0x7FF17Cu);  // 004D6311 push 0x7FF17C
    Push(c, c.ecx);  // 004D6316 push ecx
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 004D6317 mov byte ptr [esp+0x58], 0x03
    W32(c.esp + 0x1Cu, c.eax);  // 004D631C mov [esp+0x1C], eax
    CallAt(c, 0x0011A7D0, 0x004D6325);  // 004D6320 call 0x0011A7D0
    c.ebp = c.eax;  // 004D6325 mov ebp, eax
    c.edx = R32(c.esp + 0x60u);  // 004D6327 mov edx, [esp+0x60]
    c.xmm[0] = X86Xmm{};  // 004D632B xorps xmm0, xmm0
    Push(c, c.edx);  // 004D632E push edx
    c.eax = c.esp + 0x48u;  // 004D632F lea eax, [esp+0x48]
    Push(c, c.eax);  // 004D6333 push eax
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 004D6334 mov byte ptr [esp+0x60], 0x04
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004D6339 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004D633F movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004D6345 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922AF0u), 0x004D6351);  // 004D634B call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004D6351 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 004D6353 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 004D6357 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 004D635A push 0x00
    W32(c.esp + 0x48u, c.edx);  // 004D635C mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 004D6360 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 004D6363 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004D6367 push ecx
    c.edx = c.esp + 0x48u;  // 004D6368 lea edx, [esp+0x48]
    Push(c, c.edx);  // 004D636C push edx
    W32(c.esp + 0x54u, c.eax);  // 004D636D mov [esp+0x54], eax
    c.eax = c.esp + 0x38u;  // 004D6371 lea eax, [esp+0x38]
    Push(c, c.eax);  // 004D6375 push eax
    c.ecx = c.esp + 0x38u;  // 004D6376 lea ecx, [esp+0x38]
    Push(c, c.ebp);  // 004D637A push ebp
    Push(c, c.ecx);  // 004D637B push ecx
    CallAt(c, R32(0x9222FCu), 0x004D6382);  // 004D637C call [0x009222FC]
    c.ebp = R32(0x921D6Cu);  // 004D6382 mov ebp, [0x00921D6C]
    c.ebp = c.ebp + 0x90Cu;  // 004D6388 add ebp, 0x90C
    c.ebx = c.eax;  // 004D638E mov ebx, eax
    c.eax = R32(c.ebp + 0x8u);  // 004D6390 mov eax, [ebp+0x08]
    c.esp = c.esp + 0x2Cu;  // 004D6393 add esp, 0x2C
    if (c.esi >= c.eax) {  // 004D6398 jb 0x004D63AA
        c.eax = R32(c.esp + 0x10u);  // 004D639A mov eax, [esp+0x10]
        c.edx = c.esi + 0x4u;  // 004D639E lea edx, [esi+0x04]
        Push(c, c.edx);  // 004D63A1 push edx
        Push(c, c.eax);  // 004D63A2 push eax
        c.ecx = c.ebp;  // 004D63A3 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D63AA);  // 004D63A5 call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 004D63AA mov ebp, [ebp]
    c.ebp = c.ebp + c.edi;  // 004D63AD add ebp, edi
    c.ecx = c.esp + 0x1Cu;  // 004D63AF lea ecx, [esp+0x1C]
    W32(c.ebp, c.ebx);  // 004D63B3 mov [ebp], ebx
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 004D63B6 mov byte ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011D640, 0x004D63C0);  // 004D63BB call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004D63C0 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 004D63C4 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x004D63CE);  // 004D63C9 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004D63CE lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 004D63D2 mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x004D63DC);  // 004D63D7 call 0x0011D640
    c.ebp = R32(0x921D6Cu);  // 004D63DC mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x914u);  // 004D63E2 mov eax, [ebp+0x914]
    c.ebx = R32(c.esp + 0x10u);  // 004D63E8 mov ebx, [esp+0x10]
    c.ebp = c.ebp + 0x90Cu;  // 004D63EC add ebp, 0x90C
    if (c.esi >= c.eax) {  // 004D63F4 jb 0x004D6402
        c.ecx = c.esi + 0x4u;  // 004D63F6 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004D63F9 push ecx
        Push(c, c.ebx);  // 004D63FA push ebx
        c.ecx = c.ebp;  // 004D63FB mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D6402);  // 004D63FD call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 004D6402 mov ebp, [ebp]
    c.edx = R32(c.ebp + c.edi * 1);  // 004D6405 mov edx, [ebp+edi*1]
    c.ebp = c.ebp + c.edi;  // 004D6409 add ebp, edi
    Push(c, c.edx);  // 004D640B push edx
    CallAt(c, 0x0011DB20, 0x004D6411);  // 004D640C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004D6411 add esp, 0x04
    if (c.eax == 0) {  // 004D6416 jnz 0x004D641D
        c.eax = 0x922E94u;  // 004D6418 mov eax, 0x922E94
    }
    LoadSS(c, 0, R32(0x83EB58u));  // 004D641D movss xmm0, dword ptr [0x0083EB58]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004D6425 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 004D642B mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004D642F push ecx
    Push(c, 0x35EE66AFu);  // 004D6430 push 0x35EE66AF
    c.ecx = c.eax;  // 004D6435 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x004D643C);  // 004D6437 call 0x0011EA10
    c.ebp = R32(0x921D6Cu);  // 004D643C mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x914u);  // 004D6442 mov eax, [ebp+0x914]
    c.ebp = c.ebp + 0x90Cu;  // 004D6448 add ebp, 0x90C
    if (c.esi >= c.eax) {  // 004D6450 jb 0x004D645E
        c.edx = c.esi + 0x4u;  // 004D6452 lea edx, [esi+0x04]
        Push(c, c.edx);  // 004D6455 push edx
        Push(c, c.ebx);  // 004D6456 push ebx
        c.ecx = c.ebp;  // 004D6457 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D645E);  // 004D6459 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D645E mov eax, [ebp]
    c.ebp = R32(c.eax + c.edi * 1);  // 004D6461 mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D6464 add eax, edi
    Push(c, 0xCu);  // 004D6466 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D646E);  // 004D6468 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D646E add esp, 0x04
    if (c.eax != 0) {  // 004D6473 jz 0x004D6487
        W32(c.eax, 0x7F5BA0u);  // 004D6475 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x167BD0u);  // 004D647B mov dword ptr [eax+0x04], 0x167BD0
        W32(c.eax + 0x8u, c.ebp);  // 004D6482 mov [eax+0x08], ebp
        goto loc_004D6489;  // 004D6485 jmp 0x004D6489
    }
    c.eax = 0u;  // 004D6487 xor eax, eax
loc_004D6489:
    Push(c, 0x0u);  // 004D6489 push 0x00
    Push(c, c.eax);  // 004D648B push eax
    Push(c, c.ebp);  // 004D648C push ebp
    Push(c, 0x0u);  // 004D648D push 0x00
    Push(c, 0x0u);  // 004D648F push 0x00
    Push(c, 0x0u);  // 004D6491 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D6499);  // 004D6493 call [0x0092216C]
    c.ebp = R32(0x921D6Cu);  // 004D6499 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x914u);  // 004D649F mov eax, [ebp+0x914]
    c.ebp = c.ebp + 0x90Cu;  // 004D64A5 add ebp, 0x90C
    c.esp = c.esp + 0x18u;  // 004D64AB add esp, 0x18
    if (c.esi >= c.eax) {  // 004D64B0 jb 0x004D64BE
        c.eax = c.esi + 0x4u;  // 004D64B2 lea eax, [esi+0x04]
        Push(c, c.eax);  // 004D64B5 push eax
        Push(c, c.ebx);  // 004D64B6 push ebx
        c.ecx = c.ebp;  // 004D64B7 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D64BE);  // 004D64B9 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D64BE mov eax, [ebp]
    c.ebp = R32(c.eax + c.edi * 1);  // 004D64C1 mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D64C4 add eax, edi
    Push(c, 0xCu);  // 004D64C6 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D64CE);  // 004D64C8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D64CE add esp, 0x04
    if (c.eax != 0) {  // 004D64D3 jz 0x004D64E7
        W32(c.eax, 0x7F5BA0u);  // 004D64D5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C94E0u);  // 004D64DB mov dword ptr [eax+0x04], 0x4C94E0
        W32(c.eax + 0x8u, c.ebp);  // 004D64E2 mov [eax+0x08], ebp
        goto loc_004D64E9;  // 004D64E5 jmp 0x004D64E9
    }
    c.eax = 0u;  // 004D64E7 xor eax, eax
loc_004D64E9:
    Push(c, 0x0u);  // 004D64E9 push 0x00
    Push(c, c.eax);  // 004D64EB push eax
    Push(c, c.ebp);  // 004D64EC push ebp
    Push(c, 0x0u);  // 004D64ED push 0x00
    Push(c, 0x0u);  // 004D64EF push 0x00
    Push(c, 0x0u);  // 004D64F1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D64F9);  // 004D64F3 call [0x0092216C]
    c.ebp = R32(0x921D6Cu);  // 004D64F9 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x914u);  // 004D64FF mov eax, [ebp+0x914]
    c.ebp = c.ebp + 0x90Cu;  // 004D6505 add ebp, 0x90C
    c.esp = c.esp + 0x18u;  // 004D650B add esp, 0x18
    if (c.esi >= c.eax) {  // 004D6510 jb 0x004D651E
        c.ecx = c.esi + 0x4u;  // 004D6512 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004D6515 push ecx
        Push(c, c.ebx);  // 004D6516 push ebx
        c.ecx = c.ebp;  // 004D6517 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D651E);  // 004D6519 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D651E mov eax, [ebp]
    c.ebp = R32(c.eax + c.edi * 1);  // 004D6521 mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D6524 add eax, edi
    Push(c, 0x10u);  // 004D6526 push 0x10
    CallAt(c, R32(0x922928u), 0x004D652E);  // 004D6528 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D652E add esp, 0x04
    if (c.eax != 0) {  // 004D6533 jz 0x004D654E
        W32(c.eax, 0x7F8F1Cu);  // 004D6535 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, 0x4D61B0u);  // 004D653B mov dword ptr [eax+0x04], 0x4D61B0
        W32(c.eax + 0x8u, c.ebp);  // 004D6542 mov [eax+0x08], ebp
        c.edx = R32(c.esp + 0x54u);  // 004D6545 mov edx, [esp+0x54]
        W32(c.eax + 0xCu, c.edx);  // 004D6549 mov [eax+0x0C], edx
        goto loc_004D6550;  // 004D654C jmp 0x004D6550
    }
    c.eax = 0u;  // 004D654E xor eax, eax
loc_004D6550:
    Push(c, 0x0u);  // 004D6550 push 0x00
    Push(c, c.eax);  // 004D6552 push eax
    Push(c, c.ebp);  // 004D6553 push ebp
    Push(c, 0x0u);  // 004D6554 push 0x00
    Push(c, 0x0u);  // 004D6556 push 0x00
    Push(c, 0x0u);  // 004D6558 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D6560);  // 004D655A call [0x0092216C]
    c.ebp = R32(0x921D6Cu);  // 004D6560 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x914u);  // 004D6566 mov eax, [ebp+0x914]
    c.ebp = c.ebp + 0x90Cu;  // 004D656C add ebp, 0x90C
    c.esp = c.esp + 0x18u;  // 004D6572 add esp, 0x18
    if (c.esi >= c.eax) {  // 004D6577 jb 0x004D6585
        c.eax = c.esi + 0x4u;  // 004D6579 lea eax, [esi+0x04]
        Push(c, c.eax);  // 004D657C push eax
        Push(c, c.ebx);  // 004D657D push ebx
        c.ecx = c.ebp;  // 004D657E mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D6585);  // 004D6580 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D6585 mov eax, [ebp]
    c.ebp = R32(c.eax + c.edi * 1);  // 004D6588 mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D658B add eax, edi
    Push(c, 0xCu);  // 004D658D push 0x0C
    CallAt(c, R32(0x922928u), 0x004D6595);  // 004D658F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D6595 add esp, 0x04
    if (c.eax != 0) {  // 004D659A jz 0x004D65AE
        W32(c.eax, 0x7F5BA0u);  // 004D659C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CEFF0u);  // 004D65A2 mov dword ptr [eax+0x04], 0x4CEFF0
        W32(c.eax + 0x8u, c.ebp);  // 004D65A9 mov [eax+0x08], ebp
        goto loc_004D65B0;  // 004D65AC jmp 0x004D65B0
    }
    c.eax = 0u;  // 004D65AE xor eax, eax
loc_004D65B0:
    Push(c, 0x0u);  // 004D65B0 push 0x00
    Push(c, c.eax);  // 004D65B2 push eax
    Push(c, c.ebp);  // 004D65B3 push ebp
    Push(c, 0x0u);  // 004D65B4 push 0x00
    Push(c, 0x0u);  // 004D65B6 push 0x00
    Push(c, 0x0u);  // 004D65B8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D65C0);  // 004D65BA call [0x0092216C]
    c.ebp = R32(0x921D6Cu);  // 004D65C0 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x914u);  // 004D65C6 mov eax, [ebp+0x914]
    c.ebp = c.ebp + 0x90Cu;  // 004D65CC add ebp, 0x90C
    c.esp = c.esp + 0x18u;  // 004D65D2 add esp, 0x18
    if (c.esi >= c.eax) {  // 004D65D7 jb 0x004D65E5
        c.ecx = c.esi + 0x4u;  // 004D65D9 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004D65DC push ecx
        Push(c, c.ebx);  // 004D65DD push ebx
        c.ecx = c.ebp;  // 004D65DE mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D65E5);  // 004D65E0 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D65E5 mov eax, [ebp]
    c.ebp = R32(c.eax + c.edi * 1);  // 004D65E8 mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D65EB add eax, edi
    Push(c, 0xCu);  // 004D65ED push 0x0C
    CallAt(c, R32(0x922928u), 0x004D65F5);  // 004D65EF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D65F5 add esp, 0x04
    if (c.eax != 0) {  // 004D65FA jz 0x004D660E
        W32(c.eax, 0x7F5BA0u);  // 004D65FC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CB7C0u);  // 004D6602 mov dword ptr [eax+0x04], 0x4CB7C0
        W32(c.eax + 0x8u, c.ebp);  // 004D6609 mov [eax+0x08], ebp
        goto loc_004D6610;  // 004D660C jmp 0x004D6610
    }
    c.eax = 0u;  // 004D660E xor eax, eax
loc_004D6610:
    Push(c, 0x0u);  // 004D6610 push 0x00
    Push(c, c.eax);  // 004D6612 push eax
    Push(c, c.ebp);  // 004D6613 push ebp
    Push(c, 0x0u);  // 004D6614 push 0x00
    Push(c, 0x0u);  // 004D6616 push 0x00
    Push(c, 0x0u);  // 004D6618 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D6620);  // 004D661A call [0x0092216C]
    c.ebp = R32(0x921D6Cu);  // 004D6620 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x914u);  // 004D6626 mov eax, [ebp+0x914]
    c.ebp = c.ebp + 0x90Cu;  // 004D662C add ebp, 0x90C
    c.esp = c.esp + 0x18u;  // 004D6632 add esp, 0x18
    if (c.esi >= c.eax) {  // 004D6637 jb 0x004D6645
        c.edx = c.esi + 0x4u;  // 004D6639 lea edx, [esi+0x04]
        Push(c, c.edx);  // 004D663C push edx
        Push(c, c.ebx);  // 004D663D push ebx
        c.ecx = c.ebp;  // 004D663E mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D6645);  // 004D6640 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D6645 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 004D6648 add eax, edi
    c.eax = R32(c.eax);  // 004D664A mov eax, [eax]
    Push(c, 0x1388u);  // 004D664C push 0x1388
    Push(c, c.eax);  // 004D6651 push eax
    CallAt(c, R32(0x922B94u), 0x004D6658);  // 004D6652 call [0x00922B94]
    c.ebp = R32(0x921D6Cu);  // 004D6658 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x914u);  // 004D665E mov eax, [ebp+0x914]
    c.ebp = c.ebp + 0x90Cu;  // 004D6664 add ebp, 0x90C
    c.esp = c.esp + 0x8u;  // 004D666A add esp, 0x08
    if (c.esi >= c.eax) {  // 004D666F jb 0x004D667D
        c.ecx = c.esi + 0x4u;  // 004D6671 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004D6674 push ecx
        Push(c, c.ebx);  // 004D6675 push ebx
        c.ecx = c.ebp;  // 004D6676 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D667D);  // 004D6678 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D667D mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 004D6680 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D6683 add eax, edi
    Push(c, c.edx);  // 004D6685 push edx
    CallAt(c, 0x0011DB20, 0x004D668B);  // 004D6686 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004D668B add esp, 0x04
    if (c.eax == 0) {  // 004D6690 jnz 0x004D6697
        c.eax = 0x922E94u;  // 004D6692 mov eax, 0x922E94
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 004D6697 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004D669F movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 004D66A5 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004D66A9 push ecx
    Push(c, 0xEFB05F93u);  // 004D66AA push 0xEFB05F93
    c.ecx = c.eax;  // 004D66AF mov ecx, eax
    CallAt(c, 0x0011EA10, 0x004D66B6);  // 004D66B1 call 0x0011EA10
    c.ebp = R32(0x921D6Cu);  // 004D66B6 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x914u);  // 004D66BC mov eax, [ebp+0x914]
    c.ebp = c.ebp + 0x90Cu;  // 004D66C2 add ebp, 0x90C
    if (c.esi >= c.eax) {  // 004D66CA jb 0x004D66D8
        c.edx = c.esi + 0x4u;  // 004D66CC lea edx, [esi+0x04]
        Push(c, c.edx);  // 004D66CF push edx
        Push(c, c.ebx);  // 004D66D0 push ebx
        c.ecx = c.ebp;  // 004D66D1 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D66D8);  // 004D66D3 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D66D8 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 004D66DB add eax, edi
    c.eax = R32(c.eax);  // 004D66DD mov eax, [eax]
    Push(c, c.eax);  // 004D66DF push eax
    CallAt(c, 0x0011DB20, 0x004D66E5);  // 004D66E0 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004D66E5 add esp, 0x04
    if (c.eax == 0) {  // 004D66EA jnz 0x004D66F1
        c.eax = 0x922E94u;  // 004D66EC mov eax, 0x922E94
    }
    Push(c, 0x1u);  // 004D66F1 push 0x01
    Push(c, 0xC904BB71u);  // 004D66F3 push 0xC904BB71
    c.ecx = c.eax;  // 004D66F8 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x004D66FF);  // 004D66FA call 0x0011EA10
    c.ebp = R32(0x921D6Cu);  // 004D66FF mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x914u);  // 004D6705 mov eax, [ebp+0x914]
    c.ebp = c.ebp + 0x90Cu;  // 004D670B add ebp, 0x90C
    if (c.esi >= c.eax) {  // 004D6713 jb 0x004D6721
        c.ecx = c.esi + 0x4u;  // 004D6715 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004D6718 push ecx
        Push(c, c.ebx);  // 004D6719 push ebx
        c.ecx = c.ebp;  // 004D671A mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D6721);  // 004D671C call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D6721 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 004D6724 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D6727 add eax, edi
    Push(c, c.edx);  // 004D6729 push edx
    CallAt(c, 0x0011DB20, 0x004D672F);  // 004D672A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004D672F add esp, 0x04
    if (c.eax == 0) {  // 004D6734 jnz 0x004D673B
        c.eax = 0x922E94u;  // 004D6736 mov eax, 0x922E94
    }
    LoadSS(c, 0, R32(0x7FEA8Cu));  // 004D673B movss xmm0, dword ptr [0x007FEA8C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004D6743 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 004D6749 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004D674D push ecx
    Push(c, 0xA22FA6BAu);  // 004D674E push 0xA22FA6BA
    c.ecx = c.eax;  // 004D6753 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x004D675A);  // 004D6755 call 0x0011EA10
    c.ebp = R32(0x921D6Cu);  // 004D675A mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x914u);  // 004D6760 mov eax, [ebp+0x914]
    c.ebp = c.ebp + 0x90Cu;  // 004D6766 add ebp, 0x90C
    if (c.esi >= c.eax) {  // 004D676E jb 0x004D677C
        c.edx = c.esi + 0x4u;  // 004D6770 lea edx, [esi+0x04]
        Push(c, c.edx);  // 004D6773 push edx
        Push(c, c.ebx);  // 004D6774 push ebx
        c.ecx = c.ebp;  // 004D6775 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D677C);  // 004D6777 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D677C mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 004D677F add eax, edi
    c.eax = R32(c.eax);  // 004D6781 mov eax, [eax]
    c.ecx = c.esp + 0x54u;  // 004D6783 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 004D6787 push ecx
    Push(c, c.eax);  // 004D6788 push eax
    CallAt(c, R32(0x92287Cu), 0x004D678F);  // 004D6789 call [0x0092287C]
    c.ebp = R32(0x921D6Cu);  // 004D678F mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x914u);  // 004D6795 mov eax, [ebp+0x914]
    c.ebp = c.ebp + 0x90Cu;  // 004D679B add ebp, 0x90C
    c.esp = c.esp + 0x8u;  // 004D67A1 add esp, 0x08
    if (c.esi >= c.eax) {  // 004D67A6 jb 0x004D67B4
        c.esi = c.esi + 0x4u;  // 004D67A8 add esi, 0x04
        Push(c, c.esi);  // 004D67AB push esi
        Push(c, c.ebx);  // 004D67AC push ebx
        c.ecx = c.ebp;  // 004D67AD mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D67B4);  // 004D67AF call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D67B4 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 004D67B7 add eax, edi
    c.eax = R32(c.eax);  // 004D67B9 mov eax, [eax]
    Push(c, c.eax);  // 004D67BB push eax
    CallAt(c, R32(0x922880u), 0x004D67C2);  // 004D67BC call [0x00922880]
    c.esp = c.esp + 0x4u;  // 004D67C2 add esp, 0x04
loc_004D67C5:
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 004D67C5 mov dword ptr [esp+0x4C], 0xFFFFFFFF
loc_004D67CD:
    c.ecx = c.esp + 0x58u;  // 004D67CD lea ecx, [esp+0x58]
    CallAt(c, 0x0011D640, 0x004D67D6);  // 004D67D1 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 004D67D6 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 004D67DA pop edi
    c.esi = Pop(c);  // 004D67DB pop esi
    c.ebp = Pop(c);  // 004D67DC pop ebp
    W32(c.fs_base, c.ecx);  // 004D67DD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D67E4 pop ebx
    c.esp = c.esp + 0x40u;  // 004D67E5 add esp, 0x40
    return Ret(c);  // 004D67E8 ret
}

// BroLvl_tunisia_HalftrackDriverAnims (004E2AA0): calls StringMap_Index_PROLOGUE_461120 ("oran_halftrack_driver"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE
void BroLvl_tunisia_HalftrackDriverAnims(X86Context& c) {
    Push(c, c.ebp);  // 004E2AA0 push ebp
    c.ebp = c.esp;  // 004E2AA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 004E2AA3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 004E2AA6 sub esp, 0x10
    c.ecx = R32(0x921D6Cu);  // 004E2AA9 mov ecx, [0x00921D6C]
    Push(c, c.ebx);  // 004E2AAF push ebx
    Push(c, c.ebp);  // 004E2AB0 push ebp
    Push(c, c.esi);  // 004E2AB1 push esi
    Push(c, c.edi);  // 004E2AB2 push edi
    Push(c, 0x7F8F00u);  // 004E2AB3 push 0x7F8F00
    c.eax = c.esp + 0x14u;  // 004E2AB8 lea eax, [esp+0x14]
    c.edi = 0x3CD0D9EDu;  // 004E2ABC mov edi, 0x3CD0D9ED
    Push(c, c.eax);  // 004E2AC1 push eax
    c.ecx = c.ecx + 0x238u;  // 004E2AC2 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 004E2AC8 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x004E2AD1);  // 004E2ACC call 0x00461120
    c.ecx = c.eax;  // 004E2AD1 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004E2AD8);  // 004E2AD3 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 004E2AD8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E2ADC push ecx
    c.ecx = R32(0x921D6Cu);  // 004E2ADD mov ecx, [0x00921D6C]
    c.ebx = 0x8AA69263u;  // 004E2AE3 mov ebx, 0x8AA69263
    c.ecx = c.ecx + 0x19Cu;  // 004E2AE8 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 004E2AEE mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 004E2AF2 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x004E2AFB);  // 004E2AF6 call 0x004641E0
    c.esi = c.eax;  // 004E2AFB mov esi, eax
    c.edx = c.esp + 0x18u;  // 004E2AFD lea edx, [esp+0x18]
    Push(c, c.edx);  // 004E2B01 push edx
    c.eax = c.esp + 0x14u;  // 004E2B02 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004E2B06 push eax
    c.ecx = c.esi;  // 004E2B07 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2B0E);  // 004E2B09 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 004E2B0E mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 004E2B12 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 004E2B15 xor ebp, ebp
    if (c.eax == c.ecx) {  // 004E2B19 jnz 0x004E2B36
        c.ecx = c.esp + 0x18u;  // 004E2B1B lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 004E2B1F push ecx
        c.edx = c.esp + 0x14u;  // 004E2B20 lea edx, [esp+0x14]
        Push(c, c.edx);  // 004E2B24 push edx
        c.ecx = c.esi;  // 004E2B25 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E2B27 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E2B2B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E2B34);  // 004E2B2F call 0x004608A0
        c.eax = R32(c.eax);  // 004E2B34 mov eax, [eax]
    }
    c.ecx = R32(0x8C7670u);  // 004E2B36 mov ecx, [0x008C7670]
    W32(c.eax + 0xCu, c.ecx);  // 004E2B3C mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E2B3F mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E2B45 lea edx, [esp+0x18]
    c.ebx = 0x3453EC23u;  // 004E2B49 mov ebx, 0x3453EC23
    Push(c, c.edx);  // 004E2B4E push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E2B4F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E2B55 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E2B59 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2B62);  // 004E2B5D call 0x004641E0
    c.esi = c.eax;  // 004E2B62 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E2B64 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E2B68 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E2B69 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E2B6D push ecx
    c.ecx = c.esi;  // 004E2B6E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2B75);  // 004E2B70 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2B75 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E2B7C jnz 0x004E2B99
        c.edx = c.esp + 0x18u;  // 004E2B7E lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E2B82 push edx
        c.eax = c.esp + 0x14u;  // 004E2B83 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E2B87 push eax
        c.ecx = c.esi;  // 004E2B88 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E2B8A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E2B8E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E2B97);  // 004E2B92 call 0x004608A0
        c.eax = R32(c.eax);  // 004E2B97 mov eax, [eax]
    }
    c.ecx = R32(0x8C767Cu);  // 004E2B99 mov ecx, [0x008C767C]
    W32(c.eax + 0xCu, c.ecx);  // 004E2B9F mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E2BA2 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E2BA8 lea edx, [esp+0x18]
    c.ebx = 0x8BD5B2F2u;  // 004E2BAC mov ebx, 0x8BD5B2F2
    Push(c, c.edx);  // 004E2BB1 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E2BB2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E2BB8 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E2BBC mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2BC5);  // 004E2BC0 call 0x004641E0
    c.esi = c.eax;  // 004E2BC5 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E2BC7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E2BCB push eax
    c.ecx = c.esp + 0x1Cu;  // 004E2BCC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E2BD0 push ecx
    c.ecx = c.esi;  // 004E2BD1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2BD8);  // 004E2BD3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2BD8 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E2BDF jnz 0x004E2BFC
        c.edx = c.esp + 0x18u;  // 004E2BE1 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E2BE5 push edx
        c.eax = c.esp + 0x14u;  // 004E2BE6 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E2BEA push eax
        c.ecx = c.esi;  // 004E2BEB mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E2BED mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E2BF1 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E2BFA);  // 004E2BF5 call 0x004608A0
        c.eax = R32(c.eax);  // 004E2BFA mov eax, [eax]
    }
    c.ecx = R32(0x8C7688u);  // 004E2BFC mov ecx, [0x008C7688]
    W32(c.eax + 0xCu, c.ecx);  // 004E2C02 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E2C05 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E2C0B lea edx, [esp+0x18]
    c.ebx = 0x345EAC56u;  // 004E2C0F mov ebx, 0x345EAC56
    Push(c, c.edx);  // 004E2C14 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E2C15 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E2C1B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E2C1F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2C28);  // 004E2C23 call 0x004641E0
    c.esi = c.eax;  // 004E2C28 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E2C2A lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E2C2E push eax
    c.ecx = c.esp + 0x1Cu;  // 004E2C2F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E2C33 push ecx
    c.ecx = c.esi;  // 004E2C34 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2C3B);  // 004E2C36 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2C3B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E2C42 jnz 0x004E2C5F
        c.edx = c.esp + 0x18u;  // 004E2C44 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E2C48 push edx
        c.eax = c.esp + 0x14u;  // 004E2C49 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E2C4D push eax
        c.ecx = c.esi;  // 004E2C4E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E2C50 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E2C54 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E2C5D);  // 004E2C58 call 0x004608A0
        c.eax = R32(c.eax);  // 004E2C5D mov eax, [eax]
    }
    c.ecx = R32(0x8C7694u);  // 004E2C5F mov ecx, [0x008C7694]
    W32(c.eax + 0xCu, c.ecx);  // 004E2C65 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E2C68 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E2C6E lea edx, [esp+0x18]
    c.ebx = 0x8BA57D6Au;  // 004E2C72 mov ebx, 0x8BA57D6A
    Push(c, c.edx);  // 004E2C77 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E2C78 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E2C7E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E2C82 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2C8B);  // 004E2C86 call 0x004641E0
    c.esi = c.eax;  // 004E2C8B mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E2C8D lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E2C91 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E2C92 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E2C96 push ecx
    c.ecx = c.esi;  // 004E2C97 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2C9E);  // 004E2C99 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2C9E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E2CA5 jnz 0x004E2CC2
        c.edx = c.esp + 0x18u;  // 004E2CA7 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E2CAB push edx
        c.eax = c.esp + 0x14u;  // 004E2CAC lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E2CB0 push eax
        c.ecx = c.esi;  // 004E2CB1 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E2CB3 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E2CB7 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E2CC0);  // 004E2CBB call 0x004608A0
        c.eax = R32(c.eax);  // 004E2CC0 mov eax, [eax]
    }
    c.ecx = R32(0x8C76A0u);  // 004E2CC2 mov ecx, [0x008C76A0]
    W32(c.eax + 0xCu, c.ecx);  // 004E2CC8 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E2CCB mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E2CD1 lea edx, [esp+0x18]
    c.ebx = 0x95F5A760u;  // 004E2CD5 mov ebx, 0x95F5A760
    Push(c, c.edx);  // 004E2CDA push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E2CDB add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E2CE1 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E2CE5 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2CEE);  // 004E2CE9 call 0x004641E0
    c.esi = c.eax;  // 004E2CEE mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E2CF0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E2CF4 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E2CF5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E2CF9 push ecx
    c.ecx = c.esi;  // 004E2CFA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2D01);  // 004E2CFC call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2D01 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E2D08 jnz 0x004E2D25
        c.edx = c.esp + 0x18u;  // 004E2D0A lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E2D0E push edx
        c.eax = c.esp + 0x14u;  // 004E2D0F lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E2D13 push eax
        c.ecx = c.esi;  // 004E2D14 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E2D16 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E2D1A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E2D23);  // 004E2D1E call 0x004608A0
        c.eax = R32(c.eax);  // 004E2D23 mov eax, [eax]
    }
    c.ecx = R32(0x8C76ACu);  // 004E2D25 mov ecx, [0x008C76AC]
    W32(c.eax + 0xCu, c.ecx);  // 004E2D2B mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E2D2E mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E2D34 lea edx, [esp+0x18]
    c.ebx = 0xBEB4F706u;  // 004E2D38 mov ebx, 0xBEB4F706
    Push(c, c.edx);  // 004E2D3D push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E2D3E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E2D44 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E2D48 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2D51);  // 004E2D4C call 0x004641E0
    c.esi = c.eax;  // 004E2D51 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E2D53 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E2D57 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E2D58 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E2D5C push ecx
    c.ecx = c.esi;  // 004E2D5D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2D64);  // 004E2D5F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2D64 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E2D6B jnz 0x004E2D88
        c.edx = c.esp + 0x18u;  // 004E2D6D lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E2D71 push edx
        c.eax = c.esp + 0x14u;  // 004E2D72 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E2D76 push eax
        c.ecx = c.esi;  // 004E2D77 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E2D79 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E2D7D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E2D86);  // 004E2D81 call 0x004608A0
        c.eax = R32(c.eax);  // 004E2D86 mov eax, [eax]
    }
    c.ecx = R32(0x8C76B8u);  // 004E2D88 mov ecx, [0x008C76B8]
    W32(c.eax + 0xCu, c.ecx);  // 004E2D8E mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E2D91 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E2D97 lea edx, [esp+0x18]
    c.ebx = 0x8BA57D74u;  // 004E2D9B mov ebx, 0x8BA57D74
    Push(c, c.edx);  // 004E2DA0 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E2DA1 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E2DA7 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E2DAB mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2DB4);  // 004E2DAF call 0x004641E0
    c.esi = c.eax;  // 004E2DB4 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E2DB6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E2DBA push eax
    c.ecx = c.esp + 0x1Cu;  // 004E2DBB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E2DBF push ecx
    c.ecx = c.esi;  // 004E2DC0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2DC7);  // 004E2DC2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2DC7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E2DCE jnz 0x004E2DEB
        c.edx = c.esp + 0x18u;  // 004E2DD0 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E2DD4 push edx
        c.eax = c.esp + 0x14u;  // 004E2DD5 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E2DD9 push eax
        c.ecx = c.esi;  // 004E2DDA mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E2DDC mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E2DE0 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E2DE9);  // 004E2DE4 call 0x004608A0
        c.eax = R32(c.eax);  // 004E2DE9 mov eax, [eax]
    }
    c.ecx = R32(0x8C76C4u);  // 004E2DEB mov ecx, [0x008C76C4]
    W32(c.eax + 0xCu, c.ecx);  // 004E2DF1 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E2DF4 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E2DFA lea edx, [esp+0x18]
    c.ebx = 0x95F5DF60u;  // 004E2DFE mov ebx, 0x95F5DF60
    Push(c, c.edx);  // 004E2E03 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E2E04 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E2E0A mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E2E0E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2E17);  // 004E2E12 call 0x004641E0
    c.esi = c.eax;  // 004E2E17 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E2E19 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E2E1D push eax
    c.ecx = c.esp + 0x1Cu;  // 004E2E1E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E2E22 push ecx
    c.ecx = c.esi;  // 004E2E23 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2E2A);  // 004E2E25 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2E2A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E2E31 jnz 0x004E2E4E
        c.edx = c.esp + 0x18u;  // 004E2E33 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E2E37 push edx
        c.eax = c.esp + 0x14u;  // 004E2E38 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E2E3C push eax
        c.ecx = c.esi;  // 004E2E3D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E2E3F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E2E43 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E2E4C);  // 004E2E47 call 0x004608A0
        c.eax = R32(c.eax);  // 004E2E4C mov eax, [eax]
    }
    c.ecx = R32(0x8C76D0u);  // 004E2E4E mov ecx, [0x008C76D0]
    W32(c.eax + 0xCu, c.ecx);  // 004E2E54 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E2E57 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E2E5D lea edx, [esp+0x18]
    c.ebx = 0xBEBBF706u;  // 004E2E61 mov ebx, 0xBEBBF706
    Push(c, c.edx);  // 004E2E66 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E2E67 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E2E6D mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E2E71 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2E7A);  // 004E2E75 call 0x004641E0
    c.esi = c.eax;  // 004E2E7A mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E2E7C lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E2E80 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E2E81 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E2E85 push ecx
    c.ecx = c.esi;  // 004E2E86 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2E8D);  // 004E2E88 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2E8D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E2E94 jnz 0x004E2EC2
        c.edx = c.esp + 0x18u;  // 004E2E96 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E2E9A push edx
        c.eax = c.esp + 0x14u;  // 004E2E9B lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E2E9F push eax
        c.ecx = c.esi;  // 004E2EA0 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E2EA2 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E2EA6 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E2EAF);  // 004E2EAA call 0x004608A0
        c.eax = R32(c.eax);  // 004E2EAF mov eax, [eax]
        c.ecx = R32(0x8C76DCu);  // 004E2EB1 mov ecx, [0x008C76DC]
        W32(c.eax + 0xCu, c.ecx);  // 004E2EB7 mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 004E2EBA pop edi
        c.esi = Pop(c);  // 004E2EBB pop esi
        c.ebp = Pop(c);  // 004E2EBC pop ebp
        c.ebx = Pop(c);  // 004E2EBD pop ebx
        c.esp = c.ebp;  // 004E2EBE mov esp, ebp
        c.ebp = Pop(c);  // 004E2EC0 pop ebp
        return Ret(c);  // 004E2EC1 ret
    }
    c.edx = R32(0x8C76DCu);  // 004E2EC2 mov edx, [0x008C76DC]
    c.edi = Pop(c);  // 004E2EC8 pop edi
    W32(c.eax + 0xCu, c.edx);  // 004E2EC9 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 004E2ECC pop esi
    c.ebp = Pop(c);  // 004E2ECD pop ebp
    c.ebx = Pop(c);  // 004E2ECE pop ebx
    c.esp = c.ebp;  // 004E2ECF mov esp, ebp
    c.ebp = Pop(c);  // 004E2ED1 pop ebp
    return Ret(c);  // 004E2ED2 ret
}

// BroLvl_tunisia_HalftrackPassenger1Anims_4E2EE0 (004E2EE0): calls StringMap_Index_PROLOGUE_461120 ("oran_halftrack_passenger1"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE (the same code as BroLvl_oran_HalftrackPassenger2Anims, 0x00498F80, of ORAN)
void BroLvl_tunisia_HalftrackPassenger1Anims_4E2EE0(X86Context& c) {
    Push(c, c.ebp);  // 004E2EE0 push ebp
    c.ebp = c.esp;  // 004E2EE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 004E2EE3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 004E2EE6 sub esp, 0x10
    c.ecx = R32(0x921D6Cu);  // 004E2EE9 mov ecx, [0x00921D6C]
    Push(c, c.ebx);  // 004E2EEF push ebx
    Push(c, c.ebp);  // 004E2EF0 push ebp
    Push(c, c.esi);  // 004E2EF1 push esi
    Push(c, c.edi);  // 004E2EF2 push edi
    Push(c, 0x7F8ECCu);  // 004E2EF3 push 0x7F8ECC
    c.eax = c.esp + 0x14u;  // 004E2EF8 lea eax, [esp+0x14]
    c.edi = 0xDF2344ADu;  // 004E2EFC mov edi, 0xDF2344AD
    Push(c, c.eax);  // 004E2F01 push eax
    c.ecx = c.ecx + 0x238u;  // 004E2F02 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 004E2F08 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x004E2F11);  // 004E2F0C call 0x00461120
    c.ecx = c.eax;  // 004E2F11 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004E2F18);  // 004E2F13 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 004E2F18 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E2F1C push ecx
    c.ecx = R32(0x921D6Cu);  // 004E2F1D mov ecx, [0x00921D6C]
    c.ebx = 0x8AA69263u;  // 004E2F23 mov ebx, 0x8AA69263
    c.ecx = c.ecx + 0x19Cu;  // 004E2F28 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 004E2F2E mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 004E2F32 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x004E2F3B);  // 004E2F36 call 0x004641E0
    c.esi = c.eax;  // 004E2F3B mov esi, eax
    c.edx = c.esp + 0x18u;  // 004E2F3D lea edx, [esp+0x18]
    Push(c, c.edx);  // 004E2F41 push edx
    c.eax = c.esp + 0x14u;  // 004E2F42 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004E2F46 push eax
    c.ecx = c.esi;  // 004E2F47 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2F4E);  // 004E2F49 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 004E2F4E mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 004E2F52 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 004E2F55 xor ebp, ebp
    if (c.eax == c.ecx) {  // 004E2F59 jnz 0x004E2F76
        c.ecx = c.esp + 0x18u;  // 004E2F5B lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 004E2F5F push ecx
        c.edx = c.esp + 0x14u;  // 004E2F60 lea edx, [esp+0x14]
        Push(c, c.edx);  // 004E2F64 push edx
        c.ecx = c.esi;  // 004E2F65 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E2F67 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E2F6B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E2F74);  // 004E2F6F call 0x004608A0
        c.eax = R32(c.eax);  // 004E2F74 mov eax, [eax]
    }
    c.ecx = R32(0x8C75C8u);  // 004E2F76 mov ecx, [0x008C75C8]
    W32(c.eax + 0xCu, c.ecx);  // 004E2F7C mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E2F7F mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E2F85 lea edx, [esp+0x18]
    c.ebx = 0x140AAA8Fu;  // 004E2F89 mov ebx, 0x140AAA8F
    Push(c, c.edx);  // 004E2F8E push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E2F8F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E2F95 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E2F99 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2FA2);  // 004E2F9D call 0x004641E0
    c.esi = c.eax;  // 004E2FA2 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E2FA4 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E2FA8 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E2FA9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E2FAD push ecx
    c.ecx = c.esi;  // 004E2FAE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2FB5);  // 004E2FB0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2FB5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E2FBC jnz 0x004E2FD9
        c.edx = c.esp + 0x18u;  // 004E2FBE lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E2FC2 push edx
        c.eax = c.esp + 0x14u;  // 004E2FC3 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E2FC7 push eax
        c.ecx = c.esi;  // 004E2FC8 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E2FCA mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E2FCE mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E2FD7);  // 004E2FD2 call 0x004608A0
        c.eax = R32(c.eax);  // 004E2FD7 mov eax, [eax]
    }
    c.ecx = R32(0x8C75E0u);  // 004E2FD9 mov ecx, [0x008C75E0]
    W32(c.eax + 0xCu, c.ecx);  // 004E2FDF mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E2FE2 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E2FE8 lea edx, [esp+0x18]
    c.ebx = 0x3453EC23u;  // 004E2FEC mov ebx, 0x3453EC23
    Push(c, c.edx);  // 004E2FF1 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E2FF2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E2FF8 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E2FFC mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3005);  // 004E3000 call 0x004641E0
    c.esi = c.eax;  // 004E3005 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3007 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E300B push eax
    c.ecx = c.esp + 0x1Cu;  // 004E300C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3010 push ecx
    c.ecx = c.esi;  // 004E3011 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3018);  // 004E3013 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3018 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E301F jnz 0x004E303C
        c.edx = c.esp + 0x18u;  // 004E3021 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3025 push edx
        c.eax = c.esp + 0x14u;  // 004E3026 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E302A push eax
        c.ecx = c.esi;  // 004E302B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E302D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3031 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E303A);  // 004E3035 call 0x004608A0
        c.eax = R32(c.eax);  // 004E303A mov eax, [eax]
    }
    c.ecx = R32(0x8C75D4u);  // 004E303C mov ecx, [0x008C75D4]
    W32(c.eax + 0xCu, c.ecx);  // 004E3042 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3045 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E304B lea edx, [esp+0x18]
    c.ebx = 0x8BD5B2F2u;  // 004E304F mov ebx, 0x8BD5B2F2
    Push(c, c.edx);  // 004E3054 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3055 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E305B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E305F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3068);  // 004E3063 call 0x004641E0
    c.esi = c.eax;  // 004E3068 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E306A lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E306E push eax
    c.ecx = c.esp + 0x1Cu;  // 004E306F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3073 push ecx
    c.ecx = c.esi;  // 004E3074 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E307B);  // 004E3076 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E307B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3082 jnz 0x004E309F
        c.edx = c.esp + 0x18u;  // 004E3084 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3088 push edx
        c.eax = c.esp + 0x14u;  // 004E3089 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E308D push eax
        c.ecx = c.esi;  // 004E308E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3090 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3094 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E309D);  // 004E3098 call 0x004608A0
        c.eax = R32(c.eax);  // 004E309D mov eax, [eax]
    }
    c.ecx = R32(0x8C7610u);  // 004E309F mov ecx, [0x008C7610]
    W32(c.eax + 0xCu, c.ecx);  // 004E30A5 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E30A8 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E30AE lea edx, [esp+0x18]
    c.ebx = 0x345EAC56u;  // 004E30B2 mov ebx, 0x345EAC56
    Push(c, c.edx);  // 004E30B7 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E30B8 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E30BE mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E30C2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E30CB);  // 004E30C6 call 0x004641E0
    c.esi = c.eax;  // 004E30CB mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E30CD lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E30D1 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E30D2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E30D6 push ecx
    c.ecx = c.esi;  // 004E30D7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E30DE);  // 004E30D9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E30DE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E30E5 jnz 0x004E3102
        c.edx = c.esp + 0x18u;  // 004E30E7 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E30EB push edx
        c.eax = c.esp + 0x14u;  // 004E30EC lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E30F0 push eax
        c.ecx = c.esi;  // 004E30F1 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E30F3 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E30F7 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3100);  // 004E30FB call 0x004608A0
        c.eax = R32(c.eax);  // 004E3100 mov eax, [eax]
    }
    c.ecx = R32(0x8C761Cu);  // 004E3102 mov ecx, [0x008C761C]
    W32(c.eax + 0xCu, c.ecx);  // 004E3108 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E310B mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3111 lea edx, [esp+0x18]
    c.ebx = 0x8BA57D6Au;  // 004E3115 mov ebx, 0x8BA57D6A
    Push(c, c.edx);  // 004E311A push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E311B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3121 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3125 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E312E);  // 004E3129 call 0x004641E0
    c.esi = c.eax;  // 004E312E mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3130 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3134 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3135 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3139 push ecx
    c.ecx = c.esi;  // 004E313A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3141);  // 004E313C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3141 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3148 jnz 0x004E3165
        c.edx = c.esp + 0x18u;  // 004E314A lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E314E push edx
        c.eax = c.esp + 0x14u;  // 004E314F lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3153 push eax
        c.ecx = c.esi;  // 004E3154 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3156 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E315A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3163);  // 004E315E call 0x004608A0
        c.eax = R32(c.eax);  // 004E3163 mov eax, [eax]
    }
    c.ecx = R32(0x8C7628u);  // 004E3165 mov ecx, [0x008C7628]
    W32(c.eax + 0xCu, c.ecx);  // 004E316B mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E316E mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3174 lea edx, [esp+0x18]
    c.ebx = 0x95F5A760u;  // 004E3178 mov ebx, 0x95F5A760
    Push(c, c.edx);  // 004E317D push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E317E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3184 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3188 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3191);  // 004E318C call 0x004641E0
    c.esi = c.eax;  // 004E3191 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3193 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3197 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3198 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E319C push ecx
    c.ecx = c.esi;  // 004E319D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E31A4);  // 004E319F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E31A4 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E31AB jnz 0x004E31C8
        c.edx = c.esp + 0x18u;  // 004E31AD lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E31B1 push edx
        c.eax = c.esp + 0x14u;  // 004E31B2 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E31B6 push eax
        c.ecx = c.esi;  // 004E31B7 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E31B9 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E31BD mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E31C6);  // 004E31C1 call 0x004608A0
        c.eax = R32(c.eax);  // 004E31C6 mov eax, [eax]
    }
    c.ecx = R32(0x8C7634u);  // 004E31C8 mov ecx, [0x008C7634]
    W32(c.eax + 0xCu, c.ecx);  // 004E31CE mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E31D1 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E31D7 lea edx, [esp+0x18]
    c.ebx = 0xBEB4F706u;  // 004E31DB mov ebx, 0xBEB4F706
    Push(c, c.edx);  // 004E31E0 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E31E1 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E31E7 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E31EB mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E31F4);  // 004E31EF call 0x004641E0
    c.esi = c.eax;  // 004E31F4 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E31F6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E31FA push eax
    c.ecx = c.esp + 0x1Cu;  // 004E31FB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E31FF push ecx
    c.ecx = c.esi;  // 004E3200 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3207);  // 004E3202 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3207 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E320E jnz 0x004E322B
        c.edx = c.esp + 0x18u;  // 004E3210 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3214 push edx
        c.eax = c.esp + 0x14u;  // 004E3215 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3219 push eax
        c.ecx = c.esi;  // 004E321A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E321C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3220 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3229);  // 004E3224 call 0x004608A0
        c.eax = R32(c.eax);  // 004E3229 mov eax, [eax]
    }
    c.ecx = R32(0x8C7640u);  // 004E322B mov ecx, [0x008C7640]
    W32(c.eax + 0xCu, c.ecx);  // 004E3231 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3234 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E323A lea edx, [esp+0x18]
    c.ebx = 0x8BA57D74u;  // 004E323E mov ebx, 0x8BA57D74
    Push(c, c.edx);  // 004E3243 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3244 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E324A mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E324E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3257);  // 004E3252 call 0x004641E0
    c.esi = c.eax;  // 004E3257 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3259 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E325D push eax
    c.ecx = c.esp + 0x1Cu;  // 004E325E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3262 push ecx
    c.ecx = c.esi;  // 004E3263 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E326A);  // 004E3265 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E326A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3271 jnz 0x004E328E
        c.edx = c.esp + 0x18u;  // 004E3273 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3277 push edx
        c.eax = c.esp + 0x14u;  // 004E3278 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E327C push eax
        c.ecx = c.esi;  // 004E327D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E327F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3283 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E328C);  // 004E3287 call 0x004608A0
        c.eax = R32(c.eax);  // 004E328C mov eax, [eax]
    }
    c.ecx = R32(0x8C764Cu);  // 004E328E mov ecx, [0x008C764C]
    W32(c.eax + 0xCu, c.ecx);  // 004E3294 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3297 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E329D lea edx, [esp+0x18]
    c.ebx = 0x95F5DF60u;  // 004E32A1 mov ebx, 0x95F5DF60
    Push(c, c.edx);  // 004E32A6 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E32A7 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E32AD mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E32B1 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E32BA);  // 004E32B5 call 0x004641E0
    c.esi = c.eax;  // 004E32BA mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E32BC lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E32C0 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E32C1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E32C5 push ecx
    c.ecx = c.esi;  // 004E32C6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E32CD);  // 004E32C8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E32CD mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E32D4 jnz 0x004E32F1
        c.edx = c.esp + 0x18u;  // 004E32D6 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E32DA push edx
        c.eax = c.esp + 0x14u;  // 004E32DB lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E32DF push eax
        c.ecx = c.esi;  // 004E32E0 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E32E2 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E32E6 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E32EF);  // 004E32EA call 0x004608A0
        c.eax = R32(c.eax);  // 004E32EF mov eax, [eax]
    }
    c.ecx = R32(0x8C7658u);  // 004E32F1 mov ecx, [0x008C7658]
    W32(c.eax + 0xCu, c.ecx);  // 004E32F7 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E32FA mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3300 lea edx, [esp+0x18]
    c.ebx = 0xBEBBF706u;  // 004E3304 mov ebx, 0xBEBBF706
    Push(c, c.edx);  // 004E3309 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E330A add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3310 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3314 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E331D);  // 004E3318 call 0x004641E0
    c.esi = c.eax;  // 004E331D mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E331F lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3323 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3324 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3328 push ecx
    c.ecx = c.esi;  // 004E3329 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3330);  // 004E332B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3330 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3337 jnz 0x004E3354
        c.edx = c.esp + 0x18u;  // 004E3339 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E333D push edx
        c.eax = c.esp + 0x14u;  // 004E333E lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3342 push eax
        c.ecx = c.esi;  // 004E3343 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3345 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3349 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3352);  // 004E334D call 0x004608A0
        c.eax = R32(c.eax);  // 004E3352 mov eax, [eax]
    }
    c.ecx = R32(0x8C7664u);  // 004E3354 mov ecx, [0x008C7664]
    W32(c.eax + 0xCu, c.ecx);  // 004E335A mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E335D mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3363 lea edx, [esp+0x18]
    c.ebx = 0x8AF9A2F2u;  // 004E3367 mov ebx, 0x8AF9A2F2
    Push(c, c.edx);  // 004E336C push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E336D add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3373 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3377 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3380);  // 004E337B call 0x004641E0
    c.esi = c.eax;  // 004E3380 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3382 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3386 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3387 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E338B push ecx
    c.ecx = c.esi;  // 004E338C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3393);  // 004E338E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3393 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E339A jnz 0x004E33B7
        c.edx = c.esp + 0x18u;  // 004E339C lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E33A0 push edx
        c.eax = c.esp + 0x14u;  // 004E33A1 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E33A5 push eax
        c.ecx = c.esi;  // 004E33A6 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E33A8 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E33AC mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E33B5);  // 004E33B0 call 0x004608A0
        c.eax = R32(c.eax);  // 004E33B5 mov eax, [eax]
    }
    c.ecx = R32(0x8C75ECu);  // 004E33B7 mov ecx, [0x008C75EC]
    W32(c.eax + 0xCu, c.ecx);  // 004E33BD mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E33C0 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E33C6 lea edx, [esp+0x18]
    c.ebx = 0xE0D0EEA0u;  // 004E33CA mov ebx, 0xE0D0EEA0
    Push(c, c.edx);  // 004E33CF push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E33D0 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E33D6 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E33DA mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E33E3);  // 004E33DE call 0x004641E0
    c.esi = c.eax;  // 004E33E3 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E33E5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E33E9 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E33EA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E33EE push ecx
    c.ecx = c.esi;  // 004E33EF mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E33F6);  // 004E33F1 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E33F6 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E33FD jnz 0x004E341A
        c.edx = c.esp + 0x18u;  // 004E33FF lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3403 push edx
        c.eax = c.esp + 0x14u;  // 004E3404 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3408 push eax
        c.ecx = c.esi;  // 004E3409 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E340B mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E340F mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3418);  // 004E3413 call 0x004608A0
        c.eax = R32(c.eax);  // 004E3418 mov eax, [eax]
    }
    c.ecx = R32(0x8C75BCu);  // 004E341A mov ecx, [0x008C75BC]
    W32(c.eax + 0xCu, c.ecx);  // 004E3420 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3423 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3429 lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C57u;  // 004E342D mov ebx, 0x8A8B7C57
    Push(c, c.edx);  // 004E3432 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3433 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3439 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E343D mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3446);  // 004E3441 call 0x004641E0
    c.esi = c.eax;  // 004E3446 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3448 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E344C push eax
    c.ecx = c.esp + 0x1Cu;  // 004E344D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3451 push ecx
    c.ecx = c.esi;  // 004E3452 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3459);  // 004E3454 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3459 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3460 jnz 0x004E347D
        c.edx = c.esp + 0x18u;  // 004E3462 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3466 push edx
        c.eax = c.esp + 0x14u;  // 004E3467 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E346B push eax
        c.ecx = c.esi;  // 004E346C mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E346E mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3472 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E347B);  // 004E3476 call 0x004608A0
        c.eax = R32(c.eax);  // 004E347B mov eax, [eax]
    }
    c.ecx = R32(0x8C75F8u);  // 004E347D mov ecx, [0x008C75F8]
    W32(c.eax + 0xCu, c.ecx);  // 004E3483 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3486 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E348C lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C54u;  // 004E3490 mov ebx, 0x8A8B7C54
    Push(c, c.edx);  // 004E3495 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3496 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E349C mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E34A0 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E34A9);  // 004E34A4 call 0x004641E0
    c.esi = c.eax;  // 004E34A9 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E34AB lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E34AF push eax
    c.ecx = c.esp + 0x1Cu;  // 004E34B0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E34B4 push ecx
    c.ecx = c.esi;  // 004E34B5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E34BC);  // 004E34B7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E34BC mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E34C3 jnz 0x004E34F1
        c.edx = c.esp + 0x18u;  // 004E34C5 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E34C9 push edx
        c.eax = c.esp + 0x14u;  // 004E34CA lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E34CE push eax
        c.ecx = c.esi;  // 004E34CF mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E34D1 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E34D5 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E34DE);  // 004E34D9 call 0x004608A0
        c.eax = R32(c.eax);  // 004E34DE mov eax, [eax]
        c.ecx = R32(0x8C7604u);  // 004E34E0 mov ecx, [0x008C7604]
        W32(c.eax + 0xCu, c.ecx);  // 004E34E6 mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 004E34E9 pop edi
        c.esi = Pop(c);  // 004E34EA pop esi
        c.ebp = Pop(c);  // 004E34EB pop ebp
        c.ebx = Pop(c);  // 004E34EC pop ebx
        c.esp = c.ebp;  // 004E34ED mov esp, ebp
        c.ebp = Pop(c);  // 004E34EF pop ebp
        return Ret(c);  // 004E34F0 ret
    }
    c.edx = R32(0x8C7604u);  // 004E34F1 mov edx, [0x008C7604]
    c.edi = Pop(c);  // 004E34F7 pop edi
    W32(c.eax + 0xCu, c.edx);  // 004E34F8 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 004E34FB pop esi
    c.ebp = Pop(c);  // 004E34FC pop ebp
    c.ebx = Pop(c);  // 004E34FD pop ebx
    c.esp = c.ebp;  // 004E34FE mov esp, ebp
    c.ebp = Pop(c);  // 004E3500 pop ebp
    return Ret(c);  // 004E3501 ret
}

// BroLvl_tunisia_HalftrackPassenger2Anims_4E3510 (004E3510): calls StringMap_Index_PROLOGUE_461120 ("oran_halftrack_passenger2"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE (the same code as BroLvl_oran_HalftrackPassenger2Anims, 0x00498F80, of ORAN)
void BroLvl_tunisia_HalftrackPassenger2Anims_4E3510(X86Context& c) {
    Push(c, c.ebp);  // 004E3510 push ebp
    c.ebp = c.esp;  // 004E3511 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 004E3513 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 004E3516 sub esp, 0x10
    c.ecx = R32(0x921D6Cu);  // 004E3519 mov ecx, [0x00921D6C]
    Push(c, c.ebx);  // 004E351F push ebx
    Push(c, c.ebp);  // 004E3520 push ebp
    Push(c, c.esi);  // 004E3521 push esi
    Push(c, c.edi);  // 004E3522 push edi
    Push(c, 0x7F8EB0u);  // 004E3523 push 0x7F8EB0
    c.eax = c.esp + 0x14u;  // 004E3528 lea eax, [esp+0x14]
    c.edi = 0xDF2344AEu;  // 004E352C mov edi, 0xDF2344AE
    Push(c, c.eax);  // 004E3531 push eax
    c.ecx = c.ecx + 0x238u;  // 004E3532 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 004E3538 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x004E3541);  // 004E353C call 0x00461120
    c.ecx = c.eax;  // 004E3541 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004E3548);  // 004E3543 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 004E3548 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E354C push ecx
    c.ecx = R32(0x921D6Cu);  // 004E354D mov ecx, [0x00921D6C]
    c.ebx = 0x8AA69263u;  // 004E3553 mov ebx, 0x8AA69263
    c.ecx = c.ecx + 0x19Cu;  // 004E3558 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 004E355E mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 004E3562 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x004E356B);  // 004E3566 call 0x004641E0
    c.esi = c.eax;  // 004E356B mov esi, eax
    c.edx = c.esp + 0x18u;  // 004E356D lea edx, [esp+0x18]
    Push(c, c.edx);  // 004E3571 push edx
    c.eax = c.esp + 0x14u;  // 004E3572 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004E3576 push eax
    c.ecx = c.esi;  // 004E3577 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E357E);  // 004E3579 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 004E357E mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 004E3582 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 004E3585 xor ebp, ebp
    if (c.eax == c.ecx) {  // 004E3589 jnz 0x004E35A6
        c.ecx = c.esp + 0x18u;  // 004E358B lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 004E358F push ecx
        c.edx = c.esp + 0x14u;  // 004E3590 lea edx, [esp+0x14]
        Push(c, c.edx);  // 004E3594 push edx
        c.ecx = c.esi;  // 004E3595 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3597 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E359B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E35A4);  // 004E359F call 0x004608A0
        c.eax = R32(c.eax);  // 004E35A4 mov eax, [eax]
    }
    c.ecx = R32(0x8C6F2Cu);  // 004E35A6 mov ecx, [0x008C6F2C]
    W32(c.eax + 0xCu, c.ecx);  // 004E35AC mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E35AF mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E35B5 lea edx, [esp+0x18]
    c.ebx = 0x140AAA8Fu;  // 004E35B9 mov ebx, 0x140AAA8F
    Push(c, c.edx);  // 004E35BE push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E35BF add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E35C5 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E35C9 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E35D2);  // 004E35CD call 0x004641E0
    c.esi = c.eax;  // 004E35D2 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E35D4 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E35D8 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E35D9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E35DD push ecx
    c.ecx = c.esi;  // 004E35DE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E35E5);  // 004E35E0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E35E5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E35EC jnz 0x004E3609
        c.edx = c.esp + 0x18u;  // 004E35EE lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E35F2 push edx
        c.eax = c.esp + 0x14u;  // 004E35F3 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E35F7 push eax
        c.ecx = c.esi;  // 004E35F8 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E35FA mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E35FE mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3607);  // 004E3602 call 0x004608A0
        c.eax = R32(c.eax);  // 004E3607 mov eax, [eax]
    }
    c.ecx = R32(0x8C6F44u);  // 004E3609 mov ecx, [0x008C6F44]
    W32(c.eax + 0xCu, c.ecx);  // 004E360F mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3612 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3618 lea edx, [esp+0x18]
    c.ebx = 0x3453EC23u;  // 004E361C mov ebx, 0x3453EC23
    Push(c, c.edx);  // 004E3621 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3622 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3628 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E362C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3635);  // 004E3630 call 0x004641E0
    c.esi = c.eax;  // 004E3635 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3637 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E363B push eax
    c.ecx = c.esp + 0x1Cu;  // 004E363C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3640 push ecx
    c.ecx = c.esi;  // 004E3641 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3648);  // 004E3643 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3648 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E364F jnz 0x004E366C
        c.edx = c.esp + 0x18u;  // 004E3651 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3655 push edx
        c.eax = c.esp + 0x14u;  // 004E3656 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E365A push eax
        c.ecx = c.esi;  // 004E365B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E365D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3661 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E366A);  // 004E3665 call 0x004608A0
        c.eax = R32(c.eax);  // 004E366A mov eax, [eax]
    }
    c.ecx = R32(0x8C6F38u);  // 004E366C mov ecx, [0x008C6F38]
    W32(c.eax + 0xCu, c.ecx);  // 004E3672 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3675 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E367B lea edx, [esp+0x18]
    c.ebx = 0x8BD5B2F2u;  // 004E367F mov ebx, 0x8BD5B2F2
    Push(c, c.edx);  // 004E3684 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3685 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E368B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E368F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3698);  // 004E3693 call 0x004641E0
    c.esi = c.eax;  // 004E3698 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E369A lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E369E push eax
    c.ecx = c.esp + 0x1Cu;  // 004E369F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E36A3 push ecx
    c.ecx = c.esi;  // 004E36A4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E36AB);  // 004E36A6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E36AB mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E36B2 jnz 0x004E36CF
        c.edx = c.esp + 0x18u;  // 004E36B4 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E36B8 push edx
        c.eax = c.esp + 0x14u;  // 004E36B9 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E36BD push eax
        c.ecx = c.esi;  // 004E36BE mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E36C0 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E36C4 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E36CD);  // 004E36C8 call 0x004608A0
        c.eax = R32(c.eax);  // 004E36CD mov eax, [eax]
    }
    c.ecx = R32(0x8C6F74u);  // 004E36CF mov ecx, [0x008C6F74]
    W32(c.eax + 0xCu, c.ecx);  // 004E36D5 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E36D8 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E36DE lea edx, [esp+0x18]
    c.ebx = 0x345EAC56u;  // 004E36E2 mov ebx, 0x345EAC56
    Push(c, c.edx);  // 004E36E7 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E36E8 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E36EE mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E36F2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E36FB);  // 004E36F6 call 0x004641E0
    c.esi = c.eax;  // 004E36FB mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E36FD lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3701 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3702 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3706 push ecx
    c.ecx = c.esi;  // 004E3707 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E370E);  // 004E3709 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E370E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3715 jnz 0x004E3732
        c.edx = c.esp + 0x18u;  // 004E3717 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E371B push edx
        c.eax = c.esp + 0x14u;  // 004E371C lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3720 push eax
        c.ecx = c.esi;  // 004E3721 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3723 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3727 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3730);  // 004E372B call 0x004608A0
        c.eax = R32(c.eax);  // 004E3730 mov eax, [eax]
    }
    c.ecx = R32(0x8C6F80u);  // 004E3732 mov ecx, [0x008C6F80]
    W32(c.eax + 0xCu, c.ecx);  // 004E3738 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E373B mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3741 lea edx, [esp+0x18]
    c.ebx = 0x8BA57D6Au;  // 004E3745 mov ebx, 0x8BA57D6A
    Push(c, c.edx);  // 004E374A push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E374B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3751 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3755 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E375E);  // 004E3759 call 0x004641E0
    c.esi = c.eax;  // 004E375E mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3760 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3764 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3765 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3769 push ecx
    c.ecx = c.esi;  // 004E376A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3771);  // 004E376C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3771 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3778 jnz 0x004E3795
        c.edx = c.esp + 0x18u;  // 004E377A lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E377E push edx
        c.eax = c.esp + 0x14u;  // 004E377F lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3783 push eax
        c.ecx = c.esi;  // 004E3784 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3786 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E378A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3793);  // 004E378E call 0x004608A0
        c.eax = R32(c.eax);  // 004E3793 mov eax, [eax]
    }
    c.ecx = R32(0x8C6F8Cu);  // 004E3795 mov ecx, [0x008C6F8C]
    W32(c.eax + 0xCu, c.ecx);  // 004E379B mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E379E mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E37A4 lea edx, [esp+0x18]
    c.ebx = 0x95F5A760u;  // 004E37A8 mov ebx, 0x95F5A760
    Push(c, c.edx);  // 004E37AD push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E37AE add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E37B4 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E37B8 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E37C1);  // 004E37BC call 0x004641E0
    c.esi = c.eax;  // 004E37C1 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E37C3 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E37C7 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E37C8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E37CC push ecx
    c.ecx = c.esi;  // 004E37CD mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E37D4);  // 004E37CF call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E37D4 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E37DB jnz 0x004E37F8
        c.edx = c.esp + 0x18u;  // 004E37DD lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E37E1 push edx
        c.eax = c.esp + 0x14u;  // 004E37E2 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E37E6 push eax
        c.ecx = c.esi;  // 004E37E7 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E37E9 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E37ED mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E37F6);  // 004E37F1 call 0x004608A0
        c.eax = R32(c.eax);  // 004E37F6 mov eax, [eax]
    }
    c.ecx = R32(0x8C6F98u);  // 004E37F8 mov ecx, [0x008C6F98]
    W32(c.eax + 0xCu, c.ecx);  // 004E37FE mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3801 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3807 lea edx, [esp+0x18]
    c.ebx = 0xBEB4F706u;  // 004E380B mov ebx, 0xBEB4F706
    Push(c, c.edx);  // 004E3810 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3811 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3817 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E381B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3824);  // 004E381F call 0x004641E0
    c.esi = c.eax;  // 004E3824 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3826 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E382A push eax
    c.ecx = c.esp + 0x1Cu;  // 004E382B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E382F push ecx
    c.ecx = c.esi;  // 004E3830 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3837);  // 004E3832 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3837 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E383E jnz 0x004E385B
        c.edx = c.esp + 0x18u;  // 004E3840 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3844 push edx
        c.eax = c.esp + 0x14u;  // 004E3845 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3849 push eax
        c.ecx = c.esi;  // 004E384A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E384C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3850 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3859);  // 004E3854 call 0x004608A0
        c.eax = R32(c.eax);  // 004E3859 mov eax, [eax]
    }
    c.ecx = R32(0x8C6FA4u);  // 004E385B mov ecx, [0x008C6FA4]
    W32(c.eax + 0xCu, c.ecx);  // 004E3861 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3864 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E386A lea edx, [esp+0x18]
    c.ebx = 0x8BA57D74u;  // 004E386E mov ebx, 0x8BA57D74
    Push(c, c.edx);  // 004E3873 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3874 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E387A mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E387E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3887);  // 004E3882 call 0x004641E0
    c.esi = c.eax;  // 004E3887 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3889 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E388D push eax
    c.ecx = c.esp + 0x1Cu;  // 004E388E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3892 push ecx
    c.ecx = c.esi;  // 004E3893 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E389A);  // 004E3895 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E389A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E38A1 jnz 0x004E38BE
        c.edx = c.esp + 0x18u;  // 004E38A3 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E38A7 push edx
        c.eax = c.esp + 0x14u;  // 004E38A8 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E38AC push eax
        c.ecx = c.esi;  // 004E38AD mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E38AF mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E38B3 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E38BC);  // 004E38B7 call 0x004608A0
        c.eax = R32(c.eax);  // 004E38BC mov eax, [eax]
    }
    c.ecx = R32(0x8C6FB0u);  // 004E38BE mov ecx, [0x008C6FB0]
    W32(c.eax + 0xCu, c.ecx);  // 004E38C4 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E38C7 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E38CD lea edx, [esp+0x18]
    c.ebx = 0x95F5DF60u;  // 004E38D1 mov ebx, 0x95F5DF60
    Push(c, c.edx);  // 004E38D6 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E38D7 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E38DD mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E38E1 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E38EA);  // 004E38E5 call 0x004641E0
    c.esi = c.eax;  // 004E38EA mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E38EC lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E38F0 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E38F1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E38F5 push ecx
    c.ecx = c.esi;  // 004E38F6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E38FD);  // 004E38F8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E38FD mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3904 jnz 0x004E3921
        c.edx = c.esp + 0x18u;  // 004E3906 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E390A push edx
        c.eax = c.esp + 0x14u;  // 004E390B lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E390F push eax
        c.ecx = c.esi;  // 004E3910 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3912 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3916 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E391F);  // 004E391A call 0x004608A0
        c.eax = R32(c.eax);  // 004E391F mov eax, [eax]
    }
    c.ecx = R32(0x8C6FBCu);  // 004E3921 mov ecx, [0x008C6FBC]
    W32(c.eax + 0xCu, c.ecx);  // 004E3927 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E392A mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3930 lea edx, [esp+0x18]
    c.ebx = 0xBEBBF706u;  // 004E3934 mov ebx, 0xBEBBF706
    Push(c, c.edx);  // 004E3939 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E393A add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3940 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3944 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E394D);  // 004E3948 call 0x004641E0
    c.esi = c.eax;  // 004E394D mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E394F lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3953 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3954 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3958 push ecx
    c.ecx = c.esi;  // 004E3959 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3960);  // 004E395B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3960 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3967 jnz 0x004E3984
        c.edx = c.esp + 0x18u;  // 004E3969 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E396D push edx
        c.eax = c.esp + 0x14u;  // 004E396E lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3972 push eax
        c.ecx = c.esi;  // 004E3973 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3975 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3979 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3982);  // 004E397D call 0x004608A0
        c.eax = R32(c.eax);  // 004E3982 mov eax, [eax]
    }
    c.ecx = R32(0x8C6FC8u);  // 004E3984 mov ecx, [0x008C6FC8]
    W32(c.eax + 0xCu, c.ecx);  // 004E398A mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E398D mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3993 lea edx, [esp+0x18]
    c.ebx = 0x8AF9A2F2u;  // 004E3997 mov ebx, 0x8AF9A2F2
    Push(c, c.edx);  // 004E399C push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E399D add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E39A3 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E39A7 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E39B0);  // 004E39AB call 0x004641E0
    c.esi = c.eax;  // 004E39B0 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E39B2 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E39B6 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E39B7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E39BB push ecx
    c.ecx = c.esi;  // 004E39BC mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E39C3);  // 004E39BE call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E39C3 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E39CA jnz 0x004E39E7
        c.edx = c.esp + 0x18u;  // 004E39CC lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E39D0 push edx
        c.eax = c.esp + 0x14u;  // 004E39D1 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E39D5 push eax
        c.ecx = c.esi;  // 004E39D6 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E39D8 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E39DC mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E39E5);  // 004E39E0 call 0x004608A0
        c.eax = R32(c.eax);  // 004E39E5 mov eax, [eax]
    }
    c.ecx = R32(0x8C6F50u);  // 004E39E7 mov ecx, [0x008C6F50]
    W32(c.eax + 0xCu, c.ecx);  // 004E39ED mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E39F0 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E39F6 lea edx, [esp+0x18]
    c.ebx = 0xE0D0EEA0u;  // 004E39FA mov ebx, 0xE0D0EEA0
    Push(c, c.edx);  // 004E39FF push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3A00 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3A06 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3A0A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3A13);  // 004E3A0E call 0x004641E0
    c.esi = c.eax;  // 004E3A13 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3A15 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3A19 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3A1A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3A1E push ecx
    c.ecx = c.esi;  // 004E3A1F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3A26);  // 004E3A21 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3A26 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3A2D jnz 0x004E3A4A
        c.edx = c.esp + 0x18u;  // 004E3A2F lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3A33 push edx
        c.eax = c.esp + 0x14u;  // 004E3A34 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3A38 push eax
        c.ecx = c.esi;  // 004E3A39 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3A3B mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3A3F mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3A48);  // 004E3A43 call 0x004608A0
        c.eax = R32(c.eax);  // 004E3A48 mov eax, [eax]
    }
    c.ecx = R32(0x8C6F20u);  // 004E3A4A mov ecx, [0x008C6F20]
    W32(c.eax + 0xCu, c.ecx);  // 004E3A50 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3A53 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3A59 lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C57u;  // 004E3A5D mov ebx, 0x8A8B7C57
    Push(c, c.edx);  // 004E3A62 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3A63 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3A69 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3A6D mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3A76);  // 004E3A71 call 0x004641E0
    c.esi = c.eax;  // 004E3A76 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3A78 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3A7C push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3A7D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3A81 push ecx
    c.ecx = c.esi;  // 004E3A82 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3A89);  // 004E3A84 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3A89 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3A90 jnz 0x004E3AAD
        c.edx = c.esp + 0x18u;  // 004E3A92 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3A96 push edx
        c.eax = c.esp + 0x14u;  // 004E3A97 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3A9B push eax
        c.ecx = c.esi;  // 004E3A9C mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3A9E mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3AA2 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3AAB);  // 004E3AA6 call 0x004608A0
        c.eax = R32(c.eax);  // 004E3AAB mov eax, [eax]
    }
    c.ecx = R32(0x8C6F5Cu);  // 004E3AAD mov ecx, [0x008C6F5C]
    W32(c.eax + 0xCu, c.ecx);  // 004E3AB3 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3AB6 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3ABC lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C54u;  // 004E3AC0 mov ebx, 0x8A8B7C54
    Push(c, c.edx);  // 004E3AC5 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3AC6 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3ACC mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3AD0 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3AD9);  // 004E3AD4 call 0x004641E0
    c.esi = c.eax;  // 004E3AD9 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3ADB lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3ADF push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3AE0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3AE4 push ecx
    c.ecx = c.esi;  // 004E3AE5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3AEC);  // 004E3AE7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3AEC mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3AF3 jnz 0x004E3B21
        c.edx = c.esp + 0x18u;  // 004E3AF5 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3AF9 push edx
        c.eax = c.esp + 0x14u;  // 004E3AFA lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3AFE push eax
        c.ecx = c.esi;  // 004E3AFF mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3B01 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3B05 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3B0E);  // 004E3B09 call 0x004608A0
        c.eax = R32(c.eax);  // 004E3B0E mov eax, [eax]
        c.ecx = R32(0x8C6F68u);  // 004E3B10 mov ecx, [0x008C6F68]
        W32(c.eax + 0xCu, c.ecx);  // 004E3B16 mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 004E3B19 pop edi
        c.esi = Pop(c);  // 004E3B1A pop esi
        c.ebp = Pop(c);  // 004E3B1B pop ebp
        c.ebx = Pop(c);  // 004E3B1C pop ebx
        c.esp = c.ebp;  // 004E3B1D mov esp, ebp
        c.ebp = Pop(c);  // 004E3B1F pop ebp
        return Ret(c);  // 004E3B20 ret
    }
    c.edx = R32(0x8C6F68u);  // 004E3B21 mov edx, [0x008C6F68]
    c.edi = Pop(c);  // 004E3B27 pop edi
    W32(c.eax + 0xCu, c.edx);  // 004E3B28 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 004E3B2B pop esi
    c.ebp = Pop(c);  // 004E3B2C pop ebp
    c.ebx = Pop(c);  // 004E3B2D pop ebx
    c.esp = c.ebp;  // 004E3B2E mov esp, ebp
    c.ebp = Pop(c);  // 004E3B30 pop ebp
    return Ret(c);  // 004E3B31 ret
}

// BroLvl_tunisia_HalftrackPassenger3Anims_4E3B40 (004E3B40): calls StringMap_Index_PROLOGUE_461120 ("oran_halftrack_passenger3"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE (the same code as BroLvl_oran_HalftrackPassenger2Anims, 0x00498F80, of ORAN)
void BroLvl_tunisia_HalftrackPassenger3Anims_4E3B40(X86Context& c) {
    Push(c, c.ebp);  // 004E3B40 push ebp
    c.ebp = c.esp;  // 004E3B41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 004E3B43 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 004E3B46 sub esp, 0x10
    c.ecx = R32(0x921D6Cu);  // 004E3B49 mov ecx, [0x00921D6C]
    Push(c, c.ebx);  // 004E3B4F push ebx
    Push(c, c.ebp);  // 004E3B50 push ebp
    Push(c, c.esi);  // 004E3B51 push esi
    Push(c, c.edi);  // 004E3B52 push edi
    Push(c, 0x7F8E94u);  // 004E3B53 push 0x7F8E94
    c.eax = c.esp + 0x14u;  // 004E3B58 lea eax, [esp+0x14]
    c.edi = 0xDF2344AFu;  // 004E3B5C mov edi, 0xDF2344AF
    Push(c, c.eax);  // 004E3B61 push eax
    c.ecx = c.ecx + 0x238u;  // 004E3B62 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 004E3B68 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x004E3B71);  // 004E3B6C call 0x00461120
    c.ecx = c.eax;  // 004E3B71 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004E3B78);  // 004E3B73 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 004E3B78 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E3B7C push ecx
    c.ecx = R32(0x921D6Cu);  // 004E3B7D mov ecx, [0x00921D6C]
    c.ebx = 0x8AA69263u;  // 004E3B83 mov ebx, 0x8AA69263
    c.ecx = c.ecx + 0x19Cu;  // 004E3B88 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 004E3B8E mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 004E3B92 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x004E3B9B);  // 004E3B96 call 0x004641E0
    c.esi = c.eax;  // 004E3B9B mov esi, eax
    c.edx = c.esp + 0x18u;  // 004E3B9D lea edx, [esp+0x18]
    Push(c, c.edx);  // 004E3BA1 push edx
    c.eax = c.esp + 0x14u;  // 004E3BA2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004E3BA6 push eax
    c.ecx = c.esi;  // 004E3BA7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3BAE);  // 004E3BA9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 004E3BAE mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 004E3BB2 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 004E3BB5 xor ebp, ebp
    if (c.eax == c.ecx) {  // 004E3BB9 jnz 0x004E3BD6
        c.ecx = c.esp + 0x18u;  // 004E3BBB lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 004E3BBF push ecx
        c.edx = c.esp + 0x14u;  // 004E3BC0 lea edx, [esp+0x14]
        Push(c, c.edx);  // 004E3BC4 push edx
        c.ecx = c.esi;  // 004E3BC5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3BC7 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3BCB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3BD4);  // 004E3BCF call 0x004608A0
        c.eax = R32(c.eax);  // 004E3BD4 mov eax, [eax]
    }
    c.ecx = R32(0x8C76F4u);  // 004E3BD6 mov ecx, [0x008C76F4]
    W32(c.eax + 0xCu, c.ecx);  // 004E3BDC mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3BDF mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3BE5 lea edx, [esp+0x18]
    c.ebx = 0x140AAA8Fu;  // 004E3BE9 mov ebx, 0x140AAA8F
    Push(c, c.edx);  // 004E3BEE push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3BEF add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3BF5 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3BF9 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3C02);  // 004E3BFD call 0x004641E0
    c.esi = c.eax;  // 004E3C02 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3C04 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3C08 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3C09 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3C0D push ecx
    c.ecx = c.esi;  // 004E3C0E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3C15);  // 004E3C10 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3C15 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3C1C jnz 0x004E3C39
        c.edx = c.esp + 0x18u;  // 004E3C1E lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3C22 push edx
        c.eax = c.esp + 0x14u;  // 004E3C23 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3C27 push eax
        c.ecx = c.esi;  // 004E3C28 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3C2A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3C2E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3C37);  // 004E3C32 call 0x004608A0
        c.eax = R32(c.eax);  // 004E3C37 mov eax, [eax]
    }
    c.ecx = R32(0x8C770Cu);  // 004E3C39 mov ecx, [0x008C770C]
    W32(c.eax + 0xCu, c.ecx);  // 004E3C3F mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3C42 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3C48 lea edx, [esp+0x18]
    c.ebx = 0x3453EC23u;  // 004E3C4C mov ebx, 0x3453EC23
    Push(c, c.edx);  // 004E3C51 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3C52 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3C58 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3C5C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3C65);  // 004E3C60 call 0x004641E0
    c.esi = c.eax;  // 004E3C65 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3C67 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3C6B push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3C6C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3C70 push ecx
    c.ecx = c.esi;  // 004E3C71 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3C78);  // 004E3C73 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3C78 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3C7F jnz 0x004E3C9C
        c.edx = c.esp + 0x18u;  // 004E3C81 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3C85 push edx
        c.eax = c.esp + 0x14u;  // 004E3C86 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3C8A push eax
        c.ecx = c.esi;  // 004E3C8B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3C8D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3C91 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3C9A);  // 004E3C95 call 0x004608A0
        c.eax = R32(c.eax);  // 004E3C9A mov eax, [eax]
    }
    c.ecx = R32(0x8C7700u);  // 004E3C9C mov ecx, [0x008C7700]
    W32(c.eax + 0xCu, c.ecx);  // 004E3CA2 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3CA5 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3CAB lea edx, [esp+0x18]
    c.ebx = 0x8BD5B2F2u;  // 004E3CAF mov ebx, 0x8BD5B2F2
    Push(c, c.edx);  // 004E3CB4 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3CB5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3CBB mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3CBF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3CC8);  // 004E3CC3 call 0x004641E0
    c.esi = c.eax;  // 004E3CC8 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3CCA lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3CCE push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3CCF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3CD3 push ecx
    c.ecx = c.esi;  // 004E3CD4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3CDB);  // 004E3CD6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3CDB mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3CE2 jnz 0x004E3CFF
        c.edx = c.esp + 0x18u;  // 004E3CE4 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3CE8 push edx
        c.eax = c.esp + 0x14u;  // 004E3CE9 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3CED push eax
        c.ecx = c.esi;  // 004E3CEE mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3CF0 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3CF4 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3CFD);  // 004E3CF8 call 0x004608A0
        c.eax = R32(c.eax);  // 004E3CFD mov eax, [eax]
    }
    c.ecx = R32(0x8C773Cu);  // 004E3CFF mov ecx, [0x008C773C]
    W32(c.eax + 0xCu, c.ecx);  // 004E3D05 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3D08 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3D0E lea edx, [esp+0x18]
    c.ebx = 0x345EAC56u;  // 004E3D12 mov ebx, 0x345EAC56
    Push(c, c.edx);  // 004E3D17 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3D18 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3D1E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3D22 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3D2B);  // 004E3D26 call 0x004641E0
    c.esi = c.eax;  // 004E3D2B mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3D2D lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3D31 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3D32 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3D36 push ecx
    c.ecx = c.esi;  // 004E3D37 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3D3E);  // 004E3D39 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3D3E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3D45 jnz 0x004E3D62
        c.edx = c.esp + 0x18u;  // 004E3D47 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3D4B push edx
        c.eax = c.esp + 0x14u;  // 004E3D4C lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3D50 push eax
        c.ecx = c.esi;  // 004E3D51 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3D53 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3D57 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3D60);  // 004E3D5B call 0x004608A0
        c.eax = R32(c.eax);  // 004E3D60 mov eax, [eax]
    }
    c.ecx = R32(0x8C7748u);  // 004E3D62 mov ecx, [0x008C7748]
    W32(c.eax + 0xCu, c.ecx);  // 004E3D68 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3D6B mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3D71 lea edx, [esp+0x18]
    c.ebx = 0x8BA57D6Au;  // 004E3D75 mov ebx, 0x8BA57D6A
    Push(c, c.edx);  // 004E3D7A push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3D7B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3D81 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3D85 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3D8E);  // 004E3D89 call 0x004641E0
    c.esi = c.eax;  // 004E3D8E mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3D90 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3D94 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3D95 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3D99 push ecx
    c.ecx = c.esi;  // 004E3D9A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3DA1);  // 004E3D9C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3DA1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3DA8 jnz 0x004E3DC5
        c.edx = c.esp + 0x18u;  // 004E3DAA lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3DAE push edx
        c.eax = c.esp + 0x14u;  // 004E3DAF lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3DB3 push eax
        c.ecx = c.esi;  // 004E3DB4 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3DB6 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3DBA mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3DC3);  // 004E3DBE call 0x004608A0
        c.eax = R32(c.eax);  // 004E3DC3 mov eax, [eax]
    }
    c.ecx = R32(0x8C7754u);  // 004E3DC5 mov ecx, [0x008C7754]
    W32(c.eax + 0xCu, c.ecx);  // 004E3DCB mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3DCE mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3DD4 lea edx, [esp+0x18]
    c.ebx = 0x95F5A760u;  // 004E3DD8 mov ebx, 0x95F5A760
    Push(c, c.edx);  // 004E3DDD push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3DDE add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3DE4 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3DE8 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3DF1);  // 004E3DEC call 0x004641E0
    c.esi = c.eax;  // 004E3DF1 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3DF3 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3DF7 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3DF8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3DFC push ecx
    c.ecx = c.esi;  // 004E3DFD mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3E04);  // 004E3DFF call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3E04 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3E0B jnz 0x004E3E28
        c.edx = c.esp + 0x18u;  // 004E3E0D lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3E11 push edx
        c.eax = c.esp + 0x14u;  // 004E3E12 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3E16 push eax
        c.ecx = c.esi;  // 004E3E17 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3E19 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3E1D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3E26);  // 004E3E21 call 0x004608A0
        c.eax = R32(c.eax);  // 004E3E26 mov eax, [eax]
    }
    c.ecx = R32(0x8C7760u);  // 004E3E28 mov ecx, [0x008C7760]
    W32(c.eax + 0xCu, c.ecx);  // 004E3E2E mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3E31 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3E37 lea edx, [esp+0x18]
    c.ebx = 0xBEB4F706u;  // 004E3E3B mov ebx, 0xBEB4F706
    Push(c, c.edx);  // 004E3E40 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3E41 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3E47 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3E4B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3E54);  // 004E3E4F call 0x004641E0
    c.esi = c.eax;  // 004E3E54 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3E56 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3E5A push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3E5B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3E5F push ecx
    c.ecx = c.esi;  // 004E3E60 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3E67);  // 004E3E62 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3E67 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3E6E jnz 0x004E3E8B
        c.edx = c.esp + 0x18u;  // 004E3E70 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3E74 push edx
        c.eax = c.esp + 0x14u;  // 004E3E75 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3E79 push eax
        c.ecx = c.esi;  // 004E3E7A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3E7C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3E80 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3E89);  // 004E3E84 call 0x004608A0
        c.eax = R32(c.eax);  // 004E3E89 mov eax, [eax]
    }
    c.ecx = R32(0x8C776Cu);  // 004E3E8B mov ecx, [0x008C776C]
    W32(c.eax + 0xCu, c.ecx);  // 004E3E91 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3E94 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3E9A lea edx, [esp+0x18]
    c.ebx = 0x8BA57D74u;  // 004E3E9E mov ebx, 0x8BA57D74
    Push(c, c.edx);  // 004E3EA3 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3EA4 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3EAA mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3EAE mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3EB7);  // 004E3EB2 call 0x004641E0
    c.esi = c.eax;  // 004E3EB7 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3EB9 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3EBD push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3EBE lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3EC2 push ecx
    c.ecx = c.esi;  // 004E3EC3 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3ECA);  // 004E3EC5 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3ECA mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3ED1 jnz 0x004E3EEE
        c.edx = c.esp + 0x18u;  // 004E3ED3 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3ED7 push edx
        c.eax = c.esp + 0x14u;  // 004E3ED8 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3EDC push eax
        c.ecx = c.esi;  // 004E3EDD mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3EDF mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3EE3 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3EEC);  // 004E3EE7 call 0x004608A0
        c.eax = R32(c.eax);  // 004E3EEC mov eax, [eax]
    }
    c.ecx = R32(0x8C7778u);  // 004E3EEE mov ecx, [0x008C7778]
    W32(c.eax + 0xCu, c.ecx);  // 004E3EF4 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3EF7 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3EFD lea edx, [esp+0x18]
    c.ebx = 0x95F5DF60u;  // 004E3F01 mov ebx, 0x95F5DF60
    Push(c, c.edx);  // 004E3F06 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3F07 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3F0D mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3F11 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3F1A);  // 004E3F15 call 0x004641E0
    c.esi = c.eax;  // 004E3F1A mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3F1C lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3F20 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3F21 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3F25 push ecx
    c.ecx = c.esi;  // 004E3F26 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3F2D);  // 004E3F28 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3F2D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3F34 jnz 0x004E3F51
        c.edx = c.esp + 0x18u;  // 004E3F36 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3F3A push edx
        c.eax = c.esp + 0x14u;  // 004E3F3B lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3F3F push eax
        c.ecx = c.esi;  // 004E3F40 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3F42 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3F46 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3F4F);  // 004E3F4A call 0x004608A0
        c.eax = R32(c.eax);  // 004E3F4F mov eax, [eax]
    }
    c.ecx = R32(0x8C7784u);  // 004E3F51 mov ecx, [0x008C7784]
    W32(c.eax + 0xCu, c.ecx);  // 004E3F57 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3F5A mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3F60 lea edx, [esp+0x18]
    c.ebx = 0xBEBBF706u;  // 004E3F64 mov ebx, 0xBEBBF706
    Push(c, c.edx);  // 004E3F69 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3F6A add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3F70 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3F74 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3F7D);  // 004E3F78 call 0x004641E0
    c.esi = c.eax;  // 004E3F7D mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3F7F lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3F83 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3F84 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3F88 push ecx
    c.ecx = c.esi;  // 004E3F89 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3F90);  // 004E3F8B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3F90 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3F97 jnz 0x004E3FB4
        c.edx = c.esp + 0x18u;  // 004E3F99 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E3F9D push edx
        c.eax = c.esp + 0x14u;  // 004E3F9E lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E3FA2 push eax
        c.ecx = c.esi;  // 004E3FA3 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E3FA5 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E3FA9 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E3FB2);  // 004E3FAD call 0x004608A0
        c.eax = R32(c.eax);  // 004E3FB2 mov eax, [eax]
    }
    c.ecx = R32(0x8C7790u);  // 004E3FB4 mov ecx, [0x008C7790]
    W32(c.eax + 0xCu, c.ecx);  // 004E3FBA mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E3FBD mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E3FC3 lea edx, [esp+0x18]
    c.ebx = 0x8AF9A2F2u;  // 004E3FC7 mov ebx, 0x8AF9A2F2
    Push(c, c.edx);  // 004E3FCC push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E3FCD add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E3FD3 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E3FD7 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E3FE0);  // 004E3FDB call 0x004641E0
    c.esi = c.eax;  // 004E3FE0 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E3FE2 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E3FE6 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E3FE7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E3FEB push ecx
    c.ecx = c.esi;  // 004E3FEC mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E3FF3);  // 004E3FEE call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E3FF3 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E3FFA jnz 0x004E4017
        c.edx = c.esp + 0x18u;  // 004E3FFC lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4000 push edx
        c.eax = c.esp + 0x14u;  // 004E4001 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4005 push eax
        c.ecx = c.esi;  // 004E4006 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4008 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E400C mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4015);  // 004E4010 call 0x004608A0
        c.eax = R32(c.eax);  // 004E4015 mov eax, [eax]
    }
    c.ecx = R32(0x8C7718u);  // 004E4017 mov ecx, [0x008C7718]
    W32(c.eax + 0xCu, c.ecx);  // 004E401D mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4020 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4026 lea edx, [esp+0x18]
    c.ebx = 0xE0D0EEA0u;  // 004E402A mov ebx, 0xE0D0EEA0
    Push(c, c.edx);  // 004E402F push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4030 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4036 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E403A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4043);  // 004E403E call 0x004641E0
    c.esi = c.eax;  // 004E4043 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E4045 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4049 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E404A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E404E push ecx
    c.ecx = c.esi;  // 004E404F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4056);  // 004E4051 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E4056 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E405D jnz 0x004E407A
        c.edx = c.esp + 0x18u;  // 004E405F lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4063 push edx
        c.eax = c.esp + 0x14u;  // 004E4064 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4068 push eax
        c.ecx = c.esi;  // 004E4069 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E406B mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E406F mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4078);  // 004E4073 call 0x004608A0
        c.eax = R32(c.eax);  // 004E4078 mov eax, [eax]
    }
    c.ecx = R32(0x8C76E8u);  // 004E407A mov ecx, [0x008C76E8]
    W32(c.eax + 0xCu, c.ecx);  // 004E4080 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4083 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4089 lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C57u;  // 004E408D mov ebx, 0x8A8B7C57
    Push(c, c.edx);  // 004E4092 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4093 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4099 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E409D mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E40A6);  // 004E40A1 call 0x004641E0
    c.esi = c.eax;  // 004E40A6 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E40A8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E40AC push eax
    c.ecx = c.esp + 0x1Cu;  // 004E40AD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E40B1 push ecx
    c.ecx = c.esi;  // 004E40B2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E40B9);  // 004E40B4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E40B9 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E40C0 jnz 0x004E40DD
        c.edx = c.esp + 0x18u;  // 004E40C2 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E40C6 push edx
        c.eax = c.esp + 0x14u;  // 004E40C7 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E40CB push eax
        c.ecx = c.esi;  // 004E40CC mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E40CE mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E40D2 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E40DB);  // 004E40D6 call 0x004608A0
        c.eax = R32(c.eax);  // 004E40DB mov eax, [eax]
    }
    c.ecx = R32(0x8C7724u);  // 004E40DD mov ecx, [0x008C7724]
    W32(c.eax + 0xCu, c.ecx);  // 004E40E3 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E40E6 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E40EC lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C54u;  // 004E40F0 mov ebx, 0x8A8B7C54
    Push(c, c.edx);  // 004E40F5 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E40F6 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E40FC mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4100 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4109);  // 004E4104 call 0x004641E0
    c.esi = c.eax;  // 004E4109 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E410B lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E410F push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4110 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E4114 push ecx
    c.ecx = c.esi;  // 004E4115 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E411C);  // 004E4117 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E411C mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4123 jnz 0x004E4151
        c.edx = c.esp + 0x18u;  // 004E4125 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4129 push edx
        c.eax = c.esp + 0x14u;  // 004E412A lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E412E push eax
        c.ecx = c.esi;  // 004E412F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4131 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4135 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E413E);  // 004E4139 call 0x004608A0
        c.eax = R32(c.eax);  // 004E413E mov eax, [eax]
        c.ecx = R32(0x8C7730u);  // 004E4140 mov ecx, [0x008C7730]
        W32(c.eax + 0xCu, c.ecx);  // 004E4146 mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 004E4149 pop edi
        c.esi = Pop(c);  // 004E414A pop esi
        c.ebp = Pop(c);  // 004E414B pop ebp
        c.ebx = Pop(c);  // 004E414C pop ebx
        c.esp = c.ebp;  // 004E414D mov esp, ebp
        c.ebp = Pop(c);  // 004E414F pop ebp
        return Ret(c);  // 004E4150 ret
    }
    c.edx = R32(0x8C7730u);  // 004E4151 mov edx, [0x008C7730]
    c.edi = Pop(c);  // 004E4157 pop edi
    W32(c.eax + 0xCu, c.edx);  // 004E4158 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 004E415B pop esi
    c.ebp = Pop(c);  // 004E415C pop ebp
    c.ebx = Pop(c);  // 004E415D pop ebx
    c.esp = c.ebp;  // 004E415E mov esp, ebp
    c.ebp = Pop(c);  // 004E4160 pop ebp
    return Ret(c);  // 004E4161 ret
}

// BroLvl_tunisia_HalftrackPassenger4Anims_4E4170 (004E4170): calls StringMap_Index_PROLOGUE_461120 ("oran_halftrack_passenger4"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE (the same code as BroLvl_oran_HalftrackPassenger2Anims, 0x00498F80, of ORAN)
void BroLvl_tunisia_HalftrackPassenger4Anims_4E4170(X86Context& c) {
    Push(c, c.ebp);  // 004E4170 push ebp
    c.ebp = c.esp;  // 004E4171 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 004E4173 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 004E4176 sub esp, 0x10
    c.ecx = R32(0x921D6Cu);  // 004E4179 mov ecx, [0x00921D6C]
    Push(c, c.ebx);  // 004E417F push ebx
    Push(c, c.ebp);  // 004E4180 push ebp
    Push(c, c.esi);  // 004E4181 push esi
    Push(c, c.edi);  // 004E4182 push edi
    Push(c, 0x7F8E78u);  // 004E4183 push 0x7F8E78
    c.eax = c.esp + 0x14u;  // 004E4188 lea eax, [esp+0x14]
    c.edi = 0xDF2344A8u;  // 004E418C mov edi, 0xDF2344A8
    Push(c, c.eax);  // 004E4191 push eax
    c.ecx = c.ecx + 0x238u;  // 004E4192 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 004E4198 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x004E41A1);  // 004E419C call 0x00461120
    c.ecx = c.eax;  // 004E41A1 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004E41A8);  // 004E41A3 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 004E41A8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E41AC push ecx
    c.ecx = R32(0x921D6Cu);  // 004E41AD mov ecx, [0x00921D6C]
    c.ebx = 0x8AA69263u;  // 004E41B3 mov ebx, 0x8AA69263
    c.ecx = c.ecx + 0x19Cu;  // 004E41B8 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 004E41BE mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 004E41C2 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x004E41CB);  // 004E41C6 call 0x004641E0
    c.esi = c.eax;  // 004E41CB mov esi, eax
    c.edx = c.esp + 0x18u;  // 004E41CD lea edx, [esp+0x18]
    Push(c, c.edx);  // 004E41D1 push edx
    c.eax = c.esp + 0x14u;  // 004E41D2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004E41D6 push eax
    c.ecx = c.esi;  // 004E41D7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E41DE);  // 004E41D9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 004E41DE mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 004E41E2 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 004E41E5 xor ebp, ebp
    if (c.eax == c.ecx) {  // 004E41E9 jnz 0x004E4206
        c.ecx = c.esp + 0x18u;  // 004E41EB lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 004E41EF push ecx
        c.edx = c.esp + 0x14u;  // 004E41F0 lea edx, [esp+0x14]
        Push(c, c.edx);  // 004E41F4 push edx
        c.ecx = c.esi;  // 004E41F5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E41F7 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E41FB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4204);  // 004E41FF call 0x004608A0
        c.eax = R32(c.eax);  // 004E4204 mov eax, [eax]
    }
    c.ecx = R32(0x8C6FE0u);  // 004E4206 mov ecx, [0x008C6FE0]
    W32(c.eax + 0xCu, c.ecx);  // 004E420C mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E420F mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4215 lea edx, [esp+0x18]
    c.ebx = 0x140AAA8Fu;  // 004E4219 mov ebx, 0x140AAA8F
    Push(c, c.edx);  // 004E421E push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E421F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4225 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4229 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4232);  // 004E422D call 0x004641E0
    c.esi = c.eax;  // 004E4232 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E4234 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4238 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4239 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E423D push ecx
    c.ecx = c.esi;  // 004E423E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4245);  // 004E4240 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E4245 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E424C jnz 0x004E4269
        c.edx = c.esp + 0x18u;  // 004E424E lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4252 push edx
        c.eax = c.esp + 0x14u;  // 004E4253 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4257 push eax
        c.ecx = c.esi;  // 004E4258 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E425A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E425E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4267);  // 004E4262 call 0x004608A0
        c.eax = R32(c.eax);  // 004E4267 mov eax, [eax]
    }
    c.ecx = R32(0x8C6FF8u);  // 004E4269 mov ecx, [0x008C6FF8]
    W32(c.eax + 0xCu, c.ecx);  // 004E426F mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4272 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4278 lea edx, [esp+0x18]
    c.ebx = 0x3453EC23u;  // 004E427C mov ebx, 0x3453EC23
    Push(c, c.edx);  // 004E4281 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4282 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4288 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E428C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4295);  // 004E4290 call 0x004641E0
    c.esi = c.eax;  // 004E4295 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E4297 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E429B push eax
    c.ecx = c.esp + 0x1Cu;  // 004E429C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E42A0 push ecx
    c.ecx = c.esi;  // 004E42A1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E42A8);  // 004E42A3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E42A8 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E42AF jnz 0x004E42CC
        c.edx = c.esp + 0x18u;  // 004E42B1 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E42B5 push edx
        c.eax = c.esp + 0x14u;  // 004E42B6 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E42BA push eax
        c.ecx = c.esi;  // 004E42BB mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E42BD mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E42C1 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E42CA);  // 004E42C5 call 0x004608A0
        c.eax = R32(c.eax);  // 004E42CA mov eax, [eax]
    }
    c.ecx = R32(0x8C6FECu);  // 004E42CC mov ecx, [0x008C6FEC]
    W32(c.eax + 0xCu, c.ecx);  // 004E42D2 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E42D5 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E42DB lea edx, [esp+0x18]
    c.ebx = 0x8BD5B2F2u;  // 004E42DF mov ebx, 0x8BD5B2F2
    Push(c, c.edx);  // 004E42E4 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E42E5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E42EB mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E42EF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E42F8);  // 004E42F3 call 0x004641E0
    c.esi = c.eax;  // 004E42F8 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E42FA lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E42FE push eax
    c.ecx = c.esp + 0x1Cu;  // 004E42FF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E4303 push ecx
    c.ecx = c.esi;  // 004E4304 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E430B);  // 004E4306 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E430B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4312 jnz 0x004E432F
        c.edx = c.esp + 0x18u;  // 004E4314 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4318 push edx
        c.eax = c.esp + 0x14u;  // 004E4319 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E431D push eax
        c.ecx = c.esi;  // 004E431E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4320 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4324 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E432D);  // 004E4328 call 0x004608A0
        c.eax = R32(c.eax);  // 004E432D mov eax, [eax]
    }
    c.ecx = R32(0x8C7028u);  // 004E432F mov ecx, [0x008C7028]
    W32(c.eax + 0xCu, c.ecx);  // 004E4335 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4338 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E433E lea edx, [esp+0x18]
    c.ebx = 0x345EAC56u;  // 004E4342 mov ebx, 0x345EAC56
    Push(c, c.edx);  // 004E4347 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4348 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E434E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4352 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E435B);  // 004E4356 call 0x004641E0
    c.esi = c.eax;  // 004E435B mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E435D lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4361 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4362 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E4366 push ecx
    c.ecx = c.esi;  // 004E4367 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E436E);  // 004E4369 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E436E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4375 jnz 0x004E4392
        c.edx = c.esp + 0x18u;  // 004E4377 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E437B push edx
        c.eax = c.esp + 0x14u;  // 004E437C lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4380 push eax
        c.ecx = c.esi;  // 004E4381 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4383 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4387 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4390);  // 004E438B call 0x004608A0
        c.eax = R32(c.eax);  // 004E4390 mov eax, [eax]
    }
    c.ecx = R32(0x8C7034u);  // 004E4392 mov ecx, [0x008C7034]
    W32(c.eax + 0xCu, c.ecx);  // 004E4398 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E439B mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E43A1 lea edx, [esp+0x18]
    c.ebx = 0x8BA57D6Au;  // 004E43A5 mov ebx, 0x8BA57D6A
    Push(c, c.edx);  // 004E43AA push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E43AB add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E43B1 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E43B5 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E43BE);  // 004E43B9 call 0x004641E0
    c.esi = c.eax;  // 004E43BE mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E43C0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E43C4 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E43C5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E43C9 push ecx
    c.ecx = c.esi;  // 004E43CA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E43D1);  // 004E43CC call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E43D1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E43D8 jnz 0x004E43F5
        c.edx = c.esp + 0x18u;  // 004E43DA lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E43DE push edx
        c.eax = c.esp + 0x14u;  // 004E43DF lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E43E3 push eax
        c.ecx = c.esi;  // 004E43E4 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E43E6 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E43EA mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E43F3);  // 004E43EE call 0x004608A0
        c.eax = R32(c.eax);  // 004E43F3 mov eax, [eax]
    }
    c.ecx = R32(0x8C7040u);  // 004E43F5 mov ecx, [0x008C7040]
    W32(c.eax + 0xCu, c.ecx);  // 004E43FB mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E43FE mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4404 lea edx, [esp+0x18]
    c.ebx = 0x95F5A760u;  // 004E4408 mov ebx, 0x95F5A760
    Push(c, c.edx);  // 004E440D push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E440E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4414 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4418 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4421);  // 004E441C call 0x004641E0
    c.esi = c.eax;  // 004E4421 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E4423 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4427 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4428 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E442C push ecx
    c.ecx = c.esi;  // 004E442D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4434);  // 004E442F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E4434 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E443B jnz 0x004E4458
        c.edx = c.esp + 0x18u;  // 004E443D lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4441 push edx
        c.eax = c.esp + 0x14u;  // 004E4442 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4446 push eax
        c.ecx = c.esi;  // 004E4447 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4449 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E444D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4456);  // 004E4451 call 0x004608A0
        c.eax = R32(c.eax);  // 004E4456 mov eax, [eax]
    }
    c.ecx = R32(0x8C704Cu);  // 004E4458 mov ecx, [0x008C704C]
    W32(c.eax + 0xCu, c.ecx);  // 004E445E mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4461 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4467 lea edx, [esp+0x18]
    c.ebx = 0xBEB4F706u;  // 004E446B mov ebx, 0xBEB4F706
    Push(c, c.edx);  // 004E4470 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4471 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4477 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E447B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4484);  // 004E447F call 0x004641E0
    c.esi = c.eax;  // 004E4484 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E4486 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E448A push eax
    c.ecx = c.esp + 0x1Cu;  // 004E448B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E448F push ecx
    c.ecx = c.esi;  // 004E4490 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4497);  // 004E4492 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E4497 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E449E jnz 0x004E44BB
        c.edx = c.esp + 0x18u;  // 004E44A0 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E44A4 push edx
        c.eax = c.esp + 0x14u;  // 004E44A5 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E44A9 push eax
        c.ecx = c.esi;  // 004E44AA mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E44AC mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E44B0 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E44B9);  // 004E44B4 call 0x004608A0
        c.eax = R32(c.eax);  // 004E44B9 mov eax, [eax]
    }
    c.ecx = R32(0x8C7058u);  // 004E44BB mov ecx, [0x008C7058]
    W32(c.eax + 0xCu, c.ecx);  // 004E44C1 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E44C4 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E44CA lea edx, [esp+0x18]
    c.ebx = 0x8BA57D74u;  // 004E44CE mov ebx, 0x8BA57D74
    Push(c, c.edx);  // 004E44D3 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E44D4 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E44DA mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E44DE mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E44E7);  // 004E44E2 call 0x004641E0
    c.esi = c.eax;  // 004E44E7 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E44E9 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E44ED push eax
    c.ecx = c.esp + 0x1Cu;  // 004E44EE lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E44F2 push ecx
    c.ecx = c.esi;  // 004E44F3 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E44FA);  // 004E44F5 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E44FA mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4501 jnz 0x004E451E
        c.edx = c.esp + 0x18u;  // 004E4503 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4507 push edx
        c.eax = c.esp + 0x14u;  // 004E4508 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E450C push eax
        c.ecx = c.esi;  // 004E450D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E450F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4513 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E451C);  // 004E4517 call 0x004608A0
        c.eax = R32(c.eax);  // 004E451C mov eax, [eax]
    }
    c.ecx = R32(0x8C7064u);  // 004E451E mov ecx, [0x008C7064]
    W32(c.eax + 0xCu, c.ecx);  // 004E4524 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4527 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E452D lea edx, [esp+0x18]
    c.ebx = 0x95F5DF60u;  // 004E4531 mov ebx, 0x95F5DF60
    Push(c, c.edx);  // 004E4536 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4537 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E453D mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4541 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E454A);  // 004E4545 call 0x004641E0
    c.esi = c.eax;  // 004E454A mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E454C lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4550 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4551 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E4555 push ecx
    c.ecx = c.esi;  // 004E4556 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E455D);  // 004E4558 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E455D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4564 jnz 0x004E4581
        c.edx = c.esp + 0x18u;  // 004E4566 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E456A push edx
        c.eax = c.esp + 0x14u;  // 004E456B lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E456F push eax
        c.ecx = c.esi;  // 004E4570 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4572 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4576 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E457F);  // 004E457A call 0x004608A0
        c.eax = R32(c.eax);  // 004E457F mov eax, [eax]
    }
    c.ecx = R32(0x8C7070u);  // 004E4581 mov ecx, [0x008C7070]
    W32(c.eax + 0xCu, c.ecx);  // 004E4587 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E458A mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4590 lea edx, [esp+0x18]
    c.ebx = 0xBEBBF706u;  // 004E4594 mov ebx, 0xBEBBF706
    Push(c, c.edx);  // 004E4599 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E459A add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E45A0 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E45A4 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E45AD);  // 004E45A8 call 0x004641E0
    c.esi = c.eax;  // 004E45AD mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E45AF lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E45B3 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E45B4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E45B8 push ecx
    c.ecx = c.esi;  // 004E45B9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E45C0);  // 004E45BB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E45C0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E45C7 jnz 0x004E45E4
        c.edx = c.esp + 0x18u;  // 004E45C9 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E45CD push edx
        c.eax = c.esp + 0x14u;  // 004E45CE lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E45D2 push eax
        c.ecx = c.esi;  // 004E45D3 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E45D5 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E45D9 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E45E2);  // 004E45DD call 0x004608A0
        c.eax = R32(c.eax);  // 004E45E2 mov eax, [eax]
    }
    c.ecx = R32(0x8C707Cu);  // 004E45E4 mov ecx, [0x008C707C]
    W32(c.eax + 0xCu, c.ecx);  // 004E45EA mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E45ED mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E45F3 lea edx, [esp+0x18]
    c.ebx = 0x8AF9A2F2u;  // 004E45F7 mov ebx, 0x8AF9A2F2
    Push(c, c.edx);  // 004E45FC push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E45FD add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4603 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4607 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4610);  // 004E460B call 0x004641E0
    c.esi = c.eax;  // 004E4610 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E4612 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4616 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4617 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E461B push ecx
    c.ecx = c.esi;  // 004E461C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4623);  // 004E461E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E4623 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E462A jnz 0x004E4647
        c.edx = c.esp + 0x18u;  // 004E462C lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4630 push edx
        c.eax = c.esp + 0x14u;  // 004E4631 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4635 push eax
        c.ecx = c.esi;  // 004E4636 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4638 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E463C mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4645);  // 004E4640 call 0x004608A0
        c.eax = R32(c.eax);  // 004E4645 mov eax, [eax]
    }
    c.ecx = R32(0x8C7004u);  // 004E4647 mov ecx, [0x008C7004]
    W32(c.eax + 0xCu, c.ecx);  // 004E464D mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4650 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4656 lea edx, [esp+0x18]
    c.ebx = 0xE0D0EEA0u;  // 004E465A mov ebx, 0xE0D0EEA0
    Push(c, c.edx);  // 004E465F push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4660 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4666 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E466A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4673);  // 004E466E call 0x004641E0
    c.esi = c.eax;  // 004E4673 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E4675 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4679 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E467A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E467E push ecx
    c.ecx = c.esi;  // 004E467F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4686);  // 004E4681 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E4686 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E468D jnz 0x004E46AA
        c.edx = c.esp + 0x18u;  // 004E468F lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4693 push edx
        c.eax = c.esp + 0x14u;  // 004E4694 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4698 push eax
        c.ecx = c.esi;  // 004E4699 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E469B mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E469F mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E46A8);  // 004E46A3 call 0x004608A0
        c.eax = R32(c.eax);  // 004E46A8 mov eax, [eax]
    }
    c.ecx = R32(0x8C6FD4u);  // 004E46AA mov ecx, [0x008C6FD4]
    W32(c.eax + 0xCu, c.ecx);  // 004E46B0 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E46B3 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E46B9 lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C57u;  // 004E46BD mov ebx, 0x8A8B7C57
    Push(c, c.edx);  // 004E46C2 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E46C3 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E46C9 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E46CD mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E46D6);  // 004E46D1 call 0x004641E0
    c.esi = c.eax;  // 004E46D6 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E46D8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E46DC push eax
    c.ecx = c.esp + 0x1Cu;  // 004E46DD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E46E1 push ecx
    c.ecx = c.esi;  // 004E46E2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E46E9);  // 004E46E4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E46E9 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E46F0 jnz 0x004E470D
        c.edx = c.esp + 0x18u;  // 004E46F2 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E46F6 push edx
        c.eax = c.esp + 0x14u;  // 004E46F7 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E46FB push eax
        c.ecx = c.esi;  // 004E46FC mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E46FE mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4702 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E470B);  // 004E4706 call 0x004608A0
        c.eax = R32(c.eax);  // 004E470B mov eax, [eax]
    }
    c.ecx = R32(0x8C7010u);  // 004E470D mov ecx, [0x008C7010]
    W32(c.eax + 0xCu, c.ecx);  // 004E4713 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4716 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E471C lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C54u;  // 004E4720 mov ebx, 0x8A8B7C54
    Push(c, c.edx);  // 004E4725 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4726 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E472C mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4730 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4739);  // 004E4734 call 0x004641E0
    c.esi = c.eax;  // 004E4739 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E473B lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E473F push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4740 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E4744 push ecx
    c.ecx = c.esi;  // 004E4745 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E474C);  // 004E4747 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E474C mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4753 jnz 0x004E4781
        c.edx = c.esp + 0x18u;  // 004E4755 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4759 push edx
        c.eax = c.esp + 0x14u;  // 004E475A lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E475E push eax
        c.ecx = c.esi;  // 004E475F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4761 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4765 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E476E);  // 004E4769 call 0x004608A0
        c.eax = R32(c.eax);  // 004E476E mov eax, [eax]
        c.ecx = R32(0x8C701Cu);  // 004E4770 mov ecx, [0x008C701C]
        W32(c.eax + 0xCu, c.ecx);  // 004E4776 mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 004E4779 pop edi
        c.esi = Pop(c);  // 004E477A pop esi
        c.ebp = Pop(c);  // 004E477B pop ebp
        c.ebx = Pop(c);  // 004E477C pop ebx
        c.esp = c.ebp;  // 004E477D mov esp, ebp
        c.ebp = Pop(c);  // 004E477F pop ebp
        return Ret(c);  // 004E4780 ret
    }
    c.edx = R32(0x8C701Cu);  // 004E4781 mov edx, [0x008C701C]
    c.edi = Pop(c);  // 004E4787 pop edi
    W32(c.eax + 0xCu, c.edx);  // 004E4788 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 004E478B pop esi
    c.ebp = Pop(c);  // 004E478C pop ebp
    c.ebx = Pop(c);  // 004E478D pop ebx
    c.esp = c.ebp;  // 004E478E mov esp, ebp
    c.ebp = Pop(c);  // 004E4790 pop ebp
    return Ret(c);  // 004E4791 ret
}

// BroLvl_tunisia_HalftrackPassenger5Anims_4E47A0 (004E47A0): calls StringMap_Index_PROLOGUE_461120 ("oran_halftrack_passenger5"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE (the same code as BroLvl_oran_HalftrackPassenger2Anims, 0x00498F80, of ORAN)
void BroLvl_tunisia_HalftrackPassenger5Anims_4E47A0(X86Context& c) {
    Push(c, c.ebp);  // 004E47A0 push ebp
    c.ebp = c.esp;  // 004E47A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 004E47A3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 004E47A6 sub esp, 0x10
    c.ecx = R32(0x921D6Cu);  // 004E47A9 mov ecx, [0x00921D6C]
    Push(c, c.ebx);  // 004E47AF push ebx
    Push(c, c.ebp);  // 004E47B0 push ebp
    Push(c, c.esi);  // 004E47B1 push esi
    Push(c, c.edi);  // 004E47B2 push edi
    Push(c, 0x7F8E5Cu);  // 004E47B3 push 0x7F8E5C
    c.eax = c.esp + 0x14u;  // 004E47B8 lea eax, [esp+0x14]
    c.edi = 0xDF2344A9u;  // 004E47BC mov edi, 0xDF2344A9
    Push(c, c.eax);  // 004E47C1 push eax
    c.ecx = c.ecx + 0x238u;  // 004E47C2 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 004E47C8 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x004E47D1);  // 004E47CC call 0x00461120
    c.ecx = c.eax;  // 004E47D1 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004E47D8);  // 004E47D3 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 004E47D8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E47DC push ecx
    c.ecx = R32(0x921D6Cu);  // 004E47DD mov ecx, [0x00921D6C]
    c.ebx = 0x8AA69263u;  // 004E47E3 mov ebx, 0x8AA69263
    c.ecx = c.ecx + 0x19Cu;  // 004E47E8 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 004E47EE mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 004E47F2 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x004E47FB);  // 004E47F6 call 0x004641E0
    c.esi = c.eax;  // 004E47FB mov esi, eax
    c.edx = c.esp + 0x18u;  // 004E47FD lea edx, [esp+0x18]
    Push(c, c.edx);  // 004E4801 push edx
    c.eax = c.esp + 0x14u;  // 004E4802 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004E4806 push eax
    c.ecx = c.esi;  // 004E4807 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E480E);  // 004E4809 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 004E480E mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 004E4812 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 004E4815 xor ebp, ebp
    if (c.eax == c.ecx) {  // 004E4819 jnz 0x004E4836
        c.ecx = c.esp + 0x18u;  // 004E481B lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 004E481F push ecx
        c.edx = c.esp + 0x14u;  // 004E4820 lea edx, [esp+0x14]
        Push(c, c.edx);  // 004E4824 push edx
        c.ecx = c.esi;  // 004E4825 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4827 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E482B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4834);  // 004E482F call 0x004608A0
        c.eax = R32(c.eax);  // 004E4834 mov eax, [eax]
    }
    c.ecx = R32(0x8C7094u);  // 004E4836 mov ecx, [0x008C7094]
    W32(c.eax + 0xCu, c.ecx);  // 004E483C mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E483F mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4845 lea edx, [esp+0x18]
    c.ebx = 0x140AAA8Fu;  // 004E4849 mov ebx, 0x140AAA8F
    Push(c, c.edx);  // 004E484E push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E484F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4855 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4859 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4862);  // 004E485D call 0x004641E0
    c.esi = c.eax;  // 004E4862 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E4864 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4868 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4869 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E486D push ecx
    c.ecx = c.esi;  // 004E486E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4875);  // 004E4870 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E4875 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E487C jnz 0x004E4899
        c.edx = c.esp + 0x18u;  // 004E487E lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4882 push edx
        c.eax = c.esp + 0x14u;  // 004E4883 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4887 push eax
        c.ecx = c.esi;  // 004E4888 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E488A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E488E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4897);  // 004E4892 call 0x004608A0
        c.eax = R32(c.eax);  // 004E4897 mov eax, [eax]
    }
    c.ecx = R32(0x8C70ACu);  // 004E4899 mov ecx, [0x008C70AC]
    W32(c.eax + 0xCu, c.ecx);  // 004E489F mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E48A2 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E48A8 lea edx, [esp+0x18]
    c.ebx = 0x3453EC23u;  // 004E48AC mov ebx, 0x3453EC23
    Push(c, c.edx);  // 004E48B1 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E48B2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E48B8 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E48BC mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E48C5);  // 004E48C0 call 0x004641E0
    c.esi = c.eax;  // 004E48C5 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E48C7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E48CB push eax
    c.ecx = c.esp + 0x1Cu;  // 004E48CC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E48D0 push ecx
    c.ecx = c.esi;  // 004E48D1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E48D8);  // 004E48D3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E48D8 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E48DF jnz 0x004E48FC
        c.edx = c.esp + 0x18u;  // 004E48E1 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E48E5 push edx
        c.eax = c.esp + 0x14u;  // 004E48E6 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E48EA push eax
        c.ecx = c.esi;  // 004E48EB mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E48ED mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E48F1 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E48FA);  // 004E48F5 call 0x004608A0
        c.eax = R32(c.eax);  // 004E48FA mov eax, [eax]
    }
    c.ecx = R32(0x8C70A0u);  // 004E48FC mov ecx, [0x008C70A0]
    W32(c.eax + 0xCu, c.ecx);  // 004E4902 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4905 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E490B lea edx, [esp+0x18]
    c.ebx = 0x8BD5B2F2u;  // 004E490F mov ebx, 0x8BD5B2F2
    Push(c, c.edx);  // 004E4914 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4915 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E491B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E491F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4928);  // 004E4923 call 0x004641E0
    c.esi = c.eax;  // 004E4928 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E492A lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E492E push eax
    c.ecx = c.esp + 0x1Cu;  // 004E492F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E4933 push ecx
    c.ecx = c.esi;  // 004E4934 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E493B);  // 004E4936 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E493B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4942 jnz 0x004E495F
        c.edx = c.esp + 0x18u;  // 004E4944 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4948 push edx
        c.eax = c.esp + 0x14u;  // 004E4949 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E494D push eax
        c.ecx = c.esi;  // 004E494E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4950 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4954 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E495D);  // 004E4958 call 0x004608A0
        c.eax = R32(c.eax);  // 004E495D mov eax, [eax]
    }
    c.ecx = R32(0x8C70DCu);  // 004E495F mov ecx, [0x008C70DC]
    W32(c.eax + 0xCu, c.ecx);  // 004E4965 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4968 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E496E lea edx, [esp+0x18]
    c.ebx = 0x345EAC56u;  // 004E4972 mov ebx, 0x345EAC56
    Push(c, c.edx);  // 004E4977 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4978 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E497E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4982 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E498B);  // 004E4986 call 0x004641E0
    c.esi = c.eax;  // 004E498B mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E498D lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4991 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4992 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E4996 push ecx
    c.ecx = c.esi;  // 004E4997 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E499E);  // 004E4999 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E499E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E49A5 jnz 0x004E49C2
        c.edx = c.esp + 0x18u;  // 004E49A7 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E49AB push edx
        c.eax = c.esp + 0x14u;  // 004E49AC lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E49B0 push eax
        c.ecx = c.esi;  // 004E49B1 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E49B3 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E49B7 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E49C0);  // 004E49BB call 0x004608A0
        c.eax = R32(c.eax);  // 004E49C0 mov eax, [eax]
    }
    c.ecx = R32(0x8C70E8u);  // 004E49C2 mov ecx, [0x008C70E8]
    W32(c.eax + 0xCu, c.ecx);  // 004E49C8 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E49CB mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E49D1 lea edx, [esp+0x18]
    c.ebx = 0x8BA57D6Au;  // 004E49D5 mov ebx, 0x8BA57D6A
    Push(c, c.edx);  // 004E49DA push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E49DB add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E49E1 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E49E5 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E49EE);  // 004E49E9 call 0x004641E0
    c.esi = c.eax;  // 004E49EE mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E49F0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E49F4 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E49F5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E49F9 push ecx
    c.ecx = c.esi;  // 004E49FA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4A01);  // 004E49FC call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E4A01 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4A08 jnz 0x004E4A25
        c.edx = c.esp + 0x18u;  // 004E4A0A lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4A0E push edx
        c.eax = c.esp + 0x14u;  // 004E4A0F lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4A13 push eax
        c.ecx = c.esi;  // 004E4A14 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4A16 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4A1A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4A23);  // 004E4A1E call 0x004608A0
        c.eax = R32(c.eax);  // 004E4A23 mov eax, [eax]
    }
    c.ecx = R32(0x8C70F4u);  // 004E4A25 mov ecx, [0x008C70F4]
    W32(c.eax + 0xCu, c.ecx);  // 004E4A2B mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4A2E mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4A34 lea edx, [esp+0x18]
    c.ebx = 0x95F5A760u;  // 004E4A38 mov ebx, 0x95F5A760
    Push(c, c.edx);  // 004E4A3D push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4A3E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4A44 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4A48 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4A51);  // 004E4A4C call 0x004641E0
    c.esi = c.eax;  // 004E4A51 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E4A53 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4A57 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4A58 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E4A5C push ecx
    c.ecx = c.esi;  // 004E4A5D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4A64);  // 004E4A5F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E4A64 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4A6B jnz 0x004E4A88
        c.edx = c.esp + 0x18u;  // 004E4A6D lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4A71 push edx
        c.eax = c.esp + 0x14u;  // 004E4A72 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4A76 push eax
        c.ecx = c.esi;  // 004E4A77 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4A79 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4A7D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4A86);  // 004E4A81 call 0x004608A0
        c.eax = R32(c.eax);  // 004E4A86 mov eax, [eax]
    }
    c.ecx = R32(0x8C7100u);  // 004E4A88 mov ecx, [0x008C7100]
    W32(c.eax + 0xCu, c.ecx);  // 004E4A8E mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4A91 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4A97 lea edx, [esp+0x18]
    c.ebx = 0xBEB4F706u;  // 004E4A9B mov ebx, 0xBEB4F706
    Push(c, c.edx);  // 004E4AA0 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4AA1 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4AA7 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4AAB mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4AB4);  // 004E4AAF call 0x004641E0
    c.esi = c.eax;  // 004E4AB4 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E4AB6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4ABA push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4ABB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E4ABF push ecx
    c.ecx = c.esi;  // 004E4AC0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4AC7);  // 004E4AC2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E4AC7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4ACE jnz 0x004E4AEB
        c.edx = c.esp + 0x18u;  // 004E4AD0 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4AD4 push edx
        c.eax = c.esp + 0x14u;  // 004E4AD5 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4AD9 push eax
        c.ecx = c.esi;  // 004E4ADA mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4ADC mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4AE0 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4AE9);  // 004E4AE4 call 0x004608A0
        c.eax = R32(c.eax);  // 004E4AE9 mov eax, [eax]
    }
    c.ecx = R32(0x8C710Cu);  // 004E4AEB mov ecx, [0x008C710C]
    W32(c.eax + 0xCu, c.ecx);  // 004E4AF1 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4AF4 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4AFA lea edx, [esp+0x18]
    c.ebx = 0x8BA57D74u;  // 004E4AFE mov ebx, 0x8BA57D74
    Push(c, c.edx);  // 004E4B03 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4B04 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4B0A mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4B0E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4B17);  // 004E4B12 call 0x004641E0
    c.esi = c.eax;  // 004E4B17 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E4B19 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4B1D push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4B1E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E4B22 push ecx
    c.ecx = c.esi;  // 004E4B23 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4B2A);  // 004E4B25 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E4B2A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4B31 jnz 0x004E4B4E
        c.edx = c.esp + 0x18u;  // 004E4B33 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4B37 push edx
        c.eax = c.esp + 0x14u;  // 004E4B38 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4B3C push eax
        c.ecx = c.esi;  // 004E4B3D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4B3F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4B43 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4B4C);  // 004E4B47 call 0x004608A0
        c.eax = R32(c.eax);  // 004E4B4C mov eax, [eax]
    }
    c.ecx = R32(0x8C7118u);  // 004E4B4E mov ecx, [0x008C7118]
    W32(c.eax + 0xCu, c.ecx);  // 004E4B54 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4B57 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4B5D lea edx, [esp+0x18]
    c.ebx = 0x95F5DF60u;  // 004E4B61 mov ebx, 0x95F5DF60
    Push(c, c.edx);  // 004E4B66 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4B67 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4B6D mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4B71 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4B7A);  // 004E4B75 call 0x004641E0
    c.esi = c.eax;  // 004E4B7A mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E4B7C lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4B80 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4B81 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E4B85 push ecx
    c.ecx = c.esi;  // 004E4B86 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4B8D);  // 004E4B88 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E4B8D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4B94 jnz 0x004E4BB1
        c.edx = c.esp + 0x18u;  // 004E4B96 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4B9A push edx
        c.eax = c.esp + 0x14u;  // 004E4B9B lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4B9F push eax
        c.ecx = c.esi;  // 004E4BA0 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4BA2 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4BA6 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4BAF);  // 004E4BAA call 0x004608A0
        c.eax = R32(c.eax);  // 004E4BAF mov eax, [eax]
    }
    c.ecx = R32(0x8C7124u);  // 004E4BB1 mov ecx, [0x008C7124]
    W32(c.eax + 0xCu, c.ecx);  // 004E4BB7 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4BBA mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4BC0 lea edx, [esp+0x18]
    c.ebx = 0xBEBBF706u;  // 004E4BC4 mov ebx, 0xBEBBF706
    Push(c, c.edx);  // 004E4BC9 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4BCA add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4BD0 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4BD4 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4BDD);  // 004E4BD8 call 0x004641E0
    c.esi = c.eax;  // 004E4BDD mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E4BDF lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4BE3 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4BE4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E4BE8 push ecx
    c.ecx = c.esi;  // 004E4BE9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4BF0);  // 004E4BEB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E4BF0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4BF7 jnz 0x004E4C14
        c.edx = c.esp + 0x18u;  // 004E4BF9 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4BFD push edx
        c.eax = c.esp + 0x14u;  // 004E4BFE lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4C02 push eax
        c.ecx = c.esi;  // 004E4C03 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4C05 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4C09 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4C12);  // 004E4C0D call 0x004608A0
        c.eax = R32(c.eax);  // 004E4C12 mov eax, [eax]
    }
    c.ecx = R32(0x8C7130u);  // 004E4C14 mov ecx, [0x008C7130]
    W32(c.eax + 0xCu, c.ecx);  // 004E4C1A mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4C1D mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4C23 lea edx, [esp+0x18]
    c.ebx = 0x8AF9A2F2u;  // 004E4C27 mov ebx, 0x8AF9A2F2
    Push(c, c.edx);  // 004E4C2C push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4C2D add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4C33 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4C37 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4C40);  // 004E4C3B call 0x004641E0
    c.esi = c.eax;  // 004E4C40 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E4C42 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4C46 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4C47 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E4C4B push ecx
    c.ecx = c.esi;  // 004E4C4C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4C53);  // 004E4C4E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E4C53 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4C5A jnz 0x004E4C77
        c.edx = c.esp + 0x18u;  // 004E4C5C lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4C60 push edx
        c.eax = c.esp + 0x14u;  // 004E4C61 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4C65 push eax
        c.ecx = c.esi;  // 004E4C66 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4C68 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4C6C mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4C75);  // 004E4C70 call 0x004608A0
        c.eax = R32(c.eax);  // 004E4C75 mov eax, [eax]
    }
    c.ecx = R32(0x8C70B8u);  // 004E4C77 mov ecx, [0x008C70B8]
    W32(c.eax + 0xCu, c.ecx);  // 004E4C7D mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4C80 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4C86 lea edx, [esp+0x18]
    c.ebx = 0xE0D0EEA0u;  // 004E4C8A mov ebx, 0xE0D0EEA0
    Push(c, c.edx);  // 004E4C8F push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4C90 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4C96 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4C9A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4CA3);  // 004E4C9E call 0x004641E0
    c.esi = c.eax;  // 004E4CA3 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E4CA5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4CA9 push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4CAA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E4CAE push ecx
    c.ecx = c.esi;  // 004E4CAF mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4CB6);  // 004E4CB1 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E4CB6 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4CBD jnz 0x004E4CDA
        c.edx = c.esp + 0x18u;  // 004E4CBF lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4CC3 push edx
        c.eax = c.esp + 0x14u;  // 004E4CC4 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4CC8 push eax
        c.ecx = c.esi;  // 004E4CC9 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4CCB mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4CCF mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4CD8);  // 004E4CD3 call 0x004608A0
        c.eax = R32(c.eax);  // 004E4CD8 mov eax, [eax]
    }
    c.ecx = R32(0x8C7088u);  // 004E4CDA mov ecx, [0x008C7088]
    W32(c.eax + 0xCu, c.ecx);  // 004E4CE0 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4CE3 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4CE9 lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C57u;  // 004E4CED mov ebx, 0x8A8B7C57
    Push(c, c.edx);  // 004E4CF2 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4CF3 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4CF9 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4CFD mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4D06);  // 004E4D01 call 0x004641E0
    c.esi = c.eax;  // 004E4D06 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E4D08 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4D0C push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4D0D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E4D11 push ecx
    c.ecx = c.esi;  // 004E4D12 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4D19);  // 004E4D14 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E4D19 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4D20 jnz 0x004E4D3D
        c.edx = c.esp + 0x18u;  // 004E4D22 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4D26 push edx
        c.eax = c.esp + 0x14u;  // 004E4D27 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4D2B push eax
        c.ecx = c.esi;  // 004E4D2C mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4D2E mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4D32 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4D3B);  // 004E4D36 call 0x004608A0
        c.eax = R32(c.eax);  // 004E4D3B mov eax, [eax]
    }
    c.ecx = R32(0x8C70C4u);  // 004E4D3D mov ecx, [0x008C70C4]
    W32(c.eax + 0xCu, c.ecx);  // 004E4D43 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4D46 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x18u;  // 004E4D4C lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C54u;  // 004E4D50 mov ebx, 0x8A8B7C54
    Push(c, c.edx);  // 004E4D55 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4D56 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E4D5C mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E4D60 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E4D69);  // 004E4D64 call 0x004641E0
    c.esi = c.eax;  // 004E4D69 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004E4D6B lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4D6F push eax
    c.ecx = c.esp + 0x1Cu;  // 004E4D70 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004E4D74 push ecx
    c.ecx = c.esi;  // 004E4D75 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4D7C);  // 004E4D77 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E4D7C mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4D83 jnz 0x004E4DB1
        c.edx = c.esp + 0x18u;  // 004E4D85 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004E4D89 push edx
        c.eax = c.esp + 0x14u;  // 004E4D8A lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E4D8E push eax
        c.ecx = c.esi;  // 004E4D8F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E4D91 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E4D95 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E4D9E);  // 004E4D99 call 0x004608A0
        c.eax = R32(c.eax);  // 004E4D9E mov eax, [eax]
        c.ecx = R32(0x8C70D0u);  // 004E4DA0 mov ecx, [0x008C70D0]
        W32(c.eax + 0xCu, c.ecx);  // 004E4DA6 mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 004E4DA9 pop edi
        c.esi = Pop(c);  // 004E4DAA pop esi
        c.ebp = Pop(c);  // 004E4DAB pop ebp
        c.ebx = Pop(c);  // 004E4DAC pop ebx
        c.esp = c.ebp;  // 004E4DAD mov esp, ebp
        c.ebp = Pop(c);  // 004E4DAF pop ebp
        return Ret(c);  // 004E4DB0 ret
    }
    c.edx = R32(0x8C70D0u);  // 004E4DB1 mov edx, [0x008C70D0]
    c.edi = Pop(c);  // 004E4DB7 pop edi
    W32(c.eax + 0xCu, c.edx);  // 004E4DB8 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 004E4DBB pop esi
    c.ebp = Pop(c);  // 004E4DBC pop ebp
    c.ebx = Pop(c);  // 004E4DBD pop ebx
    c.esp = c.ebp;  // 004E4DBE mov esp, ebp
    c.ebp = Pop(c);  // 004E4DC0 pop ebp
    return Ret(c);  // 004E4DC1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004C1480) { decomp::BroLvl_tunisia_TankjackGuys(ctx); }
DECOMP_FUNC(004C6AA0) { decomp::BroLvl_tunisia_GetOrigin_Distance(ctx); }
DECOMP_FUNC(004D61F0) { decomp::BroLvl_tunisia_ReinforcementStuarts(ctx); }
DECOMP_FUNC(004E2AA0) { decomp::BroLvl_tunisia_HalftrackDriverAnims(ctx); }
DECOMP_FUNC(004E2EE0) { decomp::BroLvl_tunisia_HalftrackPassenger1Anims_4E2EE0(ctx); }
DECOMP_FUNC(004E3510) { decomp::BroLvl_tunisia_HalftrackPassenger2Anims_4E3510(ctx); }
DECOMP_FUNC(004E3B40) { decomp::BroLvl_tunisia_HalftrackPassenger3Anims_4E3B40(ctx); }
DECOMP_FUNC(004E4170) { decomp::BroLvl_tunisia_HalftrackPassenger4Anims_4E4170(ctx); }
DECOMP_FUNC(004E47A0) { decomp::BroLvl_tunisia_HalftrackPassenger5Anims_4E47A0(ctx); }
