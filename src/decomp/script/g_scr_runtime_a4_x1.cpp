// script/g_scr_runtime: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Scr_ThreadHandleIsValid (002F6270)
// whether the handle names a live thread
void Scr_ThreadHandleIsValid(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6270 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6274 mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 002F6276 and eax, 0xFF
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_002F629E;  // 002F6280 jnl 0x002F629E
    c.edx = R32(c.eax * 8 + 0x8DD22Cu);  // 002F6282 mov edx, [eax*8+0x8DD22C]
    c.ecx = c.ecx >> 8u;  // 002F6289 shr ecx, 0x08
    if (c.ecx != c.edx) goto loc_002F629E;  // 002F628E jnz 0x002F629E
    c.ecx = R32(c.eax * 8 + 0x8DD228u);  // 002F6290 mov ecx, [eax*8+0x8DD228]
    if (c.ecx == 0) goto loc_002F629E;  // 002F6299 jz 0x002F629E
    SetLow8(c.eax, 0x1u);  // 002F629B mov al, 0x01
    return Ret(c);  // 002F629D ret
loc_002F629E:
    SetLow8(c.eax, 0u);  // 002F629E xor al, al
    return Ret(c);  // 002F62A0 ret
}

// ScriptStringRep_Release (0011D5B0)
// a rep let go (ecx). eax as the code leaves it
void ScriptStringRep_Release(X86Context& c) {
    W16(c.ecx + 0x4u, uint16_t(uint32_t(R16(c.ecx + 0x4u)) - 1u));  // 0011D5B0 dec word ptr [ecx+0x04]
    if (int16_t(uint32_t(R16(c.ecx + 0x4u))) <= int16_t(0x0u)) {  // 0011D5B9 jnle 0x0011D5C2
        Push(c, c.ecx);  // 0011D5BB push ecx
        CallAt(c, 0x002F5E10, 0x0011D5C1);  // 0011D5BC call 0x002F5E10
        c.ecx = Pop(c);  // 0011D5C1 pop ecx
    }
    return Ret(c);  // 0011D5C2 ret
}

// ScriptString_Assign (0011D600)
// a string (ecx) assigned another: the other's rep shared, then the old one let go; returns the string
void ScriptString_Assign(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0011D600 push esi
    c.esi = c.ecx;  // 0011D601 mov esi, ecx
    c.ecx = R32(c.esp + 0x8u);  // 0011D603 mov ecx, [esp+0x08]
    c.ecx = R32(c.ecx);  // 0011D607 mov ecx, [ecx]
    ua = c.ecx;
    c.eax = R32(c.esi);  // 0011D60B mov eax, [esi]
    W32(c.esi, c.ecx);  // 0011D60D mov [esi], ecx
    if (ua != 0) {  // 0011D60F jz 0x0011D615
        W16(c.ecx + 0x4u, uint16_t(uint32_t(R16(c.ecx + 0x4u)) + 1u));  // 0011D611 inc word ptr [ecx+0x04]
    }
    if (c.eax == 0) goto loc_0011D62D;  // 0011D617 jz 0x0011D62D
    W16(c.eax + 0x4u, uint16_t(uint32_t(R16(c.eax + 0x4u)) - 1u));  // 0011D619 dec word ptr [eax+0x04]
    if (int16_t(uint32_t(R16(c.eax + 0x4u))) > int16_t(0x0u)) goto loc_0011D62D;  // 0011D622 jnle 0x0011D62D
    Push(c, c.eax);  // 0011D624 push eax
    CallAt(c, 0x002F5E10, 0x0011D62A);  // 0011D625 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011D62A add esp, 0x04
loc_0011D62D:
    c.eax = c.esi;  // 0011D62D mov eax, esi
    c.esi = Pop(c);  // 0011D62F pop esi
    return Ret(c, 0x4);  // 0011D630 ret 0x04
}

// ScriptString_Release (0011D640)
// a string (ecx) let go of its rep (the string itself kept). eax as the code leaves it
void ScriptString_Release(X86Context& c) {
    c.eax = R32(c.ecx);  // 0011D640 mov eax, [ecx]
    if (c.eax == 0) goto loc_0011D658;  // 0011D644 jz 0x0011D658
    W16(c.eax + 0x4u, uint16_t(uint32_t(R16(c.eax + 0x4u)) - 1u));  // 0011D646 dec word ptr [eax+0x04]
    if (int16_t(uint32_t(R16(c.eax + 0x4u))) > int16_t(0x0u)) goto loc_0011D658;  // 0011D64F jnle 0x0011D658
    Push(c, c.eax);  // 0011D651 push eax
    CallAt(c, 0x002F5E10, 0x0011D657);  // 0011D652 call 0x002F5E10
    c.ecx = Pop(c);  // 0011D657 pop ecx
loc_0011D658:
    return Ret(c);  // 0011D658 ret
}

// ScriptString_Clear (0011D660)
// a string (ecx) emptied: a shared rep let go (the string left without one), one of its own cut to no text. eax as the
// code leaves it
void ScriptString_Clear(X86Context& c) {
    Push(c, c.esi);  // 0011D660 push esi
    c.esi = c.ecx;  // 0011D661 mov esi, ecx
    c.eax = R32(c.esi);  // 0011D663 mov eax, [esi]
    if (c.eax != 0) {  // 0011D667 jz 0x0011D698
        if (int16_t(uint32_t(R16(c.eax + 0x4u))) > int16_t(0x1u)) {  // 0011D66E jle 0x0011D68C
            W16(c.eax + 0x4u, uint16_t(uint32_t(R16(c.eax + 0x4u)) - 1u));  // 0011D670 dec word ptr [eax+0x04]
            if (int16_t(uint32_t(R16(c.eax + 0x4u))) <= int16_t(0x0u)) {  // 0011D679 jnle 0x0011D684
                Push(c, c.eax);  // 0011D67B push eax
                CallAt(c, 0x002F5E10, 0x0011D681);  // 0011D67C call 0x002F5E10
                c.esp = c.esp + 0x4u;  // 0011D681 add esp, 0x04
            }
            W32(c.esi, 0x0u);  // 0011D684 mov dword ptr [esi], 0x00
            c.esi = Pop(c);  // 0011D68A pop esi
            return Ret(c);  // 0011D68B ret
        }
        W8(c.eax + 0x6u, uint8_t(0x0u));  // 0011D68C mov byte ptr [eax+0x06], 0x00
        c.eax = R32(c.esi);  // 0011D690 mov eax, [esi]
        W16(c.eax + 0x2u, uint16_t(0x0u));  // 0011D692 mov word ptr [eax+0x02], 0x00
    }
    c.esi = Pop(c);  // 0011D698 pop esi
    return Ret(c);  // 0011D699 ret
}

// HashMap_Insert_2 (0017E680): HashMap_Insert of one value type (resize 0x0017DC30, size check 0x0017D8D0, node 0x0017BC40)
void HashMap_Insert_2(X86Context& c) {
    uint32_t fa = 0, fb = 0;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0017E680 push ecx
    Push(c, c.ebx);  // 0017E681 push ebx
    Push(c, c.ebp);  // 0017E682 push ebp
    Push(c, c.esi);  // 0017E683 push esi
    c.esi = c.ecx;  // 0017E684 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0017E686 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0017E689 push edi
    c.edi = R32(c.esi + 0x24u);  // 0017E68A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0017E68D shr eax, 0x02
    if (c.edi > c.eax) goto loc_0017E7E9;  // 0017E692 jnbe 0x0017E7E9
    c.edx = R32(c.esi + 0x14u);  // 0017E698 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0017E69D lea ecx, [esi+0x10]
    if (ua == 0) {  // 0017E6A0 jnz 0x0017E6A6
        c.eax = 0u;  // 0017E6A2 xor eax, eax
        goto loc_0017E6AE;  // 0017E6A4 jmp 0x0017E6AE
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017E6A6 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017E6A9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017E6AB sar eax, 0x02
loc_0017E6AE:
    c.eax = c.eax - 1u;  // 0017E6AE dec eax
    if (c.eax > c.edi) goto loc_0017E6DC;  // 0017E6B1 jnbe 0x0017E6DC
    c.edx = R32(c.ecx + 0x4u);  // 0017E6B3 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0017E6B8 jnz 0x0017E6BE
        c.eax = 0u;  // 0017E6BA xor eax, eax
        goto loc_0017E6C6;  // 0017E6BC jmp 0x0017E6C6
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017E6BE mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017E6C1 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017E6C3 sar eax, 0x02
loc_0017E6C6:
    c.edx = R32(c.esi + 0x8u);  // 0017E6C6 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 0017E6C9 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0017E6CD mov [esi+0x20], eax
    Push(c, c.edx);  // 0017E6D0 push edx
    c.eax = c.eax + 0x2u;  // 0017E6D1 add eax, 0x02
    Push(c, c.eax);  // 0017E6D4 push eax
    CallAt(c, 0x0017DC30, 0x0017E6DA);  // 0017E6D5 call 0x0017DC30
    goto loc_0017E6EA;  // 0017E6DA jmp 0x0017E6EA
loc_0017E6DC:
    c.eax = R32(c.esi + 0x20u);  // 0017E6DC mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0017E6EA;  // 0017E6E1 jnb 0x0017E6EA
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 0017E6E3 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 0017E6E7 mov [esi+0x20], ecx
loc_0017E6EA:
    c.eax = R32(c.esi + 0x20u);  // 0017E6EA mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0017E6ED mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 0017E6F0 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 0017E6F3 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 0017E6F5 sub edx, eax
    c.edx = c.edx - 1u;  // 0017E6F7 dec edx
    c.ebx = c.edx * 4;  // 0017E6F8 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0017E6FF mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 0017E702 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 0017E708 mov [esp+0x10], edx
    if (ua == ub) goto loc_0017E7E6;  // 0017E70C jz 0x0017E7E6
loc_0017E712:
    c.eax = R32(c.edi + 0x8u);  // 0017E712 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 0017E715 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0017E718 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0017E71D and eax, ebp
    if (c.eax == c.edx) {  // 0017E721 jnz 0x0017E72A
        c.edi = R32(c.edi);  // 0017E723 mov edi, [edi]
        goto loc_0017E7CC;  // 0017E725 jmp 0x0017E7CC
    }
    c.ebp = R32(c.edi);  // 0017E72A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0017E7A2;  // 0017E72F jz 0x0017E7A2
    c.ecx = R32(c.esi + 0x14u);  // 0017E731 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 0017E734 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 0017E738 mov eax, edx
    if (ua != ub) goto loc_0017E75A;  // 0017E73A jnz 0x0017E75A
    // 0017E73C lea esp, [esp] (filler)
loc_0017E740:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 0017E742 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 0017E745 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 0017E748 mov [ecx], ebp
    if (ua == 0) goto loc_0017E75A;  // 0017E74A jz 0x0017E75A
    c.ecx = R32(c.esi + 0x14u);  // 0017E74C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0017E74F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 0017E750 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 0017E755 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_0017E740;  // 0017E758 jz 0x0017E740
loc_0017E75A:
    c.ebx = R32(c.esi + 0x8u);  // 0017E75A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0017E75D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 0017E762 jz 0x0017E76F
        Push(c, 0x0u);  // 0017E764 push 0x00
        CallAt(c, 0x0017D8D0, 0x0017E76B);  // 0017E766 call 0x0017D8D0
        c.edx = R32(c.esp + 0x10u);  // 0017E76B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0017E76F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 0017E772 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 0017E774 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 0017E777 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 0017E779 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0017E77C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0017E77E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 0017E781 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 0017E784 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 0017E787 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0017E78A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0017E78D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 0017E790 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 0017E793 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 0017E796 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 0017E799 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0017E79C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 0017E7A0 mov [ecx], eax
loc_0017E7A2:
    c.eax = R32(c.esi + 0x24u);  // 0017E7A2 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_0017E7C5;  // 0017E7A7 jnb 0x0017E7C5
    // 0017E7A9 lea esp, [esp] (filler)
loc_0017E7B0:
    c.ecx = R32(c.esi + 0x14u);  // 0017E7B0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 0017E7B3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 0017E7B9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_0017E7C5;  // 0017E7BC jnz 0x0017E7C5
    c.eax = c.eax - 1u;  // 0017E7BE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 0017E7C1 mov [ecx], edi
    if (ua < ub) goto loc_0017E7B0;  // 0017E7C3 jb 0x0017E7B0
loc_0017E7C5:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0017E7E6;  // 0017E7C8 jz 0x0017E7E6
    c.edi = c.ebp;  // 0017E7CA mov edi, ebp
loc_0017E7CC:
    c.eax = R32(c.esi + 0x14u);  // 0017E7CC mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0017E7CF lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 0017E7D6 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0017E7DC lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_0017E712;  // 0017E7E0 jnz 0x0017E712
loc_0017E7E6:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 0017E7E6 inc [esi+0x24]
loc_0017E7E9:
    c.ebp = R32(c.esp + 0x1Cu);  // 0017E7E9 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0017E7ED mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 0017E7F0 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 0017E7F3 mov edi, [esi+0x24]
    c.eax = c.edx;  // 0017E7F6 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0017E7F8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0017E7FD and eax, ecx
    if (c.edi <= c.eax) {  // 0017E801 jnbe 0x0017E80C
        c.ecx = c.ecx >> 1u;  // 0017E803 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0017E805 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 0017E808 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0017E80A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0017E80C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0017E80F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 0017E816 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0017E81A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0017E81E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_0017E839;  // 0017E823 jz 0x0017E839
loc_0017E825:
    c.edi = R32(c.edi + 0x4u);  // 0017E825 mov edi, [edi+0x04]
    fa = R32(c.edi + 0x8u); fb = c.edx;  // 0017E828 cmp [edi+0x08], edx
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_0017E8A9;  // 0017E82B jbe 0x0017E8A9
    c.eax = R32(c.esi + 0x14u);  // 0017E82D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0017E830 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0017E833 add eax, ebx
    if (c.edi != c.ecx) goto loc_0017E825;  // 0017E837 jnz 0x0017E825
loc_0017E839:
    c.edx = R32(c.edi + 0x4u);  // 0017E839 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0017E83C push ebp
    Push(c, c.edx);  // 0017E83D push edx
    c.ecx = c.esi + 0x4u;  // 0017E83E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 0017E841 push edi
    CallAt(c, 0x0017BC40, 0x0017E847);  // 0017E842 call 0x0017BC40
    Push(c, 0x1u);  // 0017E847 push 0x01
    c.ecx = c.esi + 0x4u;  // 0017E849 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0017E84C mov ebp, eax
    CallAt(c, 0x0017D8D0, 0x0017E853);  // 0017E84E call 0x0017D8D0
    W32(c.edi + 0x4u, c.ebp);  // 0017E853 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 0017E856 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 0017E859 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0017E85B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0017E85E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 0017E861 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 0017E864 add eax, ebx
    if (c.edi != c.edx) goto loc_0017E897;  // 0017E868 jnz 0x0017E897
    // 0017E86A lea ebx, [ebx] (filler)
loc_0017E870:
    c.eax = R32(c.esi + 0x14u);  // 0017E870 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 0017E873 add eax, ebx
    W32(c.eax, c.ecx);  // 0017E875 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 0017E877 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_0017E897;  // 0017E87D jz 0x0017E897
    c.eax = c.eax - 1u;  // 0017E87F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 0017E880 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 0017E884 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0017E88B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0017E88E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0017E891 add eax, ebx
    if (c.edi == c.edx) goto loc_0017E870;  // 0017E895 jz 0x0017E870
loc_0017E897:
    c.eax = R32(c.esp + 0x18u);  // 0017E897 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0017E89B pop edi
    c.esi = Pop(c);  // 0017E89C pop esi
    c.ebp = Pop(c);  // 0017E89D pop ebp
    W32(c.eax, c.ecx);  // 0017E89E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 0017E8A0 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 0017E8A4 pop ebx
    c.ecx = Pop(c);  // 0017E8A5 pop ecx
    return Ret(c, 0x8);  // 0017E8A6 ret 0x08
loc_0017E8A9:
    if (fa >= fb) goto loc_0017E8AF;  // 0017E8A9 jnb 0x0017E8AF
    c.edi = R32(c.edi);  // 0017E8AB mov edi, [edi]
    goto loc_0017E839;  // 0017E8AD jmp 0x0017E839
loc_0017E8AF:
    c.eax = R32(c.esp + 0x18u);  // 0017E8AF mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 0017E8B3 mov [eax], edi
    c.edi = Pop(c);  // 0017E8B5 pop edi
    c.esi = Pop(c);  // 0017E8B6 pop esi
    c.ebp = Pop(c);  // 0017E8B7 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 0017E8B8 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0017E8BC pop ebx
    c.ecx = Pop(c);  // 0017E8BD pop ecx
    return Ret(c, 0x8);  // 0017E8BE ret 0x08
}

// NodeList_Purge (002040A0)
// NodeList_Purge (ebx the list: a count +0, the first node +4, the end node +8): each node (next +0, previous +4) with
// its done flag (+0x10) is unlinked and counted off; the others are updated by 0x203280 (eax the node). The walk
// stops at the node before the last
void NodeList_Purge(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 002040A0 sub esp, 0x08
    Push(c, c.esi);  // 002040A3 push esi
    Push(c, c.edi);  // 002040A4 push edi
    c.edi = R32(c.ebx + 0x4u);  // 002040A5 mov edi, [ebx+0x04]
    if (c.edi != 0) {  // 002040AA jz 0x002040B0
        c.esi = R32(c.edi);  // 002040AC mov esi, [edi]
        goto loc_002040B2;  // 002040AE jmp 0x002040B2
    }
    c.esi = 0u;  // 002040B0 xor esi, esi
loc_002040B2:
    c.eax = c.ebx + 0x8u;  // 002040B2 lea eax, [ebx+0x08]
    if (c.edi == c.eax) goto loc_002040F3;  // 002040B7 jz 0x002040F3
    if (c.esi == 0) goto loc_002040F3;  // 002040BB jz 0x002040F3
    // 002040BD lea ecx, [ecx] (filler)
loc_002040C0:
    ua = c.esi;
    c.eax = c.edi;  // 002040C2 mov eax, edi
    c.ecx = c.esi;  // 002040C4 mov ecx, esi
    if (ua != 0) {  // 002040C6 jz 0x002040CC
        c.edi = c.esi;  // 002040C8 mov edi, esi
        c.esi = R32(c.esi);  // 002040CA mov esi, [esi]
    }
    W32(c.esp + 0xCu, c.ecx);  // 002040CC mov [esp+0x0C], ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x10u)));  // 002040D0 mov cl, byte ptr [eax+0x10]
    if ((c.ecx & 0xFF) != 0) {  // 002040D5 jz 0x002040EA
        c.ecx = R32(c.eax);  // 002040D7 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 002040D9 mov edx, [eax+0x04]
        W32(c.ecx + 0x4u, c.edx);  // 002040DC mov [ecx+0x04], edx
        c.ecx = R32(c.eax + 0x4u);  // 002040DF mov ecx, [eax+0x04]
        c.edx = R32(c.eax);  // 002040E2 mov edx, [eax]
        W32(c.ecx, c.edx);  // 002040E4 mov [ecx], edx
        W32(c.ebx, R32(c.ebx) - 1u);  // 002040E6 dec [ebx]
        goto loc_002040EF;  // 002040E8 jmp 0x002040EF
    }
    CallAt(c, 0x00203280, 0x002040EF);  // 002040EA call 0x00203280
loc_002040EF:
    if (c.esi != 0) goto loc_002040C0;  // 002040F1 jnz 0x002040C0
loc_002040F3:
    c.edi = Pop(c);  // 002040F3 pop edi
    c.esi = Pop(c);  // 002040F4 pop esi
    c.esp = c.esp + 0x8u;  // 002040F5 add esp, 0x08
    return Ret(c);  // 002040F8 ret
}

// Scr_MakeNamedString (002547D0): the name (esi) hashed (Com_HashKeyNoCase) and, when it is a name, added to the
// name map (NameMap_Insert); the hash stored at edi, which is returned (in: ESI, EDI)
void Scr_MakeNamedString(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 002547D0 push ebx
    c.edx = c.esi;  // 002547D1 mov edx, esi
    CallAt(c, 0x00292FE0, 0x002547D8);  // 002547D3 call 0x00292FE0
    ua = c.esi;
    c.ebx = c.eax;  // 002547DA mov ebx, eax
    if (ua != 0) {  // 002547DC jz 0x002547EE
        Push(c, c.esi);  // 002547DE push esi
        CallAt(c, 0x002F5470, 0x002547E4);  // 002547DF call 0x002F5470
        Push(c, c.esi);  // 002547E4 push esi
        Push(c, c.eax);  // 002547E5 push eax
        CallAt(c, 0x00300B30, 0x002547EB);  // 002547E6 call 0x00300B30
        c.esp = c.esp + 0xCu;  // 002547EB add esp, 0x0C
    }
    W32(c.edi, c.ebx);  // 002547EE mov [edi], ebx
    c.eax = c.edi;  // 002547F0 mov eax, edi
    c.ebx = Pop(c);  // 002547F2 pop ebx
    return Ret(c);  // 002547F3 ret
}

// Scr_GetEntityByHandle (002B6C20): the entity of handle (argument: number in the low 12 bits, serial above) in the
// 512-slot table 0x962860, 0 when stale (ret 4)
void Scr_GetEntityByHandle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 002B6C20 mov edx, [esp+0x04]
    c.ecx = c.edx;  // 002B6C24 mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 002B6C26 and ecx, 0xFFF
    c.eax = 0u;  // 002B6C2C xor eax, eax
    if (int32_t(c.ecx) >= int32_t(0x200u)) goto loc_002B6C4D;  // 002B6C34 jnl 0x002B6C4D
    Push(c, c.esi);  // 002B6C36 push esi
    c.esi = R32(c.ecx * 8 + 0x962864u);  // 002B6C37 mov esi, [ecx*8+0x962864]
    c.edx = c.edx >> 12u;  // 002B6C3E shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 002B6C43 pop esi
    if (ua != ub) goto loc_002B6C4D;  // 002B6C44 jnz 0x002B6C4D
    c.eax = R32(c.ecx * 8 + 0x962860u);  // 002B6C46 mov eax, [ecx*8+0x962860]
loc_002B6C4D:
    return Ret(c, 0x4);  // 002B6C4D ret 0x04
}

// Scr_GetEntityByHandle2 (002B6C50): the same (a second copy) (ret 4)
void Scr_GetEntityByHandle2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 002B6C50 mov edx, [esp+0x04]
    c.ecx = c.edx;  // 002B6C54 mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 002B6C56 and ecx, 0xFFF
    c.eax = 0u;  // 002B6C5C xor eax, eax
    if (int32_t(c.ecx) >= int32_t(0x200u)) goto loc_002B6C7D;  // 002B6C64 jnl 0x002B6C7D
    Push(c, c.esi);  // 002B6C66 push esi
    c.esi = R32(c.ecx * 8 + 0x962864u);  // 002B6C67 mov esi, [ecx*8+0x962864]
    c.edx = c.edx >> 12u;  // 002B6C6E shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 002B6C73 pop esi
    if (ua != ub) goto loc_002B6C7D;  // 002B6C74 jnz 0x002B6C7D
    c.eax = R32(c.ecx * 8 + 0x962860u);  // 002B6C76 mov eax, [ecx*8+0x962860]
loc_002B6C7D:
    return Ret(c, 0x4);  // 002B6C7D ret 0x04
}

// Scr_ClearStringSets (002C5AC0): (EBX object): its string map emptied, and with a zero argument its string arrays
// freed and its string sets reset (in: EBX)
void Scr_ClearStringSets(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ebx + 0x7Cu);  // 002C5AC0 mov eax, [ebx+0x7C]
    c.ecx = R32(c.eax + 0x4u);  // 002C5AC3 mov ecx, [eax+0x04]
    Push(c, c.ebp);  // 002C5AC6 push ebp
    Push(c, c.esi);  // 002C5AC7 push esi
    c.esi = c.ebx + 0x78u;  // 002C5AC8 lea esi, [ebx+0x78]
    Push(c, c.ecx);  // 002C5ACB push ecx
    c.ecx = c.esi;  // 002C5ACC mov ecx, esi
    CallAt(c, 0x000200D0, 0x002C5AD3);  // 002C5ACE call 0x000200D0
    c.eax = R32(c.esi + 0x4u);  // 002C5AD3 mov eax, [esi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 002C5AD6 mov [eax+0x04], eax
    c.eax = R32(c.esi + 0x4u);  // 002C5AD9 mov eax, [esi+0x04]
    c.ebp = 0u;  // 002C5ADC xor ebp, ebp
    W32(c.esi + 0x8u, c.ebp);  // 002C5ADE mov [esi+0x08], ebp
    W32(c.eax, c.eax);  // 002C5AE1 mov [eax], eax
    ua = R32(c.esp + 0xCu); ub = c.ebp;
    c.esi = R32(c.esi + 0x4u);  // 002C5AE7 mov esi, [esi+0x04]
    W32(c.esi + 0x8u, c.esi);  // 002C5AEA mov [esi+0x08], esi
    if (ua == ub) {  // 002C5AED jnz 0x002C5B57
        c.eax = R32(c.ebx + 0x8Cu);  // 002C5AEF mov eax, [ebx+0x8C]
        if (c.eax != c.ebp) {  // 002C5AF7 jz 0x002C5B1A
            c.edx = R32(c.esp + 0xCu);  // 002C5AF9 mov edx, [esp+0x0C]
            Push(c, c.edi);  // 002C5AFD push edi
            c.edi = R32(c.ebx + 0x90u);  // 002C5AFE mov edi, [ebx+0x90]
            Push(c, c.edx);  // 002C5B04 push edx
            CallAt(c, 0x00023510, 0x002C5B0A);  // 002C5B05 call 0x00023510
            c.eax = R32(c.ebx + 0x8Cu);  // 002C5B0A mov eax, [ebx+0x8C]
            Push(c, c.eax);  // 002C5B10 push eax
            CallAt(c, 0x000428D0, 0x002C5B16);  // 002C5B11 call 0x000428D0
            c.esp = c.esp + 0x8u;  // 002C5B16 add esp, 0x08
            c.edi = Pop(c);  // 002C5B19 pop edi
        }
        W32(c.ebx + 0x8Cu, c.ebp);  // 002C5B1A mov [ebx+0x8C], ebp
        W32(c.ebx + 0x90u, c.ebp);  // 002C5B20 mov [ebx+0x90], ebp
        W32(c.ebx + 0x94u, c.ebp);  // 002C5B26 mov [ebx+0x94], ebp
        c.ecx = R32(c.ebx + 0x9Cu);  // 002C5B2C mov ecx, [ebx+0x9C]
        c.edx = R32(c.ecx + 0x4u);  // 002C5B32 mov edx, [ecx+0x04]
        c.esi = c.ebx + 0x98u;  // 002C5B35 lea esi, [ebx+0x98]
        Push(c, c.edx);  // 002C5B3B push edx
        c.ecx = c.esi;  // 002C5B3C mov ecx, esi
        CallAt(c, 0x00020610, 0x002C5B43);  // 002C5B3E call 0x00020610
        c.eax = R32(c.esi + 0x4u);  // 002C5B43 mov eax, [esi+0x04]
        W32(c.eax + 0x4u, c.eax);  // 002C5B46 mov [eax+0x04], eax
        c.eax = R32(c.esi + 0x4u);  // 002C5B49 mov eax, [esi+0x04]
        W32(c.esi + 0x8u, c.ebp);  // 002C5B4C mov [esi+0x08], ebp
        W32(c.eax, c.eax);  // 002C5B4F mov [eax], eax
        c.esi = R32(c.esi + 0x4u);  // 002C5B51 mov esi, [esi+0x04]
        W32(c.esi + 0x8u, c.esi);  // 002C5B54 mov [esi+0x08], esi
    }
    Push(c, c.ebp);  // 002C5B57 push ebp
    Push(c, 0x82DFEBu);  // 002C5B58 push 0x82DFEB
    c.ecx = c.ebx + 0x4u;  // 002C5B5D lea ecx, [ebx+0x04]
    W32(c.ebx, c.ebp);  // 002C5B60 mov [ebx], ebp
    CallAt(c, 0x00015920, 0x002C5B67);  // 002C5B62 call 0x00015920
    Push(c, c.ebp);  // 002C5B67 push ebp
    Push(c, 0x82DFEBu);  // 002C5B68 push 0x82DFEB
    c.ecx = c.ebx + 0x20u;  // 002C5B6D lea ecx, [ebx+0x20]
    CallAt(c, 0x00015920, 0x002C5B75);  // 002C5B70 call 0x00015920
    c.esi = Pop(c);  // 002C5B75 pop esi
    c.ebp = Pop(c);  // 002C5B76 pop ebp
    return Ret(c, 0x4);  // 002C5B77 ret 0x04
}

// Scr_EntitySetFlag400 (002FA730)
// Scr_EntitySetFlag400 (handle): the entity's flags (+0x2a4) get 0x400, when the handle is live
void Scr_EntitySetFlag400(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA730 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA734 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA736 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA765;  // 002FA740 jnl 0x002FA765
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA742 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA749 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA765;  // 002FA74E jnz 0x002FA765
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA750 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA765;  // 002FA759 jz 0x002FA765
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) | 0x400u);  // 002FA75B or dword ptr [eax+0x2A4], 0x400
loc_002FA765:
    return Ret(c);  // 002FA765 ret
}

// Scr_EntityByHandleTail (002FABF0)
// Scr_EntityByHandleTail (handle, ...): the handle's entity passed on in eax to 0x2b7900 (a tail jump)
void Scr_EntityByHandleTail(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FABF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FABF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FABF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FAC20;  // 002FAC00 jnl 0x002FAC20
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAC02 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAC09 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FAC20;  // 002FAC0E jnz 0x002FAC20
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FAC10 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FAC20;  // 002FAC19 jz 0x002FAC20
    return Jump(c, 0x002B7900);  // 002FAC1B jmp 0x002B7900
loc_002FAC20:
    return Ret(c);  // 002FAC20 ret
}

// Scr_EntityHasPhysics (002FAD70)
// Scr_EntityHasPhysics (handle): 1 when the handle is live and its entity has a physics body (+0x244), else 0
void Scr_EntityHasPhysics(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FAD70 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FAD74 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FAD76 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FADAB;  // 002FAD80 jnl 0x002FADAB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAD82 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAD89 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FADAB;  // 002FAD8E jnz 0x002FADAB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FAD90 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FADAB;  // 002FAD99 jz 0x002FADAB
    c.ecx = R32(c.eax + 0x244u);  // 002FAD9B mov ecx, [eax+0x244]
    if (c.ecx == 0) goto loc_002FADAB;  // 002FADA3 jz 0x002FADAB
    c.eax = 0x1u;  // 002FADA5 mov eax, 0x01
    return Ret(c);  // 002FADAA ret
loc_002FADAB:
    c.eax = 0u;  // 002FADAB xor eax, eax
    return Ret(c);  // 002FADAD ret
}

// Scr_EntityIsActive (002FAE30)
// Scr_EntityIsActive (handle): for a live handle's entity, with an actor (+0x240) whether its +0x2d0 is set,
// without one whether its +0x350 is above 0
void Scr_EntityIsActive(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FAE30 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FAE34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FAE36 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FAE7F;  // 002FAE40 jnl 0x002FAE7F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAE42 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAE49 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FAE7F;  // 002FAE4E jnz 0x002FAE7F
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FAE50 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FAE7F;  // 002FAE59 jz 0x002FAE7F
    c.ecx = R32(c.eax + 0x240u);  // 002FAE5B mov ecx, [eax+0x240]
    if (c.ecx == 0) goto loc_002FAE75;  // 002FAE63 jz 0x002FAE75
    c.eax = R32(c.ecx + 0x2D0u);  // 002FAE65 mov eax, [ecx+0x2D0]
    if (c.eax == 0) goto loc_002FAE7F;  // 002FAE6D jz 0x002FAE7F
loc_002FAE6F:
    c.eax = 0x1u;  // 002FAE6F mov eax, 0x01
    return Ret(c);  // 002FAE74 ret
loc_002FAE75:
    c.ecx = R32(c.eax + 0x350u);  // 002FAE75 mov ecx, [eax+0x350]
    if (int32_t(c.ecx) > 0) goto loc_002FAE6F;  // 002FAE7D jnle 0x002FAE6F
loc_002FAE7F:
    c.eax = 0u;  // 002FAE7F xor eax, eax
    return Ret(c);  // 002FAE81 ret
}

// Scr_EntityHandleIsValid (002FAE90)
// whether the handle names a live entity
void Scr_EntityHandleIsValid(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FAE90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FAE94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FAE96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FAEBB;  // 002FAEA0 jnl 0x002FAEBB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAEA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAEA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FAEBB;  // 002FAEAE jnz 0x002FAEBB
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 002FAEB0 mov ecx, [eax*8+0x97A968]
    if (c.ecx != 0) goto loc_002FAEBE;  // 002FAEB9 jnz 0x002FAEBE
loc_002FAEBB:
    c.eax = 0u;  // 002FAEBB xor eax, eax
    return Ret(c);  // 002FAEBD ret
loc_002FAEBE:
    c.eax = 0x1u;  // 002FAEBE mov eax, 0x01
    return Ret(c);  // 002FAEC3 ret
}

// Scr_StringTableLookup (002FAF40)
// Scr_StringTableLookup (a, b, c): the two strings' texts copied into script strings (one over b's argument), looked
// up (0x2b9c00 in the string table 0x95f4f4 with c), both freed. Returns the lookup's result
void Scr_StringTableLookup(X86Context& c) {
    Push(c, c.ecx);  // 002FAF40 push ecx
    c.eax = R32(c.esp + 0xCu);  // 002FAF41 mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 002FAF45 mov eax, [eax]
    if (c.eax != 0) {  // 002FAF49 jz 0x002FAF50
        c.eax = c.eax + 0x6u;  // 002FAF4B add eax, 0x06
        goto loc_002FAF52;  // 002FAF4E jmp 0x002FAF52
    }
    c.eax = 0u;  // 002FAF50 xor eax, eax
loc_002FAF52:
    Push(c, c.eax);  // 002FAF52 push eax
    c.ecx = c.esp + 0x4u;  // 002FAF53 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x002FAF5C);  // 002FAF57 call 0x0011EB50
    c.ecx = R32(c.esp + 0x8u);  // 002FAF5C mov ecx, [esp+0x08]
    c.eax = R32(c.ecx);  // 002FAF60 mov eax, [ecx]
    if (c.eax != 0) {  // 002FAF64 jz 0x002FAF6B
        c.eax = c.eax + 0x6u;  // 002FAF66 add eax, 0x06
        goto loc_002FAF6D;  // 002FAF69 jmp 0x002FAF6D
    }
    c.eax = 0u;  // 002FAF6B xor eax, eax
loc_002FAF6D:
    Push(c, c.esi);  // 002FAF6D push esi
    Push(c, c.eax);  // 002FAF6E push eax
    c.ecx = c.esp + 0x14u;  // 002FAF6F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x002FAF78);  // 002FAF73 call 0x0011EB50
    c.edx = R32(c.esp + 0x14u);  // 002FAF78 mov edx, [esp+0x14]
    c.ecx = R32(0x95F4F4u);  // 002FAF7C mov ecx, [0x0095F4F4]
    Push(c, c.edx);  // 002FAF82 push edx
    c.eax = c.esp + 0x14u;  // 002FAF83 lea eax, [esp+0x14]
    Push(c, c.eax);  // 002FAF87 push eax
    Push(c, c.ecx);  // 002FAF88 push ecx
    c.eax = c.esp + 0x10u;  // 002FAF89 lea eax, [esp+0x10]
    CallAt(c, 0x002B9C00, 0x002FAF92);  // 002FAF8D call 0x002B9C00
    c.ecx = c.esp + 0x10u;  // 002FAF92 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 002FAF96 mov esi, eax
    CallAt(c, 0x0011D640, 0x002FAF9D);  // 002FAF98 call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 002FAF9D lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x002FAFA6);  // 002FAFA1 call 0x0011D640
    c.eax = c.esi;  // 002FAFA6 mov eax, esi
    c.esi = Pop(c);  // 002FAFA8 pop esi
    c.ecx = Pop(c);  // 002FAFA9 pop ecx
    return Ret(c);  // 002FAFAA ret
}

// ScrField_SetTextFromEntity (002FAFF0)
// ScrField_SetTextFromEntity (object, -, the script string): an object with a model (+0x22c) whose +0x38 has a text
// (+0x48) sets the string from it (0x11dd20, ecx the string)
void ScrField_SetTextFromEntity(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FAFF0 mov eax, [esp+0x04]
    c.eax = R32(c.eax + 0x22Cu);  // 002FAFF4 mov eax, [eax+0x22C]
    if (c.eax == 0) goto loc_002FB012;  // 002FAFFC jz 0x002FB012
    c.eax = R32(c.eax + 0x38u);  // 002FAFFE mov eax, [eax+0x38]
    if (c.eax == 0) goto loc_002FB012;  // 002FB003 jz 0x002FB012
    c.ecx = R32(c.eax + 0x48u);  // 002FB005 mov ecx, [eax+0x48]
    Push(c, c.ecx);  // 002FB008 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 002FB009 mov ecx, [esp+0x10]
    CallAt(c, 0x0011DD20, 0x002FB012);  // 002FB00D call 0x0011DD20
loc_002FB012:
    return Ret(c);  // 002FB012 ret
}

// ScrField_SetNameAt (002FB060)
// ScrField_SetName (entity, _, value holder): the script string at off set from the holder, and its name index
// (0x292fe0 of the text past its 6-byte header, or of none) stored next to it
void ScrField_SetNameAt(X86Context& c) {
    Push(c, c.esi);  // 002FB060 push esi
    c.esi = R32(c.esp + 0x10u);  // 002FB061 mov esi, [esp+0x10]
    Push(c, c.edi);  // 002FB065 push edi
    c.edi = R32(c.esp + 0xCu);  // 002FB066 mov edi, [esp+0x0C]
    Push(c, c.esi);  // 002FB06A push esi
    c.ecx = c.edi + 0x27Cu;  // 002FB06B lea ecx, [edi+0x27C]
    CallAt(c, 0x0011D600, 0x002FB076);  // 002FB071 call 0x0011D600
    c.eax = R32(c.esi);  // 002FB076 mov eax, [esi]
    if (c.eax != 0) {  // 002FB07A jz 0x002FB08D
        c.edx = c.eax + 0x6u;  // 002FB07C lea edx, [eax+0x06]
        CallAt(c, 0x00292FE0, 0x002FB084);  // 002FB07F call 0x00292FE0
        W32(c.edi + 0x280u, c.eax);  // 002FB084 mov [edi+0x280], eax
        c.edi = Pop(c);  // 002FB08A pop edi
        c.esi = Pop(c);  // 002FB08B pop esi
        return Ret(c);  // 002FB08C ret
    }
    c.edx = 0u;  // 002FB08D xor edx, edx
    CallAt(c, 0x00292FE0, 0x002FB094);  // 002FB08F call 0x00292FE0
    W32(c.edi + 0x280u, c.eax);  // 002FB094 mov [edi+0x280], eax
    c.edi = Pop(c);  // 002FB09A pop edi
    c.esi = Pop(c);  // 002FB09B pop esi
    return Ret(c);  // 002FB09C ret
}

// Scr_Alloc (002FB3D0)
// script memory: the small-block heap for sizes up to its largest block size (its last of +0x24 sizes, words at
// +0x28), else (or when it is full) the large heap with the alignment; an int3 when that fails too
void Scr_Alloc(X86Context& c) {
    c.ecx = R32(0x95F4A4u);  // 002FB3D0 mov ecx, [0x0095F4A4]
    c.eax = R32(c.ecx + 0x24u);  // 002FB3D6 mov eax, [ecx+0x24]
    c.eax = c.eax - 1u;  // 002FB3D9 dec eax
    c.edx = 0u;  // 002FB3DA xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 002FB3DE setle dl
    Push(c, c.esi);  // 002FB3E1 push esi
    c.esi = R32(c.esp + 0x8u);  // 002FB3E2 mov esi, [esp+0x08]
    c.edx = c.edx - 1u;  // 002FB3E6 dec edx
    c.eax = c.eax & c.edx;  // 002FB3E7 and eax, edx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2 + 0x28u)))));  // 002FB3E9 movsx eax, word ptr [ecx+eax*2+0x28]
    if (c.esi <= c.eax) {  // 002FB3F0 jnbe 0x002FB3FE
        Push(c, 0x0u);  // 002FB3F2 push 0x00
        Push(c, c.esi);  // 002FB3F4 push esi
        CallAt(c, 0x00044850, 0x002FB3FA);  // 002FB3F5 call 0x00044850
        if (c.eax != 0) goto loc_002FB414;  // 002FB3FC jnz 0x002FB414
    }
    c.ecx = R32(c.esp + 0xCu);  // 002FB3FE mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002FB402 push ecx
    c.ecx = R32(0x95F4A0u);  // 002FB403 mov ecx, [0x0095F4A0]
    Push(c, c.esi);  // 002FB409 push esi
    CallAt(c, 0x00042DE0, 0x002FB40F);  // 002FB40A call 0x00042DE0
    if (c.eax != 0) goto loc_002FB414;  // 002FB411 jnz 0x002FB414
    x86_trap(c, 0x2FB413, "int3");  // 002FB413 int3
loc_002FB414:
    c.esi = Pop(c);  // 002FB414 pop esi
    return Ret(c);  // 002FB415 ret
}

// Scr_PlayLevelAlias (002FB420)
// Scr_PlayLevelSound (alias): the text "0x832338" with the alias appended in a frame string; with a sound list
// (0x95f534 +8) the result's name index (0x292fe0) passed to 0x2b75c0. The frame string freed
void Scr_PlayLevelAlias(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 002FB420 push ecx
    Push(c, c.esi);  // 002FB421 push esi
    Push(c, c.edi);  // 002FB422 push edi
    Push(c, 0x832338u);  // 002FB423 push 0x832338
    c.ecx = c.esp + 0xCu;  // 002FB428 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x002FB431);  // 002FB42C call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 002FB431 mov eax, [esp+0x10]
    Push(c, c.eax);  // 002FB435 push eax
    c.ecx = c.esp + 0xCu;  // 002FB436 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EBC0, 0x002FB43F);  // 002FB43A call 0x0011EBC0
    c.ecx = R32(0x95F534u);  // 002FB43F mov ecx, [0x0095F534]
    c.esi = R32(c.ecx + 0x8u);  // 002FB445 mov esi, [ecx+0x08]
    if (c.esi == 0) goto loc_002FB46A;  // 002FB44A jz 0x002FB46A
    c.eax = R32(c.esp + 0x8u);  // 002FB44C mov eax, [esp+0x08]
    ua = c.eax;
    Push(c, c.ecx);  // 002FB452 push ecx
    c.edi = c.esp;  // 002FB453 mov edi, esp
    if (ua != 0) {  // 002FB455 jz 0x002FB45C
        c.edx = c.eax + 0x6u;  // 002FB457 lea edx, [eax+0x06]
        goto loc_002FB45E;  // 002FB45A jmp 0x002FB45E
    }
    c.edx = 0u;  // 002FB45C xor edx, edx
loc_002FB45E:
    CallAt(c, 0x00292FE0, 0x002FB463);  // 002FB45E call 0x00292FE0
    W32(c.edi, c.eax);  // 002FB463 mov [edi], eax
    CallAt(c, 0x002B75C0, 0x002FB46A);  // 002FB465 call 0x002B75C0
loc_002FB46A:
    c.ecx = c.esp + 0x8u;  // 002FB46A lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x002FB473);  // 002FB46E call 0x0011D640
    c.edi = Pop(c);  // 002FB473 pop edi
    c.esi = Pop(c);  // 002FB474 pop esi
    c.ecx = Pop(c);  // 002FB475 pop ecx
    return Ret(c);  // 002FB476 ret
}

// Scr_NotifyLoaded (002FB480)
// Scr_NotifyLoaded (name): the level entity (the client's +8) notified "loaded_<name>" when there is one
void Scr_NotifyLoaded(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 002FB480 push ecx
    Push(c, c.esi);  // 002FB481 push esi
    Push(c, c.edi);  // 002FB482 push edi
    Push(c, 0x832344u);  // 002FB483 push 0x832344
    c.ecx = c.esp + 0xCu;  // 002FB488 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x002FB491);  // 002FB48C call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 002FB491 mov eax, [esp+0x10]
    Push(c, c.eax);  // 002FB495 push eax
    c.ecx = c.esp + 0xCu;  // 002FB496 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EBC0, 0x002FB49F);  // 002FB49A call 0x0011EBC0
    c.ecx = R32(0x95F534u);  // 002FB49F mov ecx, [0x0095F534]
    c.esi = R32(c.ecx + 0x8u);  // 002FB4A5 mov esi, [ecx+0x08]
    if (c.esi == 0) goto loc_002FB4CA;  // 002FB4AA jz 0x002FB4CA
    c.eax = R32(c.esp + 0x8u);  // 002FB4AC mov eax, [esp+0x08]
    ua = c.eax;
    Push(c, c.ecx);  // 002FB4B2 push ecx
    c.edi = c.esp;  // 002FB4B3 mov edi, esp
    if (ua != 0) {  // 002FB4B5 jz 0x002FB4BC
        c.edx = c.eax + 0x6u;  // 002FB4B7 lea edx, [eax+0x06]
        goto loc_002FB4BE;  // 002FB4BA jmp 0x002FB4BE
    }
    c.edx = 0u;  // 002FB4BC xor edx, edx
loc_002FB4BE:
    CallAt(c, 0x00292FE0, 0x002FB4C3);  // 002FB4BE call 0x00292FE0
    W32(c.edi, c.eax);  // 002FB4C3 mov [edi], eax
    CallAt(c, 0x002B75C0, 0x002FB4CA);  // 002FB4C5 call 0x002B75C0
loc_002FB4CA:
    c.ecx = c.esp + 0x8u;  // 002FB4CA lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x002FB4D3);  // 002FB4CE call 0x0011D640
    c.edi = Pop(c);  // 002FB4D3 pop edi
    c.esi = Pop(c);  // 002FB4D4 pop esi
    c.ecx = Pop(c);  // 002FB4D5 pop ecx
    return Ret(c);  // 002FB4D6 ret
}

// Scr_GetWeaponModelHash (002FBB30)
// Scr_GetWeaponModelHash (weapon index): the hash of the weapon's model name (+0x57c, through a tail call to
// Com_HashKeyNoCase); weapons 1.. are searched by their index (+4), and only the low byte of the position found is
// kept (so the first weapon is never found); an unknown index other than 0xfefefefe and the level's no weapon
// (0x97a86c) has its warning formatted (not printed). 0 when not found
void Scr_GetWeaponModelHash(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x95F4D4u);  // 002FBB30 mov ecx, [0x0095F4D4]
    c.edx = R32(c.esp + 0x4u);  // 002FBB36 mov edx, [esp+0x04]
    Push(c, c.esi);  // 002FBB3A push esi
    c.esi = R32(0x95F4D8u);  // 002FBB3B mov esi, [0x0095F4D8]
    c.eax = 0u;  // 002FBB41 xor eax, eax
    ua = c.ecx;
    Push(c, c.edi);  // 002FBB45 push edi
    if (int32_t(ua) < 0) goto loc_002FBB55;  // 002FBB46 jl 0x002FBB55
loc_002FBB48:
    c.edi = R32(c.esi + c.eax * 4);  // 002FBB48 mov edi, [esi+eax*4]
    if (c.edx == R32(c.edi + 0x4u)) goto loc_002FBB57;  // 002FBB4E jz 0x002FBB57
    c.eax = c.eax + 1u;  // 002FBB50 inc eax
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_002FBB48;  // 002FBB53 jle 0x002FBB48
loc_002FBB55:
    SetLow8(c.eax, 0u);  // 002FBB55 xor al, al
loc_002FBB57:
    c.eax = (c.eax & 0xFF);  // 002FBB57 movzx eax, al
    if (c.eax != 0) goto loc_002FBB81;  // 002FBB5C jnz 0x002FBB81
    if (c.edx == 0xFEFEFEFEu) goto loc_002FBB7C;  // 002FBB64 jz 0x002FBB7C
    if (c.edx == R32(0x97A86Cu)) goto loc_002FBB7C;  // 002FBB6C jz 0x002FBB7C
    Push(c, c.edx);  // 002FBB6E push edx
    Push(c, 0x832550u);  // 002FBB6F push 0x832550
    CallAt(c, 0x002A93D0, 0x002FBB79);  // 002FBB74 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FBB79 add esp, 0x08
loc_002FBB7C:
    c.edi = Pop(c);  // 002FBB7C pop edi
    c.esi = Pop(c);  // 002FBB7D pop esi
    c.eax = 0u;  // 002FBB7E xor eax, eax
    return Ret(c);  // 002FBB80 ret
loc_002FBB81:
    c.eax = R32(c.esi + c.eax * 4);  // 002FBB81 mov eax, [esi+eax*4]
    c.edx = R32(c.eax + 0x57Cu);  // 002FBB84 mov edx, [eax+0x57C]
    c.edi = Pop(c);  // 002FBB8A pop edi
    c.esi = Pop(c);  // 002FBB8B pop esi
    return Jump(c, 0x00292FE0);  // 002FBB8C jmp 0x00292FE0
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002F6270) { decomp::exact::Scr_ThreadHandleIsValid(ctx); }
DECOMP_FUNC(0011D5B0) { decomp::exact::ScriptStringRep_Release(ctx); }
DECOMP_FUNC(0011D600) { decomp::exact::ScriptString_Assign(ctx); }
DECOMP_FUNC(0011D640) { decomp::exact::ScriptString_Release(ctx); }
DECOMP_FUNC(0011D660) { decomp::exact::ScriptString_Clear(ctx); }
DECOMP_FUNC(0017E680) { decomp::exact::HashMap_Insert_2(ctx); }
DECOMP_FUNC(002040A0) { decomp::exact::NodeList_Purge(ctx); }
DECOMP_FUNC(002547D0) { decomp::exact::Scr_MakeNamedString(ctx); }
DECOMP_FUNC(002B6C20) { decomp::exact::Scr_GetEntityByHandle(ctx); }
DECOMP_FUNC(002B6C50) { decomp::exact::Scr_GetEntityByHandle2(ctx); }
DECOMP_FUNC(002C5AC0) { decomp::exact::Scr_ClearStringSets(ctx); }
DECOMP_FUNC(002FA730) { decomp::exact::Scr_EntitySetFlag400(ctx); }
DECOMP_FUNC(002FABF0) { decomp::exact::Scr_EntityByHandleTail(ctx); }
DECOMP_FUNC(002FAD70) { decomp::exact::Scr_EntityHasPhysics(ctx); }
DECOMP_FUNC(002FAE30) { decomp::exact::Scr_EntityIsActive(ctx); }
DECOMP_FUNC(002FAE90) { decomp::exact::Scr_EntityHandleIsValid(ctx); }
DECOMP_FUNC(002FAF40) { decomp::exact::Scr_StringTableLookup(ctx); }
DECOMP_FUNC(002FAFF0) { decomp::exact::ScrField_SetTextFromEntity(ctx); }
DECOMP_FUNC(002FB060) { decomp::exact::ScrField_SetNameAt(ctx); }
DECOMP_FUNC(002FB3D0) { decomp::exact::Scr_Alloc(ctx); }
DECOMP_FUNC(002FB420) { decomp::exact::Scr_PlayLevelAlias(ctx); }
DECOMP_FUNC(002FB480) { decomp::exact::Scr_NotifyLoaded(ctx); }
DECOMP_FUNC(002FBB30) { decomp::exact::Scr_GetWeaponModelHash(ctx); }
