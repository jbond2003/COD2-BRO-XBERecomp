// script / g_scr_runtime, agent 2 round 57: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;


// Scr_SetObjectiveString (002FE6F0): (objective number, state, text, position) an objective's configstring set: state, str and org, with a script error for a wrong number or characters not allowed
void Scr_SetObjectiveString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 002FE6F0 mov eax, [esp+0x08]
    c.esp = c.esp - 0x128u;  // 002FE6F4 sub esp, 0x128
    Push(c, c.ebp);  // 002FE6FA push ebp
    Push(c, c.eax);  // 002FE6FB push eax
    c.ecx = c.esp + 0x8u;  // 002FE6FC lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5E0, 0x002FE705);  // 002FE700 call 0x0011D5E0
    c.ebp = R32(c.esp + 0x130u);  // 002FE705 mov ebp, [esp+0x130]
    if (int32_t(c.ebp) < 0) goto loc_002FEAC0;  // 002FE70E jl 0x002FEAC0
    if (int32_t(c.ebp) >= int32_t(0x10u)) goto loc_002FEAC0;  // 002FE717 jnl 0x002FEAC0
    c.eax = c.ebp + 0x10u;  // 002FE71D lea eax, [ebp+0x10]
    if (int32_t(c.eax) >= 0) {  // 002FE722 jl 0x002FE72B
        if (int32_t(c.eax) < int32_t(0x400u)) goto loc_002FE73B;  // 002FE729 jl 0x002FE73B
    }
    Push(c, c.eax);  // 002FE72B push eax
    Push(c, 0x832D34u);  // 002FE72C push 0x832D34
    Push(c, 0x1u);  // 002FE731 push 0x01
    CallAt(c, 0x002938F0, 0x002FE738);  // 002FE733 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002FE738 add esp, 0x0C
loc_002FE73B:
    c.eax = R32(c.eax * 4 + 0x964CE0u);  // 002FE73B mov eax, [eax*4+0x964CE0]
    if (c.eax != 0) {  // 002FE744 jz 0x002FE74B
        c.eax = c.eax + 0x6u;  // 002FE746 add eax, 0x06
        goto loc_002FE74D;  // 002FE749 jmp 0x002FE74D
    }
    c.eax = 0u;  // 002FE74B xor eax, eax
loc_002FE74D:
    Push(c, c.esi);  // 002FE74D push esi
    Push(c, c.edi);  // 002FE74E push edi
    Push(c, 0xFFu);  // 002FE74F push 0xFF
    Push(c, c.eax);  // 002FE754 push eax
    c.ecx = c.esp + 0x3Cu;  // 002FE755 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 002FE759 push ecx
    CallAt(c, 0x001EED80, 0x002FE75F);  // 002FE75A call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002FE75F add esp, 0x0C
    c.esi = c.esp + 0xCu;  // 002FE762 lea esi, [esp+0x0C]
    c.edi = c.esp + 0x10u;  // 002FE766 lea edi, [esp+0x10]
    W8(c.esp + 0x133u, uint8_t(0x0u));  // 002FE76A mov byte ptr [esp+0x133], 0x00
    CallAt(c, 0x002F4A50, 0x002FE777);  // 002FE772 call 0x002F4A50
    if ((c.eax & 0xFF) == 0) {  // 002FE779 jnz 0x002FE78C
        c.ecx = c.esi;  // 002FE77B mov ecx, esi
        CallAt(c, 0x0011D640, 0x002FE782);  // 002FE77D call 0x0011D640
        c.edi = Pop(c);  // 002FE782 pop edi
        c.esi = Pop(c);  // 002FE783 pop esi
        c.ebp = Pop(c);  // 002FE784 pop ebp
        c.esp = c.esp + 0x128u;  // 002FE785 add esp, 0x128
        return Ret(c);  // 002FE78B ret
    }
    c.edx = R32(c.esp + 0x10u);  // 002FE78C mov edx, [esp+0x10]
    Push(c, c.ebx);  // 002FE790 push ebx
    Push(c, c.edx);  // 002FE791 push edx
    Push(c, 0x82DED4u);  // 002FE792 push 0x82DED4
    CallAt(c, 0x002A93D0, 0x002FE79C);  // 002FE797 call 0x002A93D0
    c.ecx = c.esp + 0x40u;  // 002FE79C lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 002FE7A0 push ecx
    c.ecx = 0x831B30u;  // 002FE7A1 mov ecx, 0x831B30
    CallAt(c, 0x002AFF40, 0x002FE7AB);  // 002FE7A6 call 0x002AFF40
    c.edi = R32(c.esp + 0x150u);  // 002FE7AB mov edi, [esp+0x150]
    c.eax = R32(c.edi);  // 002FE7B2 mov eax, [edi]
    c.esp = c.esp + 0xCu;  // 002FE7B4 add esp, 0x0C
    if (c.eax != 0) {  // 002FE7B9 jz 0x002FE7C5
        c.ebx = uint32_t(R16(c.eax + 0x2u));  // 002FE7BB movzx ebx, word ptr [eax+0x02]
        W32(c.esp + 0x14u, c.ebx);  // 002FE7BF mov [esp+0x14], ebx
        goto loc_002FE7D1;  // 002FE7C3 jmp 0x002FE7D1
    }
    W32(c.esp + 0x14u, 0x0u);  // 002FE7C5 mov dword ptr [esp+0x14], 0x00
    c.ebx = R32(c.esp + 0x14u);  // 002FE7CD mov ebx, [esp+0x14]
loc_002FE7D1:
    c.esi = 0u;  // 002FE7D1 xor esi, esi
    if (int32_t(c.ebx) <= 0) goto loc_002FE81D;  // 002FE7D5 jle 0x002FE81D
loc_002FE7D7:
    c.eax = R32(c.edi);  // 002FE7D7 mov eax, [edi]
    if (c.eax != 0) {  // 002FE7DB jz 0x002FE7E2
        c.ecx = c.eax + 0x6u;  // 002FE7DD lea ecx, [eax+0x06]
        goto loc_002FE7E4;  // 002FE7E0 jmp 0x002FE7E4
    }
    c.ecx = 0u;  // 002FE7E2 xor ecx, ecx
loc_002FE7E4:
    if (uint32_t(R8(c.ecx + c.esi * 1)) == 0x14u) goto loc_002FE7FB;  // 002FE7E8 jz 0x002FE7FB
    if (c.eax != 0) {  // 002FE7EC jz 0x002FE7F3
        c.ecx = c.eax + 0x6u;  // 002FE7EE lea ecx, [eax+0x06]
        goto loc_002FE7F5;  // 002FE7F1 jmp 0x002FE7F5
    }
    c.ecx = 0u;  // 002FE7F3 xor ecx, ecx
loc_002FE7F5:
    if (uint32_t(R8(c.ecx + c.esi * 1)) != 0x15u) goto loc_002FE818;  // 002FE7F9 jnz 0x002FE818
loc_002FE7FB:
    if (c.eax != 0) {  // 002FE7FD jz 0x002FE804
        c.eax = c.eax + 0x6u;  // 002FE7FF add eax, 0x06
        goto loc_002FE806;  // 002FE802 jmp 0x002FE806
    }
    c.eax = 0u;  // 002FE804 xor eax, eax
loc_002FE806:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + c.esi * 1)))));  // 002FE806 movsx edx, byte ptr [eax+esi*1]
    Push(c, c.edx);  // 002FE80A push edx
    Push(c, 0x831B04u);  // 002FE80B push 0x831B04
    CallAt(c, 0x002A93D0, 0x002FE815);  // 002FE810 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FE815 add esp, 0x08
loc_002FE818:
    c.esi = c.esi + 1u;  // 002FE818 inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002FE7D7;  // 002FE81B jl 0x002FE7D7
loc_002FE81D:
    ua = c.ebx; ub = 0x100u;
    c.eax = R32(c.edi);  // 002FE823 mov eax, [edi]
    if (int32_t(ua) >= int32_t(ub)) {  // 002FE825 jl 0x002FE84E
        Push(c, c.eax);  // 002FE827 push eax
        Push(c, 0xFFu);  // 002FE828 push 0xFF
        Push(c, 0x831AD8u);  // 002FE82D push 0x831AD8
        CallAt(c, 0x002A93D0, 0x002FE837);  // 002FE832 call 0x002A93D0
        c.esp = c.esp + 0xCu;  // 002FE837 add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 002FE83A lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x002FE843);  // 002FE83E call 0x0011D640
        c.ebx = Pop(c);  // 002FE843 pop ebx
        c.edi = Pop(c);  // 002FE844 pop edi
        c.esi = Pop(c);  // 002FE845 pop esi
        c.ebp = Pop(c);  // 002FE846 pop ebp
        c.esp = c.esp + 0x128u;  // 002FE847 add esp, 0x128
        return Ret(c);  // 002FE84D ret
    }
    if (c.eax != 0) {  // 002FE850 jz 0x002FE857
        c.esi = c.eax + 0x6u;  // 002FE852 lea esi, [eax+0x06]
        goto loc_002FE859;  // 002FE855 jmp 0x002FE859
    }
    c.esi = 0u;  // 002FE857 xor esi, esi
loc_002FE859:
    Push(c, 0x22u);  // 002FE859 push 0x22
    Push(c, c.esi);  // 002FE85B push esi
    CallAt(c, 0x001EF5E0, 0x002FE861);  // 002FE85C call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002FE861 add esp, 0x08
    if (c.eax != 0) goto loc_002FEA71;  // 002FE866 jnz 0x002FEA71
    Push(c, 0x3Bu);  // 002FE86C push 0x3B
    Push(c, c.esi);  // 002FE86E push esi
    CallAt(c, 0x001EF5E0, 0x002FE874);  // 002FE86F call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002FE874 add esp, 0x08
    if (c.eax != 0) goto loc_002FEA71;  // 002FE879 jnz 0x002FEA71
    c.eax = R32(c.edi);  // 002FE87F mov eax, [edi]
    if (c.eax != 0) {  // 002FE883 jz 0x002FE88A
        c.eax = c.eax + 0x6u;  // 002FE885 add eax, 0x06
        goto loc_002FE88C;  // 002FE888 jmp 0x002FE88C
    }
    c.eax = 0u;  // 002FE88A xor eax, eax
loc_002FE88C:
    Push(c, 0x5Cu);  // 002FE88C push 0x5C
    Push(c, c.eax);  // 002FE88E push eax
    CallAt(c, 0x001EF5E0, 0x002FE894);  // 002FE88F call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002FE894 add esp, 0x08
    if (c.eax != 0) goto loc_002FEA71;  // 002FE899 jnz 0x002FEA71
    c.esi = 0u;  // 002FE89F xor esi, esi
    if (int32_t(c.ebx) <= 0) goto loc_002FE9F7;  // 002FE8A3 jle 0x002FE9F7
    SetLow8(c.ebx, 0xC8u);  // 002FE8A9 mov bl, 0xC8
    goto loc_002FE8B0;  // 002FE8AB jmp 0x002FE8B0
loc_002FE8B0:
    c.ebp = R32(c.edi);  // 002FE8B0 mov ebp, [edi]
    if (c.ebp != 0) {  // 002FE8B4 jz 0x002FE8BB
        c.eax = c.ebp + 0x6u;  // 002FE8B6 lea eax, [ebp+0x06]
        goto loc_002FE8BD;  // 002FE8B9 jmp 0x002FE8BD
    }
    c.eax = 0u;  // 002FE8BB xor eax, eax
loc_002FE8BD:
    if (uint32_t(R8(c.eax + c.esi * 1)) < 0x1u) goto loc_002FE8D4;  // 002FE8C1 jb 0x002FE8D4
    if (c.ebp != 0) {  // 002FE8C5 jz 0x002FE8CC
        c.eax = c.ebp + 0x6u;  // 002FE8C7 lea eax, [ebp+0x06]
        goto loc_002FE8CE;  // 002FE8CA jmp 0x002FE8CE
    }
    c.eax = 0u;  // 002FE8CC xor eax, eax
loc_002FE8CE:
    if (uint32_t(R8(c.eax + c.esi * 1)) <= 0x1Fu) goto loc_002FE8E9;  // 002FE8D2 jbe 0x002FE8E9
loc_002FE8D4:
    if (c.ebp != 0) {  // 002FE8D6 jz 0x002FE8DD
        c.eax = c.ebp + 0x6u;  // 002FE8D8 lea eax, [ebp+0x06]
        goto loc_002FE8DF;  // 002FE8DB jmp 0x002FE8DF
    }
    c.eax = 0u;  // 002FE8DD xor eax, eax
loc_002FE8DF:
    if (uint32_t(R8(c.eax + c.esi * 1)) < 0x7Fu) goto loc_002FE9E3;  // 002FE8E3 jb 0x002FE9E3
loc_002FE8E9:
    if (c.ebp != 0) {  // 002FE8EB jz 0x002FE8F2
        c.edi = c.ebp + 0x6u;  // 002FE8ED lea edi, [ebp+0x06]
        goto loc_002FE8F4;  // 002FE8F0 jmp 0x002FE8F4
    }
    c.edi = 0u;  // 002FE8F2 xor edi, edi
loc_002FE8F4:
    SetLow8(c.ecx, uint32_t(R8(c.edi + c.esi * 1)));  // 002FE8F4 mov cl, byte ptr [edi+esi*1]
    W8(c.esp + 0x18u, uint8_t(0xE0u));  // 002FE8F7 mov byte ptr [esp+0x18], 0xE0
    W8(c.esp + 0x19u, uint8_t(0xE1u));  // 002FE8FC mov byte ptr [esp+0x19], 0xE1
    W8(c.esp + 0x1Au, uint8_t(0xE2u));  // 002FE901 mov byte ptr [esp+0x1A], 0xE2
    W8(c.esp + 0x1Bu, uint8_t(0xE4u));  // 002FE906 mov byte ptr [esp+0x1B], 0xE4
    W8(c.esp + 0x1Cu, uint8_t(0xE9u));  // 002FE90B mov byte ptr [esp+0x1C], 0xE9
    W8(c.esp + 0x1Du, uint8_t(0xE8u));  // 002FE910 mov byte ptr [esp+0x1D], 0xE8
    W8(c.esp + 0x1Eu, uint8_t(0xEAu));  // 002FE915 mov byte ptr [esp+0x1E], 0xEA
    W8(c.esp + 0x1Fu, uint8_t(0xEBu));  // 002FE91A mov byte ptr [esp+0x1F], 0xEB
    W8(c.esp + 0x20u, uint8_t(0xC7u));  // 002FE91F mov byte ptr [esp+0x20], 0xC7
    W8(c.esp + 0x21u, uint8_t(0xEEu));  // 002FE924 mov byte ptr [esp+0x21], 0xEE
    W8(c.esp + 0x22u, uint8_t(0xEFu));  // 002FE929 mov byte ptr [esp+0x22], 0xEF
    W8(c.esp + 0x23u, uint8_t(0xF4u));  // 002FE92E mov byte ptr [esp+0x23], 0xF4
    W8(c.esp + 0x24u, uint8_t(0xF2u));  // 002FE933 mov byte ptr [esp+0x24], 0xF2
    W8(c.esp + 0x25u, uint8_t(0xD6u));  // 002FE938 mov byte ptr [esp+0x25], 0xD6
    W8(c.esp + 0x26u, uint8_t(0xFCu));  // 002FE93D mov byte ptr [esp+0x26], 0xFC
    W8(c.esp + 0x27u, uint8_t(0xEDu));  // 002FE942 mov byte ptr [esp+0x27], 0xED
    W8(c.esp + 0x28u, uint8_t(0xF3u));  // 002FE947 mov byte ptr [esp+0x28], 0xF3
    W8(c.esp + 0x29u, uint8_t(0xFAu));  // 002FE94C mov byte ptr [esp+0x29], 0xFA
    W8(c.esp + 0x2Au, uint8_t(0xF1u));  // 002FE951 mov byte ptr [esp+0x2A], 0xF1
    W8(c.esp + 0x2Bu, uint8_t(0xA1u));  // 002FE956 mov byte ptr [esp+0x2B], 0xA1
    W8(c.esp + 0x2Cu, uint8_t(0xBAu));  // 002FE95B mov byte ptr [esp+0x2C], 0xBA
    W8(c.esp + 0x2Du, uint8_t(0xECu));  // 002FE960 mov byte ptr [esp+0x2D], 0xEC
    W8(c.esp + 0x2Eu, uint8_t(0xF9u));  // 002FE965 mov byte ptr [esp+0x2E], 0xF9
    W8(c.esp + 0x2Fu, uint8_t(0xDFu));  // 002FE96A mov byte ptr [esp+0x2F], 0xDF
    W8(c.esp + 0x30u, uint8_t(0xF6u));  // 002FE96F mov byte ptr [esp+0x30], 0xF6
    W8(c.esp + 0x31u, uint8_t(0xC4u));  // 002FE974 mov byte ptr [esp+0x31], 0xC4
    W8(c.esp + 0x32u, uint8_t(0xDCu));  // 002FE979 mov byte ptr [esp+0x32], 0xDC
    W8(c.esp + 0x33u, uint8_t(0xC9u));  // 002FE97E mov byte ptr [esp+0x33], 0xC9
    W8(c.esp + 0x34u, uint8_t(0xD1u));  // 002FE983 mov byte ptr [esp+0x34], 0xD1
    W8(c.esp + 0x35u, uint8_t(0xBFu));  // 002FE988 mov byte ptr [esp+0x35], 0xBF
    W8(c.esp + 0x36u, uint8_t((c.ebx & 0xFF)));  // 002FE98D mov byte ptr [esp+0x36], bl
    c.eax = 0u;  // 002FE991 xor eax, eax
loc_002FE993:
    if ((c.ecx & 0xFF) == uint32_t(R8(c.esp + c.eax * 1 + 0x18u))) goto loc_002FE9DC;  // 002FE997 jz 0x002FE9DC
    c.eax = c.eax + 1u;  // 002FE999 inc eax
    if (int32_t(c.eax) < int32_t(0x1Fu)) goto loc_002FE993;  // 002FE99D jl 0x002FE993
    if (c.ebp != 0) {  // 002FE9A1 jz 0x002FE9A8
        c.edx = c.ebp + 0x6u;  // 002FE9A3 lea edx, [ebp+0x06]
        goto loc_002FE9AA;  // 002FE9A6 jmp 0x002FE9AA
    }
    c.edx = 0u;  // 002FE9A8 xor edx, edx
loc_002FE9AA:
    if (c.ebp != 0) {  // 002FE9AC jz 0x002FE9B3
        c.ecx = c.ebp + 0x6u;  // 002FE9AE lea ecx, [ebp+0x06]
        goto loc_002FE9B5;  // 002FE9B1 jmp 0x002FE9B5
    }
    c.ecx = 0u;  // 002FE9B3 xor ecx, ecx
loc_002FE9B5:
    if (c.ebp != 0) {  // 002FE9B7 jz 0x002FE9BE
        c.eax = c.ebp + 0x6u;  // 002FE9B9 lea eax, [ebp+0x06]
        goto loc_002FE9C0;  // 002FE9BC jmp 0x002FE9C0
    }
    c.eax = 0u;  // 002FE9BE xor eax, eax
loc_002FE9C0:
    c.ecx = uint32_t(R8(c.ecx + c.esi * 1));  // 002FE9C0 movzx ecx, byte ptr [ecx+esi*1]
    Push(c, c.edx);  // 002FE9C4 push edx
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + c.esi * 1)))));  // 002FE9C5 movsx edx, byte ptr [eax+esi*1]
    Push(c, c.ecx);  // 002FE9C9 push ecx
    Push(c, c.edx);  // 002FE9CA push edx
    Push(c, 0x831A3Cu);  // 002FE9CB push 0x831A3C
    CallAt(c, 0x002A93D0, 0x002FE9D5);  // 002FE9D0 call 0x002A93D0
    c.esp = c.esp + 0x10u;  // 002FE9D5 add esp, 0x10
    W8(c.edi + c.esi * 1, uint8_t(0x20u));  // 002FE9D8 mov byte ptr [edi+esi*1], 0x20
loc_002FE9DC:
    c.edi = R32(c.esp + 0x144u);  // 002FE9DC mov edi, [esp+0x144]
loc_002FE9E3:
    c.eax = R32(c.esp + 0x14u);  // 002FE9E3 mov eax, [esp+0x14]
    c.esi = c.esi + 1u;  // 002FE9E7 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_002FE8B0;  // 002FE9EA jl 0x002FE8B0
    c.ebp = R32(c.esp + 0x13Cu);  // 002FE9F0 mov ebp, [esp+0x13C]
loc_002FE9F7:
    c.eax = R32(c.edi);  // 002FE9F7 mov eax, [edi]
    if (c.eax != 0) {  // 002FE9FB jz 0x002FEA02
        c.eax = c.eax + 0x6u;  // 002FE9FD add eax, 0x06
        goto loc_002FEA04;  // 002FEA00 jmp 0x002FEA04
    }
    c.eax = 0u;  // 002FEA02 xor eax, eax
loc_002FEA04:
    c.ecx = c.esp + 0x38u;  // 002FEA04 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 002FEA08 push ecx
    c.ecx = 0x831A78u;  // 002FEA09 mov ecx, 0x831A78
    CallAt(c, 0x002AFF40, 0x002FEA13);  // 002FEA0E call 0x002AFF40
    c.eax = R32(c.esp + 0x14Cu);  // 002FEA13 mov eax, [esp+0x14C]
    c.edx = uint32_t(sse_cvtt(F(c.eax + 0x8u)));  // 002FEA1A cvttss2si edx, [eax+0x08]
    c.ecx = uint32_t(sse_cvtt(F(c.eax + 0x4u)));  // 002FEA1F cvttss2si ecx, [eax+0x04]
    Push(c, c.edx);  // 002FEA24 push edx
    c.edx = uint32_t(sse_cvtt(F(c.eax)));  // 002FEA25 cvttss2si edx, [eax]
    Push(c, c.ecx);  // 002FEA29 push ecx
    Push(c, c.edx);  // 002FEA2A push edx
    Push(c, 0x831A30u);  // 002FEA2B push 0x831A30
    CallAt(c, 0x002A93D0, 0x002FEA35);  // 002FEA30 call 0x002A93D0
    c.ecx = c.esp + 0x4Cu;  // 002FEA35 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 002FEA39 push ecx
    c.ecx = 0x831A2Cu;  // 002FEA3A mov ecx, 0x831A2C
    CallAt(c, 0x002AFF40, 0x002FEA44);  // 002FEA3F call 0x002AFF40
    c.edx = c.esp + 0x50u;  // 002FEA44 lea edx, [esp+0x50]
    Push(c, c.edx);  // 002FEA48 push edx
    c.eax = c.ebp + 0x10u;  // 002FEA49 lea eax, [ebp+0x10]
    Push(c, c.eax);  // 002FEA4C push eax
    CallAt(c, 0x002BFD80, 0x002FEA52);  // 002FEA4D call 0x002BFD80
    Push(c, c.ebp);  // 002FEA52 push ebp
    c.esi = c.esp + 0x34u;  // 002FEA53 lea esi, [esp+0x34]
    CallAt(c, 0x002FC920, 0x002FEA5C);  // 002FEA57 call 0x002FC920
    c.esp = c.esp + 0x24u;  // 002FEA5C add esp, 0x24
    c.ecx = c.esi;  // 002FEA5F mov ecx, esi
    CallAt(c, 0x0011D640, 0x002FEA66);  // 002FEA61 call 0x0011D640
    c.ebx = Pop(c);  // 002FEA66 pop ebx
    c.edi = Pop(c);  // 002FEA67 pop edi
    c.esi = Pop(c);  // 002FEA68 pop esi
    c.ebp = Pop(c);  // 002FEA69 pop ebp
    c.esp = c.esp + 0x128u;  // 002FEA6A add esp, 0x128
    return Ret(c);  // 002FEA70 ret
loc_002FEA71:
    c.eax = R32(c.edi);  // 002FEA71 mov eax, [edi]
    if (c.eax != 0) {  // 002FEA75 jz 0x002FEA9C
        c.eax = c.eax + 0x6u;  // 002FEA77 add eax, 0x06
        Push(c, c.eax);  // 002FEA7A push eax
        Push(c, 0x831A80u);  // 002FEA7B push 0x831A80
        CallAt(c, 0x002A93D0, 0x002FEA85);  // 002FEA80 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FEA85 add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 002FEA88 lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x002FEA91);  // 002FEA8C call 0x0011D640
        c.ebx = Pop(c);  // 002FEA91 pop ebx
        c.edi = Pop(c);  // 002FEA92 pop edi
        c.esi = Pop(c);  // 002FEA93 pop esi
        c.ebp = Pop(c);  // 002FEA94 pop ebp
        c.esp = c.esp + 0x128u;  // 002FEA95 add esp, 0x128
        return Ret(c);  // 002FEA9B ret
    }
    c.eax = 0u;  // 002FEA9C xor eax, eax
    Push(c, c.eax);  // 002FEA9E push eax
    Push(c, 0x831A80u);  // 002FEA9F push 0x831A80
    CallAt(c, 0x002A93D0, 0x002FEAA9);  // 002FEAA4 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FEAA9 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 002FEAAC lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x002FEAB5);  // 002FEAB0 call 0x0011D640
    c.ebx = Pop(c);  // 002FEAB5 pop ebx
    c.edi = Pop(c);  // 002FEAB6 pop edi
    c.esi = Pop(c);  // 002FEAB7 pop esi
    c.ebp = Pop(c);  // 002FEAB8 pop ebp
    c.esp = c.esp + 0x128u;  // 002FEAB9 add esp, 0x128
    return Ret(c);  // 002FEABF ret
loc_002FEAC0:
    Push(c, 0xFu);  // 002FEAC0 push 0x0F
    Push(c, c.ebp);  // 002FEAC2 push ebp
    Push(c, 0x831B38u);  // 002FEAC3 push 0x831B38
    CallAt(c, 0x002A93D0, 0x002FEACD);  // 002FEAC8 call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002FEACD add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 002FEAD0 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x002FEAD9);  // 002FEAD4 call 0x0011D640
    c.ebp = Pop(c);  // 002FEAD9 pop ebp
    c.esp = c.esp + 0x128u;  // 002FEADA add esp, 0x128
    return Ret(c);  // 002FEAE0 ret
}

// GameApi_FillTable2 (003094A0): part of the script functions' table at [0x95F49C] filled with the addresses of the game's functions (spawning, sounds, effects, entity, checkpoint and HUD calls)
void GameApi_FillTable2(X86Context& c) {
    Push(c, c.esi);  // 003094A0 push esi
    Push(c, c.edi);  // 003094A1 push edi
    c.eax = R32(0x95F49Cu);  // 003094A2 mov eax, [0x0095F49C]
    W32(c.eax + 0x84u, 0x307D40u);  // 003094A7 mov dword ptr [eax+0x84], 0x307D40
    c.ecx = R32(0x95F49Cu);  // 003094B1 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x8A8u, 0x2FB230u);  // 003094B7 mov dword ptr [ecx+0x8A8], 0x2FB230
    c.edx = R32(0x95F49Cu);  // 003094C1 mov edx, [0x0095F49C]
    W32(c.edx + 0x8ACu, 0x2FB2A0u);  // 003094C7 mov dword ptr [edx+0x8AC], 0x2FB2A0
    c.eax = R32(0x95F49Cu);  // 003094D1 mov eax, [0x0095F49C]
    W32(c.eax + 0x8B0u, 0x2FB290u);  // 003094D6 mov dword ptr [eax+0x8B0], 0x2FB290
    c.ecx = R32(0x95F49Cu);  // 003094E0 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x88u, 0x2FAFB0u);  // 003094E6 mov dword ptr [ecx+0x88], 0x2FAFB0
    c.edx = R32(0x95F49Cu);  // 003094F0 mov edx, [0x0095F49C]
    W32(c.edx + 0x8Cu, 0x2FAF40u);  // 003094F6 mov dword ptr [edx+0x8C], 0x2FAF40
    c.eax = R32(0x95F49Cu);  // 00309500 mov eax, [0x0095F49C]
    W32(c.eax + 0x90u, 0x2FAF10u);  // 00309505 mov dword ptr [eax+0x90], 0x2FAF10
    c.ecx = R32(0x95F49Cu);  // 0030950F mov ecx, [0x0095F49C]
    W32(c.ecx + 0x94u, 0x2FD650u);  // 00309515 mov dword ptr [ecx+0x94], 0x2FD650
    c.edx = R32(0x95F49Cu);  // 0030951F mov edx, [0x0095F49C]
    W32(c.edx + 0x98u, 0x2FAF00u);  // 00309525 mov dword ptr [edx+0x98], 0x2FAF00
    c.eax = R32(0x95F49Cu);  // 0030952F mov eax, [0x0095F49C]
    W32(c.eax + 0x9Cu, 0x305F00u);  // 00309534 mov dword ptr [eax+0x9C], 0x305F00
    c.ecx = R32(0x95F49Cu);  // 0030953E mov ecx, [0x0095F49C]
    W32(c.ecx + 0xA0u, 0x305E70u);  // 00309544 mov dword ptr [ecx+0xA0], 0x305E70
    c.edx = R32(0x95F49Cu);  // 0030954E mov edx, [0x0095F49C]
    W32(c.edx + 0xA4u, 0x305DE0u);  // 00309554 mov dword ptr [edx+0xA4], 0x305DE0
    c.eax = R32(0x95F49Cu);  // 0030955E mov eax, [0x0095F49C]
    W32(c.eax + 0xA8u, 0x305D80u);  // 00309563 mov dword ptr [eax+0xA8], 0x305D80
    c.ecx = R32(0x95F49Cu);  // 0030956D mov ecx, [0x0095F49C]
    W32(c.ecx + 0xACu, 0x2FAEF0u);  // 00309573 mov dword ptr [ecx+0xAC], 0x2FAEF0
    c.edx = R32(0x95F49Cu);  // 0030957D mov edx, [0x0095F49C]
    W32(c.edx + 0xB0u, 0x2FD630u);  // 00309583 mov dword ptr [edx+0xB0], 0x2FD630
    c.eax = R32(0x95F49Cu);  // 0030958D mov eax, [0x0095F49C]
    W32(c.eax + 0xB4u, 0x2FF3C0u);  // 00309592 mov dword ptr [eax+0xB4], 0x2FF3C0
    c.ecx = R32(0x95F49Cu);  // 0030959C mov ecx, [0x0095F49C]
    W32(c.ecx + 0xB8u, 0x2FAED0u);  // 003095A2 mov dword ptr [ecx+0xB8], 0x2FAED0
    c.edx = R32(0x95F49Cu);  // 003095AC mov edx, [0x0095F49C]
    W32(c.edx + 0xBCu, 0x305F90u);  // 003095B2 mov dword ptr [edx+0xBC], 0x305F90
    c.eax = R32(0x95F49Cu);  // 003095BC mov eax, [0x0095F49C]
    W32(c.eax + 0xC0u, 0x2F5C90u);  // 003095C1 mov dword ptr [eax+0xC0], 0x2F5C90
    c.ecx = R32(0x95F49Cu);  // 003095CB mov ecx, [0x0095F49C]
    W32(c.ecx + 0xC4u, 0x2F5C70u);  // 003095D1 mov dword ptr [ecx+0xC4], 0x2F5C70
    c.edx = R32(0x95F49Cu);  // 003095DB mov edx, [0x0095F49C]
    W32(c.edx + 0xC8u, 0x2F4EA0u);  // 003095E1 mov dword ptr [edx+0xC8], 0x2F4EA0
    c.eax = R32(0x95F49Cu);  // 003095EB mov eax, [0x0095F49C]
    W32(c.eax + 0xCCu, 0x300390u);  // 003095F0 mov dword ptr [eax+0xCC], 0x300390
    c.ecx = R32(0x95F49Cu);  // 003095FA mov ecx, [0x0095F49C]
    W32(c.ecx + 0xD0u, 0x2FAE30u);  // 00309600 mov dword ptr [ecx+0xD0], 0x2FAE30
    c.edx = R32(0x95F49Cu);  // 0030960A mov edx, [0x0095F49C]
    W32(c.edx + 0xD4u, 0x2FAE90u);  // 00309610 mov dword ptr [edx+0xD4], 0x2FAE90
    c.eax = R32(0x95F49Cu);  // 0030961A mov eax, [0x0095F49C]
    W32(c.eax + 0xD8u, 0x2FADF0u);  // 0030961F mov dword ptr [eax+0xD8], 0x2FADF0
    c.ecx = R32(0x95F49Cu);  // 00309629 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xDCu, 0x2FADB0u);  // 0030962F mov dword ptr [ecx+0xDC], 0x2FADB0
    c.edx = R32(0x95F49Cu);  // 00309639 mov edx, [0x0095F49C]
    W32(c.edx + 0xE0u, 0x2FAD70u);  // 0030963F mov dword ptr [edx+0xE0], 0x2FAD70
    c.eax = R32(0x95F49Cu);  // 00309649 mov eax, [0x0095F49C]
    W32(c.eax + 0xE4u, 0x2F5C50u);  // 0030964E mov dword ptr [eax+0xE4], 0x2F5C50
    c.ecx = R32(0x95F49Cu);  // 00309658 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xE8u, 0x2F5C40u);  // 0030965E mov dword ptr [ecx+0xE8], 0x2F5C40
    c.edx = R32(0x95F49Cu);  // 00309668 mov edx, [0x0095F49C]
    W32(c.edx + 0x2D4u, 0x3056C0u);  // 0030966E mov dword ptr [edx+0x2D4], 0x3056C0
    c.eax = R32(0x95F49Cu);  // 00309678 mov eax, [0x0095F49C]
    W32(c.eax + 0x2D8u, 0x303600u);  // 0030967D mov dword ptr [eax+0x2D8], 0x303600
    c.ecx = R32(0x95F49Cu);  // 00309687 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x1E0u, 0x300140u);  // 0030968D mov dword ptr [ecx+0x1E0], 0x300140
    c.edx = R32(0x95F49Cu);  // 00309697 mov edx, [0x0095F49C]
    W32(c.edx + 0x1E8u, 0x2F5830u);  // 0030969D mov dword ptr [edx+0x1E8], 0x2F5830
    c.eax = R32(0x95F49Cu);  // 003096A7 mov eax, [0x0095F49C]
    W32(c.eax + 0x1ECu, 0x2F5920u);  // 003096AC mov dword ptr [eax+0x1EC], 0x2F5920
    c.ecx = R32(0x95F49Cu);  // 003096B6 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x1F0u, 0x2F58D0u);  // 003096BC mov dword ptr [ecx+0x1F0], 0x2F58D0
    c.edx = R32(0x95F49Cu);  // 003096C6 mov edx, [0x0095F49C]
    W32(c.edx + 0x1F4u, 0x2F5960u);  // 003096CC mov dword ptr [edx+0x1F4], 0x2F5960
    c.eax = R32(0x95F49Cu);  // 003096D6 mov eax, [0x0095F49C]
    W32(c.eax + 0x1F8u, 0x2F59D0u);  // 003096DB mov dword ptr [eax+0x1F8], 0x2F59D0
    c.ecx = R32(0x95F49Cu);  // 003096E5 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x1FCu, 0x2F59A0u);  // 003096EB mov dword ptr [ecx+0x1FC], 0x2F59A0
    c.edx = R32(0x95F49Cu);  // 003096F5 mov edx, [0x0095F49C]
    W32(c.edx + 0x1E4u, 0x301640u);  // 003096FB mov dword ptr [edx+0x1E4], 0x301640
    c.eax = R32(0x95F49Cu);  // 00309705 mov eax, [0x0095F49C]
    W32(c.eax + 0x200u, 0x2F4BF0u);  // 0030970A mov dword ptr [eax+0x200], 0x2F4BF0
    c.ecx = R32(0x95F49Cu);  // 00309714 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x204u, 0x2F4BE0u);  // 0030971A mov dword ptr [ecx+0x204], 0x2F4BE0
    c.edx = R32(0x95F49Cu);  // 00309724 mov edx, [0x0095F49C]
    W32(c.edx + 0x208u, 0x2F9550u);  // 0030972A mov dword ptr [edx+0x208], 0x2F9550
    c.eax = R32(0x95F49Cu);  // 00309734 mov eax, [0x0095F49C]
    W32(c.eax + 0x268u, 0x2F5A60u);  // 00309739 mov dword ptr [eax+0x268], 0x2F5A60
    c.ecx = R32(0x95F49Cu);  // 00309743 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x26Cu, 0x2F9260u);  // 00309749 mov dword ptr [ecx+0x26C], 0x2F9260
    c.edx = R32(0x95F49Cu);  // 00309753 mov edx, [0x0095F49C]
    W32(c.edx + 0x270u, 0x301F60u);  // 00309759 mov dword ptr [edx+0x270], 0x301F60
    c.eax = R32(0x95F49Cu);  // 00309763 mov eax, [0x0095F49C]
    W32(c.eax + 0x274u, 0x2FD1E0u);  // 00309768 mov dword ptr [eax+0x274], 0x2FD1E0
    c.ecx = R32(0x95F49Cu);  // 00309772 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x278u, 0x2FD2D0u);  // 00309778 mov dword ptr [ecx+0x278], 0x2FD2D0
    c.edx = R32(0x95F49Cu);  // 00309782 mov edx, [0x0095F49C]
    W32(c.edx + 0x27Cu, 0x3000E0u);  // 00309788 mov dword ptr [edx+0x27C], 0x3000E0
    c.eax = R32(0x95F49Cu);  // 00309792 mov eax, [0x0095F49C]
    W32(c.eax + 0x280u, 0x300090u);  // 00309797 mov dword ptr [eax+0x280], 0x300090
    c.ecx = R32(0x95F49Cu);  // 003097A1 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x20Cu, 0x2F9510u);  // 003097A7 mov dword ptr [ecx+0x20C], 0x2F9510
    c.edx = R32(0x95F49Cu);  // 003097B1 mov edx, [0x0095F49C]
    W32(c.edx + 0x210u, 0x2F5A30u);  // 003097B7 mov dword ptr [edx+0x210], 0x2F5A30
    c.eax = R32(0x95F49Cu);  // 003097C1 mov eax, [0x0095F49C]
    W32(c.eax + 0x214u, 0x2F5A10u);  // 003097C6 mov dword ptr [eax+0x214], 0x2F5A10
    c.ecx = R32(0x95F49Cu);  // 003097D0 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x218u, 0x2F94C0u);  // 003097D6 mov dword ptr [ecx+0x218], 0x2F94C0
    c.edx = R32(0x95F49Cu);  // 003097E0 mov edx, [0x0095F49C]
    W32(c.edx + 0x21Cu, 0x2F59F0u);  // 003097E6 mov dword ptr [edx+0x21C], 0x2F59F0
    c.eax = R32(0x95F49Cu);  // 003097F0 mov eax, [0x0095F49C]
    W32(c.eax + 0x220u, 0x2FEFA0u);  // 003097F5 mov dword ptr [eax+0x220], 0x2FEFA0
    c.ecx = R32(0x95F49Cu);  // 003097FF mov ecx, [0x0095F49C]
    W32(c.ecx + 0x224u, 0x2FEF80u);  // 00309805 mov dword ptr [ecx+0x224], 0x2FEF80
    c.edx = R32(0x95F49Cu);  // 0030980F mov edx, [0x0095F49C]
    W32(c.edx + 0x228u, 0x2F94A0u);  // 00309815 mov dword ptr [edx+0x228], 0x2F94A0
    c.eax = R32(0x95F49Cu);  // 0030981F mov eax, [0x0095F49C]
    W32(c.eax + 0x22Cu, 0x2F9480u);  // 00309824 mov dword ptr [eax+0x22C], 0x2F9480
    c.ecx = R32(0x95F49Cu);  // 0030982E mov ecx, [0x0095F49C]
    W32(c.ecx + 0x230u, 0x2F9460u);  // 00309834 mov dword ptr [ecx+0x230], 0x2F9460
    c.edx = R32(0x95F49Cu);  // 0030983E mov edx, [0x0095F49C]
    W32(c.edx + 0x234u, 0x2F9410u);  // 00309844 mov dword ptr [edx+0x234], 0x2F9410
    c.eax = R32(0x95F49Cu);  // 0030984E mov eax, [0x0095F49C]
    W32(c.eax + 0x238u, 0x2F93F0u);  // 00309853 mov dword ptr [eax+0x238], 0x2F93F0
    c.ecx = R32(0x95F49Cu);  // 0030985D mov ecx, [0x0095F49C]
    W32(c.ecx + 0x23Cu, 0x2FD3A0u);  // 00309863 mov dword ptr [ecx+0x23C], 0x2FD3A0
    c.edx = R32(0x95F49Cu);  // 0030986D mov edx, [0x0095F49C]
    W32(c.edx + 0x240u, 0x2F93E0u);  // 00309873 mov dword ptr [edx+0x240], 0x2F93E0
    c.eax = R32(0x95F49Cu);  // 0030987D mov eax, [0x0095F49C]
    W32(c.eax + 0x244u, 0x2F93D0u);  // 00309882 mov dword ptr [eax+0x244], 0x2F93D0
    c.ecx = R32(0x95F49Cu);  // 0030988C mov ecx, [0x0095F49C]
    W32(c.ecx + 0x248u, 0x2F93C0u);  // 00309892 mov dword ptr [ecx+0x248], 0x2F93C0
    c.edx = R32(0x95F49Cu);  // 0030989C mov edx, [0x0095F49C]
    W32(c.edx + 0x24Cu, 0x2F93A0u);  // 003098A2 mov dword ptr [edx+0x24C], 0x2F93A0
    c.eax = R32(0x95F49Cu);  // 003098AC mov eax, [0x0095F49C]
    W32(c.eax + 0x250u, 0x2F9380u);  // 003098B1 mov dword ptr [eax+0x250], 0x2F9380
    c.ecx = R32(0x95F49Cu);  // 003098BB mov ecx, [0x0095F49C]
    W32(c.ecx + 0x254u, 0x2F9360u);  // 003098C1 mov dword ptr [ecx+0x254], 0x2F9360
    c.edx = R32(0x95F49Cu);  // 003098CB mov edx, [0x0095F49C]
    W32(c.edx + 0x258u, 0x2F9340u);  // 003098D1 mov dword ptr [edx+0x258], 0x2F9340
    c.eax = R32(0x95F49Cu);  // 003098DB mov eax, [0x0095F49C]
    W32(c.eax + 0x25Cu, 0x2F9320u);  // 003098E0 mov dword ptr [eax+0x25C], 0x2F9320
    c.ecx = R32(0x95F49Cu);  // 003098EA mov ecx, [0x0095F49C]
    W32(c.ecx + 0x260u, 0x308AF0u);  // 003098F0 mov dword ptr [ecx+0x260], 0x308AF0
    c.edx = R32(0x95F49Cu);  // 003098FA mov edx, [0x0095F49C]
    W32(c.edx + 0x264u, 0x2F92B0u);  // 00309900 mov dword ptr [edx+0x264], 0x2F92B0
    c.eax = R32(0x95F49Cu);  // 0030990A mov eax, [0x0095F49C]
    W32(c.eax + 0x380u, 0x307CF0u);  // 0030990F mov dword ptr [eax+0x380], 0x307CF0
    c.ecx = R32(0x95F49Cu);  // 00309919 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x384u, 0x307460u);  // 0030991F mov dword ptr [ecx+0x384], 0x307460
    c.edx = R32(0x95F49Cu);  // 00309929 mov edx, [0x0095F49C]
    W32(c.edx + 0x388u, 0x301BA0u);  // 0030992F mov dword ptr [edx+0x388], 0x301BA0
    c.eax = R32(0x95F49Cu);  // 00309939 mov eax, [0x0095F49C]
    W32(c.eax + 0x38Cu, 0x3051C0u);  // 0030993E mov dword ptr [eax+0x38C], 0x3051C0
    c.ecx = R32(0x95F49Cu);  // 00309948 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x390u, 0x3056A0u);  // 0030994E mov dword ptr [ecx+0x390], 0x3056A0
    c.edx = R32(0x95F49Cu);  // 00309958 mov edx, [0x0095F49C]
    W32(c.edx + 0x394u, 0x305660u);  // 0030995E mov dword ptr [edx+0x394], 0x305660
    c.eax = R32(0x95F49Cu);  // 00309968 mov eax, [0x0095F49C]
    W32(c.eax + 0x398u, 0x305150u);  // 0030996D mov dword ptr [eax+0x398], 0x305150
    c.ecx = R32(0x95F49Cu);  // 00309977 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x39Cu, 0x305630u);  // 0030997D mov dword ptr [ecx+0x39C], 0x305630
    c.edx = R32(0x95F49Cu);  // 00309987 mov edx, [0x0095F49C]
    W32(c.edx + 0x3A0u, 0x305110u);  // 0030998D mov dword ptr [edx+0x3A0], 0x305110
    c.eax = R32(0x95F49Cu);  // 00309997 mov eax, [0x0095F49C]
    W32(c.eax + 0x3A4u, 0x2FAD20u);  // 0030999C mov dword ptr [eax+0x3A4], 0x2FAD20
    c.ecx = R32(0x95F49Cu);  // 003099A6 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x3A8u, 0x2FACD0u);  // 003099AC mov dword ptr [ecx+0x3A8], 0x2FACD0
    c.edx = R32(0x95F49Cu);  // 003099B6 mov edx, [0x0095F49C]
    W32(c.edx + 0x3ACu, 0x2FAC80u);  // 003099BC mov dword ptr [edx+0x3AC], 0x2FAC80
    c.eax = R32(0x95F49Cu);  // 003099C6 mov eax, [0x0095F49C]
    W32(c.eax + 0x3B0u, 0x2FAC30u);  // 003099CB mov dword ptr [eax+0x3B0], 0x2FAC30
    c.ecx = R32(0x95F49Cu);  // 003099D5 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x4BCu, 0x2FD570u);  // 003099DB mov dword ptr [ecx+0x4BC], 0x2FD570
    c.edx = R32(0x95F49Cu);  // 003099E5 mov edx, [0x0095F49C]
    W32(c.edx + 0x3B4u, 0x3034E0u);  // 003099EB mov dword ptr [edx+0x3B4], 0x3034E0
    c.eax = R32(0x95F49Cu);  // 003099F5 mov eax, [0x0095F49C]
    W32(c.eax + 0x3B8u, 0x303400u);  // 003099FA mov dword ptr [eax+0x3B8], 0x303400
    c.ecx = R32(0x95F49Cu);  // 00309A04 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x3BCu, 0x303330u);  // 00309A0A mov dword ptr [ecx+0x3BC], 0x303330
    c.edx = R32(0x95F49Cu);  // 00309A14 mov edx, [0x0095F49C]
    W32(c.edx + 0x3C0u, 0x303260u);  // 00309A1A mov dword ptr [edx+0x3C0], 0x303260
    c.eax = R32(0x95F49Cu);  // 00309A24 mov eax, [0x0095F49C]
    W32(c.eax + 0x3C4u, 0x3031D0u);  // 00309A29 mov dword ptr [eax+0x3C4], 0x3031D0
    c.ecx = R32(0x95F49Cu);  // 00309A33 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x3C8u, 0x303150u);  // 00309A39 mov dword ptr [ecx+0x3C8], 0x303150
    c.edx = R32(0x95F49Cu);  // 00309A43 mov edx, [0x0095F49C]
    W32(c.edx + 0x3CCu, 0x2FABF0u);  // 00309A49 mov dword ptr [edx+0x3CC], 0x2FABF0
    c.eax = R32(0x95F49Cu);  // 00309A53 mov eax, [0x0095F49C]
    W32(c.eax + 0x3D0u, 0x2FAB10u);  // 00309A58 mov dword ptr [eax+0x3D0], 0x2FAB10
    c.ecx = R32(0x95F49Cu);  // 00309A62 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x3D4u, 0x308DF0u);  // 00309A68 mov dword ptr [ecx+0x3D4], 0x308DF0
    c.edx = R32(0x95F49Cu);  // 00309A72 mov edx, [0x0095F49C]
    W32(c.edx + 0x3D8u, 0x308FF0u);  // 00309A78 mov dword ptr [edx+0x3D8], 0x308FF0
    c.eax = R32(0x95F49Cu);  // 00309A82 mov eax, [0x0095F49C]
    W32(c.eax + 0x3DCu, 0x308CC0u);  // 00309A87 mov dword ptr [eax+0x3DC], 0x308CC0
    c.ecx = R32(0x95F49Cu);  // 00309A91 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x3E0u, 0x308FB0u);  // 00309A97 mov dword ptr [ecx+0x3E0], 0x308FB0
    c.edx = R32(0x95F49Cu);  // 00309AA1 mov edx, [0x0095F49C]
    W32(c.edx + 0x3E4u, 0x2FAA30u);  // 00309AA7 mov dword ptr [edx+0x3E4], 0x2FAA30
    c.eax = R32(0x95F49Cu);  // 00309AB1 mov eax, [0x0095F49C]
    W32(c.eax + 0x3E8u, 0x3050B0u);  // 00309AB6 mov dword ptr [eax+0x3E8], 0x3050B0
    c.ecx = R32(0x95F49Cu);  // 00309AC0 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x538u, 0x300530u);  // 00309AC6 mov dword ptr [ecx+0x538], 0x300530
    c.edx = R32(0x95F49Cu);  // 00309AD0 mov edx, [0x0095F49C]
    W32(c.edx + 0x53Cu, 0x2FD740u);  // 00309AD6 mov dword ptr [edx+0x53C], 0x2FD740
    c.eax = R32(0x95F49Cu);  // 00309AE0 mov eax, [0x0095F49C]
    W32(c.eax + 0x3ECu, 0x2FF320u);  // 00309AE5 mov dword ptr [eax+0x3EC], 0x2FF320
    c.ecx = R32(0x95F49Cu);  // 00309AEF mov ecx, [0x0095F49C]
    W32(c.ecx + 0x3F0u, 0x3045F0u);  // 00309AF5 mov dword ptr [ecx+0x3F0], 0x3045F0
    c.edx = R32(0x95F49Cu);  // 00309AFF mov edx, [0x0095F49C]
    W32(c.edx + 0x3F4u, 0x305050u);  // 00309B05 mov dword ptr [edx+0x3F4], 0x305050
    c.eax = R32(0x95F49Cu);  // 00309B0F mov eax, [0x0095F49C]
    W32(c.eax + 0x3F8u, 0x304FF0u);  // 00309B14 mov dword ptr [eax+0x3F8], 0x304FF0
    c.ecx = R32(0x95F49Cu);  // 00309B1E mov ecx, [0x0095F49C]
    W32(c.ecx + 0x3FCu, 0x2FA9D0u);  // 00309B24 mov dword ptr [ecx+0x3FC], 0x2FA9D0
    c.edx = R32(0x95F49Cu);  // 00309B2E mov edx, [0x0095F49C]
    W32(c.edx + 0x400u, 0x2FD520u);  // 00309B34 mov dword ptr [edx+0x400], 0x2FD520
    c.eax = R32(0x95F49Cu);  // 00309B3E mov eax, [0x0095F49C]
    W32(c.eax + 0x404u, 0x2FD4D0u);  // 00309B43 mov dword ptr [eax+0x404], 0x2FD4D0
    c.ecx = R32(0x95F49Cu);  // 00309B4D mov ecx, [0x0095F49C]
    W32(c.ecx + 0x408u, 0x304570u);  // 00309B53 mov dword ptr [ecx+0x408], 0x304570
    c.edx = R32(0x95F49Cu);  // 00309B5D mov edx, [0x0095F49C]
    W32(c.edx + 0x40Cu, 0x2FD490u);  // 00309B63 mov dword ptr [edx+0x40C], 0x2FD490
    c.eax = R32(0x95F49Cu);  // 00309B6D mov eax, [0x0095F49C]
    W32(c.eax + 0x410u, 0x2FA960u);  // 00309B72 mov dword ptr [eax+0x410], 0x2FA960
    c.ecx = R32(0x95F49Cu);  // 00309B7C mov ecx, [0x0095F49C]
    W32(c.ecx + 0x414u, 0x2FA830u);  // 00309B82 mov dword ptr [ecx+0x414], 0x2FA830
    c.edx = R32(0x95F49Cu);  // 00309B8C mov edx, [0x0095F49C]
    W32(c.edx + 0x418u, 0x2FF1A0u);  // 00309B92 mov dword ptr [edx+0x418], 0x2FF1A0
    c.eax = R32(0x95F49Cu);  // 00309B9C mov eax, [0x0095F49C]
    W32(c.eax + 0x41Cu, 0x2FA7F0u);  // 00309BA1 mov dword ptr [eax+0x41C], 0x2FA7F0
    c.ecx = R32(0x95F49Cu);  // 00309BAB mov ecx, [0x0095F49C]
    W32(c.ecx + 0x420u, 0x2FA7B0u);  // 00309BB1 mov dword ptr [ecx+0x420], 0x2FA7B0
    c.edx = R32(0x95F49Cu);  // 00309BBB mov edx, [0x0095F49C]
    W32(c.edx + 0x424u, 0x2FA770u);  // 00309BC1 mov dword ptr [edx+0x424], 0x2FA770
    c.eax = R32(0x95F49Cu);  // 00309BCB mov eax, [0x0095F49C]
    W32(c.eax + 0x428u, 0x2FA730u);  // 00309BD0 mov dword ptr [eax+0x428], 0x2FA730
    c.ecx = R32(0x95F49Cu);  // 00309BDA mov ecx, [0x0095F49C]
    W32(c.ecx + 0x42Cu, 0x3029B0u);  // 00309BE0 mov dword ptr [ecx+0x42C], 0x3029B0
    c.edx = R32(0x95F49Cu);  // 00309BEA mov edx, [0x0095F49C]
    W32(c.edx + 0x430u, 0x304500u);  // 00309BF0 mov dword ptr [edx+0x430], 0x304500
    c.eax = R32(0x95F49Cu);  // 00309BFA mov eax, [0x0095F49C]
    W32(c.eax + 0x434u, 0x2FF120u);  // 00309BFF mov dword ptr [eax+0x434], 0x2FF120
    c.ecx = R32(0x95F49Cu);  // 00309C09 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x438u, 0x2FA6C0u);  // 00309C0F mov dword ptr [ecx+0x438], 0x2FA6C0
    c.edx = R32(0x95F49Cu);  // 00309C19 mov edx, [0x0095F49C]
    W32(c.edx + 0x43Cu, 0x2FA650u);  // 00309C1F mov dword ptr [edx+0x43C], 0x2FA650
    c.eax = R32(0x95F49Cu);  // 00309C29 mov eax, [0x0095F49C]
    W32(c.eax + 0x440u, 0x308BB0u);  // 00309C2E mov dword ptr [eax+0x440], 0x308BB0
    c.ecx = R32(0x95F49Cu);  // 00309C38 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x444u, 0x2FA580u);  // 00309C3E mov dword ptr [ecx+0x444], 0x2FA580
    c.edx = R32(0x95F49Cu);  // 00309C48 mov edx, [0x0095F49C]
    W32(c.edx + 0x448u, 0x2FA500u);  // 00309C4E mov dword ptr [edx+0x448], 0x2FA500
    c.eax = R32(0x95F49Cu);  // 00309C58 mov eax, [0x0095F49C]
    W32(c.eax + 0x44Cu, 0x2FA4C0u);  // 00309C5D mov dword ptr [eax+0x44C], 0x2FA4C0
    c.ecx = R32(0x95F49Cu);  // 00309C67 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x450u, 0x2FA420u);  // 00309C6D mov dword ptr [ecx+0x450], 0x2FA420
    c.edx = R32(0x95F49Cu);  // 00309C77 mov edx, [0x0095F49C]
    W32(c.edx + 0x454u, 0x2FA3B0u);  // 00309C7D mov dword ptr [edx+0x454], 0x2FA3B0
    c.eax = R32(0x95F49Cu);  // 00309C87 mov eax, [0x0095F49C]
    W32(c.eax + 0x458u, 0x2FA2C0u);  // 00309C8C mov dword ptr [eax+0x458], 0x2FA2C0
    c.ecx = R32(0x95F49Cu);  // 00309C96 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x45Cu, 0x2FA250u);  // 00309C9C mov dword ptr [ecx+0x45C], 0x2FA250
    c.edx = R32(0x95F49Cu);  // 00309CA6 mov edx, [0x0095F49C]
    W32(c.edx + 0x460u, 0x2FA1E0u);  // 00309CAC mov dword ptr [edx+0x460], 0x2FA1E0
    c.eax = R32(0x95F49Cu);  // 00309CB6 mov eax, [0x0095F49C]
    W32(c.eax + 0x464u, 0x2FA160u);  // 00309CBB mov dword ptr [eax+0x464], 0x2FA160
    c.ecx = R32(0x95F49Cu);  // 00309CC5 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x468u, 0x2FA0E0u);  // 00309CCB mov dword ptr [ecx+0x468], 0x2FA0E0
    c.edx = R32(0x95F49Cu);  // 00309CD5 mov edx, [0x0095F49C]
    W32(c.edx + 0x46Cu, 0x2FA070u);  // 00309CDB mov dword ptr [edx+0x46C], 0x2FA070
    c.eax = R32(0x95F49Cu);  // 00309CE5 mov eax, [0x0095F49C]
    W32(c.eax + 0x470u, 0x2F9FF0u);  // 00309CEA mov dword ptr [eax+0x470], 0x2F9FF0
    c.ecx = R32(0x95F49Cu);  // 00309CF4 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x474u, 0x2F9EF0u);  // 00309CFA mov dword ptr [ecx+0x474], 0x2F9EF0
    c.edx = R32(0x95F49Cu);  // 00309D04 mov edx, [0x0095F49C]
    W32(c.edx + 0x478u, 0x2F9E80u);  // 00309D0A mov dword ptr [edx+0x478], 0x2F9E80
    c.eax = R32(0x95F49Cu);  // 00309D14 mov eax, [0x0095F49C]
    W32(c.eax + 0x47Cu, 0x2FF060u);  // 00309D19 mov dword ptr [eax+0x47C], 0x2FF060
    c.ecx = R32(0x95F49Cu);  // 00309D23 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x480u, 0x2F9E20u);  // 00309D29 mov dword ptr [ecx+0x480], 0x2F9E20
    c.edx = R32(0x95F49Cu);  // 00309D33 mov edx, [0x0095F49C]
    W32(c.edx + 0x48Cu, 0x2FEFF0u);  // 00309D39 mov dword ptr [edx+0x48C], 0x2FEFF0
    c.eax = R32(0x95F49Cu);  // 00309D43 mov eax, [0x0095F49C]
    W32(c.eax + 0x490u, 0x2F9E00u);  // 00309D48 mov dword ptr [eax+0x490], 0x2F9E00
    c.ecx = R32(0x95F49Cu);  // 00309D52 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x494u, 0x301AF0u);  // 00309D58 mov dword ptr [ecx+0x494], 0x301AF0
    c.edx = R32(0x95F49Cu);  // 00309D62 mov edx, [0x0095F49C]
    W32(c.edx + 0x498u, 0x301A50u);  // 00309D68 mov dword ptr [edx+0x498], 0x301A50
    c.eax = R32(0x95F49Cu);  // 00309D72 mov eax, [0x0095F49C]
    W32(c.eax + 0x488u, 0x3019B0u);  // 00309D77 mov dword ptr [eax+0x488], 0x3019B0
    c.ecx = R32(0x95F49Cu);  // 00309D81 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x49Cu, 0x301910u);  // 00309D87 mov dword ptr [ecx+0x49C], 0x301910
    c.edx = R32(0x95F49Cu);  // 00309D91 mov edx, [0x0095F49C]
    W32(c.edx + 0x4ACu, 0x301860u);  // 00309D97 mov dword ptr [edx+0x4AC], 0x301860
    c.eax = R32(0x95F49Cu);  // 00309DA1 mov eax, [0x0095F49C]
    W32(c.eax + 0x4A0u, 0x301790u);  // 00309DA6 mov dword ptr [eax+0x4A0], 0x301790
    c.ecx = R32(0x95F49Cu);  // 00309DB0 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x4A4u, 0x3016F0u);  // 00309DB6 mov dword ptr [ecx+0x4A4], 0x3016F0
    c.edx = R32(0x95F49Cu);  // 00309DC0 mov edx, [0x0095F49C]
    W32(c.edx + 0x4A8u, 0x301650u);  // 00309DC6 mov dword ptr [edx+0x4A8], 0x301650
    c.eax = R32(0x95F49Cu);  // 00309DD0 mov eax, [0x0095F49C]
    W32(c.eax + 0x4B0u, 0x304F50u);  // 00309DD5 mov dword ptr [eax+0x4B0], 0x304F50
    c.ecx = R32(0x95F49Cu);  // 00309DDF mov ecx, [0x0095F49C]
    W32(c.ecx + 0x4B4u, 0x304E60u);  // 00309DE5 mov dword ptr [ecx+0x4B4], 0x304E60
    c.edx = R32(0x95F49Cu);  // 00309DEF mov edx, [0x0095F49C]
    W32(c.edx + 0x484u, 0x300360u);  // 00309DF5 mov dword ptr [edx+0x484], 0x300360
    c.eax = R32(0x95F49Cu);  // 00309DFF mov eax, [0x0095F49C]
    W32(c.eax + 0x4B8u, 0x300320u);  // 00309E04 mov dword ptr [eax+0x4B8], 0x300320
    c.ecx = R32(0x95F49Cu);  // 00309E0E mov ecx, [0x0095F49C]
    W32(c.ecx + 0x4C0u, 0x2F9D90u);  // 00309E14 mov dword ptr [ecx+0x4C0], 0x2F9D90
    c.edx = R32(0x95F49Cu);  // 00309E1E mov edx, [0x0095F49C]
    W32(c.edx + 0x4C4u, 0x307350u);  // 00309E24 mov dword ptr [edx+0x4C4], 0x307350
    c.eax = R32(0x95F49Cu);  // 00309E2E mov eax, [0x0095F49C]
    W32(c.eax + 0x4C8u, 0x307CA0u);  // 00309E33 mov dword ptr [eax+0x4C8], 0x307CA0
    c.ecx = R32(0x95F49Cu);  // 00309E3D mov ecx, [0x0095F49C]
    W32(c.ecx + 0x4CCu, 0x304E00u);  // 00309E43 mov dword ptr [ecx+0x4CC], 0x304E00
    c.edx = R32(0x95F49Cu);  // 00309E4D mov edx, [0x0095F49C]
    W32(c.edx + 0x4D0u, 0x305610u);  // 00309E53 mov dword ptr [edx+0x4D0], 0x305610
    c.eax = R32(0x95F49Cu);  // 00309E5D mov eax, [0x0095F49C]
    W32(c.eax + 0x4D4u, 0x2F9D30u);  // 00309E62 mov dword ptr [eax+0x4D4], 0x2F9D30
    c.ecx = R32(0x95F49Cu);  // 00309E6C mov ecx, [0x0095F49C]
    W32(c.ecx + 0x4D8u, 0x2FD420u);  // 00309E72 mov dword ptr [ecx+0x4D8], 0x2FD420
    c.edx = R32(0x95F49Cu);  // 00309E7C mov edx, [0x0095F49C]
    W32(c.edx + 0x4DCu, 0x303CC0u);  // 00309E82 mov dword ptr [edx+0x4DC], 0x303CC0
    c.eax = R32(0x95F49Cu);  // 00309E8C mov eax, [0x0095F49C]
    W32(c.eax + 0x4E0u, 0x303C70u);  // 00309E91 mov dword ptr [eax+0x4E0], 0x303C70
    c.ecx = R32(0x95F49Cu);  // 00309E9B mov ecx, [0x0095F49C]
    W32(c.ecx + 0x4E4u, 0x300160u);  // 00309EA1 mov dword ptr [ecx+0x4E4], 0x300160
    c.edx = R32(0x95F49Cu);  // 00309EAB mov edx, [0x0095F49C]
    W32(c.edx + 0x4E8u, 0x2F9CD0u);  // 00309EB1 mov dword ptr [edx+0x4E8], 0x2F9CD0
    c.eax = R32(0x95F49Cu);  // 00309EBB mov eax, [0x0095F49C]
    W32(c.eax + 0x4ECu, 0x2F9BF0u);  // 00309EC0 mov dword ptr [eax+0x4EC], 0x2F9BF0
    c.ecx = R32(0x95F49Cu);  // 00309ECA mov ecx, [0x0095F49C]
    W32(c.ecx + 0x4F0u, 0x2F9BB0u);  // 00309ED0 mov dword ptr [ecx+0x4F0], 0x2F9BB0
    c.edx = R32(0x95F49Cu);  // 00309EDA mov edx, [0x0095F49C]
    W32(c.edx + 0x4F4u, 0x2F9B70u);  // 00309EE0 mov dword ptr [edx+0x4F4], 0x2F9B70
    c.eax = R32(0x95F49Cu);  // 00309EEA mov eax, [0x0095F49C]
    W32(c.eax + 0x4F8u, 0x2F9B10u);  // 00309EEF mov dword ptr [eax+0x4F8], 0x2F9B10
    c.ecx = R32(0x95F49Cu);  // 00309EF9 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x4FCu, 0x302060u);  // 00309EFF mov dword ptr [ecx+0x4FC], 0x302060
    c.edx = R32(0x95F49Cu);  // 00309F09 mov edx, [0x0095F49C]
    W32(c.edx + 0x500u, 0x2F9AD0u);  // 00309F0F mov dword ptr [edx+0x500], 0x2F9AD0
    c.eax = R32(0x95F49Cu);  // 00309F19 mov eax, [0x0095F49C]
    W32(c.eax + 0x504u, 0x2F9A90u);  // 00309F1E mov dword ptr [eax+0x504], 0x2F9A90
    c.ecx = R32(0x95F49Cu);  // 00309F28 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x508u, 0x2F9A50u);  // 00309F2E mov dword ptr [ecx+0x508], 0x2F9A50
    c.edx = R32(0x95F49Cu);  // 00309F38 mov edx, [0x0095F49C]
    W32(c.edx + 0x50Cu, 0x2F9A10u);  // 00309F3E mov dword ptr [edx+0x50C], 0x2F9A10
    c.eax = R32(0x95F49Cu);  // 00309F48 mov eax, [0x0095F49C]
    W32(c.eax + 0x510u, 0x2F99D0u);  // 00309F4D mov dword ptr [eax+0x510], 0x2F99D0
    c.ecx = R32(0x95F49Cu);  // 00309F57 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x514u, 0x3028D0u);  // 00309F5D mov dword ptr [ecx+0x514], 0x3028D0
    c.edx = R32(0x95F49Cu);  // 00309F67 mov edx, [0x0095F49C]
    W32(c.edx + 0x518u, 0x2F9900u);  // 00309F6D mov dword ptr [edx+0x518], 0x2F9900
    c.eax = R32(0x95F49Cu);  // 00309F77 mov eax, [0x0095F49C]
    W32(c.eax + 0x51Cu, 0x2F98A0u);  // 00309F7C mov dword ptr [eax+0x51C], 0x2F98A0
    c.ecx = R32(0x95F49Cu);  // 00309F86 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x520u, 0x2F9850u);  // 00309F8C mov dword ptr [ecx+0x520], 0x2F9850
    c.edx = R32(0x95F49Cu);  // 00309F96 mov edx, [0x0095F49C]
    W32(c.edx + 0x524u, 0x2F9800u);  // 00309F9C mov dword ptr [edx+0x524], 0x2F9800
    c.eax = R32(0x95F49Cu);  // 00309FA6 mov eax, [0x0095F49C]
    W32(c.eax + 0x528u, 0x2F97B0u);  // 00309FAB mov dword ptr [eax+0x528], 0x2F97B0
    c.ecx = R32(0x95F49Cu);  // 00309FB5 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x52Cu, 0x2F9760u);  // 00309FBB mov dword ptr [ecx+0x52C], 0x2F9760
    c.edx = R32(0x95F49Cu);  // 00309FC5 mov edx, [0x0095F49C]
    W32(c.edx + 0x530u, 0x2F9710u);  // 00309FCB mov dword ptr [edx+0x530], 0x2F9710
    c.eax = R32(0x95F49Cu);  // 00309FD5 mov eax, [0x0095F49C]
    W32(c.eax + 0x534u, 0x304DC0u);  // 00309FDA mov dword ptr [eax+0x534], 0x304DC0
    c.ecx = R32(0x95F49Cu);  // 00309FE4 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x154u, 0x2F4C20u);  // 00309FEA mov dword ptr [ecx+0x154], 0x2F4C20
    c.edx = R32(0x95F49Cu);  // 00309FF4 mov edx, [0x0095F49C]
    W32(c.edx + 0x158u, 0x2F4C00u);  // 00309FFA mov dword ptr [edx+0x158], 0x2F4C00
    CallAt(c, 0x00309030, 0x0030A009);  // 0030A004 call 0x00309030
    CallAt(c, 0x00303BB0, 0x0030A00E);  // 0030A009 call 0x00303BB0
    CallAt(c, 0x00302360, 0x0030A013);  // 0030A00E call 0x00302360
    c.eax = R32(0x95F49Cu);  // 0030A013 mov eax, [0x0095F49C]
    W32(c.eax + 0x908u, 0x15C50u);  // 0030A018 mov dword ptr [eax+0x908], 0x15C50
    c.ecx = R32(0x95F49Cu);  // 0030A022 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x90Cu, 0x15C70u);  // 0030A028 mov dword ptr [ecx+0x90C], 0x15C70
    c.edx = R32(0x95F49Cu);  // 0030A032 mov edx, [0x0095F49C]
    W32(c.edx + 0x910u, 0x15C90u);  // 0030A038 mov dword ptr [edx+0x910], 0x15C90
    c.eax = R32(0x95F49Cu);  // 0030A042 mov eax, [0x0095F49C]
    W32(c.eax + 0x914u, 0x15CB0u);  // 0030A047 mov dword ptr [eax+0x914], 0x15CB0
    c.ecx = R32(0x95F49Cu);  // 0030A051 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x918u, 0x15CD0u);  // 0030A057 mov dword ptr [ecx+0x918], 0x15CD0
    c.edx = R32(0x95F49Cu);  // 0030A061 mov edx, [0x0095F49C]
    W32(c.edx + 0x91Cu, 0x15CF0u);  // 0030A067 mov dword ptr [edx+0x91C], 0x15CF0
    c.eax = R32(0x95F49Cu);  // 0030A071 mov eax, [0x0095F49C]
    W32(c.eax + 0x920u, 0x15D10u);  // 0030A076 mov dword ptr [eax+0x920], 0x15D10
    c.ecx = R32(0x95F49Cu);  // 0030A080 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x924u, 0x15D30u);  // 0030A086 mov dword ptr [ecx+0x924], 0x15D30
    c.edx = R32(0x95F49Cu);  // 0030A090 mov edx, [0x0095F49C]
    W32(c.edx + 0x928u, 0x15D50u);  // 0030A096 mov dword ptr [edx+0x928], 0x15D50
    c.eax = R32(0x95F49Cu);  // 0030A0A0 mov eax, [0x0095F49C]
    W32(c.eax + 0x92Cu, 0x15D70u);  // 0030A0A5 mov dword ptr [eax+0x92C], 0x15D70
    c.ecx = R32(0x95F49Cu);  // 0030A0AF mov ecx, [0x0095F49C]
    W32(c.ecx + 0x930u, 0x15D90u);  // 0030A0B5 mov dword ptr [ecx+0x930], 0x15D90
    c.edx = R32(0x95F49Cu);  // 0030A0BF mov edx, [0x0095F49C]
    W32(c.edx + 0x934u, 0x15DB0u);  // 0030A0C5 mov dword ptr [edx+0x934], 0x15DB0
    c.eax = R32(0x95F49Cu);  // 0030A0CF mov eax, [0x0095F49C]
    W32(c.eax + 0x938u, 0x15DD0u);  // 0030A0D4 mov dword ptr [eax+0x938], 0x15DD0
    c.ecx = R32(0x95F49Cu);  // 0030A0DE mov ecx, [0x0095F49C]
    W32(c.ecx + 0x93Cu, 0x15DF0u);  // 0030A0E4 mov dword ptr [ecx+0x93C], 0x15DF0
    c.edx = R32(0x95F49Cu);  // 0030A0EE mov edx, [0x0095F49C]
    W32(c.edx + 0x940u, 0x15E10u);  // 0030A0F4 mov dword ptr [edx+0x940], 0x15E10
    c.eax = R32(0x95F49Cu);  // 0030A0FE mov eax, [0x0095F49C]
    W32(c.eax + 0x944u, 0x15E30u);  // 0030A103 mov dword ptr [eax+0x944], 0x15E30
    c.ecx = R32(0x95F49Cu);  // 0030A10D mov ecx, [0x0095F49C]
    W32(c.ecx + 0x948u, 0x15E50u);  // 0030A113 mov dword ptr [ecx+0x948], 0x15E50
    c.edx = R32(0x95F49Cu);  // 0030A11D mov edx, [0x0095F49C]
    W32(c.edx + 0x94Cu, 0x15E70u);  // 0030A123 mov dword ptr [edx+0x94C], 0x15E70
    c.eax = R32(0x95F49Cu);  // 0030A12D mov eax, [0x0095F49C]
    W32(c.eax + 0x950u, 0x15E90u);  // 0030A132 mov dword ptr [eax+0x950], 0x15E90
    c.ecx = R32(0x95F49Cu);  // 0030A13C mov ecx, [0x0095F49C]
    W32(c.ecx + 0x954u, 0x15EB0u);  // 0030A142 mov dword ptr [ecx+0x954], 0x15EB0
    c.edx = R32(0x95F49Cu);  // 0030A14C mov edx, [0x0095F49C]
    W32(c.edx + 0x95Cu, 0x15ED0u);  // 0030A152 mov dword ptr [edx+0x95C], 0x15ED0
    c.eax = R32(0x95F49Cu);  // 0030A15C mov eax, [0x0095F49C]
    W32(c.eax + 0x958u, 0x15F50u);  // 0030A161 mov dword ptr [eax+0x958], 0x15F50
    c.ecx = R32(0x95F49Cu);  // 0030A16B mov ecx, [0x0095F49C]
    W32(c.ecx + 0x964u, 0x16010u);  // 0030A171 mov dword ptr [ecx+0x964], 0x16010
    c.edx = R32(0x95F49Cu);  // 0030A17B mov edx, [0x0095F49C]
    W32(c.edx + 0x960u, 0x16090u);  // 0030A181 mov dword ptr [edx+0x960], 0x16090
    c.eax = R32(0x95F49Cu);  // 0030A18B mov eax, [0x0095F49C]
    W32(c.eax + 0x96Cu, 0x16150u);  // 0030A190 mov dword ptr [eax+0x96C], 0x16150
    c.ecx = R32(0x95F49Cu);  // 0030A19A mov ecx, [0x0095F49C]
    W32(c.ecx + 0x968u, 0x161D0u);  // 0030A1A0 mov dword ptr [ecx+0x968], 0x161D0
    c.edx = R32(0x95F49Cu);  // 0030A1AA mov edx, [0x0095F49C]
    W32(c.edx + 0x974u, 0x16290u);  // 0030A1B0 mov dword ptr [edx+0x974], 0x16290
    c.eax = R32(0x95F49Cu);  // 0030A1BA mov eax, [0x0095F49C]
    W32(c.eax + 0x970u, 0x16310u);  // 0030A1BF mov dword ptr [eax+0x970], 0x16310
    c.ecx = R32(0x95F49Cu);  // 0030A1C9 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x97Cu, 0x163D0u);  // 0030A1CF mov dword ptr [ecx+0x97C], 0x163D0
    c.edx = R32(0x95F49Cu);  // 0030A1D9 mov edx, [0x0095F49C]
    W32(c.edx + 0x978u, 0x16450u);  // 0030A1DF mov dword ptr [edx+0x978], 0x16450
    c.eax = R32(0x95F49Cu);  // 0030A1E9 mov eax, [0x0095F49C]
    W32(c.eax + 0x984u, 0x16530u);  // 0030A1EE mov dword ptr [eax+0x984], 0x16530
    c.ecx = R32(0x95F49Cu);  // 0030A1F8 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x980u, 0x165B0u);  // 0030A1FE mov dword ptr [ecx+0x980], 0x165B0
    c.edx = R32(0x95F49Cu);  // 0030A208 mov edx, [0x0095F49C]
    W32(c.edx + 0x98Cu, 0x16690u);  // 0030A20E mov dword ptr [edx+0x98C], 0x16690
    c.eax = R32(0x95F49Cu);  // 0030A218 mov eax, [0x0095F49C]
    W32(c.eax + 0x988u, 0x16700u);  // 0030A21D mov dword ptr [eax+0x988], 0x16700
    c.ecx = R32(0x95F49Cu);  // 0030A227 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x994u, 0x16770u);  // 0030A22D mov dword ptr [ecx+0x994], 0x16770
    c.edx = R32(0x95F49Cu);  // 0030A237 mov edx, [0x0095F49C]
    W32(c.edx + 0x990u, 0x167E0u);  // 0030A23D mov dword ptr [edx+0x990], 0x167E0
    c.eax = R32(0x95F49Cu);  // 0030A247 mov eax, [0x0095F49C]
    W32(c.eax + 0x99Cu, 0x16850u);  // 0030A24C mov dword ptr [eax+0x99C], 0x16850
    c.ecx = R32(0x95F49Cu);  // 0030A256 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x998u, 0x168D0u);  // 0030A25C mov dword ptr [ecx+0x998], 0x168D0
    c.edx = R32(0x95F49Cu);  // 0030A266 mov edx, [0x0095F49C]
    W32(c.edx + 0x9A4u, 0x16990u);  // 0030A26C mov dword ptr [edx+0x9A4], 0x16990
    c.eax = R32(0x95F49Cu);  // 0030A276 mov eax, [0x0095F49C]
    W32(c.eax + 0x9A0u, 0x169C0u);  // 0030A27B mov dword ptr [eax+0x9A0], 0x169C0
    c.ecx = R32(0x95F49Cu);  // 0030A285 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x9ACu, 0x16A00u);  // 0030A28B mov dword ptr [ecx+0x9AC], 0x16A00
    c.edx = R32(0x95F49Cu);  // 0030A295 mov edx, [0x0095F49C]
    W32(c.edx + 0x9A8u, 0x16A30u);  // 0030A29B mov dword ptr [edx+0x9A8], 0x16A30
    c.eax = R32(0x95F49Cu);  // 0030A2A5 mov eax, [0x0095F49C]
    W32(c.eax + 0x9B4u, 0x16A70u);  // 0030A2AA mov dword ptr [eax+0x9B4], 0x16A70
    c.ecx = R32(0x95F49Cu);  // 0030A2B4 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x9B0u, 0x16AA0u);  // 0030A2BA mov dword ptr [ecx+0x9B0], 0x16AA0
    c.edx = R32(0x95F49Cu);  // 0030A2C4 mov edx, [0x0095F49C]
    W32(c.edx + 0x9BCu, 0x16AF0u);  // 0030A2CA mov dword ptr [edx+0x9BC], 0x16AF0
    c.eax = R32(0x95F49Cu);  // 0030A2D4 mov eax, [0x0095F49C]
    W32(c.eax + 0x9B8u, 0x16B20u);  // 0030A2D9 mov dword ptr [eax+0x9B8], 0x16B20
    c.ecx = R32(0x95F49Cu);  // 0030A2E3 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x9C4u, 0x16B70u);  // 0030A2E9 mov dword ptr [ecx+0x9C4], 0x16B70
    c.edx = R32(0x95F49Cu);  // 0030A2F3 mov edx, [0x0095F49C]
    W32(c.edx + 0x9C0u, 0x16B90u);  // 0030A2F9 mov dword ptr [edx+0x9C0], 0x16B90
    c.eax = R32(0x95F49Cu);  // 0030A303 mov eax, [0x0095F49C]
    W32(c.eax + 0x9CCu, 0x16BB0u);  // 0030A308 mov dword ptr [eax+0x9CC], 0x16BB0
    c.ecx = R32(0x95F49Cu);  // 0030A312 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x9C8u, 0x16BD0u);  // 0030A318 mov dword ptr [ecx+0x9C8], 0x16BD0
    c.edx = R32(0x95F49Cu);  // 0030A322 mov edx, [0x0095F49C]
    W32(c.edx + 0x9D4u, 0x16BF0u);  // 0030A328 mov dword ptr [edx+0x9D4], 0x16BF0
    c.eax = R32(0x95F49Cu);  // 0030A332 mov eax, [0x0095F49C]
    W32(c.eax + 0x9D0u, 0x16C20u);  // 0030A337 mov dword ptr [eax+0x9D0], 0x16C20
    c.ecx = R32(0x95F49Cu);  // 0030A341 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x9DCu, 0x16C60u);  // 0030A347 mov dword ptr [ecx+0x9DC], 0x16C60
    c.edx = R32(0x95F49Cu);  // 0030A351 mov edx, [0x0095F49C]
    W32(c.edx + 0x9D8u, 0x16CD0u);  // 0030A357 mov dword ptr [edx+0x9D8], 0x16CD0
    c.eax = R32(0x95F49Cu);  // 0030A361 mov eax, [0x0095F49C]
    W32(c.eax + 0x9E4u, 0x16D70u);  // 0030A366 mov dword ptr [eax+0x9E4], 0x16D70
    c.ecx = R32(0x95F49Cu);  // 0030A370 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x9E0u, 0x16DE0u);  // 0030A376 mov dword ptr [ecx+0x9E0], 0x16DE0
    c.edx = R32(0x95F49Cu);  // 0030A380 mov edx, [0x0095F49C]
    W32(c.edx + 0x9ECu, 0x16EB0u);  // 0030A386 mov dword ptr [edx+0x9EC], 0x16EB0
    c.eax = R32(0x95F49Cu);  // 0030A390 mov eax, [0x0095F49C]
    W32(c.eax + 0x9E8u, 0x16F20u);  // 0030A395 mov dword ptr [eax+0x9E8], 0x16F20
    c.ecx = R32(0x95F49Cu);  // 0030A39F mov ecx, [0x0095F49C]
    W32(c.ecx + 0x9F4u, 0x16FC0u);  // 0030A3A5 mov dword ptr [ecx+0x9F4], 0x16FC0
    c.edx = R32(0x95F49Cu);  // 0030A3AF mov edx, [0x0095F49C]
    W32(c.edx + 0x9F0u, 0x17020u);  // 0030A3B5 mov dword ptr [edx+0x9F0], 0x17020
    c.eax = R32(0x95F49Cu);  // 0030A3BF mov eax, [0x0095F49C]
    c.esi = 0x17080u;  // 0030A3C4 mov esi, 0x17080
    W32(c.eax + 0x9FCu, c.esi);  // 0030A3C9 mov [eax+0x9FC], esi
    c.ecx = R32(0x95F49Cu);  // 0030A3CF mov ecx, [0x0095F49C]
    c.edx = 0x170E0u;  // 0030A3D5 mov edx, 0x170E0
    W32(c.ecx + 0x9F8u, c.edx);  // 0030A3DA mov [ecx+0x9F8], edx
    c.eax = R32(0x95F49Cu);  // 0030A3E0 mov eax, [0x0095F49C]
    W32(c.eax + 0xA04u, 0x17140u);  // 0030A3E5 mov dword ptr [eax+0xA04], 0x17140
    c.ecx = R32(0x95F49Cu);  // 0030A3EF mov ecx, [0x0095F49C]
    W32(c.ecx + 0xA00u, 0x171A0u);  // 0030A3F5 mov dword ptr [ecx+0xA00], 0x171A0
    c.eax = R32(0x95F49Cu);  // 0030A3FF mov eax, [0x0095F49C]
    W32(c.eax + 0xA0Cu, 0x17200u);  // 0030A404 mov dword ptr [eax+0xA0C], 0x17200
    c.ecx = R32(0x95F49Cu);  // 0030A40E mov ecx, [0x0095F49C]
    W32(c.ecx + 0xA08u, 0x17270u);  // 0030A414 mov dword ptr [ecx+0xA08], 0x17270
    c.eax = R32(0x95F49Cu);  // 0030A41E mov eax, [0x0095F49C]
    W32(c.eax + 0xA14u, 0x17310u);  // 0030A423 mov dword ptr [eax+0xA14], 0x17310
    c.ecx = R32(0x95F49Cu);  // 0030A42D mov ecx, [0x0095F49C]
    W32(c.ecx + 0xA10u, 0x17380u);  // 0030A433 mov dword ptr [ecx+0xA10], 0x17380
    c.eax = R32(0x95F49Cu);  // 0030A43D mov eax, [0x0095F49C]
    W32(c.eax + 0xA34u, 0x17420u);  // 0030A442 mov dword ptr [eax+0xA34], 0x17420
    c.ecx = R32(0x95F49Cu);  // 0030A44C mov ecx, [0x0095F49C]
    W32(c.ecx + 0xA30u, 0x17490u);  // 0030A452 mov dword ptr [ecx+0xA30], 0x17490
    c.eax = R32(0x95F49Cu);  // 0030A45C mov eax, [0x0095F49C]
    W32(c.eax + 0xA3Cu, 0x17530u);  // 0030A461 mov dword ptr [eax+0xA3C], 0x17530
    c.ecx = R32(0x95F49Cu);  // 0030A46B mov ecx, [0x0095F49C]
    W32(c.ecx + 0xA38u, 0x17590u);  // 0030A471 mov dword ptr [ecx+0xA38], 0x17590
    c.eax = R32(0x95F49Cu);  // 0030A47B mov eax, [0x0095F49C]
    W32(c.eax + 0xA44u, 0x175F0u);  // 0030A480 mov dword ptr [eax+0xA44], 0x175F0
    c.ecx = R32(0x95F49Cu);  // 0030A48A mov ecx, [0x0095F49C]
    W32(c.ecx + 0xA40u, 0x17650u);  // 0030A490 mov dword ptr [ecx+0xA40], 0x17650
    c.eax = R32(0x95F49Cu);  // 0030A49A mov eax, [0x0095F49C]
    c.ecx = 0x176B0u;  // 0030A49F mov ecx, 0x176B0
    W32(c.eax + 0xA4Cu, c.ecx);  // 0030A4A4 mov [eax+0xA4C], ecx
    c.edi = R32(0x95F49Cu);  // 0030A4AA mov edi, [0x0095F49C]
    c.eax = 0x17710u;  // 0030A4B0 mov eax, 0x17710
    W32(c.edi + 0xA48u, c.eax);  // 0030A4B5 mov [edi+0xA48], eax
    c.edi = R32(0x95F49Cu);  // 0030A4BB mov edi, [0x0095F49C]
    W32(c.edi + 0xA54u, 0x17770u);  // 0030A4C1 mov dword ptr [edi+0xA54], 0x17770
    c.edi = R32(0x95F49Cu);  // 0030A4CB mov edi, [0x0095F49C]
    W32(c.edi + 0xA50u, 0x177D0u);  // 0030A4D1 mov dword ptr [edi+0xA50], 0x177D0
    c.edi = R32(0x95F49Cu);  // 0030A4DB mov edi, [0x0095F49C]
    W32(c.edi + 0xA5Cu, 0x17830u);  // 0030A4E1 mov dword ptr [edi+0xA5C], 0x17830
    c.edi = R32(0x95F49Cu);  // 0030A4EB mov edi, [0x0095F49C]
    W32(c.edi + 0xA58u, 0x17890u);  // 0030A4F1 mov dword ptr [edi+0xA58], 0x17890
    c.edi = R32(0x95F49Cu);  // 0030A4FB mov edi, [0x0095F49C]
    W32(c.edi + 0xA64u, 0x178F0u);  // 0030A501 mov dword ptr [edi+0xA64], 0x178F0
    c.edi = R32(0x95F49Cu);  // 0030A50B mov edi, [0x0095F49C]
    W32(c.edi + 0xA60u, 0x17960u);  // 0030A511 mov dword ptr [edi+0xA60], 0x17960
    c.edi = R32(0x95F49Cu);  // 0030A51B mov edi, [0x0095F49C]
    W32(c.edi + 0xA74u, 0x17A30u);  // 0030A521 mov dword ptr [edi+0xA74], 0x17A30
    c.edi = R32(0x95F49Cu);  // 0030A52B mov edi, [0x0095F49C]
    W32(c.edi + 0xA70u, 0x17AA0u);  // 0030A531 mov dword ptr [edi+0xA70], 0x17AA0
    c.edi = R32(0x95F49Cu);  // 0030A53B mov edi, [0x0095F49C]
    W32(c.edi + 0xA7Cu, 0x17B70u);  // 0030A541 mov dword ptr [edi+0xA7C], 0x17B70
    c.edi = R32(0x95F49Cu);  // 0030A54B mov edi, [0x0095F49C]
    W32(c.edi + 0xA78u, 0x17BD0u);  // 0030A551 mov dword ptr [edi+0xA78], 0x17BD0
    c.edi = R32(0x95F49Cu);  // 0030A55B mov edi, [0x0095F49C]
    W32(c.edi + 0xA84u, c.esi);  // 0030A561 mov [edi+0xA84], esi
    c.esi = R32(0x95F49Cu);  // 0030A567 mov esi, [0x0095F49C]
    W32(c.esi + 0xA80u, c.edx);  // 0030A56D mov [esi+0xA80], edx
    c.edx = R32(0x95F49Cu);  // 0030A573 mov edx, [0x0095F49C]
    W32(c.edx + 0xA9Cu, 0x17C30u);  // 0030A579 mov dword ptr [edx+0xA9C], 0x17C30
    c.edx = R32(0x95F49Cu);  // 0030A583 mov edx, [0x0095F49C]
    W32(c.edx + 0xA98u, 0x17C90u);  // 0030A589 mov dword ptr [edx+0xA98], 0x17C90
    c.edx = R32(0x95F49Cu);  // 0030A593 mov edx, [0x0095F49C]
    W32(c.edx + 0xAA4u, 0x17CF0u);  // 0030A599 mov dword ptr [edx+0xAA4], 0x17CF0
    c.edx = R32(0x95F49Cu);  // 0030A5A3 mov edx, [0x0095F49C]
    W32(c.edx + 0xAA0u, 0x17D50u);  // 0030A5A9 mov dword ptr [edx+0xAA0], 0x17D50
    c.edx = R32(0x95F49Cu);  // 0030A5B3 mov edx, [0x0095F49C]
    W32(c.edx + 0xAC4u, c.ecx);  // 0030A5B9 mov [edx+0xAC4], ecx
    c.ecx = R32(0x95F49Cu);  // 0030A5BF mov ecx, [0x0095F49C]
    W32(c.ecx + 0xAC0u, c.eax);  // 0030A5C5 mov [ecx+0xAC0], eax
    c.edx = R32(0x95F49Cu);  // 0030A5CB mov edx, [0x0095F49C]
    W32(c.edx + 0xACCu, 0x17DB0u);  // 0030A5D1 mov dword ptr [edx+0xACC], 0x17DB0
    c.eax = R32(0x95F49Cu);  // 0030A5DB mov eax, [0x0095F49C]
    W32(c.eax + 0xAC8u, 0x17E20u);  // 0030A5E0 mov dword ptr [eax+0xAC8], 0x17E20
    c.ecx = R32(0x95F49Cu);  // 0030A5EA mov ecx, [0x0095F49C]
    W32(c.ecx + 0xADCu, 0x17EC0u);  // 0030A5F0 mov dword ptr [ecx+0xADC], 0x17EC0
    c.edx = R32(0x95F49Cu);  // 0030A5FA mov edx, [0x0095F49C]
    W32(c.edx + 0xAD8u, 0x17F30u);  // 0030A600 mov dword ptr [edx+0xAD8], 0x17F30
    c.eax = R32(0x95F49Cu);  // 0030A60A mov eax, [0x0095F49C]
    W32(c.eax + 0xAECu, 0x17FD0u);  // 0030A60F mov dword ptr [eax+0xAEC], 0x17FD0
    c.ecx = R32(0x95F49Cu);  // 0030A619 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xAE8u, 0x18040u);  // 0030A61F mov dword ptr [ecx+0xAE8], 0x18040
    c.edx = R32(0x95F49Cu);  // 0030A629 mov edx, [0x0095F49C]
    W32(c.edx + 0xAF4u, 0x180E0u);  // 0030A62F mov dword ptr [edx+0xAF4], 0x180E0
    c.eax = R32(0x95F49Cu);  // 0030A639 mov eax, [0x0095F49C]
    W32(c.eax + 0xAF0u, 0x18140u);  // 0030A63E mov dword ptr [eax+0xAF0], 0x18140
    c.ecx = R32(0x95F49Cu);  // 0030A648 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xB04u, 0x181A0u);  // 0030A64E mov dword ptr [ecx+0xB04], 0x181A0
    c.edx = R32(0x95F49Cu);  // 0030A658 mov edx, [0x0095F49C]
    W32(c.edx + 0xB00u, 0x18210u);  // 0030A65E mov dword ptr [edx+0xB00], 0x18210
    c.eax = R32(0x95F49Cu);  // 0030A668 mov eax, [0x0095F49C]
    W32(c.eax + 0xB0Cu, 0x182B0u);  // 0030A66D mov dword ptr [eax+0xB0C], 0x182B0
    c.ecx = R32(0x95F49Cu);  // 0030A677 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xB08u, 0x18310u);  // 0030A67D mov dword ptr [ecx+0xB08], 0x18310
    c.edx = R32(0x95F49Cu);  // 0030A687 mov edx, [0x0095F49C]
    W32(c.edx + 0xB14u, 0x18370u);  // 0030A68D mov dword ptr [edx+0xB14], 0x18370
    c.eax = R32(0x95F49Cu);  // 0030A697 mov eax, [0x0095F49C]
    W32(c.eax + 0xB10u, 0x183D0u);  // 0030A69C mov dword ptr [eax+0xB10], 0x183D0
    c.ecx = R32(0x95F49Cu);  // 0030A6A6 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xB1Cu, 0x18430u);  // 0030A6AC mov dword ptr [ecx+0xB1C], 0x18430
    c.edx = R32(0x95F49Cu);  // 0030A6B6 mov edx, [0x0095F49C]
    W32(c.edx + 0xB18u, 0x18490u);  // 0030A6BC mov dword ptr [edx+0xB18], 0x18490
    c.eax = R32(0x95F49Cu);  // 0030A6C6 mov eax, [0x0095F49C]
    W32(c.eax + 0xB24u, 0x18500u);  // 0030A6CB mov dword ptr [eax+0xB24], 0x18500
    c.ecx = R32(0x95F49Cu);  // 0030A6D5 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xB20u, 0x18560u);  // 0030A6DB mov dword ptr [ecx+0xB20], 0x18560
    c.edx = R32(0x95F49Cu);  // 0030A6E5 mov edx, [0x0095F49C]
    W32(c.edx + 0xB2Cu, 0x185D0u);  // 0030A6EB mov dword ptr [edx+0xB2C], 0x185D0
    c.eax = R32(0x95F49Cu);  // 0030A6F5 mov eax, [0x0095F49C]
    W32(c.eax + 0xB28u, 0x18640u);  // 0030A6FA mov dword ptr [eax+0xB28], 0x18640
    c.ecx = R32(0x95F49Cu);  // 0030A704 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xB34u, 0x18720u);  // 0030A70A mov dword ptr [ecx+0xB34], 0x18720
    c.edx = R32(0x95F49Cu);  // 0030A714 mov edx, [0x0095F49C]
    W32(c.edx + 0xB30u, 0x18790u);  // 0030A71A mov dword ptr [edx+0xB30], 0x18790
    c.eax = R32(0x95F49Cu);  // 0030A724 mov eax, [0x0095F49C]
    W32(c.eax + 0xB3Cu, 0x18870u);  // 0030A729 mov dword ptr [eax+0xB3C], 0x18870
    c.ecx = R32(0x95F49Cu);  // 0030A733 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xB38u, 0x188E0u);  // 0030A739 mov dword ptr [ecx+0xB38], 0x188E0
    c.edx = R32(0x95F49Cu);  // 0030A743 mov edx, [0x0095F49C]
    W32(c.edx + 0xB44u, 0x189C0u);  // 0030A749 mov dword ptr [edx+0xB44], 0x189C0
    c.eax = R32(0x95F49Cu);  // 0030A753 mov eax, [0x0095F49C]
    W32(c.eax + 0xB40u, 0x18A20u);  // 0030A758 mov dword ptr [eax+0xB40], 0x18A20
    c.ecx = R32(0x95F49Cu);  // 0030A762 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xB4Cu, 0x18A90u);  // 0030A768 mov dword ptr [ecx+0xB4C], 0x18A90
    c.edx = R32(0x95F49Cu);  // 0030A772 mov edx, [0x0095F49C]
    W32(c.edx + 0xB48u, 0x18AF0u);  // 0030A778 mov dword ptr [edx+0xB48], 0x18AF0
    c.eax = R32(0x95F49Cu);  // 0030A782 mov eax, [0x0095F49C]
    W32(c.eax + 0xB54u, 0x18B60u);  // 0030A787 mov dword ptr [eax+0xB54], 0x18B60
    c.ecx = R32(0x95F49Cu);  // 0030A791 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xB50u, 0x18BC0u);  // 0030A797 mov dword ptr [ecx+0xB50], 0x18BC0
    c.edx = R32(0x95F49Cu);  // 0030A7A1 mov edx, [0x0095F49C]
    W32(c.edx + 0xB5Cu, 0x18C30u);  // 0030A7A7 mov dword ptr [edx+0xB5C], 0x18C30
    c.eax = R32(0x95F49Cu);  // 0030A7B1 mov eax, [0x0095F49C]
    W32(c.eax + 0xB58u, 0x18C90u);  // 0030A7B6 mov dword ptr [eax+0xB58], 0x18C90
    c.ecx = R32(0x95F49Cu);  // 0030A7C0 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xB64u, 0x18CF0u);  // 0030A7C6 mov dword ptr [ecx+0xB64], 0x18CF0
    c.edx = R32(0x95F49Cu);  // 0030A7D0 mov edx, [0x0095F49C]
    W32(c.edx + 0xB60u, 0x18D50u);  // 0030A7D6 mov dword ptr [edx+0xB60], 0x18D50
    c.eax = R32(0x95F49Cu);  // 0030A7E0 mov eax, [0x0095F49C]
    W32(c.eax + 0xB6Cu, 0x18DB0u);  // 0030A7E5 mov dword ptr [eax+0xB6C], 0x18DB0
    c.ecx = R32(0x95F49Cu);  // 0030A7EF mov ecx, [0x0095F49C]
    W32(c.ecx + 0xB68u, 0x18E10u);  // 0030A7F5 mov dword ptr [ecx+0xB68], 0x18E10
    c.edx = R32(0x95F49Cu);  // 0030A7FF mov edx, [0x0095F49C]
    W32(c.edx + 0xB74u, 0x18E70u);  // 0030A805 mov dword ptr [edx+0xB74], 0x18E70
    c.eax = R32(0x95F49Cu);  // 0030A80F mov eax, [0x0095F49C]
    W32(c.eax + 0xB70u, 0x18ED0u);  // 0030A814 mov dword ptr [eax+0xB70], 0x18ED0
    c.ecx = R32(0x95F49Cu);  // 0030A81E mov ecx, [0x0095F49C]
    W32(c.ecx + 0xB7Cu, 0x18F40u);  // 0030A824 mov dword ptr [ecx+0xB7C], 0x18F40
    c.edx = R32(0x95F49Cu);  // 0030A82E mov edx, [0x0095F49C]
    W32(c.edx + 0xB78u, 0x18FA0u);  // 0030A834 mov dword ptr [edx+0xB78], 0x18FA0
    c.eax = R32(0x95F49Cu);  // 0030A83E mov eax, [0x0095F49C]
    W32(c.eax + 0xB84u, 0x19010u);  // 0030A843 mov dword ptr [eax+0xB84], 0x19010
    c.ecx = R32(0x95F49Cu);  // 0030A84D mov ecx, [0x0095F49C]
    W32(c.ecx + 0xB80u, 0x19070u);  // 0030A853 mov dword ptr [ecx+0xB80], 0x19070
    c.edx = R32(0x95F49Cu);  // 0030A85D mov edx, [0x0095F49C]
    W32(c.edx + 0xB8Cu, 0x190E0u);  // 0030A863 mov dword ptr [edx+0xB8C], 0x190E0
    c.eax = R32(0x95F49Cu);  // 0030A86D mov eax, [0x0095F49C]
    W32(c.eax + 0xB88u, 0x19140u);  // 0030A872 mov dword ptr [eax+0xB88], 0x19140
    c.ecx = R32(0x95F49Cu);  // 0030A87C mov ecx, [0x0095F49C]
    W32(c.ecx + 0xB94u, 0x191A0u);  // 0030A882 mov dword ptr [ecx+0xB94], 0x191A0
    c.edx = R32(0x95F49Cu);  // 0030A88C mov edx, [0x0095F49C]
    W32(c.edx + 0xB90u, 0x19200u);  // 0030A892 mov dword ptr [edx+0xB90], 0x19200
    c.eax = R32(0x95F49Cu);  // 0030A89C mov eax, [0x0095F49C]
    W32(c.eax + 0xB9Cu, 0x19260u);  // 0030A8A1 mov dword ptr [eax+0xB9C], 0x19260
    c.ecx = R32(0x95F49Cu);  // 0030A8AB mov ecx, [0x0095F49C]
    W32(c.ecx + 0xB98u, 0x192D0u);  // 0030A8B1 mov dword ptr [ecx+0xB98], 0x192D0
    c.edx = R32(0x95F49Cu);  // 0030A8BB mov edx, [0x0095F49C]
    W32(c.edx + 0xBA4u, 0x193B0u);  // 0030A8C1 mov dword ptr [edx+0xBA4], 0x193B0
    c.eax = R32(0x95F49Cu);  // 0030A8CB mov eax, [0x0095F49C]
    W32(c.eax + 0xBA0u, 0x19410u);  // 0030A8D0 mov dword ptr [eax+0xBA0], 0x19410
    c.ecx = R32(0x95F49Cu);  // 0030A8DA mov ecx, [0x0095F49C]
    W32(c.ecx + 0xBACu, 0x19470u);  // 0030A8E0 mov dword ptr [ecx+0xBAC], 0x19470
    c.edx = R32(0x95F49Cu);  // 0030A8EA mov edx, [0x0095F49C]
    W32(c.edx + 0xBA8u, 0x194D0u);  // 0030A8F0 mov dword ptr [edx+0xBA8], 0x194D0
    c.eax = R32(0x95F49Cu);  // 0030A8FA mov eax, [0x0095F49C]
    W32(c.eax + 0xBB4u, 0x19530u);  // 0030A8FF mov dword ptr [eax+0xBB4], 0x19530
    c.ecx = R32(0x95F49Cu);  // 0030A909 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xBB0u, 0x19590u);  // 0030A90F mov dword ptr [ecx+0xBB0], 0x19590
    c.edx = R32(0x95F49Cu);  // 0030A919 mov edx, [0x0095F49C]
    W32(c.edx + 0xBBCu, 0x195F0u);  // 0030A91F mov dword ptr [edx+0xBBC], 0x195F0
    c.eax = R32(0x95F49Cu);  // 0030A929 mov eax, [0x0095F49C]
    W32(c.eax + 0xBB8u, 0x19650u);  // 0030A92E mov dword ptr [eax+0xBB8], 0x19650
    c.ecx = R32(0x95F49Cu);  // 0030A938 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xBC4u, 0x196C0u);  // 0030A93E mov dword ptr [ecx+0xBC4], 0x196C0
    c.edx = R32(0x95F49Cu);  // 0030A948 mov edx, [0x0095F49C]
    W32(c.edx + 0xBC0u, 0x19720u);  // 0030A94E mov dword ptr [edx+0xBC0], 0x19720
    c.eax = R32(0x95F49Cu);  // 0030A958 mov eax, [0x0095F49C]
    W32(c.eax + 0xBCCu, 0x19790u);  // 0030A95D mov dword ptr [eax+0xBCC], 0x19790
    c.ecx = R32(0x95F49Cu);  // 0030A967 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xBC8u, 0x197F0u);  // 0030A96D mov dword ptr [ecx+0xBC8], 0x197F0
    c.edx = R32(0x95F49Cu);  // 0030A977 mov edx, [0x0095F49C]
    W32(c.edx + 0xBD4u, 0x19860u);  // 0030A97D mov dword ptr [edx+0xBD4], 0x19860
    c.eax = R32(0x95F49Cu);  // 0030A987 mov eax, [0x0095F49C]
    W32(c.eax + 0xBD0u, 0x198C0u);  // 0030A98C mov dword ptr [eax+0xBD0], 0x198C0
    c.ecx = R32(0x95F49Cu);  // 0030A996 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xBDCu, 0x19920u);  // 0030A99C mov dword ptr [ecx+0xBDC], 0x19920
    c.edx = R32(0x95F49Cu);  // 0030A9A6 mov edx, [0x0095F49C]
    W32(c.edx + 0xBD8u, 0x19980u);  // 0030A9AC mov dword ptr [edx+0xBD8], 0x19980
    c.eax = R32(0x95F49Cu);  // 0030A9B6 mov eax, [0x0095F49C]
    W32(c.eax + 0xBE4u, 0x199E0u);  // 0030A9BB mov dword ptr [eax+0xBE4], 0x199E0
    c.ecx = R32(0x95F49Cu);  // 0030A9C5 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xBE0u, 0x19A40u);  // 0030A9CB mov dword ptr [ecx+0xBE0], 0x19A40
    c.edx = R32(0x95F49Cu);  // 0030A9D5 mov edx, [0x0095F49C]
    W32(c.edx + 0xBECu, 0x19AA0u);  // 0030A9DB mov dword ptr [edx+0xBEC], 0x19AA0
    c.eax = R32(0x95F49Cu);  // 0030A9E5 mov eax, [0x0095F49C]
    W32(c.eax + 0xBE8u, 0x19B20u);  // 0030A9EA mov dword ptr [eax+0xBE8], 0x19B20
    c.ecx = R32(0x95F49Cu);  // 0030A9F4 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xBF4u, 0x19BD0u);  // 0030A9FA mov dword ptr [ecx+0xBF4], 0x19BD0
    c.edx = R32(0x95F49Cu);  // 0030AA04 mov edx, [0x0095F49C]
    W32(c.edx + 0xBF0u, 0x19C30u);  // 0030AA0A mov dword ptr [edx+0xBF0], 0x19C30
    c.eax = R32(0x95F49Cu);  // 0030AA14 mov eax, [0x0095F49C]
    W32(c.eax + 0xBFCu, 0x19C90u);  // 0030AA19 mov dword ptr [eax+0xBFC], 0x19C90
    c.ecx = R32(0x95F49Cu);  // 0030AA23 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xBF8u, 0x19CF0u);  // 0030AA29 mov dword ptr [ecx+0xBF8], 0x19CF0
    c.edx = R32(0x95F49Cu);  // 0030AA33 mov edx, [0x0095F49C]
    W32(c.edx + 0xC04u, 0x19D50u);  // 0030AA39 mov dword ptr [edx+0xC04], 0x19D50
    c.eax = R32(0x95F49Cu);  // 0030AA43 mov eax, [0x0095F49C]
    W32(c.eax + 0xC00u, 0x19DD0u);  // 0030AA48 mov dword ptr [eax+0xC00], 0x19DD0
    c.ecx = R32(0x95F49Cu);  // 0030AA52 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xC0Cu, 0x19E80u);  // 0030AA58 mov dword ptr [ecx+0xC0C], 0x19E80
    c.edx = R32(0x95F49Cu);  // 0030AA62 mov edx, [0x0095F49C]
    W32(c.edx + 0xC08u, 0x19EE0u);  // 0030AA68 mov dword ptr [edx+0xC08], 0x19EE0
    c.eax = R32(0x95F49Cu);  // 0030AA72 mov eax, [0x0095F49C]
    W32(c.eax + 0xC14u, 0x19F40u);  // 0030AA77 mov dword ptr [eax+0xC14], 0x19F40
    c.ecx = R32(0x95F49Cu);  // 0030AA81 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xC10u, 0x19FA0u);  // 0030AA87 mov dword ptr [ecx+0xC10], 0x19FA0
    c.edx = R32(0x95F49Cu);  // 0030AA91 mov edx, [0x0095F49C]
    W32(c.edx + 0xC1Cu, 0x1A010u);  // 0030AA97 mov dword ptr [edx+0xC1C], 0x1A010
    c.eax = R32(0x95F49Cu);  // 0030AAA1 mov eax, [0x0095F49C]
    W32(c.eax + 0xC18u, 0x1A070u);  // 0030AAA6 mov dword ptr [eax+0xC18], 0x1A070
    c.ecx = R32(0x95F49Cu);  // 0030AAB0 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xC24u, 0x1A0F0u);  // 0030AAB6 mov dword ptr [ecx+0xC24], 0x1A0F0
    c.edx = R32(0x95F49Cu);  // 0030AAC0 mov edx, [0x0095F49C]
    W32(c.edx + 0xC20u, 0x1A150u);  // 0030AAC6 mov dword ptr [edx+0xC20], 0x1A150
    c.eax = R32(0x95F49Cu);  // 0030AAD0 mov eax, [0x0095F49C]
    W32(c.eax + 0xC2Cu, 0x1A1B0u);  // 0030AAD5 mov dword ptr [eax+0xC2C], 0x1A1B0
    c.ecx = R32(0x95F49Cu);  // 0030AADF mov ecx, [0x0095F49C]
    W32(c.ecx + 0xC28u, 0x1A210u);  // 0030AAE5 mov dword ptr [ecx+0xC28], 0x1A210
    c.edx = R32(0x95F49Cu);  // 0030AAEF mov edx, [0x0095F49C]
    W32(c.edx + 0xC34u, 0x1A270u);  // 0030AAF5 mov dword ptr [edx+0xC34], 0x1A270
    c.eax = R32(0x95F49Cu);  // 0030AAFF mov eax, [0x0095F49C]
    W32(c.eax + 0xC30u, 0x1A2D0u);  // 0030AB04 mov dword ptr [eax+0xC30], 0x1A2D0
    c.ecx = R32(0x95F49Cu);  // 0030AB0E mov ecx, [0x0095F49C]
    W32(c.ecx + 0xC3Cu, 0x1A350u);  // 0030AB14 mov dword ptr [ecx+0xC3C], 0x1A350
    c.edx = R32(0x95F49Cu);  // 0030AB1E mov edx, [0x0095F49C]
    W32(c.edx + 0xC38u, 0x1A3B0u);  // 0030AB24 mov dword ptr [edx+0xC38], 0x1A3B0
    c.eax = R32(0x95F49Cu);  // 0030AB2E mov eax, [0x0095F49C]
    W32(c.eax + 0xC44u, 0x1A410u);  // 0030AB33 mov dword ptr [eax+0xC44], 0x1A410
    c.ecx = R32(0x95F49Cu);  // 0030AB3D mov ecx, [0x0095F49C]
    W32(c.ecx + 0xC40u, 0x1A470u);  // 0030AB43 mov dword ptr [ecx+0xC40], 0x1A470
    c.edx = R32(0x95F49Cu);  // 0030AB4D mov edx, [0x0095F49C]
    W32(c.edx + 0xC4Cu, 0x1A4D0u);  // 0030AB53 mov dword ptr [edx+0xC4C], 0x1A4D0
    c.eax = R32(0x95F49Cu);  // 0030AB5D mov eax, [0x0095F49C]
    W32(c.eax + 0xC48u, 0x1A530u);  // 0030AB62 mov dword ptr [eax+0xC48], 0x1A530
    c.ecx = R32(0x95F49Cu);  // 0030AB6C mov ecx, [0x0095F49C]
    W32(c.ecx + 0xC54u, 0x1A590u);  // 0030AB72 mov dword ptr [ecx+0xC54], 0x1A590
    c.edx = R32(0x95F49Cu);  // 0030AB7C mov edx, [0x0095F49C]
    W32(c.edx + 0xC50u, 0x1A5F0u);  // 0030AB82 mov dword ptr [edx+0xC50], 0x1A5F0
    c.eax = R32(0x95F49Cu);  // 0030AB8C mov eax, [0x0095F49C]
    W32(c.eax + 0xC5Cu, 0x1A650u);  // 0030AB91 mov dword ptr [eax+0xC5C], 0x1A650
    c.ecx = R32(0x95F49Cu);  // 0030AB9B mov ecx, [0x0095F49C]
    W32(c.ecx + 0xC58u, 0x1A6B0u);  // 0030ABA1 mov dword ptr [ecx+0xC58], 0x1A6B0
    c.edx = R32(0x95F49Cu);  // 0030ABAB mov edx, [0x0095F49C]
    W32(c.edx + 0xC64u, 0x1A710u);  // 0030ABB1 mov dword ptr [edx+0xC64], 0x1A710
    c.eax = R32(0x95F49Cu);  // 0030ABBB mov eax, [0x0095F49C]
    W32(c.eax + 0xC60u, 0x1A790u);  // 0030ABC0 mov dword ptr [eax+0xC60], 0x1A790
    c.ecx = R32(0x95F49Cu);  // 0030ABCA mov ecx, [0x0095F49C]
    W32(c.ecx + 0xC6Cu, 0x1A840u);  // 0030ABD0 mov dword ptr [ecx+0xC6C], 0x1A840
    c.edx = R32(0x95F49Cu);  // 0030ABDA mov edx, [0x0095F49C]
    W32(c.edx + 0xC68u, 0x1A8C0u);  // 0030ABE0 mov dword ptr [edx+0xC68], 0x1A8C0
    c.eax = R32(0x95F49Cu);  // 0030ABEA mov eax, [0x0095F49C]
    W32(c.eax + 0xC74u, 0x1A970u);  // 0030ABEF mov dword ptr [eax+0xC74], 0x1A970
    c.ecx = R32(0x95F49Cu);  // 0030ABF9 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xC70u, 0x1A9F0u);  // 0030ABFF mov dword ptr [ecx+0xC70], 0x1A9F0
    c.edx = R32(0x95F49Cu);  // 0030AC09 mov edx, [0x0095F49C]
    W32(c.edx + 0xC7Cu, 0x1AAA0u);  // 0030AC0F mov dword ptr [edx+0xC7C], 0x1AAA0
    c.eax = R32(0x95F49Cu);  // 0030AC19 mov eax, [0x0095F49C]
    W32(c.eax + 0xC78u, 0x1AB20u);  // 0030AC1E mov dword ptr [eax+0xC78], 0x1AB20
    c.ecx = R32(0x95F49Cu);  // 0030AC28 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xC84u, 0x1ABD0u);  // 0030AC2E mov dword ptr [ecx+0xC84], 0x1ABD0
    c.edx = R32(0x95F49Cu);  // 0030AC38 mov edx, [0x0095F49C]
    W32(c.edx + 0xC80u, 0x1AC30u);  // 0030AC3E mov dword ptr [edx+0xC80], 0x1AC30
    c.eax = R32(0x95F49Cu);  // 0030AC48 mov eax, [0x0095F49C]
    W32(c.eax + 0xC8Cu, 0x1AC90u);  // 0030AC4D mov dword ptr [eax+0xC8C], 0x1AC90
    c.ecx = R32(0x95F49Cu);  // 0030AC57 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xC88u, 0x1AD00u);  // 0030AC5D mov dword ptr [ecx+0xC88], 0x1AD00
    c.edx = R32(0x95F49Cu);  // 0030AC67 mov edx, [0x0095F49C]
    W32(c.edx + 0xC94u, 0x1ADA0u);  // 0030AC6D mov dword ptr [edx+0xC94], 0x1ADA0
    c.eax = R32(0x95F49Cu);  // 0030AC77 mov eax, [0x0095F49C]
    W32(c.eax + 0xC90u, 0x1AE00u);  // 0030AC7C mov dword ptr [eax+0xC90], 0x1AE00
    c.ecx = R32(0x95F49Cu);  // 0030AC86 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xC9Cu, 0x1AE60u);  // 0030AC8C mov dword ptr [ecx+0xC9C], 0x1AE60
    c.edx = R32(0x95F49Cu);  // 0030AC96 mov edx, [0x0095F49C]
    W32(c.edx + 0xC98u, 0x1AEC0u);  // 0030AC9C mov dword ptr [edx+0xC98], 0x1AEC0
    c.eax = R32(0x95F49Cu);  // 0030ACA6 mov eax, [0x0095F49C]
    W32(c.eax + 0xCA4u, 0x1AF20u);  // 0030ACAB mov dword ptr [eax+0xCA4], 0x1AF20
    c.ecx = R32(0x95F49Cu);  // 0030ACB5 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xCA0u, 0x1AF80u);  // 0030ACBB mov dword ptr [ecx+0xCA0], 0x1AF80
    c.edx = R32(0x95F49Cu);  // 0030ACC5 mov edx, [0x0095F49C]
    W32(c.edx + 0xCACu, 0x1B000u);  // 0030ACCB mov dword ptr [edx+0xCAC], 0x1B000
    c.eax = R32(0x95F49Cu);  // 0030ACD5 mov eax, [0x0095F49C]
    W32(c.eax + 0xCA8u, 0x1B060u);  // 0030ACDA mov dword ptr [eax+0xCA8], 0x1B060
    c.ecx = R32(0x95F49Cu);  // 0030ACE4 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xCB4u, 0x1B0E0u);  // 0030ACEA mov dword ptr [ecx+0xCB4], 0x1B0E0
    c.edx = R32(0x95F49Cu);  // 0030ACF4 mov edx, [0x0095F49C]
    W32(c.edx + 0xCB0u, 0x1B140u);  // 0030ACFA mov dword ptr [edx+0xCB0], 0x1B140
    c.eax = R32(0x95F49Cu);  // 0030AD04 mov eax, [0x0095F49C]
    W32(c.eax + 0xCBCu, 0x1B1A0u);  // 0030AD09 mov dword ptr [eax+0xCBC], 0x1B1A0
    c.ecx = R32(0x95F49Cu);  // 0030AD13 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xCB8u, 0x1B200u);  // 0030AD19 mov dword ptr [ecx+0xCB8], 0x1B200
    c.edx = R32(0x95F49Cu);  // 0030AD23 mov edx, [0x0095F49C]
    W32(c.edx + 0xCC4u, 0x1B260u);  // 0030AD29 mov dword ptr [edx+0xCC4], 0x1B260
    c.eax = R32(0x95F49Cu);  // 0030AD33 mov eax, [0x0095F49C]
    W32(c.eax + 0xCC0u, 0x1B2C0u);  // 0030AD38 mov dword ptr [eax+0xCC0], 0x1B2C0
    c.ecx = R32(0x95F49Cu);  // 0030AD42 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xCCCu, 0x1B340u);  // 0030AD48 mov dword ptr [ecx+0xCCC], 0x1B340
    c.edx = R32(0x95F49Cu);  // 0030AD52 mov edx, [0x0095F49C]
    W32(c.edx + 0xCC8u, 0x1B3A0u);  // 0030AD58 mov dword ptr [edx+0xCC8], 0x1B3A0
    c.eax = R32(0x95F49Cu);  // 0030AD62 mov eax, [0x0095F49C]
    W32(c.eax + 0xCD4u, 0x1B400u);  // 0030AD67 mov dword ptr [eax+0xCD4], 0x1B400
    c.ecx = R32(0x95F49Cu);  // 0030AD71 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xCD0u, 0x1B460u);  // 0030AD77 mov dword ptr [ecx+0xCD0], 0x1B460
    c.edx = R32(0x95F49Cu);  // 0030AD81 mov edx, [0x0095F49C]
    W32(c.edx + 0xCECu, 0x1B4C0u);  // 0030AD87 mov dword ptr [edx+0xCEC], 0x1B4C0
    c.eax = R32(0x95F49Cu);  // 0030AD91 mov eax, [0x0095F49C]
    c.edi = Pop(c);  // 0030AD96 pop edi
    W32(c.eax + 0xCE8u, 0x1B520u);  // 0030AD97 mov dword ptr [eax+0xCE8], 0x1B520
    c.esi = Pop(c);  // 0030ADA1 pop esi
    return Ret(c);  // 0030ADA2 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002FE6F0) { decomp::Scr_SetObjectiveString(ctx); }
DECOMP_FUNC(003094A0) { decomp::GameApi_FillTable2(ctx); }
