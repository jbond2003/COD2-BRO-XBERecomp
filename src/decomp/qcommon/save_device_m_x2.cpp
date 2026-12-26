// qcommon/save_device: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// Save_GetNextMemoryUnit (000D0F10)
void Save_GetNextMemoryUnit(X86Context& c) {
    c.esp = c.esp - 0x24u;  // 000D0F10 sub esp, 0x24
    c.eax = c.esp;  // 000D0F13 lea eax, [esp]
    Push(c, c.eax);  // 000D0F16 push eax
    CallAt(c, 0x000D1440, 0x000D0F1C);  // 000D0F17 call 0x000D1440
    c.esp = c.esp + 0x4u;  // 000D0F1C add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_000D0F4A;  // 000D0F21 jle 0x000D0F4A
    c.edx = R32(0x8C02D0u);  // 000D0F23 mov edx, [0x008C02D0]
    if (c.edx == R32(c.esp + c.eax * 4 - 0x4u)) {  // 000D0F2D jnz 0x000D0F36
        c.eax = R32(c.esp);  // 000D0F2F mov eax, [esp]
        c.esp = c.esp + 0x24u;  // 000D0F32 add esp, 0x24
        return Ret(c);  // 000D0F35 ret
    }
    c.ecx = 0u;  // 000D0F36 xor ecx, ecx
    if (int32_t(c.eax) <= 0) goto loc_000D0F4A;  // 000D0F3A jle 0x000D0F4A
    // 000D0F3C lea esp, [esp] (filler)
loc_000D0F40:
    if (int32_t(c.edx) < int32_t(R32(c.esp + c.ecx * 4))) goto loc_000D0F51;  // 000D0F43 jl 0x000D0F51
    c.ecx = c.ecx + 1u;  // 000D0F45 inc ecx
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_000D0F40;  // 000D0F48 jl 0x000D0F40
loc_000D0F4A:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000D0F4A or eax, 0xFFFFFFFF
    c.esp = c.esp + 0x24u;  // 000D0F4D add esp, 0x24
    return Ret(c);  // 000D0F50 ret
loc_000D0F51:
    c.eax = R32(c.esp + c.ecx * 4);  // 000D0F51 mov eax, [esp+ecx*4]
    c.esp = c.esp + 0x24u;  // 000D0F54 add esp, 0x24
    return Ret(c);  // 000D0F57 ret
}

// Save_EnumMemoryUnits (000D1440)
void Save_EnumMemoryUnits(X86Context& c) {
    Push(c, c.esi);  // 000D1440 push esi
    c.esi = R32(c.esp + 0x8u);  // 000D1441 mov esi, [esp+0x08]
    Push(c, c.edi);  // 000D1445 push edi
    Push(c, 0x7AA028u);  // 000D1446 push 0x7AA028
    c.edi = 0u;  // 000D144B xor edi, edi
    CallAt(c, 0x007AC250, 0x000D1452);  // 000D144D call 0x007AC250
    if (c.eax == 0) goto loc_000D14EA;  // 000D1454 jz 0x000D14EA
    if ((R32(0x8C02E0u) & c.eax) != 0) {  // 000D1460 jz 0x000D146C
        W32(c.esi, c.edi);  // 000D1462 mov [esi], edi
        c.esi = c.esi + 0x4u;  // 000D1464 add esi, 0x04
        c.edi = 0x1u;  // 000D1467 mov edi, 0x01
    }
    if ((R32(0x8C02E4u) & c.eax) != 0) {  // 000D1472 jz 0x000D147E
        W32(c.esi, 0x1u);  // 000D1474 mov dword ptr [esi], 0x01
        c.esi = c.esi + 0x4u;  // 000D147A add esi, 0x04
        c.edi = c.edi + 1u;  // 000D147D inc edi
    }
    if ((R32(0x8C02E8u) & c.eax) != 0) {  // 000D1484 jz 0x000D1490
        W32(c.esi, 0x2u);  // 000D1486 mov dword ptr [esi], 0x02
        c.esi = c.esi + 0x4u;  // 000D148C add esi, 0x04
        c.edi = c.edi + 1u;  // 000D148F inc edi
    }
    if ((R32(0x8C02ECu) & c.eax) != 0) {  // 000D1496 jz 0x000D14A2
        W32(c.esi, 0x3u);  // 000D1498 mov dword ptr [esi], 0x03
        c.esi = c.esi + 0x4u;  // 000D149E add esi, 0x04
        c.edi = c.edi + 1u;  // 000D14A1 inc edi
    }
    if ((R32(0x8C02F0u) & c.eax) != 0) {  // 000D14A8 jz 0x000D14B4
        W32(c.esi, 0x4u);  // 000D14AA mov dword ptr [esi], 0x04
        c.esi = c.esi + 0x4u;  // 000D14B0 add esi, 0x04
        c.edi = c.edi + 1u;  // 000D14B3 inc edi
    }
    if ((R32(0x8C02F4u) & c.eax) != 0) {  // 000D14BA jz 0x000D14C6
        W32(c.esi, 0x5u);  // 000D14BC mov dword ptr [esi], 0x05
        c.esi = c.esi + 0x4u;  // 000D14C2 add esi, 0x04
        c.edi = c.edi + 1u;  // 000D14C5 inc edi
    }
    if ((R32(0x8C02F8u) & c.eax) != 0) {  // 000D14CC jz 0x000D14D8
        W32(c.esi, 0x6u);  // 000D14CE mov dword ptr [esi], 0x06
        c.esi = c.esi + 0x4u;  // 000D14D4 add esi, 0x04
        c.edi = c.edi + 1u;  // 000D14D7 inc edi
    }
    if ((R32(0x8C02FCu) & c.eax) == 0) goto loc_000D14EA;  // 000D14DE jz 0x000D14EA
    W32(c.esi, 0x7u);  // 000D14E0 mov dword ptr [esi], 0x07
    c.esi = c.esi + 0x4u;  // 000D14E6 add esi, 0x04
    c.edi = c.edi + 1u;  // 000D14E9 inc edi
loc_000D14EA:
    c.eax = c.edi + 0x1u;  // 000D14EA lea eax, [edi+0x01]
    c.edi = Pop(c);  // 000D14ED pop edi
    W32(c.esi, 0x8u);  // 000D14EE mov dword ptr [esi], 0x08
    c.esi = Pop(c);  // 000D14F4 pop esi
    return Ret(c);  // 000D14F5 ret
}

// Save_GetProgressFraction (000D1570)
void Save_GetProgressFraction(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 000D1570 sub esp, 0x0C
    CallAt(c, 0x000D0E40, 0x000D1578);  // 000D1573 call 0x000D0E40
    if (c.eax == 0) goto loc_000D1604;  // 000D157A jz 0x000D1604
    if (R32(0x8C02D0u) == 0xFFFFFFFFu) goto loc_000D1604;  // 000D1587 jz 0x000D1604
    c.eax = R32(0x920D44u);  // 000D1589 mov eax, [0x00920D44]
    { uint32_t ea = (uint32_t)(0x920D44u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000D158E fild [0x00920D44]
    if (int32_t(c.eax) < 0) {  // 000D1596 jnl 0x000D159E
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000D1598 fadd [0x0083EB2C]
    }
    c.ecx = R32(0x920D40u);  // 000D159E mov ecx, [0x00920D40]
    c.ecx = c.ecx - 1u;  // 000D15A4 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x4u, c.ecx);  // 000D15A7 mov [esp+0x04], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000D15AB fild [esp+0x04]
    if (int32_t(ua) < 0) {  // 000D15AF jnl 0x000D15B7
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000D15B1 fadd [0x0083EB2C]
    }
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s)); }  // 000D15B7 fdiv st0, st1
    c.edx = R32(0x920D98u);  // 000D15B9 mov edx, [0x00920D98]
    ua = c.edx;
    FstpF(c, c.esp + 0x4u);  // 000D15C1 fstp [esp+0x04]
    x87_push(c, double(F(0x83EB20u)));  // 000D15C5 fld [0x0083EB20]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s)); }  // 000D15CB fdiv st0, st1
    { uint32_t ea = (uint32_t)(0x920D98u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000D15CD fild [0x00920D98]
    if (int32_t(ua) < 0) {  // 000D15D3 jnl 0x000D15DB
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000D15D5 fadd [0x0083EB2C]
    }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Mul(d, s)); x87_pop(c); }  // 000D15DB fmulp st1, st0
    FstpF(c, c.esp);  // 000D15DD fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000D15E0 fstp st0
    CallAt(c, 0x000D0D00, 0x000D15E7);  // 000D15E2 call 0x000D0D00
    ua = c.eax;
    W32(c.esp + 0x8u, c.eax);  // 000D15E9 mov [esp+0x08], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000D15ED fild [esp+0x08]
    if (int32_t(ua) < 0) {  // 000D15F1 jnl 0x000D15F9
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000D15F3 fadd [0x0083EB2C]
    }
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000D15F9 fdivr [esp]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000D15FC fadd [esp+0x04]
    c.esp = c.esp + 0xCu;  // 000D1600 add esp, 0x0C
    return Ret(c);  // 000D1603 ret
loc_000D1604:
    x87_push(c, double(F(0x83EAFCu)));  // 000D1604 fld [0x0083EAFC]
    c.esp = c.esp + 0xCu;  // 000D160A add esp, 0x0C
    return Ret(c);  // 000D160D ret
}

// Save_MountDevice (000D16A0)
void Save_MountDevice(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 000D16A0 sub esp, 0x08
    W8(0x8C02D4u, uint8_t(0x3Fu));  // 000D16A3 mov byte ptr [0x008C02D4], 0x3F
    CallAt(c, 0x000D0CA0, 0x000D16AF);  // 000D16AA call 0x000D0CA0
    if (c.eax == 0x8u) {  // 000D16B2 jnz 0x000D16C1
        W8(0x8C02D4u, uint8_t(0x55u));  // 000D16B4 mov byte ptr [0x008C02D4], 0x55
        c.eax = 0u;  // 000D16BB xor eax, eax
        c.esp = c.esp + 0x8u;  // 000D16BD add esp, 0x08
        return Ret(c);  // 000D16C0 ret
    }
    c.eax = c.esp;  // 000D16C1 lea eax, [esp]
    Push(c, c.eax);  // 000D16C4 push eax
    c.ecx = c.esp + 0x8u;  // 000D16C5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 000D16C9 push ecx
    CallAt(c, 0x000D0CA0, 0x000D16CF);  // 000D16CA call 0x000D0CA0
    Push(c, c.eax);  // 000D16CF push eax
    CallAt(c, 0x000D1630, 0x000D16D5);  // 000D16D0 call 0x000D1630
    c.esp = c.esp + 0xCu;  // 000D16D5 add esp, 0x0C
    if (c.eax != 0) goto loc_000D1726;  // 000D16DA jnz 0x000D1726
    CallAt(c, 0x000D0CA0, 0x000D16E1);  // 000D16DC call 0x000D0CA0
    if (int32_t(c.eax) < 0) goto loc_000D1721;  // 000D16E3 jl 0x000D1721
    Push(c, c.esi);  // 000D16E5 push esi
    Push(c, 0x7AA028u);  // 000D16E6 push 0x7AA028
    CallAt(c, 0x007AC250, 0x000D16F0);  // 000D16EB call 0x007AC250
    c.esi = c.eax;  // 000D16F0 mov esi, eax
    CallAt(c, 0x000D0CA0, 0x000D16F7);  // 000D16F2 call 0x000D0CA0
    ua = R32(c.eax * 4 + 0x8C02E0u); ub = c.esi;
    c.esi = Pop(c);  // 000D16FE pop esi
    if ((ua & ub) == 0) goto loc_000D1721;  // 000D16FF jz 0x000D1721
    c.edx = R32(c.esp);  // 000D1701 mov edx, [esp]
    c.eax = R32(c.esp + 0x4u);  // 000D1704 mov eax, [esp+0x04]
    Push(c, 0x8C02D4u);  // 000D1708 push 0x8C02D4
    Push(c, c.edx);  // 000D170D push edx
    Push(c, c.eax);  // 000D170E push eax
    CallAt(c, 0x007AC7B1, 0x000D1714);  // 000D170F call 0x007AC7B1
    Push(c, c.eax);  // 000D1714 push eax
    CallAt(c, 0x000D1360, 0x000D171A);  // 000D1715 call 0x000D1360
    c.esp = c.esp + 0x4u;  // 000D171A add esp, 0x04
    c.esp = c.esp + 0x8u;  // 000D171D add esp, 0x08
    return Ret(c);  // 000D1720 ret
loc_000D1721:
    c.eax = 0xFFFFFFF6u;  // 000D1721 mov eax, 0xFFFFFFF6
loc_000D1726:
    c.esp = c.esp + 0x8u;  // 000D1726 add esp, 0x08
    return Ret(c);  // 000D1729 ret
}

// Save_UnmountDevice (000D1730)
void Save_UnmountDevice(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 000D1730 sub esp, 0x08
    W8(0x8C02D4u, uint8_t(0x3Fu));  // 000D1733 mov byte ptr [0x008C02D4], 0x3F
    CallAt(c, 0x000D0CA0, 0x000D173F);  // 000D173A call 0x000D0CA0
    if (c.eax == 0x8u) goto loc_000D17A6;  // 000D1742 jz 0x000D17A6
    c.eax = c.esp;  // 000D1744 lea eax, [esp]
    Push(c, c.eax);  // 000D1747 push eax
    c.ecx = c.esp + 0x8u;  // 000D1748 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 000D174C push ecx
    CallAt(c, 0x000D0CA0, 0x000D1752);  // 000D174D call 0x000D0CA0
    Push(c, c.eax);  // 000D1752 push eax
    CallAt(c, 0x000D1630, 0x000D1758);  // 000D1753 call 0x000D1630
    c.esp = c.esp + 0xCu;  // 000D1758 add esp, 0x0C
    if (c.eax != 0) goto loc_000D17A8;  // 000D175D jnz 0x000D17A8
    c.edx = R32(c.esp);  // 000D175F mov edx, [esp]
    c.eax = R32(c.esp + 0x4u);  // 000D1762 mov eax, [esp+0x04]
    Push(c, c.edx);  // 000D1766 push edx
    Push(c, c.eax);  // 000D1767 push eax
    CallAt(c, 0x007AC8E3, 0x000D176D);  // 000D1768 call 0x007AC8E3
    if (int32_t(c.eax) <= int32_t(0x70u)) {  // 000D1770 jnle 0x000D178F
        if (c.eax != 0x70u) {  // 000D1772 jz 0x000D1786
            if (c.eax == 0) goto loc_000D17A6;  // 000D1776 jz 0x000D17A6
            if (c.eax != 0x55u) goto loc_000D1796;  // 000D177B jnz 0x000D1796
            c.eax = 0xFFFFFFEFu;  // 000D177D mov eax, 0xFFFFFFEF
            c.esp = c.esp + 0x8u;  // 000D1782 add esp, 0x08
            return Ret(c);  // 000D1785 ret
        }
        c.eax = 0xFFFFFFFDu;  // 000D1786 mov eax, 0xFFFFFFFD
        c.esp = c.esp + 0x8u;  // 000D178B add esp, 0x08
        return Ret(c);  // 000D178E ret
    }
    if (c.eax == 0x48Fu) goto loc_000D179D;  // 000D1794 jz 0x000D179D
loc_000D1796:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000D1796 or eax, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 000D1799 add esp, 0x08
    return Ret(c);  // 000D179C ret
loc_000D179D:
    c.eax = 0xFFFFFFF6u;  // 000D179D mov eax, 0xFFFFFFF6
    c.esp = c.esp + 0x8u;  // 000D17A2 add esp, 0x08
    return Ret(c);  // 000D17A5 ret
loc_000D17A6:
    c.eax = 0u;  // 000D17A6 xor eax, eax
loc_000D17A8:
    c.esp = c.esp + 0x8u;  // 000D17A8 add esp, 0x08
    return Ret(c);  // 000D17AB ret
}

// Save_OpenFile (000D18E0)
void Save_OpenFile(X86Context& c) {
    c.esp = c.esp - 0x104u;  // 000D18E0 sub esp, 0x104
    c.eax = 0u;  // 000D18E6 xor eax, eax
    goto loc_000D18F0;  // 000D18E8 jmp 0x000D18F0
loc_000D18F0:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x920DA8u)));  // 000D18F0 mov cl, byte ptr [eax+0x920DA8]
    W8(c.esp + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 000D18F6 mov byte ptr [esp+eax*1], cl
    c.eax = c.eax + 1u;  // 000D18F9 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_000D18F0;  // 000D18FC jnz 0x000D18F0
    Push(c, c.esi);  // 000D18FE push esi
    Push(c, c.edi);  // 000D18FF push edi
    c.edi = c.esp + 0x8u;  // 000D1900 lea edi, [esp+0x08]
    c.edi = c.edi - 1u;  // 000D1904 dec edi
loc_000D1905:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 000D1905 mov al, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 000D1908 inc edi
    if ((c.eax & 0xFF) != 0) goto loc_000D1905;  // 000D190B jnz 0x000D1905
    SetLow16(c.eax, uint32_t(R16(0x832F60u)));  // 000D190D mov ax, word ptr [0x00832F60]
    W16(c.edi, uint16_t((c.eax & 0xFFFF)));  // 000D1913 mov word ptr [edi], ax
    c.eax = R32(c.esp + 0x110u);  // 000D1916 mov eax, [esp+0x110]
    c.edx = c.eax;  // 000D191D mov edx, eax
loc_000D1920:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 000D1920 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 000D1922 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_000D1920;  // 000D1925 jnz 0x000D1920
    c.edi = c.esp + 0x8u;  // 000D1927 lea edi, [esp+0x08]
    c.eax = c.eax - c.edx;  // 000D192B sub eax, edx
    c.edi = c.edi - 1u;  // 000D192D dec edi
    // 000D192E mov edi, edi (filler)
loc_000D1930:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 000D1930 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 000D1933 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_000D1930;  // 000D1936 jnz 0x000D1930
    c.ecx = c.eax;  // 000D1938 mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 000D193A shr ecx, 0x02
    c.esi = c.edx;  // 000D193D mov esi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 000D193F rep movsd
    Push(c, 0x0u);  // 000D1941 push 0x00
    Push(c, 0x60000080u);  // 000D1943 push 0x60000080
    Push(c, 0x4u);  // 000D1948 push 0x04
    c.ecx = c.eax;  // 000D194A mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 000D194C and ecx, 0x03
    Push(c, 0x0u);  // 000D194F push 0x00
    x86_rep_movs(c, kernel::g_base, 1);  // 000D1951 rep movsb
    c.ecx = R32(c.esp + 0x124u);  // 000D1953 mov ecx, [esp+0x124]
    Push(c, 0x0u);  // 000D195A push 0x00
    Push(c, c.ecx);  // 000D195C push ecx
    c.edx = c.esp + 0x20u;  // 000D195D lea edx, [esp+0x20]
    Push(c, c.edx);  // 000D1961 push edx
    CallAt(c, 0x001E7D56, 0x000D1967);  // 000D1962 call 0x001E7D56
    c.ecx = 0u;  // 000D1967 xor ecx, ecx
    SetLow8(c.ecx, (c.eax != 0xFFFFFFFFu) ? 1u : 0u);  // 000D196C setnz cl
    c.edi = Pop(c);  // 000D196F pop edi
    W32(0x920EACu, c.eax);  // 000D1970 mov [0x00920EAC], eax
    c.esi = Pop(c);  // 000D1975 pop esi
    c.ecx = c.ecx - 1u;  // 000D1976 dec ecx
    c.eax = c.ecx;  // 000D1977 mov eax, ecx
    c.esp = c.esp + 0x104u;  // 000D1979 add esp, 0x104
    return Ret(c);  // 000D197F ret
}

// Func_000D19E0 (000D19E0)
void Func_000D19E0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000D19E0 push ebp
    c.ebp = c.esp;  // 000D19E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 000D19E3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x364u;  // 000D19E6 sub esp, 0x364
    c.eax = R32(0x920AF4u);  // 000D19EC mov eax, [0x00920AF4]
    ua = c.eax;
    Push(c, c.ebx);  // 000D19F3 push ebx
    Push(c, c.esi);  // 000D19F4 push esi
    Push(c, c.edi);  // 000D19F5 push edi
    if (ua != 0) {  // 000D19F6 jz 0x000D1A0E
        Push(c, 0xFFFFFFEFu);  // 000D19F8 push 0xFFFFFFEF
        CallAt(c, 0x000D0C50, 0x000D19FF);  // 000D19FA call 0x000D0C50
        c.esp = c.esp + 0x4u;  // 000D19FF add esp, 0x04
        CallAt(c, 0x000D0C40, 0x000D1A07);  // 000D1A02 call 0x000D0C40
        c.edi = Pop(c);  // 000D1A07 pop edi
        c.esi = Pop(c);  // 000D1A08 pop esi
        c.ebx = Pop(c);  // 000D1A09 pop ebx
        c.esp = c.ebp;  // 000D1A0A mov esp, ebp
        c.ebp = Pop(c);  // 000D1A0C pop ebp
        return Ret(c);  // 000D1A0D ret
    }
    c.ebx = 0u;  // 000D1A0E xor ebx, ebx
    CallAt(c, 0x000D16A0, 0x000D1A15);  // 000D1A10 call 0x000D16A0
    Push(c, c.eax);  // 000D1A15 push eax
    CallAt(c, 0x000D0C50, 0x000D1A1B);  // 000D1A16 call 0x000D0C50
    c.esp = c.esp + 0x4u;  // 000D1A1B add esp, 0x04
    CallAt(c, 0x000D0C40, 0x000D1A23);  // 000D1A1E call 0x000D0C40
    if (c.eax != 0) goto loc_000D1B11;  // 000D1A25 jnz 0x000D1B11
    SetLow8(c.eax, uint32_t(R8(0x8C02D4u)));  // 000D1A2B mov al, byte ptr [0x008C02D4]
    c.ecx = c.esp + 0x28u;  // 000D1A30 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 000D1A34 push ecx
    Push(c, 0x8C02D8u);  // 000D1A35 push 0x8C02D8
    W8(0x8C02D8u, uint8_t((c.eax & 0xFF)));  // 000D1A3A mov byte ptr [0x008C02D8], al
    CallAt(c, 0x001E92EF, 0x000D1A44);  // 000D1A3F call 0x001E92EF
    c.edi = c.eax;  // 000D1A44 mov edi, eax
    if (c.edi == 0xFFFFFFFFu) {  // 000D1A49 jnz 0x000D1A59
        CallAt(c, 0x000D1730, 0x000D1A50);  // 000D1A4B call 0x000D1730
        c.eax = 0u;  // 000D1A50 xor eax, eax
        c.edi = Pop(c);  // 000D1A52 pop edi
        c.esi = Pop(c);  // 000D1A53 pop esi
        c.ebx = Pop(c);  // 000D1A54 pop ebx
        c.esp = c.ebp;  // 000D1A55 mov esp, ebp
        c.ebp = Pop(c);  // 000D1A57 pop ebp
        return Ret(c);  // 000D1A58 ret
    }
    c.esi = R32(c.ebp + 0x8u);  // 000D1A59 mov esi, [ebp+0x08]
    c.esi = c.esi + 0x44u;  // 000D1A5C add esi, 0x44
loc_000D1A60:
    Push(c, 0x0u);  // 000D1A60 push 0x00
    Push(c, 0x0u);  // 000D1A62 push 0x00
    Push(c, 0x40u);  // 000D1A64 push 0x40
    c.edx = c.esi - 0x44u;  // 000D1A66 lea edx, [esi-0x44]
    Push(c, c.edx);  // 000D1A69 push edx
    c.eax = c.esp + 0x27Cu;  // 000D1A6A lea eax, [esp+0x27C]
    Push(c, c.eax);  // 000D1A71 push eax
    CallAt(c, 0x001F1343, 0x000D1A77);  // 000D1A72 call 0x001F1343
    c.esp = c.esp + 0x4u;  // 000D1A77 add esp, 0x04
    c.eax = c.eax + 1u;  // 000D1A7A inc eax
    Push(c, c.eax);  // 000D1A7B push eax
    c.ecx = c.esp + 0x280u;  // 000D1A7C lea ecx, [esp+0x280]
    Push(c, c.ecx);  // 000D1A83 push ecx
    Push(c, 0x0u);  // 000D1A84 push 0x00
    Push(c, 0x0u);  // 000D1A86 push 0x00
    CallAt(c, 0x001E975F, 0x000D1A8D);  // 000D1A88 call 0x001E975F
    c.edx = c.esp + 0x168u;  // 000D1A8D lea edx, [esp+0x168]
    Push(c, c.edx);  // 000D1A94 push edx
    CallAt(c, 0x001EA047, 0x000D1A9A);  // 000D1A95 call 0x001EA047
    W32(c.esi - 0x4u, c.eax);  // 000D1A9A mov [esi-0x04], eax
    c.eax = c.esp + 0x20u;  // 000D1A9D lea eax, [esp+0x20]
    Push(c, c.eax);  // 000D1AA1 push eax
    c.ecx = c.esp + 0x40u;  // 000D1AA2 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 000D1AA6 push ecx
    CallAt(c, 0x001E75B4, 0x000D1AAC);  // 000D1AA7 call 0x001E75B4
    c.edx = c.esp + 0x10u;  // 000D1AAC lea edx, [esp+0x10]
    Push(c, c.edx);  // 000D1AB0 push edx
    c.eax = c.esp + 0x24u;  // 000D1AB1 lea eax, [esp+0x24]
    Push(c, c.eax);  // 000D1AB5 push eax
    CallAt(c, 0x001E7062, 0x000D1ABB);  // 000D1AB6 call 0x001E7062
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1Cu)));  // 000D1ABB mov cl, byte ptr [esp+0x1C]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x1Au)));  // 000D1ABF mov dl, byte ptr [esp+0x1A]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 000D1AC3 mov al, byte ptr [esp+0x18]
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 000D1AC7 mov byte ptr [esi], cl
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x16u)));  // 000D1AC9 mov cl, byte ptr [esp+0x16]
    W8(c.esi + 0x3u, uint8_t((c.ecx & 0xFF)));  // 000D1ACD mov byte ptr [esi+0x03], cl
    W8(c.esi + 0x1u, uint8_t((c.edx & 0xFF)));  // 000D1AD0 mov byte ptr [esi+0x01], dl
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x12u)));  // 000D1AD3 mov dl, byte ptr [esp+0x12]
    W8(c.esi + 0x2u, uint8_t((c.eax & 0xFF)));  // 000D1AD7 mov byte ptr [esi+0x02], al
    SetLow16(c.eax, uint32_t(R16(c.esp + 0x10u)));  // 000D1ADA mov ax, word ptr [esp+0x10]
    c.ecx = c.esp + 0x28u;  // 000D1ADF lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 000D1AE3 push ecx
    W8(c.esi + 0x4u, uint8_t((c.edx & 0xFF)));  // 000D1AE4 mov byte ptr [esi+0x04], dl
    W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 000D1AE7 mov word ptr [esi+0x06], ax
    Push(c, c.edi);  // 000D1AEB push edi
    c.ebx = c.ebx + 1u;  // 000D1AEC inc ebx
    c.esi = c.esi + 0x4Cu;  // 000D1AED add esi, 0x4C
    CallAt(c, 0x001E93F9, 0x000D1AF5);  // 000D1AF0 call 0x001E93F9
    if (c.eax != 0) goto loc_000D1A60;  // 000D1AF7 jnz 0x000D1A60
    Push(c, c.edi);  // 000D1AFD push edi
    CallAt(c, 0x001E9440, 0x000D1B03);  // 000D1AFE call 0x001E9440
    if (c.eax != 0) goto loc_000D1B20;  // 000D1B05 jnz 0x000D1B20
    Push(c, 0xFFFFFFFFu);  // 000D1B07 push 0xFFFFFFFF
    CallAt(c, 0x000D0C50, 0x000D1B0E);  // 000D1B09 call 0x000D0C50
    c.esp = c.esp + 0x4u;  // 000D1B0E add esp, 0x04
loc_000D1B11:
    CallAt(c, 0x000D1730, 0x000D1B16);  // 000D1B11 call 0x000D1730
loc_000D1B16:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000D1B16 or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 000D1B19 pop edi
    c.esi = Pop(c);  // 000D1B1A pop esi
    c.ebx = Pop(c);  // 000D1B1B pop ebx
    c.esp = c.ebp;  // 000D1B1C mov esp, ebp
    c.ebp = Pop(c);  // 000D1B1E pop ebp
    return Ret(c);  // 000D1B1F ret
loc_000D1B20:
    CallAt(c, 0x000D1730, 0x000D1B25);  // 000D1B20 call 0x000D1730
    Push(c, c.eax);  // 000D1B25 push eax
    CallAt(c, 0x000D0C50, 0x000D1B2B);  // 000D1B26 call 0x000D0C50
    c.esp = c.esp + 0x4u;  // 000D1B2B add esp, 0x04
    CallAt(c, 0x000D0C40, 0x000D1B33);  // 000D1B2E call 0x000D0C40
    if (c.eax != 0) goto loc_000D1B16;  // 000D1B35 jnz 0x000D1B16
    c.edi = Pop(c);  // 000D1B37 pop edi
    c.esi = Pop(c);  // 000D1B38 pop esi
    c.eax = c.ebx;  // 000D1B39 mov eax, ebx
    c.ebx = Pop(c);  // 000D1B3B pop ebx
    c.esp = c.ebp;  // 000D1B3C mov esp, ebp
    c.ebp = Pop(c);  // 000D1B3E pop ebp
    return Ret(c);  // 000D1B3F ret
}

// Save_ClustersForSize (000D1E10)
void Save_ClustersForSize(X86Context& c) {
    CallAt(c, 0x000D16A0, 0x000D1E15);  // 000D1E10 call 0x000D16A0
    Push(c, c.eax);  // 000D1E15 push eax
    CallAt(c, 0x000D0C50, 0x000D1E1B);  // 000D1E16 call 0x000D0C50
    c.esp = c.esp + 0x4u;  // 000D1E1B add esp, 0x04
    CallAt(c, 0x000D0C40, 0x000D1E23);  // 000D1E1E call 0x000D0C40
    if (c.eax != 0) {  // 000D1E25 jz 0x000D1E2F
        CallAt(c, 0x000D1730, 0x000D1E2C);  // 000D1E27 call 0x000D1730
        c.eax = 0u;  // 000D1E2C xor eax, eax
        return Ret(c);  // 000D1E2E ret
    }
    SetLow8(c.eax, uint32_t(R8(0x8C02D4u)));  // 000D1E2F mov al, byte ptr [0x008C02D4]
    Push(c, c.esi);  // 000D1E34 push esi
    c.esi = R32(c.esp + 0x8u);  // 000D1E35 mov esi, [esp+0x08]
    Push(c, c.edi);  // 000D1E39 push edi
    Push(c, 0x8C02D8u);  // 000D1E3A push 0x8C02D8
    c.esi = c.esi + 0x20u;  // 000D1E3F add esi, 0x20
    W8(0x8C02D8u, uint8_t((c.eax & 0xFF)));  // 000D1E42 mov byte ptr [0x008C02D8], al
    CallAt(c, 0x001E9CC8, 0x000D1E4C);  // 000D1E47 call 0x001E9CC8
    c.ecx = c.eax;  // 000D1E4C mov ecx, eax
    c.edx = 0u;  // 000D1E4E xor edx, edx
    c.eax = c.esi;  // 000D1E50 mov eax, esi
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.ecx; if (!d) x86_trap(c, 0xD1E52, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xD1E52, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000D1E52 div ecx
    c.edi = c.edx;  // 000D1E54 mov edi, edx
    if (c.edi != 0) {  // 000D1E58 jz 0x000D1E74
        SetLow8(c.edx, uint32_t(R8(0x8C02D4u)));  // 000D1E5A mov dl, byte ptr [0x008C02D4]
        Push(c, 0x8C02D8u);  // 000D1E60 push 0x8C02D8
        W8(0x8C02D8u, uint8_t((c.edx & 0xFF)));  // 000D1E65 mov byte ptr [0x008C02D8], dl
        CallAt(c, 0x001E9CC8, 0x000D1E70);  // 000D1E6B call 0x001E9CC8
        c.eax = c.eax - c.edi;  // 000D1E70 sub eax, edi
        c.esi = c.esi + c.eax;  // 000D1E72 add esi, eax
    }
    CallAt(c, 0x000D1730, 0x000D1E79);  // 000D1E74 call 0x000D1730
    Push(c, c.eax);  // 000D1E79 push eax
    CallAt(c, 0x000D0C50, 0x000D1E7F);  // 000D1E7A call 0x000D0C50
    c.esp = c.esp + 0x4u;  // 000D1E7F add esp, 0x04
    CallAt(c, 0x000D0C40, 0x000D1E87);  // 000D1E82 call 0x000D0C40
    c.eax = 0u - c.eax;  // 000D1E87 neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 000D1E89 sbb eax, eax
    c.eax = ~c.eax;  // 000D1E8B not eax
    c.edi = Pop(c);  // 000D1E8D pop edi
    c.eax = c.eax & c.esi;  // 000D1E8E and eax, esi
    c.esi = Pop(c);  // 000D1E90 pop esi
    return Ret(c);  // 000D1E91 ret
}

// Save_GetClusterSize (000D1EC0)
void Save_GetClusterSize(X86Context& c) {
    Push(c, c.esi);  // 000D1EC0 push esi
    CallAt(c, 0x000D16A0, 0x000D1EC6);  // 000D1EC1 call 0x000D16A0
    SetLow8(c.eax, uint32_t(R8(0x8C02D4u)));  // 000D1EC6 mov al, byte ptr [0x008C02D4]
    Push(c, 0x8C02D8u);  // 000D1ECB push 0x8C02D8
    W8(0x8C02D8u, uint8_t((c.eax & 0xFF)));  // 000D1ED0 mov byte ptr [0x008C02D8], al
    CallAt(c, 0x001E9CC8, 0x000D1EDA);  // 000D1ED5 call 0x001E9CC8
    c.esi = c.eax;  // 000D1EDA mov esi, eax
    CallAt(c, 0x000D1730, 0x000D1EE1);  // 000D1EDC call 0x000D1730
    c.eax = c.esi;  // 000D1EE1 mov eax, esi
    c.esi = Pop(c);  // 000D1EE3 pop esi
    return Ret(c);  // 000D1EE4 ret
}

// Save_StartAsyncWrite (000D2090)
void Save_StartAsyncWrite(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 000D2090 push esi
    c.esi = 0u;  // 000D2091 xor esi, esi
    Push(c, c.esi);  // 000D2093 push esi
    Push(c, c.esi);  // 000D2094 push esi
    Push(c, 0x1u);  // 000D2095 push 0x01
    Push(c, c.esi);  // 000D2097 push esi
    W32(0x920EB0u, 0xD1EF0u);  // 000D2098 mov dword ptr [0x00920EB0], 0xD1EF0
    W32(0x920DA0u, c.esi);  // 000D20A2 mov [0x00920DA0], esi
    W32(0x920D90u, c.esi);  // 000D20A8 mov [0x00920D90], esi
    W32(0x920D94u, c.esi);  // 000D20AE mov [0x00920D94], esi
    W32(0x920D98u, c.esi);  // 000D20B4 mov [0x00920D98], esi
    W32(0x920D9Cu, c.esi);  // 000D20BA mov [0x00920D9C], esi
    CallAt(c, 0x001E851C, 0x000D20C5);  // 000D20C0 call 0x001E851C
    Push(c, c.esi);  // 000D20C5 push esi
    Push(c, c.esi);  // 000D20C6 push esi
    W32(0x920DA0u, c.eax);  // 000D20C7 mov [0x00920DA0], eax
    CallAt(c, 0x000D0D00, 0x000D20D1);  // 000D20CC call 0x000D0D00
    Push(c, c.eax);  // 000D20D1 push eax
    c.eax = R32(0x920EACu);  // 000D20D2 mov eax, [0x00920EAC]
    Push(c, c.eax);  // 000D20D7 push eax
    CallAt(c, 0x001E8171, 0x000D20DD);  // 000D20D8 call 0x001E8171
    c.ecx = R32(0x920EACu);  // 000D20DD mov ecx, [0x00920EAC]
    Push(c, c.ecx);  // 000D20E3 push ecx
    CallAt(c, 0x001E80ED, 0x000D20E9);  // 000D20E4 call 0x001E80ED
    SetLow8(c.edx, uint32_t(R8(0x8C02D4u)));  // 000D20E9 mov dl, byte ptr [0x008C02D4]
    Push(c, 0x920D90u);  // 000D20EF push 0x920D90
    Push(c, c.esi);  // 000D20F4 push esi
    Push(c, 0x8C02D8u);  // 000D20F5 push 0x8C02D8
    W8(0x8C02D8u, uint8_t((c.edx & 0xFF)));  // 000D20FA mov byte ptr [0x008C02D8], dl
    CallAt(c, 0x001E9D67, 0x000D2105);  // 000D2100 call 0x001E9D67
    Push(c, c.eax);  // 000D2105 push eax
    CallAt(c, 0x000D0CF0, 0x000D210B);  // 000D2106 call 0x000D0CF0
    Push(c, c.eax);  // 000D210B push eax
    c.eax = R32(0x920EACu);  // 000D210C mov eax, [0x00920EAC]
    Push(c, c.eax);  // 000D2111 push eax
    CallAt(c, 0x001E8017, 0x000D2117);  // 000D2112 call 0x001E8017
    ua = c.eax;
    c.esi = Pop(c);  // 000D2119 pop esi
    if (ua != 0) goto loc_000D2131;  // 000D211A jnz 0x000D2131
    CallAt(c, 0x001E7C84, 0x000D2121);  // 000D211C call 0x001E7C84
    if (c.eax == 0x3E5u) goto loc_000D2131;  // 000D2126 jz 0x000D2131
    CallAt(c, 0x000D1300, 0x000D212D);  // 000D2128 call 0x000D1300
    c.eax = c.eax | 0xFFFFFFFFu;  // 000D212D or eax, 0xFFFFFFFF
    return Ret(c);  // 000D2130 ret
loc_000D2131:
    c.eax = 0u;  // 000D2131 xor eax, eax
    return Ret(c);  // 000D2133 ret
}

// Save_WriteFile (000D21C0)
void Save_WriteFile(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 000D21C0 mov eax, [esp+0x0C]
    c.esp = c.esp - 0x14u;  // 000D21C4 sub esp, 0x14
    ua = c.eax; ub = 0x20u;
    Push(c, c.ebx);  // 000D21CA push ebx
    c.ebx = R32(c.esp + 0x20u);  // 000D21CB mov ebx, [esp+0x20]
    W32(0x920AE8u, c.ebx);  // 000D21CF mov [0x00920AE8], ebx
    W32(0x920AECu, c.eax);  // 000D21D5 mov [0x00920AEC], eax
    if (ua > ub) {  // 000D21DA jbe 0x000D222B
        Push(c, c.ebp);  // 000D21DC push ebp
        Push(c, c.esi);  // 000D21DD push esi
        c.esi = c.ebx + c.eax * 1 - 0x20u;  // 000D21DE lea esi, [ebx+eax*1-0x20]
        ua = c.esi;
        c.ebp = c.eax - 0x20u;  // 000D21E4 lea ebp, [eax-0x20]
        if (ua != 0) {  // 000D21E7 jz 0x000D2229
            Push(c, c.edi);  // 000D21E9 push edi
            Push(c, 0x0u);  // 000D21EA push 0x00
            CallAt(c, 0x001E8AC7, 0x000D21F1);  // 000D21EC call 0x001E8AC7
            Push(c, c.ebp);  // 000D21F1 push ebp
            c.edi = c.eax;  // 000D21F2 mov edi, eax
            Push(c, c.ebx);  // 000D21F4 push ebx
            Push(c, c.edi);  // 000D21F5 push edi
            CallAt(c, 0x001E8ADB, 0x000D21FB);  // 000D21F6 call 0x001E8ADB
            c.eax = c.esp + 0x10u;  // 000D21FB lea eax, [esp+0x10]
            Push(c, c.eax);  // 000D21FF push eax
            Push(c, c.edi);  // 000D2200 push edi
            CallAt(c, 0x001E8B29, 0x000D2206);  // 000D2201 call 0x001E8B29
            c.ecx = R32(c.esp + 0x10u);  // 000D2206 mov ecx, [esp+0x10]
            c.edx = R32(c.esp + 0x14u);  // 000D220A mov edx, [esp+0x14]
            c.eax = R32(c.esp + 0x18u);  // 000D220E mov eax, [esp+0x18]
            W32(c.esi, c.ecx);  // 000D2212 mov [esi], ecx
            c.ecx = R32(c.esp + 0x1Cu);  // 000D2214 mov ecx, [esp+0x1C]
            W32(c.esi + 0x4u, c.edx);  // 000D2218 mov [esi+0x04], edx
            c.edx = R32(c.esp + 0x20u);  // 000D221B mov edx, [esp+0x20]
            W32(c.esi + 0x8u, c.eax);  // 000D221F mov [esi+0x08], eax
            W32(c.esi + 0xCu, c.ecx);  // 000D2222 mov [esi+0x0C], ecx
            W32(c.esi + 0x10u, c.edx);  // 000D2225 mov [esi+0x10], edx
            c.edi = Pop(c);  // 000D2228 pop edi
        }
        c.esi = Pop(c);  // 000D2229 pop esi
        c.ebp = Pop(c);  // 000D222A pop ebp
    }
    c.eax = R32(c.esp + 0x1Cu);  // 000D222B mov eax, [esp+0x1C]
    Push(c, 0x40000000u);  // 000D222F push 0x40000000
    Push(c, c.eax);  // 000D2234 push eax
    CallAt(c, 0x000D18E0, 0x000D223A);  // 000D2235 call 0x000D18E0
    Push(c, c.eax);  // 000D223A push eax
    CallAt(c, 0x000D0C50, 0x000D2240);  // 000D223B call 0x000D0C50
    c.esp = c.esp + 0xCu;  // 000D2240 add esp, 0x0C
    CallAt(c, 0x000D0C40, 0x000D2248);  // 000D2243 call 0x000D0C40
    ua = c.eax;
    c.ebx = Pop(c);  // 000D224A pop ebx
    if (ua != 0) goto loc_000D2293;  // 000D224B jnz 0x000D2293
    SetLow8(c.eax, uint32_t(R8(0x8C02D4u)));  // 000D224D mov al, byte ptr [0x008C02D4]
    Push(c, 0x8C02D8u);  // 000D2252 push 0x8C02D8
    W8(0x8C02D8u, uint8_t((c.eax & 0xFF)));  // 000D2257 mov byte ptr [0x008C02D8], al
    CallAt(c, 0x001E9D67, 0x000D2261);  // 000D225C call 0x001E9D67
    c.ecx = c.eax;  // 000D2261 mov ecx, eax
    c.eax = R32(0x920AECu);  // 000D2263 mov eax, [0x00920AEC]
    c.edx = 0u;  // 000D2268 xor edx, edx
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.ecx; if (!d) x86_trap(c, 0xD226A, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xD226A, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000D226A div ecx
    if (c.edx != 0) {  // 000D226E jz 0x000D227C
        Push(c, 0xFFFFFFF7u);  // 000D2270 push 0xFFFFFFF7
        CallAt(c, 0x000D0C50, 0x000D2277);  // 000D2272 call 0x000D0C50
        c.esp = c.esp + 0x4u;  // 000D2277 add esp, 0x04
        goto loc_000D2293;  // 000D227A jmp 0x000D2293
    }
    CallAt(c, 0x000D2090, 0x000D2281);  // 000D227C call 0x000D2090
    Push(c, c.eax);  // 000D2281 push eax
    CallAt(c, 0x000D0C50, 0x000D2287);  // 000D2282 call 0x000D0C50
    c.esp = c.esp + 0x4u;  // 000D2287 add esp, 0x04
    CallAt(c, 0x000D0C40, 0x000D228F);  // 000D228A call 0x000D0C40
    if (c.eax == 0) goto loc_000D22CA;  // 000D2291 jz 0x000D22CA
loc_000D2293:
    CallAt(c, 0x000D1730, 0x000D2298);  // 000D2293 call 0x000D1730
    CallAt(c, 0x000D1300, 0x000D229D);  // 000D2298 call 0x000D1300
    c.ecx = 0x920B00u;  // 000D229D mov ecx, 0x920B00
    Push(c, 0x82DFEBu);  // 000D22A2 push 0x82DFEB
    CallAt(c, 0x000D0D10, 0x000D22AC);  // 000D22A7 call 0x000D0D10
    c.ecx = R32(0x920AF0u);  // 000D22AC mov ecx, [0x00920AF0]
    ua = c.ecx;
    c.eax = R32(0x920AF4u);  // 000D22B4 mov eax, [0x00920AF4]
    W32(0x920AF4u, 0x0u);  // 000D22B9 mov dword ptr [0x00920AF4], 0x00
    if (ua == 0) goto loc_000D22CA;  // 000D22C3 jz 0x000D22CA
    c.edx = R32(c.ecx);  // 000D22C5 mov edx, [ecx]
    Push(c, c.eax);  // 000D22C7 push eax
    CallAt(c, R32(c.edx), 0x000D22CA);  // 000D22C8 call [edx]
loc_000D22CA:
    CallAt(c, 0x000D0C40, 0x000D22CF);  // 000D22CA call 0x000D0C40
    c.esp = c.esp + 0x14u;  // 000D22CF add esp, 0x14
    return Ret(c);  // 000D22D2 ret
}

// Save_ReadFile (000D22E0)
void Save_ReadFile(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 000D22E0 mov edx, [esp+0x04]
    c.eax = R32(c.esp + 0x8u);  // 000D22E4 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0xCu);  // 000D22E8 mov ecx, [esp+0x0C]
    Push(c, 0x80000000u);  // 000D22EC push 0x80000000
    Push(c, c.edx);  // 000D22F1 push edx
    W32(0x920AE8u, c.eax);  // 000D22F2 mov [0x00920AE8], eax
    W32(0x920AECu, c.ecx);  // 000D22F7 mov [0x00920AEC], ecx
    CallAt(c, 0x000D18E0, 0x000D2302);  // 000D22FD call 0x000D18E0
    Push(c, c.eax);  // 000D2302 push eax
    CallAt(c, 0x000D0C50, 0x000D2308);  // 000D2303 call 0x000D0C50
    c.esp = c.esp + 0xCu;  // 000D2308 add esp, 0x0C
    CallAt(c, 0x000D0C40, 0x000D2310);  // 000D230B call 0x000D0C40
    if (c.eax == 0) {  // 000D2312 jnz 0x000D2341
        SetLow8(c.eax, uint32_t(R8(0x8C02D4u)));  // 000D2314 mov al, byte ptr [0x008C02D4]
        Push(c, 0x8C02D8u);  // 000D2319 push 0x8C02D8
        W8(0x8C02D8u, uint8_t((c.eax & 0xFF)));  // 000D231E mov byte ptr [0x008C02D8], al
        CallAt(c, 0x001E9D67, 0x000D2328);  // 000D2323 call 0x001E9D67
        c.ecx = c.eax;  // 000D2328 mov ecx, eax
        c.eax = R32(0x920AECu);  // 000D232A mov eax, [0x00920AEC]
        c.edx = 0u;  // 000D232F xor edx, edx
        { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.ecx; if (!d) x86_trap(c, 0xD2331, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xD2331, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000D2331 div ecx
        if (c.edx == 0) goto loc_000D237D;  // 000D2335 jz 0x000D237D
        Push(c, 0xFFFFFFF7u);  // 000D2337 push 0xFFFFFFF7
        CallAt(c, 0x000D0C50, 0x000D233E);  // 000D2339 call 0x000D0C50
        c.esp = c.esp + 0x4u;  // 000D233E add esp, 0x04
    }
    CallAt(c, 0x000D1730, 0x000D2346);  // 000D2341 call 0x000D1730
    CallAt(c, 0x000D1300, 0x000D234B);  // 000D2346 call 0x000D1300
    Push(c, 0x82DFEBu);  // 000D234B push 0x82DFEB
    c.ecx = 0x920B00u;  // 000D2350 mov ecx, 0x920B00
    CallAt(c, 0x000D0D10, 0x000D235A);  // 000D2355 call 0x000D0D10
    c.ecx = R32(0x920AF0u);  // 000D235A mov ecx, [0x00920AF0]
    ua = c.ecx;
    c.eax = R32(0x920AF4u);  // 000D2362 mov eax, [0x00920AF4]
    W32(0x920AF4u, 0x0u);  // 000D2367 mov dword ptr [0x00920AF4], 0x00
    if (ua == 0) goto loc_000D23CB;  // 000D2371 jz 0x000D23CB
    c.edx = R32(c.ecx);  // 000D2373 mov edx, [ecx]
    Push(c, c.eax);  // 000D2375 push eax
    CallAt(c, R32(c.edx), 0x000D2378);  // 000D2376 call [edx]
    return Jump(c, 0x000D0C40);  // 000D2378 jmp 0x000D0C40
loc_000D237D:
    CallAt(c, 0x000D2140, 0x000D2382);  // 000D237D call 0x000D2140
    Push(c, c.eax);  // 000D2382 push eax
    CallAt(c, 0x000D0C50, 0x000D2388);  // 000D2383 call 0x000D0C50
    c.esp = c.esp + 0x4u;  // 000D2388 add esp, 0x04
    CallAt(c, 0x000D0C40, 0x000D2390);  // 000D238B call 0x000D0C40
    if (c.eax == 0) goto loc_000D23CB;  // 000D2392 jz 0x000D23CB
    CallAt(c, 0x000D1730, 0x000D2399);  // 000D2394 call 0x000D1730
    CallAt(c, 0x000D1300, 0x000D239E);  // 000D2399 call 0x000D1300
    Push(c, 0x82DFEBu);  // 000D239E push 0x82DFEB
    c.ecx = 0x920B00u;  // 000D23A3 mov ecx, 0x920B00
    CallAt(c, 0x000D0D10, 0x000D23AD);  // 000D23A8 call 0x000D0D10
    c.ecx = R32(0x920AF0u);  // 000D23AD mov ecx, [0x00920AF0]
    ua = c.ecx;
    c.eax = R32(0x920AF4u);  // 000D23B5 mov eax, [0x00920AF4]
    W32(0x920AF4u, 0x0u);  // 000D23BA mov dword ptr [0x00920AF4], 0x00
    if (ua == 0) goto loc_000D23CB;  // 000D23C4 jz 0x000D23CB
    c.edx = R32(c.ecx);  // 000D23C6 mov edx, [ecx]
    Push(c, c.eax);  // 000D23C8 push eax
    CallAt(c, R32(c.edx), 0x000D23CB);  // 000D23C9 call [edx]
loc_000D23CB:
    return Jump(c, 0x000D0C40);  // 000D23CB jmp 0x000D0C40
}

// Save_StartFileOp (000D23D0)
void Save_StartFileOp(X86Context& c) {
    c.esp = c.esp - 0x48u;  // 000D23D0 sub esp, 0x48
    Push(c, c.ebx);  // 000D23D3 push ebx
    Push(c, c.edi);  // 000D23D4 push edi
    c.ebx = 0u;  // 000D23D5 xor ebx, ebx
    c.eax = 0u;  // 000D23D7 xor eax, eax
    W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));  // 000D23D9 mov byte ptr [esp+0x10], bl
    c.ecx = 0xFu;  // 000D23DD mov ecx, 0x0F
    c.edi = c.esp + 0x11u;  // 000D23E2 lea edi, [esp+0x11]
    x86_rep_stos(c, kernel::g_base, 4);  // 000D23E6 rep stosd
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = (uint16_t)c.eax; c.edi += d; }  // 000D23E8 stosw
    { int32_t d = c.df ? -1 : 1; kernel::G<uint8_t>(c.edi) = (uint8_t)c.eax; c.edi += d; }  // 000D23EA stosb
    c.eax = c.esp + 0x8u;  // 000D23EB lea eax, [esp+0x08]
    Push(c, c.eax);  // 000D23EF push eax
    c.ecx = c.esp + 0x10u;  // 000D23F0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 000D23F4 push ecx
    c.edx = c.esp + 0x18u;  // 000D23F5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 000D23F9 push edx
    c.ecx = 0x920B00u;  // 000D23FA mov ecx, 0x920B00
    W32(c.esp + 0x18u, c.ebx);  // 000D23FF mov [esp+0x18], ebx
    W32(c.esp + 0x14u, c.ebx);  // 000D2403 mov [esp+0x14], ebx
    CallAt(c, 0x000D0DD0, 0x000D240C);  // 000D2407 call 0x000D0DD0
    if ((c.eax & 0xFF) == 0) goto loc_000D2459;  // 000D240E jz 0x000D2459
    c.eax = R32(0x920AF4u);  // 000D2410 mov eax, [0x00920AF4]
    c.eax = c.eax - 1u;  // 000D2415 dec eax
    if (c.eax != 0) {  // 000D2416 jz 0x000D243A
        c.eax = c.eax - 1u;  // 000D2418 dec eax
        if (c.eax != 0) goto loc_000D2451;  // 000D2419 jnz 0x000D2451
        c.eax = R32(c.esp + 0x8u);  // 000D241B mov eax, [esp+0x08]
        c.ecx = R32(c.esp + 0xCu);  // 000D241F mov ecx, [esp+0x0C]
        Push(c, c.eax);  // 000D2423 push eax
        Push(c, c.ecx);  // 000D2424 push ecx
        c.edx = c.esp + 0x18u;  // 000D2425 lea edx, [esp+0x18]
        Push(c, c.edx);  // 000D2429 push edx
        CallAt(c, 0x000D21C0, 0x000D242F);  // 000D242A call 0x000D21C0
        c.esp = c.esp + 0xCu;  // 000D242F add esp, 0x0C
        c.edi = Pop(c);  // 000D2432 pop edi
        SetLow8(c.eax, 0x1u);  // 000D2433 mov al, 0x01
        c.ebx = Pop(c);  // 000D2435 pop ebx
        c.esp = c.esp + 0x48u;  // 000D2436 add esp, 0x48
        return Ret(c);  // 000D2439 ret
    }
    c.eax = R32(c.esp + 0x8u);  // 000D243A mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0xCu);  // 000D243E mov ecx, [esp+0x0C]
    Push(c, c.eax);  // 000D2442 push eax
    Push(c, c.ecx);  // 000D2443 push ecx
    c.edx = c.esp + 0x18u;  // 000D2444 lea edx, [esp+0x18]
    Push(c, c.edx);  // 000D2448 push edx
    CallAt(c, 0x000D22E0, 0x000D244E);  // 000D2449 call 0x000D22E0
    c.esp = c.esp + 0xCu;  // 000D244E add esp, 0x0C
loc_000D2451:
    c.edi = Pop(c);  // 000D2451 pop edi
    SetLow8(c.eax, 0x1u);  // 000D2452 mov al, 0x01
    c.ebx = Pop(c);  // 000D2454 pop ebx
    c.esp = c.esp + 0x48u;  // 000D2455 add esp, 0x48
    return Ret(c);  // 000D2458 ret
loc_000D2459:
    Push(c, c.esi);  // 000D2459 push esi
    c.esi = R32(0x920AF4u);  // 000D245A mov esi, [0x00920AF4]
    Push(c, 0x82DFEBu);  // 000D2460 push 0x82DFEB
    c.ecx = 0x920B00u;  // 000D2465 mov ecx, 0x920B00
    W32(0x920AF4u, c.ebx);  // 000D246A mov [0x00920AF4], ebx
    CallAt(c, 0x000D0D10, 0x000D2475);  // 000D2470 call 0x000D0D10
    CallAt(c, 0x000D1300, 0x000D247A);  // 000D2475 call 0x000D1300
    CallAt(c, 0x000D1730, 0x000D247F);  // 000D247A call 0x000D1730
    Push(c, c.eax);  // 000D247F push eax
    CallAt(c, 0x000D0C50, 0x000D2485);  // 000D2480 call 0x000D0C50
    c.ecx = R32(0x920AF0u);  // 000D2485 mov ecx, [0x00920AF0]
    c.esp = c.esp + 0x4u;  // 000D248B add esp, 0x04
    if (c.ecx != c.ebx) {  // 000D2490 jz 0x000D2497
        c.eax = R32(c.ecx);  // 000D2492 mov eax, [ecx]
        Push(c, c.esi);  // 000D2494 push esi
        CallAt(c, R32(c.eax), 0x000D2497);  // 000D2495 call [eax]
    }
    c.esi = Pop(c);  // 000D2497 pop esi
    c.edi = Pop(c);  // 000D2498 pop edi
    SetLow8(c.eax, 0u);  // 000D2499 xor al, al
    c.ebx = Pop(c);  // 000D249B pop ebx
    c.esp = c.esp + 0x48u;  // 000D249C add esp, 0x48
    return Ret(c);  // 000D249F ret
}

// Save_Update (000D24A0)
void Save_Update(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x920EB0u);  // 000D24A0 mov eax, [0x00920EB0]
    c.esp = c.esp - 0x28u;  // 000D24A5 sub esp, 0x28
    if (c.eax != 0) goto loc_000D2508;  // 000D24AA jnz 0x000D2508
    c.ecx = R32(0x920AF4u);  // 000D24AC mov ecx, [0x00920AF4]
    if (c.ecx != 0) goto loc_000D2504;  // 000D24B4 jnz 0x000D2504
    c.eax = c.esp;  // 000D24B6 lea eax, [esp]
    Push(c, c.eax);  // 000D24B9 push eax
    c.ecx = c.esp + 0x8u;  // 000D24BA lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 000D24BE push ecx
    Push(c, 0x7AA028u);  // 000D24BF push 0x7AA028
    CallAt(c, 0x007AC272, 0x000D24C9);  // 000D24C4 call 0x007AC272
    if (c.eax == 0) goto loc_000D24FE;  // 000D24CB jz 0x000D24FE
    if (R32(0x8C02D0u) == 0x8u) goto loc_000D24FE;  // 000D24D4 jz 0x000D24FE
    CallAt(c, 0x000D0CA0, 0x000D24DB);  // 000D24D6 call 0x000D0CA0
    c.edx = R32(c.esp);  // 000D24DB mov edx, [esp]
    if ((R32(c.eax * 4 + 0x8C02E0u) & c.edx) == 0) goto loc_000D24FE;  // 000D24E5 jz 0x000D24FE
    c.ecx = R32(0x920AF8u);  // 000D24E7 mov ecx, [0x00920AF8]
    if (c.ecx == 0) goto loc_000D24FE;  // 000D24EF jz 0x000D24FE
    c.edx = R32(0x8C02D0u);  // 000D24F1 mov edx, [0x008C02D0]
    c.eax = R32(c.ecx);  // 000D24F7 mov eax, [ecx]
    Push(c, c.edx);  // 000D24F9 push edx
    Push(c, 0x1u);  // 000D24FA push 0x01
    CallAt(c, R32(c.eax), 0x000D24FE);  // 000D24FC call [eax]
loc_000D24FE:
    SetLow8(c.eax, 0u);  // 000D24FE xor al, al
    c.esp = c.esp + 0x28u;  // 000D2500 add esp, 0x28
    return Ret(c);  // 000D2503 ret
loc_000D2504:
    if (c.eax == 0) goto loc_000D2560;  // 000D2506 jz 0x000D2560
loc_000D2508:
    CallAt(c, c.eax, 0x000D250A);  // 000D2508 call eax
    if (c.eax == 0xFFFFFFEFu) goto loc_000D2615;  // 000D250D jz 0x000D2615
    if (c.eax == 0) goto loc_000D2560;  // 000D2515 jz 0x000D2560
    Push(c, c.esi);  // 000D2517 push esi
    Push(c, c.eax);  // 000D2518 push eax
    CallAt(c, 0x000D0C50, 0x000D251E);  // 000D2519 call 0x000D0C50
    c.esi = R32(0x920AF4u);  // 000D251E mov esi, [0x00920AF4]
    c.esp = c.esp + 0x4u;  // 000D2524 add esp, 0x04
    W32(0x920AF4u, 0x0u);  // 000D2527 mov dword ptr [0x00920AF4], 0x00
    CallAt(c, 0x000D1730, 0x000D2536);  // 000D2531 call 0x000D1730
    CallAt(c, 0x000D1300, 0x000D253B);  // 000D2536 call 0x000D1300
    Push(c, 0x82DFEBu);  // 000D253B push 0x82DFEB
    c.ecx = 0x920B00u;  // 000D2540 mov ecx, 0x920B00
    CallAt(c, 0x000D0D10, 0x000D254A);  // 000D2545 call 0x000D0D10
    c.ecx = R32(0x920AF0u);  // 000D254A mov ecx, [0x00920AF0]
    if (c.ecx != 0) {  // 000D2552 jz 0x000D2559
        c.eax = R32(c.ecx);  // 000D2554 mov eax, [ecx]
        Push(c, c.esi);  // 000D2556 push esi
        CallAt(c, R32(c.eax), 0x000D2559);  // 000D2557 call [eax]
    }
    SetLow8(c.eax, 0u);  // 000D2559 xor al, al
    c.esi = Pop(c);  // 000D255B pop esi
    c.esp = c.esp + 0x28u;  // 000D255C add esp, 0x28
    return Ret(c);  // 000D255F ret
loc_000D2560:
    Push(c, 0x0u);  // 000D2560 push 0x00
    CallAt(c, 0x000D0C50, 0x000D2567);  // 000D2562 call 0x000D0C50
    c.eax = R32(0x920AF4u);  // 000D2567 mov eax, [0x00920AF4]
    c.esp = c.esp + 0x4u;  // 000D256C add esp, 0x04
    if (c.eax != 0x1u) goto loc_000D260C;  // 000D2572 jnz 0x000D260C
    c.eax = R32(0x920AECu);  // 000D2578 mov eax, [0x00920AEC]
    c.ecx = c.esp;  // 000D257D lea ecx, [esp]
    Push(c, c.ecx);  // 000D2580 push ecx
    c.ecx = R32(0x920AE8u);  // 000D2581 mov ecx, [0x00920AE8]
    c.edx = c.esp + 0xCu;  // 000D2587 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 000D258B push edx
    c.eax = c.eax + 0xFFFFFFE0u;  // 000D258C add eax, 0xFFFFFFE0
    Push(c, c.eax);  // 000D258F push eax
    Push(c, c.ecx);  // 000D2590 push ecx
    W32(c.esp + 0x10u, 0x0u);  // 000D2591 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x000D1500, 0x000D259E);  // 000D2599 call 0x000D1500
    c.edx = R32(c.esp + 0x10u);  // 000D259E mov edx, [esp+0x10]
    c.ecx = R32(0x920AECu);  // 000D25A2 mov ecx, [0x00920AEC]
    Push(c, c.edx);  // 000D25A8 push edx
    c.edx = R32(0x920AE8u);  // 000D25A9 mov edx, [0x00920AE8]
    c.eax = c.esp + 0x1Cu;  // 000D25AF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 000D25B3 push eax
    c.eax = c.edx + c.ecx * 1 - 0x20u;  // 000D25B4 lea eax, [edx+ecx*1-0x20]
    Push(c, c.eax);  // 000D25B8 push eax
    CallAt(c, 0x001EEAF0, 0x000D25BE);  // 000D25B9 call 0x001EEAF0
    c.esp = c.esp + 0x1Cu;  // 000D25BE add esp, 0x1C
    if (c.eax == 0) goto loc_000D260C;  // 000D25C3 jz 0x000D260C
    Push(c, 0xFFFFFFF4u);  // 000D25C5 push 0xFFFFFFF4
    CallAt(c, 0x000D0C50, 0x000D25CC);  // 000D25C7 call 0x000D0C50
    c.esp = c.esp + 0x4u;  // 000D25CC add esp, 0x04
    CallAt(c, 0x000D1730, 0x000D25D4);  // 000D25CF call 0x000D1730
    CallAt(c, 0x000D1300, 0x000D25D9);  // 000D25D4 call 0x000D1300
    Push(c, 0x82DFEBu);  // 000D25D9 push 0x82DFEB
    c.ecx = 0x920B00u;  // 000D25DE mov ecx, 0x920B00
    CallAt(c, 0x000D0D10, 0x000D25E8);  // 000D25E3 call 0x000D0D10
    c.ecx = R32(0x920AF0u);  // 000D25E8 mov ecx, [0x00920AF0]
    ua = c.ecx;
    c.eax = R32(0x920AF4u);  // 000D25F0 mov eax, [0x00920AF4]
    W32(0x920AF4u, 0x0u);  // 000D25F5 mov dword ptr [0x00920AF4], 0x00
    if (ua != 0) {  // 000D25FF jz 0x000D2606
        c.edx = R32(c.ecx);  // 000D2601 mov edx, [ecx]
        Push(c, c.eax);  // 000D2603 push eax
        CallAt(c, R32(c.edx), 0x000D2606);  // 000D2604 call [edx]
    }
    SetLow8(c.eax, 0u);  // 000D2606 xor al, al
    c.esp = c.esp + 0x28u;  // 000D2608 add esp, 0x28
    return Ret(c);  // 000D260B ret
loc_000D260C:
    CallAt(c, 0x000D23D0, 0x000D2611);  // 000D260C call 0x000D23D0
    c.esp = c.esp + 0x28u;  // 000D2611 add esp, 0x28
    return Ret(c);  // 000D2614 ret
loc_000D2615:
    SetLow8(c.eax, 0x1u);  // 000D2615 mov al, 0x01
    c.esp = c.esp + 0x28u;  // 000D2617 add esp, 0x28
    return Ret(c);  // 000D261A ret
}

// Save_BeginWrite (000D2620)
void Save_BeginWrite(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x920AF4u);  // 000D2620 mov eax, [0x00920AF4]
    if (c.eax != 0) {  // 000D2627 jz 0x000D2638
        Push(c, 0xFFFFFFEFu);  // 000D2629 push 0xFFFFFFEF
        CallAt(c, 0x000D0C50, 0x000D2630);  // 000D262B call 0x000D0C50
        c.esp = c.esp + 0x4u;  // 000D2630 add esp, 0x04
        return Jump(c, 0x000D0C40);  // 000D2633 jmp 0x000D0C40
    }
    Push(c, c.esi);  // 000D2638 push esi
    c.esi = R32(c.esp + 0x8u);  // 000D2639 mov esi, [esp+0x08]
    Push(c, c.edi);  // 000D263D push edi
    c.ecx = 0xA2u;  // 000D263E mov ecx, 0xA2
    c.edi = 0x920B00u;  // 000D2643 mov edi, 0x920B00
    x86_rep_movs(c, kernel::g_base, 4);  // 000D2648 rep movsd
    W32(0x920AF4u, 0x2u);  // 000D264A mov dword ptr [0x00920AF4], 0x02
    CallAt(c, 0x000D16A0, 0x000D2659);  // 000D2654 call 0x000D16A0
    Push(c, c.eax);  // 000D2659 push eax
    CallAt(c, 0x000D0C50, 0x000D265F);  // 000D265A call 0x000D0C50
    c.esp = c.esp + 0x4u;  // 000D265F add esp, 0x04
    CallAt(c, 0x000D0C40, 0x000D2667);  // 000D2662 call 0x000D0C40
    ua = c.eax;
    c.edi = Pop(c);  // 000D2669 pop edi
    c.esi = Pop(c);  // 000D266A pop esi
    if (ua != 0) {  // 000D266B jz 0x000D2695
        CallAt(c, 0x000D1730, 0x000D2672);  // 000D266D call 0x000D1730
        CallAt(c, 0x000D1300, 0x000D2677);  // 000D2672 call 0x000D1300
        Push(c, 0x82DFEBu);  // 000D2677 push 0x82DFEB
        c.ecx = 0x920B00u;  // 000D267C mov ecx, 0x920B00
        CallAt(c, 0x000D0D10, 0x000D2686);  // 000D2681 call 0x000D0D10
        W32(0x920AF4u, 0x0u);  // 000D2686 mov dword ptr [0x00920AF4], 0x00
        return Jump(c, 0x000D0C40);  // 000D2690 jmp 0x000D0C40
    }
    c.ecx = 0x920B00u;  // 000D2695 mov ecx, 0x920B00
    CallAt(c, 0x000D0E30, 0x000D269F);  // 000D269A call 0x000D0E30
    Push(c, c.eax);  // 000D269F push eax
    CallAt(c, 0x000D17B0, 0x000D26A5);  // 000D26A0 call 0x000D17B0
    Push(c, c.eax);  // 000D26A5 push eax
    CallAt(c, 0x000D0C50, 0x000D26AB);  // 000D26A6 call 0x000D0C50
    c.esp = c.esp + 0x8u;  // 000D26AB add esp, 0x08
    CallAt(c, 0x000D0C40, 0x000D26B3);  // 000D26AE call 0x000D0C40
    if (c.eax != 0) {  // 000D26B5 jz 0x000D26DF
        CallAt(c, 0x000D1730, 0x000D26BC);  // 000D26B7 call 0x000D1730
        CallAt(c, 0x000D1300, 0x000D26C1);  // 000D26BC call 0x000D1300
        Push(c, 0x82DFEBu);  // 000D26C1 push 0x82DFEB
        c.ecx = 0x920B00u;  // 000D26C6 mov ecx, 0x920B00
        CallAt(c, 0x000D0D10, 0x000D26D0);  // 000D26CB call 0x000D0D10
        W32(0x920AF4u, 0x0u);  // 000D26D0 mov dword ptr [0x00920AF4], 0x00
        return Jump(c, 0x000D0C40);  // 000D26DA jmp 0x000D0C40
    }
    CallAt(c, 0x000D23D0, 0x000D26E4);  // 000D26DF call 0x000D23D0
    return Jump(c, 0x000D0C40);  // 000D26E4 jmp 0x000D0C40
}

// Save_BeginRead (000D26F0)
void Save_BeginRead(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x920AF4u);  // 000D26F0 mov eax, [0x00920AF4]
    if (c.eax != 0) {  // 000D26F7 jz 0x000D2708
        Push(c, 0xFFFFFFEFu);  // 000D26F9 push 0xFFFFFFEF
        CallAt(c, 0x000D0C50, 0x000D2700);  // 000D26FB call 0x000D0C50
        c.esp = c.esp + 0x4u;  // 000D2700 add esp, 0x04
        return Jump(c, 0x000D0C40);  // 000D2703 jmp 0x000D0C40
    }
    Push(c, c.esi);  // 000D2708 push esi
    c.esi = R32(c.esp + 0x8u);  // 000D2709 mov esi, [esp+0x08]
    Push(c, c.edi);  // 000D270D push edi
    c.ecx = 0xA2u;  // 000D270E mov ecx, 0xA2
    c.edi = 0x920B00u;  // 000D2713 mov edi, 0x920B00
    x86_rep_movs(c, kernel::g_base, 4);  // 000D2718 rep movsd
    W32(0x920AF4u, 0x1u);  // 000D271A mov dword ptr [0x00920AF4], 0x01
    CallAt(c, 0x000D16A0, 0x000D2729);  // 000D2724 call 0x000D16A0
    Push(c, c.eax);  // 000D2729 push eax
    CallAt(c, 0x000D0C50, 0x000D272F);  // 000D272A call 0x000D0C50
    c.esp = c.esp + 0x4u;  // 000D272F add esp, 0x04
    CallAt(c, 0x000D0C40, 0x000D2737);  // 000D2732 call 0x000D0C40
    ua = c.eax;
    c.edi = Pop(c);  // 000D2739 pop edi
    c.esi = Pop(c);  // 000D273A pop esi
    if (ua != 0) {  // 000D273B jz 0x000D2765
        CallAt(c, 0x000D1730, 0x000D2742);  // 000D273D call 0x000D1730
        CallAt(c, 0x000D1300, 0x000D2747);  // 000D2742 call 0x000D1300
        Push(c, 0x82DFEBu);  // 000D2747 push 0x82DFEB
        c.ecx = 0x920B00u;  // 000D274C mov ecx, 0x920B00
        CallAt(c, 0x000D0D10, 0x000D2756);  // 000D2751 call 0x000D0D10
        W32(0x920AF4u, 0x0u);  // 000D2756 mov dword ptr [0x00920AF4], 0x00
        return Jump(c, 0x000D0C40);  // 000D2760 jmp 0x000D0C40
    }
    c.ecx = 0x920B00u;  // 000D2765 mov ecx, 0x920B00
    CallAt(c, 0x000D0E30, 0x000D276F);  // 000D276A call 0x000D0E30
    Push(c, c.eax);  // 000D276F push eax
    CallAt(c, 0x000D17B0, 0x000D2775);  // 000D2770 call 0x000D17B0
    Push(c, c.eax);  // 000D2775 push eax
    CallAt(c, 0x000D0C50, 0x000D277B);  // 000D2776 call 0x000D0C50
    c.esp = c.esp + 0x8u;  // 000D277B add esp, 0x08
    CallAt(c, 0x000D0C40, 0x000D2783);  // 000D277E call 0x000D0C40
    if (c.eax != 0) {  // 000D2785 jz 0x000D27AF
        CallAt(c, 0x000D1730, 0x000D278C);  // 000D2787 call 0x000D1730
        CallAt(c, 0x000D1300, 0x000D2791);  // 000D278C call 0x000D1300
        Push(c, 0x82DFEBu);  // 000D2791 push 0x82DFEB
        c.ecx = 0x920B00u;  // 000D2796 mov ecx, 0x920B00
        CallAt(c, 0x000D0D10, 0x000D27A0);  // 000D279B call 0x000D0D10
        W32(0x920AF4u, 0x0u);  // 000D27A0 mov dword ptr [0x00920AF4], 0x00
        return Jump(c, 0x000D0C40);  // 000D27AA jmp 0x000D0C40
    }
    CallAt(c, 0x000D23D0, 0x000D27B4);  // 000D27AF call 0x000D23D0
    return Jump(c, 0x000D0C40);  // 000D27B4 jmp 0x000D0C40
}

// Func_000D2B19 (000D2B19)
void Func_000D2B19(X86Context& c) {
    c.ecx = c.ecx + 0x1Cu;  // 000D2B19 add ecx, 0x1C
    return Jump(c, 0x000DD6D0);  // 000D2B1C jmp 0x000DD6D0
}

// Func_000D2D46 (000D2D46)
void Func_000D2D46(X86Context& c) {
    c.eax = 0u;  // 000D2D46 xor eax, eax
    return Ret(c, 0x8);  // 000D2D48 ret 0x08
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000D0F10) { decomp::exact::Save_GetNextMemoryUnit(ctx); }
DECOMP_FUNC(000D1440) { decomp::exact::Save_EnumMemoryUnits(ctx); }
DECOMP_FUNC(000D1570) { decomp::exact::Save_GetProgressFraction(ctx); }
DECOMP_FUNC(000D16A0) { decomp::exact::Save_MountDevice(ctx); }
DECOMP_FUNC(000D1730) { decomp::exact::Save_UnmountDevice(ctx); }
DECOMP_FUNC(000D18E0) { decomp::exact::Save_OpenFile(ctx); }
DECOMP_FUNC(000D19E0) { decomp::exact::Func_000D19E0(ctx); }
DECOMP_FUNC(000D1E10) { decomp::exact::Save_ClustersForSize(ctx); }
DECOMP_FUNC(000D1EC0) { decomp::exact::Save_GetClusterSize(ctx); }
DECOMP_FUNC(000D2090) { decomp::exact::Save_StartAsyncWrite(ctx); }
DECOMP_FUNC(000D21C0) { decomp::exact::Save_WriteFile(ctx); }
DECOMP_FUNC(000D22E0) { decomp::exact::Save_ReadFile(ctx); }
DECOMP_FUNC(000D23D0) { decomp::exact::Save_StartFileOp(ctx); }
DECOMP_FUNC(000D24A0) { decomp::exact::Save_Update(ctx); }
DECOMP_FUNC(000D2620) { decomp::exact::Save_BeginWrite(ctx); }
DECOMP_FUNC(000D26F0) { decomp::exact::Save_BeginRead(ctx); }
DECOMP_FUNC(000D2B19) { decomp::exact::Func_000D2B19(ctx); }
DECOMP_FUNC(000D2D46) { decomp::exact::Func_000D2D46(ctx); }
