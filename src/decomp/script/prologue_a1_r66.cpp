// script / PROLOGUE mission section, agent 1 round 66: prologue functions whose code is the same, instruction for
// instruction, as a mission script function already decompiled (only the addresses differ: the section's own
// callees, globals, keys and return addresses), generated from that function's body with every address moved
// to the copy's own and checked against the copy's listing line by line.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// std_list_InsertRange_Catch_PROLOGUE (0045F4F5): a catch block of std_list_InsertRange_PROLOGUE: the nodes inserted so far erased (BroLvl_prologue_StringList_Erase) and the exception thrown on; ret 0x10 (the same code as std_list_InsertRange_Catch, 0x0045F445, of PROLOGUE)
void std_list_InsertRange_Catch_PROLOGUE(X86Context& c) {
    c.esi = R32(c.ebp - 0x18u);  // 0045F4F5 mov esi, [ebp-0x18]
    c.edi = R32(c.ebp + 0xCu);  // 0045F4F8 mov edi, [ebp+0x0C]
    if (c.esi == c.edi) goto loc_0045F51A;  // 0045F4FD jz 0x0045F51A
    c.ebx = R32(c.ebp - 0x14u);  // 0045F4FF mov ebx, [ebp-0x14]
loc_0045F502:
    c.edx = R32(c.ebp + 0x8u);  // 0045F502 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x4u);  // 0045F505 mov eax, [edx+0x04]
    Push(c, c.eax);  // 0045F508 push eax
    c.eax = c.ebp + 0xCu;  // 0045F509 lea eax, [ebp+0x0C]
    Push(c, c.eax);  // 0045F50C push eax
    c.ecx = c.ebx;  // 0045F50D mov ecx, ebx
    CallAt(c, 0x0045D440, 0x0045F514);  // 0045F50F call 0x0045D440
    c.esi = R32(c.esi);  // 0045F514 mov esi, [esi]
    if (c.esi != c.edi) goto loc_0045F502;  // 0045F518 jnz 0x0045F502
loc_0045F51A:
    Push(c, 0x0u);  // 0045F51A push 0x00
    Push(c, 0x0u);  // 0045F51C push 0x00
    CallAt(c, 0x001F2302, 0x0045F523);  // 0045F51E call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0045F523 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0045F526 pop edi
    c.esi = Pop(c);  // 0045F527 pop esi
    W32(c.fs_base, c.ecx);  // 0045F528 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045F52F pop ebx
    c.esp = c.ebp;  // 0045F530 mov esp, ebp
    c.ebp = Pop(c);  // 0045F532 pop ebp
    return Ret(c, 0x10);  // 0045F533 ret 0x10
}

// std_list_InsertRange_Catch_PROLOGUE_45F5A5 (0045F5A5): a catch block of std_list_InsertRange_PROLOGUE: the nodes inserted so far erased (BroLvl_prologue_StringList_Erase) and the exception thrown on; ret 0x10 (the same code as std_list_InsertRange_Catch, 0x0045F445, of PROLOGUE)
void std_list_InsertRange_Catch_PROLOGUE_45F5A5(X86Context& c) {
    c.esi = R32(c.ebp - 0x18u);  // 0045F5A5 mov esi, [ebp-0x18]
    c.edi = R32(c.ebp + 0xCu);  // 0045F5A8 mov edi, [ebp+0x0C]
    if (c.esi == c.edi) goto loc_0045F5CA;  // 0045F5AD jz 0x0045F5CA
    c.ebx = R32(c.ebp - 0x14u);  // 0045F5AF mov ebx, [ebp-0x14]
loc_0045F5B2:
    c.edx = R32(c.ebp + 0x8u);  // 0045F5B2 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x4u);  // 0045F5B5 mov eax, [edx+0x04]
    Push(c, c.eax);  // 0045F5B8 push eax
    c.eax = c.ebp + 0xCu;  // 0045F5B9 lea eax, [ebp+0x0C]
    Push(c, c.eax);  // 0045F5BC push eax
    c.ecx = c.ebx;  // 0045F5BD mov ecx, ebx
    CallAt(c, 0x0045F050, 0x0045F5C4);  // 0045F5BF call 0x0045F050
    c.esi = R32(c.esi);  // 0045F5C4 mov esi, [esi]
    if (c.esi != c.edi) goto loc_0045F5B2;  // 0045F5C8 jnz 0x0045F5B2
loc_0045F5CA:
    Push(c, 0x0u);  // 0045F5CA push 0x00
    Push(c, 0x0u);  // 0045F5CC push 0x00
    CallAt(c, 0x001F2302, 0x0045F5D3);  // 0045F5CE call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0045F5D3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0045F5D6 pop edi
    c.esi = Pop(c);  // 0045F5D7 pop esi
    W32(c.fs_base, c.ecx);  // 0045F5D8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045F5DF pop ebx
    c.esp = c.ebp;  // 0045F5E0 mov esp, ebp
    c.ebp = Pop(c);  // 0045F5E2 pop ebp
    return Ret(c, 0x10);  // 0045F5E3 ret 0x10
}

// HashMap_CopyFrom_PROLOGUE (0045F760): (ecx map, other; ret 4) other's bucket vector size, traits and list copied (WordVector_Resize_PROLOGUE, std_list_InsertRange_PROLOGUE) and the buckets pointed at the copied nodes (the same code as HashMap_CopyFrom_PROLOGUE, 0x0045F650, of PROLOGUE)
void HashMap_CopyFrom_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0045F760 push ebp
    c.ebp = c.esp;  // 0045F761 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0045F763 push 0xFFFFFFFF
    Push(c, 0x33E550u);  // 0045F765 push 0x33E550
    c.eax = R32(c.fs_base);  // 0045F76A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045F770 push eax
    W32(c.fs_base, c.esp);  // 0045F771 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0045F778 sub esp, 0x08
    Push(c, c.ebx);  // 0045F77B push ebx
    Push(c, c.esi);  // 0045F77C push esi
    Push(c, c.edi);  // 0045F77D push edi
    c.edi = R32(c.ebp + 0x8u);  // 0045F77E mov edi, [ebp+0x08]
    c.esi = c.ecx;  // 0045F781 mov esi, ecx
    c.ecx = R32(c.edi + 0x14u);  // 0045F783 mov ecx, [edi+0x14]
    ua = c.ecx;
    c.edx = R32(c.esi + 0x8u);  // 0045F788 mov edx, [esi+0x08]
    W32(c.ebp - 0x10u, c.esp);  // 0045F78B mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.esi);  // 0045F78E mov [ebp-0x14], esi
    if (ua == 0) {  // 0045F791 jnz 0x0045F797
        c.eax = 0u;  // 0045F793 xor eax, eax
        goto loc_0045F79F;  // 0045F795 jmp 0x0045F79F
    }
    c.eax = R32(c.edi + 0x18u);  // 0045F797 mov eax, [edi+0x18]
    c.eax = c.eax - c.ecx;  // 0045F79A sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0045F79C sar eax, 0x02
loc_0045F79F:
    Push(c, c.edx);  // 0045F79F push edx
    c.ecx = c.esi + 0x10u;  // 0045F7A0 lea ecx, [esi+0x10]
    Push(c, c.eax);  // 0045F7A3 push eax
    CallAt(c, 0x0045F250, 0x0045F7A9);  // 0045F7A4 call 0x0045F250
    c.eax = R32(c.edi + 0x20u);  // 0045F7A9 mov eax, [edi+0x20]
    W32(c.esi + 0x20u, c.eax);  // 0045F7AC mov [esi+0x20], eax
    c.ecx = R32(c.edi + 0x24u);  // 0045F7AF mov ecx, [edi+0x24]
    W32(c.esi + 0x24u, c.ecx);  // 0045F7B2 mov [esi+0x24], ecx
    c.ebx = c.esi + 0x4u;  // 0045F7B5 lea ebx, [esi+0x04]
    c.ecx = c.ebx;  // 0045F7B8 mov ecx, ebx
    CallAt(c, 0x0045CA00, 0x0045F7BF);  // 0045F7BA call 0x0045CA00
    c.eax = R32(c.edi + 0x8u);  // 0045F7BF mov eax, [edi+0x08]
    c.edx = R32(c.ebp + 0x8u);  // 0045F7C2 mov edx, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0045F7C5 mov ecx, [eax]
    Push(c, c.edx);  // 0045F7C7 push edx
    Push(c, c.eax);  // 0045F7C8 push eax
    c.eax = R32(c.esi + 0x8u);  // 0045F7C9 mov eax, [esi+0x08]
    Push(c, c.ecx);  // 0045F7CC push ecx
    Push(c, c.eax);  // 0045F7CD push eax
    c.ecx = c.ebx;  // 0045F7CE mov ecx, ebx
    W32(c.ebp - 0x4u, 0x0u);  // 0045F7D0 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0045F490, 0x0045F7DC);  // 0045F7D7 call 0x0045F490
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 0045F7DC mov al, byte ptr [edi]
    c.ecx = R32(c.esi + 0x8u);  // 0045F7DE mov ecx, [esi+0x08]
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0045F7E1 mov byte ptr [esi], al
    c.edx = R32(c.ecx);  // 0045F7E3 mov edx, [ecx]
    c.eax = R32(c.edi + 0x8u);  // 0045F7E5 mov eax, [edi+0x08]
    c.ebx = R32(c.eax);  // 0045F7E8 mov ebx, [eax]
    W32(c.ebp + 0x8u, c.edx);  // 0045F7EA mov [ebp+0x08], edx
    c.edx = 0u;  // 0045F7ED xor edx, edx
loc_0045F7F0:
    c.ecx = R32(c.esi + 0x14u);  // 0045F7F0 mov ecx, [esi+0x14]
    if (c.ecx == 0) goto loc_0045F85A;  // 0045F7F5 jz 0x0045F85A
    c.eax = R32(c.esi + 0x18u);  // 0045F7F7 mov eax, [esi+0x18]
    c.eax = c.eax - c.ecx;  // 0045F7FA sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0045F7FC sar eax, 0x02
    if (c.edx >= c.eax) goto loc_0045F85A;  // 0045F801 jnb 0x0045F85A
    c.eax = R32(c.edi + 0x14u);  // 0045F803 mov eax, [edi+0x14]
    c.ecx = c.edx * 4;  // 0045F806 lea ecx, [edx*4]
    c.eax = c.eax + c.ecx;  // 0045F80D add eax, ecx
    if (c.ebx == R32(c.eax)) {  // 0045F811 jnz 0x0045F820
        c.eax = R32(c.esi + 0x14u);  // 0045F813 mov eax, [esi+0x14]
        c.eax = c.eax + c.ecx;  // 0045F816 add eax, ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0045F818 mov ecx, [ebp+0x08]
        W32(c.eax, c.ecx);  // 0045F81B mov [eax], ecx
        c.edx = c.edx + 1u;  // 0045F81D inc edx
        goto loc_0045F7F0;  // 0045F81E jmp 0x0045F7F0
    }
    c.eax = R32(c.ebp + 0x8u);  // 0045F820 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0045F823 mov ecx, [eax]
    c.ebx = R32(c.ebx);  // 0045F825 mov ebx, [ebx]
    W32(c.ebp + 0x8u, c.ecx);  // 0045F827 mov [ebp+0x08], ecx
    goto loc_0045F7F0;  // 0045F82A jmp 0x0045F7F0
loc_0045F85A:
    c.ecx = R32(c.ebp - 0xCu);  // 0045F85A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0045F85D pop edi
    c.esi = Pop(c);  // 0045F85E pop esi
    W32(c.fs_base, c.ecx);  // 0045F85F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045F866 pop ebx
    c.esp = c.ebp;  // 0045F867 mov esp, ebp
    c.ebp = Pop(c);  // 0045F869 pop ebp
    return Ret(c, 0x4);  // 0045F86A ret 0x04
}

// HashMap_CopyFrom_Catch_PROLOGUE (0045F82C): a catch block of HashMap_CopyFrom_PROLOGUE: the list cleared (std_list_Clear_PROLOGUE_45E540), the buckets reset (std_fill_u32_PROLOGUE) and the exception thrown on; ret 4 (the same code as HashMap_CopyFrom_Catch, 0x0045F71C, of PROLOGUE)
void HashMap_CopyFrom_Catch_PROLOGUE(X86Context& c) {
    c.esi = R32(c.ebp - 0x14u);  // 0045F82C mov esi, [ebp-0x14]
    c.ecx = c.esi + 0x4u;  // 0045F82F lea ecx, [esi+0x04]
    CallAt(c, 0x0045CA00, 0x0045F837);  // 0045F832 call 0x0045CA00
    c.eax = R32(c.esi + 0x18u);  // 0045F837 mov eax, [esi+0x18]
    c.edx = R32(c.esi + 0x8u);  // 0045F83A mov edx, [esi+0x08]
    c.esi = R32(c.esi + 0x14u);  // 0045F83D mov esi, [esi+0x14]
    c.ecx = c.ebp + 0x8u;  // 0045F840 lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 0045F843 push ecx
    Push(c, c.eax);  // 0045F844 push eax
    Push(c, c.esi);  // 0045F845 push esi
    W32(c.ebp + 0x8u, c.edx);  // 0045F846 mov [ebp+0x08], edx
    CallAt(c, 0x00458F40, 0x0045F84E);  // 0045F849 call 0x00458F40
    c.esp = c.esp + 0xCu;  // 0045F84E add esp, 0x0C
    Push(c, 0x0u);  // 0045F851 push 0x00
    Push(c, 0x0u);  // 0045F853 push 0x00
    CallAt(c, 0x001F2302, 0x0045F85A);  // 0045F855 call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0045F85A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0045F85D pop edi
    c.esi = Pop(c);  // 0045F85E pop esi
    W32(c.fs_base, c.ecx);  // 0045F85F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045F866 pop ebx
    c.esp = c.ebp;  // 0045F867 mov esp, ebp
    c.ebp = Pop(c);  // 0045F869 pop ebp
    return Ret(c, 0x4);  // 0045F86A ret 0x04
}

// HashMap_CopyFrom_PROLOGUE_45FD30 (0045FD30): (ecx map, other; ret 4) other's bucket vector size, traits and list copied (WordVector_Resize_PROLOGUE, std_list_InsertRange_PROLOGUE) and the buckets pointed at the copied nodes (the same code as HashMap_CopyFrom_PROLOGUE, 0x0045F650, of PROLOGUE)
void HashMap_CopyFrom_PROLOGUE_45FD30(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0045FD30 push ebp
    c.ebp = c.esp;  // 0045FD31 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0045FD33 push 0xFFFFFFFF
    Push(c, 0x33E6B0u);  // 0045FD35 push 0x33E6B0
    c.eax = R32(c.fs_base);  // 0045FD3A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045FD40 push eax
    W32(c.fs_base, c.esp);  // 0045FD41 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0045FD48 sub esp, 0x08
    Push(c, c.ebx);  // 0045FD4B push ebx
    Push(c, c.esi);  // 0045FD4C push esi
    Push(c, c.edi);  // 0045FD4D push edi
    c.edi = R32(c.ebp + 0x8u);  // 0045FD4E mov edi, [ebp+0x08]
    c.esi = c.ecx;  // 0045FD51 mov esi, ecx
    c.ecx = R32(c.edi + 0x14u);  // 0045FD53 mov ecx, [edi+0x14]
    ua = c.ecx;
    c.edx = R32(c.esi + 0x8u);  // 0045FD58 mov edx, [esi+0x08]
    W32(c.ebp - 0x10u, c.esp);  // 0045FD5B mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.esi);  // 0045FD5E mov [ebp-0x14], esi
    if (ua == 0) {  // 0045FD61 jnz 0x0045FD67
        c.eax = 0u;  // 0045FD63 xor eax, eax
        goto loc_0045FD6F;  // 0045FD65 jmp 0x0045FD6F
    }
    c.eax = R32(c.edi + 0x18u);  // 0045FD67 mov eax, [edi+0x18]
    c.eax = c.eax - c.ecx;  // 0045FD6A sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0045FD6C sar eax, 0x02
loc_0045FD6F:
    Push(c, c.edx);  // 0045FD6F push edx
    c.ecx = c.esi + 0x10u;  // 0045FD70 lea ecx, [esi+0x10]
    Push(c, c.eax);  // 0045FD73 push eax
    CallAt(c, 0x0045F250, 0x0045FD79);  // 0045FD74 call 0x0045F250
    c.eax = R32(c.edi + 0x20u);  // 0045FD79 mov eax, [edi+0x20]
    W32(c.esi + 0x20u, c.eax);  // 0045FD7C mov [esi+0x20], eax
    c.ecx = R32(c.edi + 0x24u);  // 0045FD7F mov ecx, [edi+0x24]
    W32(c.esi + 0x24u, c.ecx);  // 0045FD82 mov [esi+0x24], ecx
    c.ebx = c.esi + 0x4u;  // 0045FD85 lea ebx, [esi+0x04]
    c.ecx = c.ebx;  // 0045FD88 mov ecx, ebx
    CallAt(c, 0x0045F3A0, 0x0045FD8F);  // 0045FD8A call 0x0045F3A0
    c.eax = R32(c.edi + 0x8u);  // 0045FD8F mov eax, [edi+0x08]
    c.edx = R32(c.ebp + 0x8u);  // 0045FD92 mov edx, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0045FD95 mov ecx, [eax]
    Push(c, c.edx);  // 0045FD97 push edx
    Push(c, c.eax);  // 0045FD98 push eax
    c.eax = R32(c.esi + 0x8u);  // 0045FD99 mov eax, [esi+0x08]
    Push(c, c.ecx);  // 0045FD9C push ecx
    Push(c, c.eax);  // 0045FD9D push eax
    c.ecx = c.ebx;  // 0045FD9E mov ecx, ebx
    W32(c.ebp - 0x4u, 0x0u);  // 0045FDA0 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0045F540, 0x0045FDAC);  // 0045FDA7 call 0x0045F540
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 0045FDAC mov al, byte ptr [edi]
    c.ecx = R32(c.esi + 0x8u);  // 0045FDAE mov ecx, [esi+0x08]
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0045FDB1 mov byte ptr [esi], al
    c.edx = R32(c.ecx);  // 0045FDB3 mov edx, [ecx]
    c.eax = R32(c.edi + 0x8u);  // 0045FDB5 mov eax, [edi+0x08]
    c.ebx = R32(c.eax);  // 0045FDB8 mov ebx, [eax]
    W32(c.ebp + 0x8u, c.edx);  // 0045FDBA mov [ebp+0x08], edx
    c.edx = 0u;  // 0045FDBD xor edx, edx
loc_0045FDC0:
    c.ecx = R32(c.esi + 0x14u);  // 0045FDC0 mov ecx, [esi+0x14]
    if (c.ecx == 0) goto loc_0045FE2A;  // 0045FDC5 jz 0x0045FE2A
    c.eax = R32(c.esi + 0x18u);  // 0045FDC7 mov eax, [esi+0x18]
    c.eax = c.eax - c.ecx;  // 0045FDCA sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0045FDCC sar eax, 0x02
    if (c.edx >= c.eax) goto loc_0045FE2A;  // 0045FDD1 jnb 0x0045FE2A
    c.eax = R32(c.edi + 0x14u);  // 0045FDD3 mov eax, [edi+0x14]
    c.ecx = c.edx * 4;  // 0045FDD6 lea ecx, [edx*4]
    c.eax = c.eax + c.ecx;  // 0045FDDD add eax, ecx
    if (c.ebx == R32(c.eax)) {  // 0045FDE1 jnz 0x0045FDF0
        c.eax = R32(c.esi + 0x14u);  // 0045FDE3 mov eax, [esi+0x14]
        c.eax = c.eax + c.ecx;  // 0045FDE6 add eax, ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0045FDE8 mov ecx, [ebp+0x08]
        W32(c.eax, c.ecx);  // 0045FDEB mov [eax], ecx
        c.edx = c.edx + 1u;  // 0045FDED inc edx
        goto loc_0045FDC0;  // 0045FDEE jmp 0x0045FDC0
    }
    c.eax = R32(c.ebp + 0x8u);  // 0045FDF0 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0045FDF3 mov ecx, [eax]
    c.ebx = R32(c.ebx);  // 0045FDF5 mov ebx, [ebx]
    W32(c.ebp + 0x8u, c.ecx);  // 0045FDF7 mov [ebp+0x08], ecx
    goto loc_0045FDC0;  // 0045FDFA jmp 0x0045FDC0
loc_0045FE2A:
    c.ecx = R32(c.ebp - 0xCu);  // 0045FE2A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0045FE2D pop edi
    c.esi = Pop(c);  // 0045FE2E pop esi
    W32(c.fs_base, c.ecx);  // 0045FE2F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045FE36 pop ebx
    c.esp = c.ebp;  // 0045FE37 mov esp, ebp
    c.ebp = Pop(c);  // 0045FE39 pop ebp
    return Ret(c, 0x4);  // 0045FE3A ret 0x04
}

// HashMap_CopyFrom_Catch_PROLOGUE_45FDFC (0045FDFC): a catch block of HashMap_CopyFrom_PROLOGUE: the list cleared (std_list_Clear_PROLOGUE_45E540), the buckets reset (std_fill_u32_PROLOGUE) and the exception thrown on; ret 4 (the same code as HashMap_CopyFrom_Catch, 0x0045F71C, of PROLOGUE)
void HashMap_CopyFrom_Catch_PROLOGUE_45FDFC(X86Context& c) {
    c.esi = R32(c.ebp - 0x14u);  // 0045FDFC mov esi, [ebp-0x14]
    c.ecx = c.esi + 0x4u;  // 0045FDFF lea ecx, [esi+0x04]
    CallAt(c, 0x0045F3A0, 0x0045FE07);  // 0045FE02 call 0x0045F3A0
    c.eax = R32(c.esi + 0x18u);  // 0045FE07 mov eax, [esi+0x18]
    c.edx = R32(c.esi + 0x8u);  // 0045FE0A mov edx, [esi+0x08]
    c.esi = R32(c.esi + 0x14u);  // 0045FE0D mov esi, [esi+0x14]
    c.ecx = c.ebp + 0x8u;  // 0045FE10 lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 0045FE13 push ecx
    Push(c, c.eax);  // 0045FE14 push eax
    Push(c, c.esi);  // 0045FE15 push esi
    W32(c.ebp + 0x8u, c.edx);  // 0045FE16 mov [ebp+0x08], edx
    CallAt(c, 0x00458F40, 0x0045FE1E);  // 0045FE19 call 0x00458F40
    c.esp = c.esp + 0xCu;  // 0045FE1E add esp, 0x0C
    Push(c, 0x0u);  // 0045FE21 push 0x00
    Push(c, 0x0u);  // 0045FE23 push 0x00
    CallAt(c, 0x001F2302, 0x0045FE2A);  // 0045FE25 call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0045FE2A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0045FE2D pop edi
    c.esi = Pop(c);  // 0045FE2E pop esi
    W32(c.fs_base, c.ecx);  // 0045FE2F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045FE36 pop ebx
    c.esp = c.ebp;  // 0045FE37 mov esp, ebp
    c.ebp = Pop(c);  // 0045FE39 pop ebp
    return Ret(c, 0x4);  // 0045FE3A ret 0x04
}

// HashMap_Insert_PROLOGUE (004608A0): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 004608A0 push ecx
    Push(c, c.ebx);  // 004608A1 push ebx
    Push(c, c.ebp);  // 004608A2 push ebp
    Push(c, c.esi);  // 004608A3 push esi
    c.esi = c.ecx;  // 004608A4 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 004608A6 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 004608A9 push edi
    c.edi = R32(c.esi + 0x24u);  // 004608AA mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 004608AD shr eax, 0x02
    if (c.edi > c.eax) goto loc_00460A09;  // 004608B2 jnbe 0x00460A09
    c.edx = R32(c.esi + 0x14u);  // 004608B8 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 004608BD lea ecx, [esi+0x10]
    if (ua == 0) {  // 004608C0 jnz 0x004608C6
        c.eax = 0u;  // 004608C2 xor eax, eax
        goto loc_004608CE;  // 004608C4 jmp 0x004608CE
    }
    c.eax = R32(c.ecx + 0x8u);  // 004608C6 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 004608C9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004608CB sar eax, 0x02
loc_004608CE:
    c.eax = c.eax - 1u;  // 004608CE dec eax
    if (c.eax > c.edi) goto loc_004608FC;  // 004608D1 jnbe 0x004608FC
    c.edx = R32(c.ecx + 0x4u);  // 004608D3 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 004608D8 jnz 0x004608DE
        c.eax = 0u;  // 004608DA xor eax, eax
        goto loc_004608E6;  // 004608DC jmp 0x004608E6
    }
    c.eax = R32(c.ecx + 0x8u);  // 004608DE mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 004608E1 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004608E3 sar eax, 0x02
loc_004608E6:
    c.edx = R32(c.esi + 0x8u);  // 004608E6 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 004608E9 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 004608ED mov [esi+0x20], eax
    Push(c, c.edx);  // 004608F0 push edx
    c.eax = c.eax + 0x2u;  // 004608F1 add eax, 0x02
    Push(c, c.eax);  // 004608F4 push eax
    CallAt(c, 0x0045F250, 0x004608FA);  // 004608F5 call 0x0045F250
    goto loc_0046090A;  // 004608FA jmp 0x0046090A
loc_004608FC:
    c.eax = R32(c.esi + 0x20u);  // 004608FC mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0046090A;  // 00460901 jnb 0x0046090A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 00460903 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 00460907 mov [esi+0x20], ecx
loc_0046090A:
    c.eax = R32(c.esi + 0x20u);  // 0046090A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0046090D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 00460910 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 00460913 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 00460915 sub edx, eax
    c.edx = c.edx - 1u;  // 00460917 dec edx
    c.ebx = c.edx * 4;  // 00460918 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0046091F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 00460922 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 00460928 mov [esp+0x10], edx
    if (ua == ub) goto loc_00460A06;  // 0046092C jz 0x00460A06
loc_00460932:
    c.eax = R32(c.edi + 0x8u);  // 00460932 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00460935 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00460938 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0046093D and eax, ebp
    if (c.eax == c.edx) {  // 00460941 jnz 0x0046094A
        c.edi = R32(c.edi);  // 00460943 mov edi, [edi]
        goto loc_004609EC;  // 00460945 jmp 0x004609EC
    }
    c.ebp = R32(c.edi);  // 0046094A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_004609C2;  // 0046094F jz 0x004609C2
    c.ecx = R32(c.esi + 0x14u);  // 00460951 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00460954 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00460958 mov eax, edx
    if (ua != ub) goto loc_0046097A;  // 0046095A jnz 0x0046097A
    c.esp = c.esp;  // 0046095C lea esp, [esp]
loc_00460960:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00460962 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00460965 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00460968 mov [ecx], ebp
    if (ua == 0) goto loc_0046097A;  // 0046096A jz 0x0046097A
    c.ecx = R32(c.esi + 0x14u);  // 0046096C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0046096F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 00460970 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 00460975 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00460960;  // 00460978 jz 0x00460960
loc_0046097A:
    c.ebx = R32(c.esi + 0x8u);  // 0046097A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0046097D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 00460982 jz 0x0046098F
        Push(c, 0x0u);  // 00460984 push 0x00
        CallAt(c, 0x0045EAD0, 0x0046098B);  // 00460986 call 0x0045EAD0
        c.edx = R32(c.esp + 0x10u);  // 0046098B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0046098F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 00460992 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 00460994 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 00460997 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 00460999 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0046099C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0046099E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 004609A1 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 004609A4 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 004609A7 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 004609AA mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 004609AD mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 004609B0 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 004609B3 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 004609B6 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 004609B9 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 004609BC lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 004609C0 mov [ecx], eax
loc_004609C2:
    c.eax = R32(c.esi + 0x24u);  // 004609C2 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_004609E5;  // 004609C7 jnb 0x004609E5
    c.esp = c.esp;  // 004609C9 lea esp, [esp]
loc_004609D0:
    c.ecx = R32(c.esi + 0x14u);  // 004609D0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 004609D3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 004609D9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_004609E5;  // 004609DC jnz 0x004609E5
    c.eax = c.eax - 1u;  // 004609DE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 004609E1 mov [ecx], edi
    if (ua < ub) goto loc_004609D0;  // 004609E3 jb 0x004609D0
loc_004609E5:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00460A06;  // 004609E8 jz 0x00460A06
    c.edi = c.ebp;  // 004609EA mov edi, ebp
loc_004609EC:
    c.eax = R32(c.esi + 0x14u);  // 004609EC mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 004609EF lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 004609F6 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 004609FC lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00460932;  // 00460A00 jnz 0x00460932
loc_00460A06:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 00460A06 inc [esi+0x24]
loc_00460A09:
    c.ebp = R32(c.esp + 0x1Cu);  // 00460A09 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 00460A0D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 00460A10 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 00460A13 mov edi, [esi+0x24]
    c.eax = c.edx;  // 00460A16 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00460A18 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 00460A1D and eax, ecx
    if (c.edi <= c.eax) {  // 00460A21 jnbe 0x00460A2C
        c.ecx = c.ecx >> 1u;  // 00460A23 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 00460A25 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 00460A28 sub edi, ecx
        c.eax = c.eax + c.edi;  // 00460A2A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 00460A2C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 00460A2F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 00460A36 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 00460A3A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 00460A3E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00460A59;  // 00460A43 jz 0x00460A59
loc_00460A45:
    c.edi = R32(c.edi + 0x4u);  // 00460A45 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_00460AC9;  // 00460A4B jbe 0x00460AC9
    c.eax = R32(c.esi + 0x14u);  // 00460A4D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00460A50 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00460A53 add eax, ebx
    if (c.edi != c.ecx) goto loc_00460A45;  // 00460A57 jnz 0x00460A45
loc_00460A59:
    c.edx = R32(c.edi + 0x4u);  // 00460A59 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 00460A5C push ebp
    Push(c, c.edx);  // 00460A5D push edx
    c.ecx = c.esi + 0x4u;  // 00460A5E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 00460A61 push edi
    CallAt(c, 0x0045CAA0, 0x00460A67);  // 00460A62 call 0x0045CAA0
    Push(c, 0x1u);  // 00460A67 push 0x01
    c.ecx = c.esi + 0x4u;  // 00460A69 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 00460A6C mov ebp, eax
    CallAt(c, 0x0045EAD0, 0x00460A73);  // 00460A6E call 0x0045EAD0
    W32(c.edi + 0x4u, c.ebp);  // 00460A73 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 00460A76 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 00460A79 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 00460A7B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 00460A7E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 00460A81 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 00460A84 add eax, ebx
    if (c.edi != c.edx) goto loc_00460AB7;  // 00460A88 jnz 0x00460AB7
    c.ebx = c.ebx;  // 00460A8A lea ebx, [ebx]
loc_00460A90:
    c.eax = R32(c.esi + 0x14u);  // 00460A90 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 00460A93 add eax, ebx
    W32(c.eax, c.ecx);  // 00460A95 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 00460A97 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_00460AB7;  // 00460A9D jz 0x00460AB7
    c.eax = c.eax - 1u;  // 00460A9F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 00460AA0 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 00460AA4 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 00460AAB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 00460AAE mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00460AB1 add eax, ebx
    if (c.edi == c.edx) goto loc_00460A90;  // 00460AB5 jz 0x00460A90
loc_00460AB7:
    c.eax = R32(c.esp + 0x18u);  // 00460AB7 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 00460ABB pop edi
    c.esi = Pop(c);  // 00460ABC pop esi
    c.ebp = Pop(c);  // 00460ABD pop ebp
    W32(c.eax, c.ecx);  // 00460ABE mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00460AC0 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 00460AC4 pop ebx
    c.ecx = Pop(c);  // 00460AC5 pop ecx
    return Ret(c, 0x8);  // 00460AC6 ret 0x08
loc_00460AC9:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_00460ACF;  // 00460AC9 jnb 0x00460ACF (reached only from 00460A4B jbe 0x00460AC9 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 00460ACB mov edi, [edi]
    goto loc_00460A59;  // 00460ACD jmp 0x00460A59
loc_00460ACF:
    c.eax = R32(c.esp + 0x18u);  // 00460ACF mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 00460AD3 mov [eax], edi
    c.edi = Pop(c);  // 00460AD5 pop edi
    c.esi = Pop(c);  // 00460AD6 pop esi
    c.ebp = Pop(c);  // 00460AD7 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 00460AD8 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 00460ADC pop ebx
    c.ecx = Pop(c);  // 00460ADD pop ecx
    return Ret(c, 0x8);  // 00460ADE ret 0x08
}

// AllocAndConstruct_Catch_PROLOGUE (00461588): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException) (the same code as AllocAndConstruct_Catch, 0x0045D428, of PROLOGUE)
void AllocAndConstruct_Catch_PROLOGUE(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 00461588 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 0046158B push eax
    CallAt(c, 0x002F5E10, 0x00461591);  // 0046158C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00461591 add esp, 0x04
    Push(c, 0x0u);  // 00461594 push 0x00
    Push(c, 0x0u);  // 00461596 push 0x00
    CallAt(c, 0x001F2302, 0x0046159D);  // 00461598 call 0x001F2302
    x86_trap(c, 0x46159D, "int3");  // 0046159D int3
}

// AllocAndConstruct_Catch_PROLOGUE_461618 (00461618): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException) (the same code as AllocAndConstruct_Catch, 0x0045D428, of PROLOGUE)
void AllocAndConstruct_Catch_PROLOGUE_461618(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 00461618 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 0046161B push eax
    CallAt(c, 0x002F5E10, 0x00461621);  // 0046161C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00461621 add esp, 0x04
    Push(c, 0x0u);  // 00461624 push 0x00
    Push(c, 0x0u);  // 00461626 push 0x00
    CallAt(c, 0x001F2302, 0x0046162D);  // 00461628 call 0x001F2302
    x86_trap(c, 0x46162D, "int3");  // 0046162D int3
}

// AllocAndConstruct_Catch_PROLOGUE_4616A8 (004616A8): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException) (the same code as AllocAndConstruct_Catch, 0x0045D428, of PROLOGUE)
void AllocAndConstruct_Catch_PROLOGUE_4616A8(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 004616A8 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 004616AB push eax
    CallAt(c, 0x002F5E10, 0x004616B1);  // 004616AC call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004616B1 add esp, 0x04
    Push(c, 0x0u);  // 004616B4 push 0x00
    Push(c, 0x0u);  // 004616B6 push 0x00
    CallAt(c, 0x001F2302, 0x004616BD);  // 004616B8 call 0x001F2302
    x86_trap(c, 0x4616BD, "int3");  // 004616BD int3
}

// AllocAndConstruct_Catch_PROLOGUE_461738 (00461738): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException) (the same code as AllocAndConstruct_Catch, 0x0045D428, of PROLOGUE)
void AllocAndConstruct_Catch_PROLOGUE_461738(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 00461738 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 0046173B push eax
    CallAt(c, 0x002F5E10, 0x00461741);  // 0046173C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00461741 add esp, 0x04
    Push(c, 0x0u);  // 00461744 push 0x00
    Push(c, 0x0u);  // 00461746 push 0x00
    CallAt(c, 0x001F2302, 0x0046174D);  // 00461748 call 0x001F2302
    x86_trap(c, 0x46174D, "int3");  // 0046174D int3
}

// AllocAndConstruct_Catch_PROLOGUE_4617C8 (004617C8): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException) (the same code as AllocAndConstruct_Catch, 0x0045D428, of PROLOGUE)
void AllocAndConstruct_Catch_PROLOGUE_4617C8(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 004617C8 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 004617CB push eax
    CallAt(c, 0x002F5E10, 0x004617D1);  // 004617CC call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004617D1 add esp, 0x04
    Push(c, 0x0u);  // 004617D4 push 0x00
    Push(c, 0x0u);  // 004617D6 push 0x00
    CallAt(c, 0x001F2302, 0x004617DD);  // 004617D8 call 0x001F2302
    x86_trap(c, 0x4617DD, "int3");  // 004617DD int3
}

// AllocAndConstruct_Catch_PROLOGUE_4618B8 (004618B8): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException) (the same code as AllocAndConstruct_Catch, 0x0045D428, of PROLOGUE)
void AllocAndConstruct_Catch_PROLOGUE_4618B8(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 004618B8 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 004618BB push eax
    CallAt(c, 0x002F5E10, 0x004618C1);  // 004618BC call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004618C1 add esp, 0x04
    Push(c, 0x0u);  // 004618C4 push 0x00
    Push(c, 0x0u);  // 004618C6 push 0x00
    CallAt(c, 0x001F2302, 0x004618CD);  // 004618C8 call 0x001F2302
    x86_trap(c, 0x4618CD, "int3");  // 004618CD int3
}

// AllocAndConstruct_Catch_PROLOGUE_461948 (00461948): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException) (the same code as AllocAndConstruct_Catch, 0x0045D428, of PROLOGUE)
void AllocAndConstruct_Catch_PROLOGUE_461948(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 00461948 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 0046194B push eax
    CallAt(c, 0x002F5E10, 0x00461951);  // 0046194C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00461951 add esp, 0x04
    Push(c, 0x0u);  // 00461954 push 0x00
    Push(c, 0x0u);  // 00461956 push 0x00
    CallAt(c, 0x001F2302, 0x0046195D);  // 00461958 call 0x001F2302
    x86_trap(c, 0x46195D, "int3");  // 0046195D int3
}

// AllocAndConstruct_Catch_PROLOGUE_4619D8 (004619D8): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException) (the same code as AllocAndConstruct_Catch, 0x0045D428, of PROLOGUE)
void AllocAndConstruct_Catch_PROLOGUE_4619D8(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 004619D8 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 004619DB push eax
    CallAt(c, 0x002F5E10, 0x004619E1);  // 004619DC call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004619E1 add esp, 0x04
    Push(c, 0x0u);  // 004619E4 push 0x00
    Push(c, 0x0u);  // 004619E6 push 0x00
    CallAt(c, 0x001F2302, 0x004619ED);  // 004619E8 call 0x001F2302
    x86_trap(c, 0x4619ED, "int3");  // 004619ED int3
}

// AllocAndConstruct_Catch_PROLOGUE_461A68 (00461A68): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException) (the same code as AllocAndConstruct_Catch, 0x0045D428, of PROLOGUE)
void AllocAndConstruct_Catch_PROLOGUE_461A68(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 00461A68 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 00461A6B push eax
    CallAt(c, 0x002F5E10, 0x00461A71);  // 00461A6C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00461A71 add esp, 0x04
    Push(c, 0x0u);  // 00461A74 push 0x00
    Push(c, 0x0u);  // 00461A76 push 0x00
    CallAt(c, 0x001F2302, 0x00461A7D);  // 00461A78 call 0x001F2302
    x86_trap(c, 0x461A7D, "int3");  // 00461A7D int3
}

// HashMap_InsertSigned_PROLOGUE (004627C0): (ecx map, out, value; ret 8) as HashMap_Insert_PROLOGUE with signed key compares: the node found or inserted, out = {node, inserted} (the same code as HashMap_InsertSigned_PROLOGUE, 0x00460650, of PROLOGUE)
void HashMap_InsertSigned_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 004627C0 push ecx
    Push(c, c.ebx);  // 004627C1 push ebx
    Push(c, c.ebp);  // 004627C2 push ebp
    Push(c, c.esi);  // 004627C3 push esi
    c.esi = c.ecx;  // 004627C4 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 004627C6 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 004627C9 push edi
    c.edi = R32(c.esi + 0x24u);  // 004627CA mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 004627CD shr eax, 0x02
    if (c.edi > c.eax) goto loc_00462929;  // 004627D2 jnbe 0x00462929
    c.edx = R32(c.esi + 0x14u);  // 004627D8 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 004627DD lea ecx, [esi+0x10]
    if (ua == 0) {  // 004627E0 jnz 0x004627E6
        c.eax = 0u;  // 004627E2 xor eax, eax
        goto loc_004627EE;  // 004627E4 jmp 0x004627EE
    }
    c.eax = R32(c.ecx + 0x8u);  // 004627E6 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 004627E9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004627EB sar eax, 0x02
loc_004627EE:
    c.eax = c.eax - 1u;  // 004627EE dec eax
    if (c.eax > c.edi) goto loc_0046281C;  // 004627F1 jnbe 0x0046281C
    c.edx = R32(c.ecx + 0x4u);  // 004627F3 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 004627F8 jnz 0x004627FE
        c.eax = 0u;  // 004627FA xor eax, eax
        goto loc_00462806;  // 004627FC jmp 0x00462806
    }
    c.eax = R32(c.ecx + 0x8u);  // 004627FE mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00462801 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00462803 sar eax, 0x02
loc_00462806:
    c.edx = R32(c.esi + 0x8u);  // 00462806 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 00462809 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0046280D mov [esi+0x20], eax
    Push(c, c.edx);  // 00462810 push edx
    c.eax = c.eax + 0x2u;  // 00462811 add eax, 0x02
    Push(c, c.eax);  // 00462814 push eax
    CallAt(c, 0x0045F250, 0x0046281A);  // 00462815 call 0x0045F250
    goto loc_0046282A;  // 0046281A jmp 0x0046282A
loc_0046281C:
    c.eax = R32(c.esi + 0x20u);  // 0046281C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0046282A;  // 00462821 jnb 0x0046282A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 00462823 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 00462827 mov [esi+0x20], ecx
loc_0046282A:
    c.eax = R32(c.esi + 0x20u);  // 0046282A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0046282D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 00462830 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 00462833 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 00462835 sub edx, eax
    c.edx = c.edx - 1u;  // 00462837 dec edx
    c.ebx = c.edx * 4;  // 00462838 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0046283F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 00462842 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 00462848 mov [esp+0x10], edx
    if (ua == ub) goto loc_00462926;  // 0046284C jz 0x00462926
loc_00462852:
    c.eax = R32(c.edi + 0x8u);  // 00462852 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00462855 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00462858 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0046285D and eax, ebp
    if (c.eax == c.edx) {  // 00462861 jnz 0x0046286A
        c.edi = R32(c.edi);  // 00462863 mov edi, [edi]
        goto loc_0046290C;  // 00462865 jmp 0x0046290C
    }
    c.ebp = R32(c.edi);  // 0046286A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_004628E2;  // 0046286F jz 0x004628E2
    c.ecx = R32(c.esi + 0x14u);  // 00462871 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00462874 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00462878 mov eax, edx
    if (ua != ub) goto loc_0046289A;  // 0046287A jnz 0x0046289A
    c.esp = c.esp;  // 0046287C lea esp, [esp]
loc_00462880:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00462882 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00462885 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00462888 mov [ecx], ebp
    if (ua == 0) goto loc_0046289A;  // 0046288A jz 0x0046289A
    c.ecx = R32(c.esi + 0x14u);  // 0046288C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0046288F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 00462890 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 00462895 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00462880;  // 00462898 jz 0x00462880
loc_0046289A:
    c.ebx = R32(c.esi + 0x8u);  // 0046289A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0046289D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 004628A2 jz 0x004628AF
        Push(c, 0x0u);  // 004628A4 push 0x00
        CallAt(c, 0x0045EF10, 0x004628AB);  // 004628A6 call 0x0045EF10
        c.edx = R32(c.esp + 0x10u);  // 004628AB mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 004628AF mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 004628B2 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 004628B4 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 004628B7 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 004628B9 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 004628BC mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 004628BE mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 004628C1 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 004628C4 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 004628C7 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 004628CA mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 004628CD mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 004628D0 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 004628D3 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 004628D6 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 004628D9 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 004628DC lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 004628E0 mov [ecx], eax
loc_004628E2:
    c.eax = R32(c.esi + 0x24u);  // 004628E2 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_00462905;  // 004628E7 jnb 0x00462905
    c.esp = c.esp;  // 004628E9 lea esp, [esp]
loc_004628F0:
    c.ecx = R32(c.esi + 0x14u);  // 004628F0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 004628F3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 004628F9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_00462905;  // 004628FC jnz 0x00462905
    c.eax = c.eax - 1u;  // 004628FE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 00462901 mov [ecx], edi
    if (ua < ub) goto loc_004628F0;  // 00462903 jb 0x004628F0
loc_00462905:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00462926;  // 00462908 jz 0x00462926
    c.edi = c.ebp;  // 0046290A mov edi, ebp
loc_0046290C:
    c.eax = R32(c.esi + 0x14u);  // 0046290C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0046290F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 00462916 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0046291C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00462852;  // 00462920 jnz 0x00462852
loc_00462926:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 00462926 inc [esi+0x24]
loc_00462929:
    c.ebp = R32(c.esp + 0x1Cu);  // 00462929 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0046292D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 00462930 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 00462933 mov edi, [esi+0x24]
    c.eax = c.edx;  // 00462936 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00462938 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0046293D and eax, ecx
    if (c.edi <= c.eax) {  // 00462941 jnbe 0x0046294C
        c.ecx = c.ecx >> 1u;  // 00462943 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 00462945 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 00462948 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0046294A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0046294C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0046294F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 00462956 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0046295A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0046295E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00462979;  // 00462963 jz 0x00462979
loc_00462965:
    c.edi = R32(c.edi + 0x4u);  // 00462965 mov edi, [edi+0x04]
    if (int32_t(R32(c.edi + 0x8u)) <= int32_t(c.edx)) goto loc_004629E9;  // 0046296B jle 0x004629E9
    c.eax = R32(c.esi + 0x14u);  // 0046296D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00462970 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00462973 add eax, ebx
    if (c.edi != c.ecx) goto loc_00462965;  // 00462977 jnz 0x00462965
loc_00462979:
    c.edx = R32(c.edi + 0x4u);  // 00462979 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0046297C push ebp
    Push(c, c.edx);  // 0046297D push edx
    c.ecx = c.esi + 0x4u;  // 0046297E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 00462981 push edi
    CallAt(c, 0x004615A0, 0x00462987);  // 00462982 call 0x004615A0
    Push(c, 0x1u);  // 00462987 push 0x01
    c.ecx = c.esi + 0x4u;  // 00462989 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0046298C mov ebp, eax
    CallAt(c, 0x0045EF10, 0x00462993);  // 0046298E call 0x0045EF10
    W32(c.edi + 0x4u, c.ebp);  // 00462993 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 00462996 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 00462999 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0046299B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0046299E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 004629A1 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 004629A4 add eax, ebx
    if (c.edi != c.edx) goto loc_004629D7;  // 004629A8 jnz 0x004629D7
    c.ebx = c.ebx;  // 004629AA lea ebx, [ebx]
loc_004629B0:
    c.eax = R32(c.esi + 0x14u);  // 004629B0 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 004629B3 add eax, ebx
    W32(c.eax, c.ecx);  // 004629B5 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 004629B7 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_004629D7;  // 004629BD jz 0x004629D7
    c.eax = c.eax - 1u;  // 004629BF dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 004629C0 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 004629C4 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 004629CB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 004629CE mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004629D1 add eax, ebx
    if (c.edi == c.edx) goto loc_004629B0;  // 004629D5 jz 0x004629B0
loc_004629D7:
    c.eax = R32(c.esp + 0x18u);  // 004629D7 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 004629DB pop edi
    c.esi = Pop(c);  // 004629DC pop esi
    c.ebp = Pop(c);  // 004629DD pop ebp
    W32(c.eax, c.ecx);  // 004629DE mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 004629E0 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 004629E4 pop ebx
    c.ecx = Pop(c);  // 004629E5 pop ecx
    return Ret(c, 0x8);  // 004629E6 ret 0x08
loc_004629E9:
    if (int32_t(R32(c.edi+0x08u)) >= int32_t(c.edx)) goto loc_004629EF;  // 004629E9 jnl 0x004629EF (reached only from 0046296B jle 0x004629E9 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 004629EB mov edi, [edi]
    goto loc_00462979;  // 004629ED jmp 0x00462979
loc_004629EF:
    c.eax = R32(c.esp + 0x18u);  // 004629EF mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 004629F3 mov [eax], edi
    c.edi = Pop(c);  // 004629F5 pop edi
    c.esi = Pop(c);  // 004629F6 pop esi
    c.ebp = Pop(c);  // 004629F7 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 004629F8 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 004629FC pop ebx
    c.ecx = Pop(c);  // 004629FD pop ecx
    return Ret(c, 0x8);  // 004629FE ret 0x08
}

// HashMap_InsertSigned_PROLOGUE_462A10 (00462A10): (ecx map, out, value; ret 8) as HashMap_Insert_PROLOGUE with signed key compares: the node found or inserted, out = {node, inserted} (the same code as HashMap_InsertSigned_PROLOGUE, 0x00460650, of PROLOGUE)
void HashMap_InsertSigned_PROLOGUE_462A10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00462A10 push ecx
    Push(c, c.ebx);  // 00462A11 push ebx
    Push(c, c.ebp);  // 00462A12 push ebp
    Push(c, c.esi);  // 00462A13 push esi
    c.esi = c.ecx;  // 00462A14 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 00462A16 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 00462A19 push edi
    c.edi = R32(c.esi + 0x24u);  // 00462A1A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 00462A1D shr eax, 0x02
    if (c.edi > c.eax) goto loc_00462B79;  // 00462A22 jnbe 0x00462B79
    c.edx = R32(c.esi + 0x14u);  // 00462A28 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 00462A2D lea ecx, [esi+0x10]
    if (ua == 0) {  // 00462A30 jnz 0x00462A36
        c.eax = 0u;  // 00462A32 xor eax, eax
        goto loc_00462A3E;  // 00462A34 jmp 0x00462A3E
    }
    c.eax = R32(c.ecx + 0x8u);  // 00462A36 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00462A39 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00462A3B sar eax, 0x02
loc_00462A3E:
    c.eax = c.eax - 1u;  // 00462A3E dec eax
    if (c.eax > c.edi) goto loc_00462A6C;  // 00462A41 jnbe 0x00462A6C
    c.edx = R32(c.ecx + 0x4u);  // 00462A43 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 00462A48 jnz 0x00462A4E
        c.eax = 0u;  // 00462A4A xor eax, eax
        goto loc_00462A56;  // 00462A4C jmp 0x00462A56
    }
    c.eax = R32(c.ecx + 0x8u);  // 00462A4E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00462A51 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00462A53 sar eax, 0x02
loc_00462A56:
    c.edx = R32(c.esi + 0x8u);  // 00462A56 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 00462A59 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 00462A5D mov [esi+0x20], eax
    Push(c, c.edx);  // 00462A60 push edx
    c.eax = c.eax + 0x2u;  // 00462A61 add eax, 0x02
    Push(c, c.eax);  // 00462A64 push eax
    CallAt(c, 0x0045F250, 0x00462A6A);  // 00462A65 call 0x0045F250
    goto loc_00462A7A;  // 00462A6A jmp 0x00462A7A
loc_00462A6C:
    c.eax = R32(c.esi + 0x20u);  // 00462A6C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_00462A7A;  // 00462A71 jnb 0x00462A7A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 00462A73 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 00462A77 mov [esi+0x20], ecx
loc_00462A7A:
    c.eax = R32(c.esi + 0x20u);  // 00462A7A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 00462A7D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 00462A80 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 00462A83 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 00462A85 sub edx, eax
    c.edx = c.edx - 1u;  // 00462A87 dec edx
    c.ebx = c.edx * 4;  // 00462A88 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 00462A8F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 00462A92 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 00462A98 mov [esp+0x10], edx
    if (ua == ub) goto loc_00462B76;  // 00462A9C jz 0x00462B76
loc_00462AA2:
    c.eax = R32(c.edi + 0x8u);  // 00462AA2 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00462AA5 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00462AA8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 00462AAD and eax, ebp
    if (c.eax == c.edx) {  // 00462AB1 jnz 0x00462ABA
        c.edi = R32(c.edi);  // 00462AB3 mov edi, [edi]
        goto loc_00462B5C;  // 00462AB5 jmp 0x00462B5C
    }
    c.ebp = R32(c.edi);  // 00462ABA mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00462B32;  // 00462ABF jz 0x00462B32
    c.ecx = R32(c.esi + 0x14u);  // 00462AC1 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00462AC4 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00462AC8 mov eax, edx
    if (ua != ub) goto loc_00462AEA;  // 00462ACA jnz 0x00462AEA
    c.esp = c.esp;  // 00462ACC lea esp, [esp]
loc_00462AD0:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00462AD2 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00462AD5 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00462AD8 mov [ecx], ebp
    if (ua == 0) goto loc_00462AEA;  // 00462ADA jz 0x00462AEA
    c.ecx = R32(c.esi + 0x14u);  // 00462ADC mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 00462ADF dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 00462AE0 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 00462AE5 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00462AD0;  // 00462AE8 jz 0x00462AD0
loc_00462AEA:
    c.ebx = R32(c.esi + 0x8u);  // 00462AEA mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 00462AED lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 00462AF2 jz 0x00462AFF
        Push(c, 0x0u);  // 00462AF4 push 0x00
        CallAt(c, 0x0045EF10, 0x00462AFB);  // 00462AF6 call 0x0045EF10
        c.edx = R32(c.esp + 0x10u);  // 00462AFB mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 00462AFF mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 00462B02 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 00462B04 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 00462B07 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 00462B09 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 00462B0C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 00462B0E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 00462B11 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 00462B14 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 00462B17 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 00462B1A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 00462B1D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 00462B20 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 00462B23 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 00462B26 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 00462B29 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 00462B2C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 00462B30 mov [ecx], eax
loc_00462B32:
    c.eax = R32(c.esi + 0x24u);  // 00462B32 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_00462B55;  // 00462B37 jnb 0x00462B55
    c.esp = c.esp;  // 00462B39 lea esp, [esp]
loc_00462B40:
    c.ecx = R32(c.esi + 0x14u);  // 00462B40 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 00462B43 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 00462B49 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_00462B55;  // 00462B4C jnz 0x00462B55
    c.eax = c.eax - 1u;  // 00462B4E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 00462B51 mov [ecx], edi
    if (ua < ub) goto loc_00462B40;  // 00462B53 jb 0x00462B40
loc_00462B55:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00462B76;  // 00462B58 jz 0x00462B76
    c.edi = c.ebp;  // 00462B5A mov edi, ebp
loc_00462B5C:
    c.eax = R32(c.esi + 0x14u);  // 00462B5C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 00462B5F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 00462B66 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 00462B6C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00462AA2;  // 00462B70 jnz 0x00462AA2
loc_00462B76:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 00462B76 inc [esi+0x24]
loc_00462B79:
    c.ebp = R32(c.esp + 0x1Cu);  // 00462B79 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 00462B7D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 00462B80 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 00462B83 mov edi, [esi+0x24]
    c.eax = c.edx;  // 00462B86 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00462B88 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 00462B8D and eax, ecx
    if (c.edi <= c.eax) {  // 00462B91 jnbe 0x00462B9C
        c.ecx = c.ecx >> 1u;  // 00462B93 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 00462B95 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 00462B98 sub edi, ecx
        c.eax = c.eax + c.edi;  // 00462B9A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 00462B9C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 00462B9F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 00462BA6 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 00462BAA mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 00462BAE lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00462BC9;  // 00462BB3 jz 0x00462BC9
loc_00462BB5:
    c.edi = R32(c.edi + 0x4u);  // 00462BB5 mov edi, [edi+0x04]
    if (int32_t(R32(c.edi + 0x8u)) <= int32_t(c.edx)) goto loc_00462C39;  // 00462BBB jle 0x00462C39
    c.eax = R32(c.esi + 0x14u);  // 00462BBD mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00462BC0 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00462BC3 add eax, ebx
    if (c.edi != c.ecx) goto loc_00462BB5;  // 00462BC7 jnz 0x00462BB5
loc_00462BC9:
    c.edx = R32(c.edi + 0x4u);  // 00462BC9 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 00462BCC push ebp
    Push(c, c.edx);  // 00462BCD push edx
    c.ecx = c.esi + 0x4u;  // 00462BCE lea ecx, [esi+0x04]
    Push(c, c.edi);  // 00462BD1 push edi
    CallAt(c, 0x00461630, 0x00462BD7);  // 00462BD2 call 0x00461630
    Push(c, 0x1u);  // 00462BD7 push 0x01
    c.ecx = c.esi + 0x4u;  // 00462BD9 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 00462BDC mov ebp, eax
    CallAt(c, 0x0045EF10, 0x00462BE3);  // 00462BDE call 0x0045EF10
    W32(c.edi + 0x4u, c.ebp);  // 00462BE3 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 00462BE6 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 00462BE9 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 00462BEB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 00462BEE mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 00462BF1 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 00462BF4 add eax, ebx
    if (c.edi != c.edx) goto loc_00462C27;  // 00462BF8 jnz 0x00462C27
    c.ebx = c.ebx;  // 00462BFA lea ebx, [ebx]
loc_00462C00:
    c.eax = R32(c.esi + 0x14u);  // 00462C00 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 00462C03 add eax, ebx
    W32(c.eax, c.ecx);  // 00462C05 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 00462C07 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_00462C27;  // 00462C0D jz 0x00462C27
    c.eax = c.eax - 1u;  // 00462C0F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 00462C10 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 00462C14 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 00462C1B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 00462C1E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00462C21 add eax, ebx
    if (c.edi == c.edx) goto loc_00462C00;  // 00462C25 jz 0x00462C00
loc_00462C27:
    c.eax = R32(c.esp + 0x18u);  // 00462C27 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 00462C2B pop edi
    c.esi = Pop(c);  // 00462C2C pop esi
    c.ebp = Pop(c);  // 00462C2D pop ebp
    W32(c.eax, c.ecx);  // 00462C2E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00462C30 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 00462C34 pop ebx
    c.ecx = Pop(c);  // 00462C35 pop ecx
    return Ret(c, 0x8);  // 00462C36 ret 0x08
loc_00462C39:
    if (int32_t(R32(c.edi+0x08u)) >= int32_t(c.edx)) goto loc_00462C3F;  // 00462C39 jnl 0x00462C3F (reached only from 00462BBB jle 0x00462C39 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 00462C3B mov edi, [edi]
    goto loc_00462BC9;  // 00462C3D jmp 0x00462BC9
loc_00462C3F:
    c.eax = R32(c.esp + 0x18u);  // 00462C3F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 00462C43 mov [eax], edi
    c.edi = Pop(c);  // 00462C45 pop edi
    c.esi = Pop(c);  // 00462C46 pop esi
    c.ebp = Pop(c);  // 00462C47 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 00462C48 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 00462C4C pop ebx
    c.ecx = Pop(c);  // 00462C4D pop ecx
    return Ret(c, 0x8);  // 00462C4E ret 0x08
}

// HashMap_InsertSigned_PROLOGUE_462EB0 (00462EB0): (ecx map, out, value; ret 8) as HashMap_Insert_PROLOGUE with signed key compares: the node found or inserted, out = {node, inserted} (the same code as HashMap_InsertSigned_PROLOGUE, 0x00460650, of PROLOGUE)
void HashMap_InsertSigned_PROLOGUE_462EB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00462EB0 push ecx
    Push(c, c.ebx);  // 00462EB1 push ebx
    Push(c, c.ebp);  // 00462EB2 push ebp
    Push(c, c.esi);  // 00462EB3 push esi
    c.esi = c.ecx;  // 00462EB4 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 00462EB6 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 00462EB9 push edi
    c.edi = R32(c.esi + 0x24u);  // 00462EBA mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 00462EBD shr eax, 0x02
    if (c.edi > c.eax) goto loc_00463019;  // 00462EC2 jnbe 0x00463019
    c.edx = R32(c.esi + 0x14u);  // 00462EC8 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 00462ECD lea ecx, [esi+0x10]
    if (ua == 0) {  // 00462ED0 jnz 0x00462ED6
        c.eax = 0u;  // 00462ED2 xor eax, eax
        goto loc_00462EDE;  // 00462ED4 jmp 0x00462EDE
    }
    c.eax = R32(c.ecx + 0x8u);  // 00462ED6 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00462ED9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00462EDB sar eax, 0x02
loc_00462EDE:
    c.eax = c.eax - 1u;  // 00462EDE dec eax
    if (c.eax > c.edi) goto loc_00462F0C;  // 00462EE1 jnbe 0x00462F0C
    c.edx = R32(c.ecx + 0x4u);  // 00462EE3 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 00462EE8 jnz 0x00462EEE
        c.eax = 0u;  // 00462EEA xor eax, eax
        goto loc_00462EF6;  // 00462EEC jmp 0x00462EF6
    }
    c.eax = R32(c.ecx + 0x8u);  // 00462EEE mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00462EF1 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00462EF3 sar eax, 0x02
loc_00462EF6:
    c.edx = R32(c.esi + 0x8u);  // 00462EF6 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 00462EF9 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 00462EFD mov [esi+0x20], eax
    Push(c, c.edx);  // 00462F00 push edx
    c.eax = c.eax + 0x2u;  // 00462F01 add eax, 0x02
    Push(c, c.eax);  // 00462F04 push eax
    CallAt(c, 0x0045F250, 0x00462F0A);  // 00462F05 call 0x0045F250
    goto loc_00462F1A;  // 00462F0A jmp 0x00462F1A
loc_00462F0C:
    c.eax = R32(c.esi + 0x20u);  // 00462F0C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_00462F1A;  // 00462F11 jnb 0x00462F1A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 00462F13 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 00462F17 mov [esi+0x20], ecx
loc_00462F1A:
    c.eax = R32(c.esi + 0x20u);  // 00462F1A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 00462F1D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 00462F20 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 00462F23 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 00462F25 sub edx, eax
    c.edx = c.edx - 1u;  // 00462F27 dec edx
    c.ebx = c.edx * 4;  // 00462F28 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 00462F2F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 00462F32 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 00462F38 mov [esp+0x10], edx
    if (ua == ub) goto loc_00463016;  // 00462F3C jz 0x00463016
loc_00462F42:
    c.eax = R32(c.edi + 0x8u);  // 00462F42 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00462F45 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00462F48 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 00462F4D and eax, ebp
    if (c.eax == c.edx) {  // 00462F51 jnz 0x00462F5A
        c.edi = R32(c.edi);  // 00462F53 mov edi, [edi]
        goto loc_00462FFC;  // 00462F55 jmp 0x00462FFC
    }
    c.ebp = R32(c.edi);  // 00462F5A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00462FD2;  // 00462F5F jz 0x00462FD2
    c.ecx = R32(c.esi + 0x14u);  // 00462F61 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00462F64 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00462F68 mov eax, edx
    if (ua != ub) goto loc_00462F8A;  // 00462F6A jnz 0x00462F8A
    c.esp = c.esp;  // 00462F6C lea esp, [esp]
loc_00462F70:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00462F72 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00462F75 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00462F78 mov [ecx], ebp
    if (ua == 0) goto loc_00462F8A;  // 00462F7A jz 0x00462F8A
    c.ecx = R32(c.esi + 0x14u);  // 00462F7C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 00462F7F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 00462F80 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 00462F85 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00462F70;  // 00462F88 jz 0x00462F70
loc_00462F8A:
    c.ebx = R32(c.esi + 0x8u);  // 00462F8A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 00462F8D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 00462F92 jz 0x00462F9F
        Push(c, 0x0u);  // 00462F94 push 0x00
        CallAt(c, 0x0045EF10, 0x00462F9B);  // 00462F96 call 0x0045EF10
        c.edx = R32(c.esp + 0x10u);  // 00462F9B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 00462F9F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 00462FA2 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 00462FA4 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 00462FA7 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 00462FA9 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 00462FAC mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 00462FAE mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 00462FB1 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 00462FB4 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 00462FB7 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 00462FBA mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 00462FBD mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 00462FC0 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 00462FC3 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 00462FC6 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 00462FC9 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 00462FCC lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 00462FD0 mov [ecx], eax
loc_00462FD2:
    c.eax = R32(c.esi + 0x24u);  // 00462FD2 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_00462FF5;  // 00462FD7 jnb 0x00462FF5
    c.esp = c.esp;  // 00462FD9 lea esp, [esp]
loc_00462FE0:
    c.ecx = R32(c.esi + 0x14u);  // 00462FE0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 00462FE3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 00462FE9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_00462FF5;  // 00462FEC jnz 0x00462FF5
    c.eax = c.eax - 1u;  // 00462FEE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 00462FF1 mov [ecx], edi
    if (ua < ub) goto loc_00462FE0;  // 00462FF3 jb 0x00462FE0
loc_00462FF5:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00463016;  // 00462FF8 jz 0x00463016
    c.edi = c.ebp;  // 00462FFA mov edi, ebp
loc_00462FFC:
    c.eax = R32(c.esi + 0x14u);  // 00462FFC mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 00462FFF lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 00463006 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0046300C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00462F42;  // 00463010 jnz 0x00462F42
loc_00463016:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 00463016 inc [esi+0x24]
loc_00463019:
    c.ebp = R32(c.esp + 0x1Cu);  // 00463019 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0046301D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 00463020 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 00463023 mov edi, [esi+0x24]
    c.eax = c.edx;  // 00463026 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00463028 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0046302D and eax, ecx
    if (c.edi <= c.eax) {  // 00463031 jnbe 0x0046303C
        c.ecx = c.ecx >> 1u;  // 00463033 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 00463035 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 00463038 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0046303A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0046303C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0046303F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 00463046 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0046304A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0046304E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00463069;  // 00463053 jz 0x00463069
loc_00463055:
    c.edi = R32(c.edi + 0x4u);  // 00463055 mov edi, [edi+0x04]
    if (int32_t(R32(c.edi + 0x8u)) <= int32_t(c.edx)) goto loc_004630D9;  // 0046305B jle 0x004630D9
    c.eax = R32(c.esi + 0x14u);  // 0046305D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00463060 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00463063 add eax, ebx
    if (c.edi != c.ecx) goto loc_00463055;  // 00463067 jnz 0x00463055
loc_00463069:
    c.edx = R32(c.edi + 0x4u);  // 00463069 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0046306C push ebp
    Push(c, c.edx);  // 0046306D push edx
    c.ecx = c.esi + 0x4u;  // 0046306E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 00463071 push edi
    CallAt(c, 0x00461750, 0x00463077);  // 00463072 call 0x00461750
    Push(c, 0x1u);  // 00463077 push 0x01
    c.ecx = c.esi + 0x4u;  // 00463079 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0046307C mov ebp, eax
    CallAt(c, 0x0045EF10, 0x00463083);  // 0046307E call 0x0045EF10
    W32(c.edi + 0x4u, c.ebp);  // 00463083 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 00463086 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 00463089 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0046308B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0046308E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 00463091 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 00463094 add eax, ebx
    if (c.edi != c.edx) goto loc_004630C7;  // 00463098 jnz 0x004630C7
    c.ebx = c.ebx;  // 0046309A lea ebx, [ebx]
loc_004630A0:
    c.eax = R32(c.esi + 0x14u);  // 004630A0 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 004630A3 add eax, ebx
    W32(c.eax, c.ecx);  // 004630A5 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 004630A7 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_004630C7;  // 004630AD jz 0x004630C7
    c.eax = c.eax - 1u;  // 004630AF dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 004630B0 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 004630B4 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 004630BB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 004630BE mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004630C1 add eax, ebx
    if (c.edi == c.edx) goto loc_004630A0;  // 004630C5 jz 0x004630A0
loc_004630C7:
    c.eax = R32(c.esp + 0x18u);  // 004630C7 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 004630CB pop edi
    c.esi = Pop(c);  // 004630CC pop esi
    c.ebp = Pop(c);  // 004630CD pop ebp
    W32(c.eax, c.ecx);  // 004630CE mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 004630D0 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 004630D4 pop ebx
    c.ecx = Pop(c);  // 004630D5 pop ecx
    return Ret(c, 0x8);  // 004630D6 ret 0x08
loc_004630D9:
    if (int32_t(R32(c.edi+0x08u)) >= int32_t(c.edx)) goto loc_004630DF;  // 004630D9 jnl 0x004630DF (reached only from 0046305B jle 0x004630D9 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 004630DB mov edi, [edi]
    goto loc_00463069;  // 004630DD jmp 0x00463069
loc_004630DF:
    c.eax = R32(c.esp + 0x18u);  // 004630DF mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 004630E3 mov [eax], edi
    c.edi = Pop(c);  // 004630E5 pop edi
    c.esi = Pop(c);  // 004630E6 pop esi
    c.ebp = Pop(c);  // 004630E7 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 004630E8 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 004630EC pop ebx
    c.ecx = Pop(c);  // 004630ED pop ecx
    return Ret(c, 0x8);  // 004630EE ret 0x08
}

// HashMap_Insert_PROLOGUE_463270 (00463270): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_PROLOGUE_463270(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00463270 push ecx
    Push(c, c.ebx);  // 00463271 push ebx
    Push(c, c.ebp);  // 00463272 push ebp
    Push(c, c.esi);  // 00463273 push esi
    c.esi = c.ecx;  // 00463274 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 00463276 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 00463279 push edi
    c.edi = R32(c.esi + 0x24u);  // 0046327A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0046327D shr eax, 0x02
    if (c.edi > c.eax) goto loc_004633D9;  // 00463282 jnbe 0x004633D9
    c.edx = R32(c.esi + 0x14u);  // 00463288 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0046328D lea ecx, [esi+0x10]
    if (ua == 0) {  // 00463290 jnz 0x00463296
        c.eax = 0u;  // 00463292 xor eax, eax
        goto loc_0046329E;  // 00463294 jmp 0x0046329E
    }
    c.eax = R32(c.ecx + 0x8u);  // 00463296 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00463299 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0046329B sar eax, 0x02
loc_0046329E:
    c.eax = c.eax - 1u;  // 0046329E dec eax
    if (c.eax > c.edi) goto loc_004632CC;  // 004632A1 jnbe 0x004632CC
    c.edx = R32(c.ecx + 0x4u);  // 004632A3 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 004632A8 jnz 0x004632AE
        c.eax = 0u;  // 004632AA xor eax, eax
        goto loc_004632B6;  // 004632AC jmp 0x004632B6
    }
    c.eax = R32(c.ecx + 0x8u);  // 004632AE mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 004632B1 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004632B3 sar eax, 0x02
loc_004632B6:
    c.edx = R32(c.esi + 0x8u);  // 004632B6 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 004632B9 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 004632BD mov [esi+0x20], eax
    Push(c, c.edx);  // 004632C0 push edx
    c.eax = c.eax + 0x2u;  // 004632C1 add eax, 0x02
    Push(c, c.eax);  // 004632C4 push eax
    CallAt(c, 0x0045F250, 0x004632CA);  // 004632C5 call 0x0045F250
    goto loc_004632DA;  // 004632CA jmp 0x004632DA
loc_004632CC:
    c.eax = R32(c.esi + 0x20u);  // 004632CC mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_004632DA;  // 004632D1 jnb 0x004632DA
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 004632D3 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 004632D7 mov [esi+0x20], ecx
loc_004632DA:
    c.eax = R32(c.esi + 0x20u);  // 004632DA mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 004632DD mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 004632E0 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 004632E3 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 004632E5 sub edx, eax
    c.edx = c.edx - 1u;  // 004632E7 dec edx
    c.ebx = c.edx * 4;  // 004632E8 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 004632EF mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 004632F2 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 004632F8 mov [esp+0x10], edx
    if (ua == ub) goto loc_004633D6;  // 004632FC jz 0x004633D6
loc_00463302:
    c.eax = R32(c.edi + 0x8u);  // 00463302 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00463305 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00463308 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0046330D and eax, ebp
    if (c.eax == c.edx) {  // 00463311 jnz 0x0046331A
        c.edi = R32(c.edi);  // 00463313 mov edi, [edi]
        goto loc_004633BC;  // 00463315 jmp 0x004633BC
    }
    c.ebp = R32(c.edi);  // 0046331A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00463392;  // 0046331F jz 0x00463392
    c.ecx = R32(c.esi + 0x14u);  // 00463321 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00463324 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00463328 mov eax, edx
    if (ua != ub) goto loc_0046334A;  // 0046332A jnz 0x0046334A
    c.esp = c.esp;  // 0046332C lea esp, [esp]
loc_00463330:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00463332 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00463335 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00463338 mov [ecx], ebp
    if (ua == 0) goto loc_0046334A;  // 0046333A jz 0x0046334A
    c.ecx = R32(c.esi + 0x14u);  // 0046333C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0046333F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 00463340 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 00463345 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00463330;  // 00463348 jz 0x00463330
loc_0046334A:
    c.ebx = R32(c.esi + 0x8u);  // 0046334A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0046334D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 00463352 jz 0x0046335F
        Push(c, 0x0u);  // 00463354 push 0x00
        CallAt(c, 0x0045EF10, 0x0046335B);  // 00463356 call 0x0045EF10
        c.edx = R32(c.esp + 0x10u);  // 0046335B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0046335F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 00463362 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 00463364 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 00463367 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 00463369 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0046336C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0046336E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 00463371 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 00463374 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 00463377 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0046337A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0046337D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 00463380 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 00463383 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 00463386 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 00463389 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0046338C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 00463390 mov [ecx], eax
loc_00463392:
    c.eax = R32(c.esi + 0x24u);  // 00463392 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_004633B5;  // 00463397 jnb 0x004633B5
    c.esp = c.esp;  // 00463399 lea esp, [esp]
loc_004633A0:
    c.ecx = R32(c.esi + 0x14u);  // 004633A0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 004633A3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 004633A9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_004633B5;  // 004633AC jnz 0x004633B5
    c.eax = c.eax - 1u;  // 004633AE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 004633B1 mov [ecx], edi
    if (ua < ub) goto loc_004633A0;  // 004633B3 jb 0x004633A0
loc_004633B5:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_004633D6;  // 004633B8 jz 0x004633D6
    c.edi = c.ebp;  // 004633BA mov edi, ebp
loc_004633BC:
    c.eax = R32(c.esi + 0x14u);  // 004633BC mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 004633BF lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 004633C6 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 004633CC lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00463302;  // 004633D0 jnz 0x00463302
loc_004633D6:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 004633D6 inc [esi+0x24]
loc_004633D9:
    c.ebp = R32(c.esp + 0x1Cu);  // 004633D9 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 004633DD mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 004633E0 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 004633E3 mov edi, [esi+0x24]
    c.eax = c.edx;  // 004633E6 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 004633E8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 004633ED and eax, ecx
    if (c.edi <= c.eax) {  // 004633F1 jnbe 0x004633FC
        c.ecx = c.ecx >> 1u;  // 004633F3 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 004633F5 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 004633F8 sub edi, ecx
        c.eax = c.eax + c.edi;  // 004633FA add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 004633FC mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 004633FF lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 00463406 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0046340A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0046340E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00463429;  // 00463413 jz 0x00463429
loc_00463415:
    c.edi = R32(c.edi + 0x4u);  // 00463415 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_00463499;  // 0046341B jbe 0x00463499
    c.eax = R32(c.esi + 0x14u);  // 0046341D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00463420 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00463423 add eax, ebx
    if (c.edi != c.ecx) goto loc_00463415;  // 00463427 jnz 0x00463415
loc_00463429:
    c.edx = R32(c.edi + 0x4u);  // 00463429 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0046342C push ebp
    Push(c, c.edx);  // 0046342D push edx
    c.ecx = c.esi + 0x4u;  // 0046342E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 00463431 push edi
    CallAt(c, 0x00461840, 0x00463437);  // 00463432 call 0x00461840
    Push(c, 0x1u);  // 00463437 push 0x01
    c.ecx = c.esi + 0x4u;  // 00463439 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0046343C mov ebp, eax
    CallAt(c, 0x0045EF10, 0x00463443);  // 0046343E call 0x0045EF10
    W32(c.edi + 0x4u, c.ebp);  // 00463443 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 00463446 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 00463449 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0046344B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0046344E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 00463451 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 00463454 add eax, ebx
    if (c.edi != c.edx) goto loc_00463487;  // 00463458 jnz 0x00463487
    c.ebx = c.ebx;  // 0046345A lea ebx, [ebx]
loc_00463460:
    c.eax = R32(c.esi + 0x14u);  // 00463460 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 00463463 add eax, ebx
    W32(c.eax, c.ecx);  // 00463465 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 00463467 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_00463487;  // 0046346D jz 0x00463487
    c.eax = c.eax - 1u;  // 0046346F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 00463470 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 00463474 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0046347B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0046347E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00463481 add eax, ebx
    if (c.edi == c.edx) goto loc_00463460;  // 00463485 jz 0x00463460
loc_00463487:
    c.eax = R32(c.esp + 0x18u);  // 00463487 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0046348B pop edi
    c.esi = Pop(c);  // 0046348C pop esi
    c.ebp = Pop(c);  // 0046348D pop ebp
    W32(c.eax, c.ecx);  // 0046348E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00463490 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 00463494 pop ebx
    c.ecx = Pop(c);  // 00463495 pop ecx
    return Ret(c, 0x8);  // 00463496 ret 0x08
loc_00463499:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_0046349F;  // 00463499 jnb 0x0046349F (reached only from 0046341B jbe 0x00463499 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 0046349B mov edi, [edi]
    goto loc_00463429;  // 0046349D jmp 0x00463429
loc_0046349F:
    c.eax = R32(c.esp + 0x18u);  // 0046349F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 004634A3 mov [eax], edi
    c.edi = Pop(c);  // 004634A5 pop edi
    c.esi = Pop(c);  // 004634A6 pop esi
    c.ebp = Pop(c);  // 004634A7 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 004634A8 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 004634AC pop ebx
    c.ecx = Pop(c);  // 004634AD pop ecx
    return Ret(c, 0x8);  // 004634AE ret 0x08
}

// HashMap_Insert_PROLOGUE_463710 (00463710): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_PROLOGUE_463710(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00463710 push ecx
    Push(c, c.ebx);  // 00463711 push ebx
    Push(c, c.ebp);  // 00463712 push ebp
    Push(c, c.esi);  // 00463713 push esi
    c.esi = c.ecx;  // 00463714 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 00463716 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 00463719 push edi
    c.edi = R32(c.esi + 0x24u);  // 0046371A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0046371D shr eax, 0x02
    if (c.edi > c.eax) goto loc_00463879;  // 00463722 jnbe 0x00463879
    c.edx = R32(c.esi + 0x14u);  // 00463728 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0046372D lea ecx, [esi+0x10]
    if (ua == 0) {  // 00463730 jnz 0x00463736
        c.eax = 0u;  // 00463732 xor eax, eax
        goto loc_0046373E;  // 00463734 jmp 0x0046373E
    }
    c.eax = R32(c.ecx + 0x8u);  // 00463736 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00463739 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0046373B sar eax, 0x02
loc_0046373E:
    c.eax = c.eax - 1u;  // 0046373E dec eax
    if (c.eax > c.edi) goto loc_0046376C;  // 00463741 jnbe 0x0046376C
    c.edx = R32(c.ecx + 0x4u);  // 00463743 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 00463748 jnz 0x0046374E
        c.eax = 0u;  // 0046374A xor eax, eax
        goto loc_00463756;  // 0046374C jmp 0x00463756
    }
    c.eax = R32(c.ecx + 0x8u);  // 0046374E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00463751 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00463753 sar eax, 0x02
loc_00463756:
    c.edx = R32(c.esi + 0x8u);  // 00463756 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 00463759 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0046375D mov [esi+0x20], eax
    Push(c, c.edx);  // 00463760 push edx
    c.eax = c.eax + 0x2u;  // 00463761 add eax, 0x02
    Push(c, c.eax);  // 00463764 push eax
    CallAt(c, 0x0045F250, 0x0046376A);  // 00463765 call 0x0045F250
    goto loc_0046377A;  // 0046376A jmp 0x0046377A
loc_0046376C:
    c.eax = R32(c.esi + 0x20u);  // 0046376C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0046377A;  // 00463771 jnb 0x0046377A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 00463773 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 00463777 mov [esi+0x20], ecx
loc_0046377A:
    c.eax = R32(c.esi + 0x20u);  // 0046377A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0046377D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 00463780 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 00463783 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 00463785 sub edx, eax
    c.edx = c.edx - 1u;  // 00463787 dec edx
    c.ebx = c.edx * 4;  // 00463788 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0046378F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 00463792 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 00463798 mov [esp+0x10], edx
    if (ua == ub) goto loc_00463876;  // 0046379C jz 0x00463876
loc_004637A2:
    c.eax = R32(c.edi + 0x8u);  // 004637A2 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 004637A5 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 004637A8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 004637AD and eax, ebp
    if (c.eax == c.edx) {  // 004637B1 jnz 0x004637BA
        c.edi = R32(c.edi);  // 004637B3 mov edi, [edi]
        goto loc_0046385C;  // 004637B5 jmp 0x0046385C
    }
    c.ebp = R32(c.edi);  // 004637BA mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00463832;  // 004637BF jz 0x00463832
    c.ecx = R32(c.esi + 0x14u);  // 004637C1 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 004637C4 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 004637C8 mov eax, edx
    if (ua != ub) goto loc_004637EA;  // 004637CA jnz 0x004637EA
    c.esp = c.esp;  // 004637CC lea esp, [esp]
loc_004637D0:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 004637D2 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 004637D5 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 004637D8 mov [ecx], ebp
    if (ua == 0) goto loc_004637EA;  // 004637DA jz 0x004637EA
    c.ecx = R32(c.esi + 0x14u);  // 004637DC mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 004637DF dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 004637E0 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 004637E5 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_004637D0;  // 004637E8 jz 0x004637D0
loc_004637EA:
    c.ebx = R32(c.esi + 0x8u);  // 004637EA mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 004637ED lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 004637F2 jz 0x004637FF
        Push(c, 0x0u);  // 004637F4 push 0x00
        CallAt(c, 0x0045EF10, 0x004637FB);  // 004637F6 call 0x0045EF10
        c.edx = R32(c.esp + 0x10u);  // 004637FB mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 004637FF mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 00463802 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 00463804 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 00463807 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 00463809 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0046380C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0046380E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 00463811 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 00463814 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 00463817 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0046381A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0046381D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 00463820 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 00463823 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 00463826 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 00463829 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0046382C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 00463830 mov [ecx], eax
loc_00463832:
    c.eax = R32(c.esi + 0x24u);  // 00463832 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_00463855;  // 00463837 jnb 0x00463855
    c.esp = c.esp;  // 00463839 lea esp, [esp]
loc_00463840:
    c.ecx = R32(c.esi + 0x14u);  // 00463840 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 00463843 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 00463849 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_00463855;  // 0046384C jnz 0x00463855
    c.eax = c.eax - 1u;  // 0046384E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 00463851 mov [ecx], edi
    if (ua < ub) goto loc_00463840;  // 00463853 jb 0x00463840
loc_00463855:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00463876;  // 00463858 jz 0x00463876
    c.edi = c.ebp;  // 0046385A mov edi, ebp
loc_0046385C:
    c.eax = R32(c.esi + 0x14u);  // 0046385C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0046385F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 00463866 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0046386C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_004637A2;  // 00463870 jnz 0x004637A2
loc_00463876:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 00463876 inc [esi+0x24]
loc_00463879:
    c.ebp = R32(c.esp + 0x1Cu);  // 00463879 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0046387D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 00463880 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 00463883 mov edi, [esi+0x24]
    c.eax = c.edx;  // 00463886 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00463888 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0046388D and eax, ecx
    if (c.edi <= c.eax) {  // 00463891 jnbe 0x0046389C
        c.ecx = c.ecx >> 1u;  // 00463893 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 00463895 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 00463898 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0046389A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0046389C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0046389F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 004638A6 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 004638AA mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 004638AE lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_004638C9;  // 004638B3 jz 0x004638C9
loc_004638B5:
    c.edi = R32(c.edi + 0x4u);  // 004638B5 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_00463939;  // 004638BB jbe 0x00463939
    c.eax = R32(c.esi + 0x14u);  // 004638BD mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 004638C0 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004638C3 add eax, ebx
    if (c.edi != c.ecx) goto loc_004638B5;  // 004638C7 jnz 0x004638B5
loc_004638C9:
    c.edx = R32(c.edi + 0x4u);  // 004638C9 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 004638CC push ebp
    Push(c, c.edx);  // 004638CD push edx
    c.ecx = c.esi + 0x4u;  // 004638CE lea ecx, [esi+0x04]
    Push(c, c.edi);  // 004638D1 push edi
    CallAt(c, 0x00461960, 0x004638D7);  // 004638D2 call 0x00461960
    Push(c, 0x1u);  // 004638D7 push 0x01
    c.ecx = c.esi + 0x4u;  // 004638D9 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 004638DC mov ebp, eax
    CallAt(c, 0x0045EF10, 0x004638E3);  // 004638DE call 0x0045EF10
    W32(c.edi + 0x4u, c.ebp);  // 004638E3 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 004638E6 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 004638E9 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 004638EB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 004638EE mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 004638F1 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 004638F4 add eax, ebx
    if (c.edi != c.edx) goto loc_00463927;  // 004638F8 jnz 0x00463927
    c.ebx = c.ebx;  // 004638FA lea ebx, [ebx]
loc_00463900:
    c.eax = R32(c.esi + 0x14u);  // 00463900 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 00463903 add eax, ebx
    W32(c.eax, c.ecx);  // 00463905 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 00463907 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_00463927;  // 0046390D jz 0x00463927
    c.eax = c.eax - 1u;  // 0046390F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 00463910 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 00463914 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0046391B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0046391E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00463921 add eax, ebx
    if (c.edi == c.edx) goto loc_00463900;  // 00463925 jz 0x00463900
loc_00463927:
    c.eax = R32(c.esp + 0x18u);  // 00463927 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0046392B pop edi
    c.esi = Pop(c);  // 0046392C pop esi
    c.ebp = Pop(c);  // 0046392D pop ebp
    W32(c.eax, c.ecx);  // 0046392E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00463930 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 00463934 pop ebx
    c.ecx = Pop(c);  // 00463935 pop ecx
    return Ret(c, 0x8);  // 00463936 ret 0x08
loc_00463939:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_0046393F;  // 00463939 jnb 0x0046393F (reached only from 004638BB jbe 0x00463939 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 0046393B mov edi, [edi]
    goto loc_004638C9;  // 0046393D jmp 0x004638C9
loc_0046393F:
    c.eax = R32(c.esp + 0x18u);  // 0046393F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 00463943 mov [eax], edi
    c.edi = Pop(c);  // 00463945 pop edi
    c.esi = Pop(c);  // 00463946 pop esi
    c.ebp = Pop(c);  // 00463947 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 00463948 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0046394C pop ebx
    c.ecx = Pop(c);  // 0046394D pop ecx
    return Ret(c, 0x8);  // 0046394E ret 0x08
}

// BroLvl_prologue_Shutdown (00455CC0): the objects at 0x921CC4 and 0x921CC8, when there are any, deleted (their deleting destructor, flag 1); the words 0x921CBC, 0x921CC0, 0x921CC4, 0x921CC8, 0x922EE0, 0x922EE4, 0x922EF8 and 0x922EFC cleared; the twelve static hash maps destroyed (StaticHashMap_921D3C .. _921D68_CreateOrDestroy_ORAN with 1) (the same code as BroLvl_oran_Shutdown, 0x004A6E10, of ORAN) (the same code as BroLvl_prologue_Shutdown, 0x00455CC0, of PROLOGUE)
void BroLvl_prologue_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x921CC4u);  // 00455CC0 mov ecx, [0x00921CC4]
    Push(c, c.esi);  // 00455CC6 push esi
    c.esi = 0u;  // 00455CC7 xor esi, esi
    if (c.ecx != c.esi) {  // 00455CCB jz 0x00455CD3
        c.eax = R32(c.ecx);  // 00455CCD mov eax, [ecx]
        Push(c, 0x1u);  // 00455CCF push 0x01
        CallAt(c, R32(c.eax), 0x00455CD3);  // 00455CD1 call [eax]
    }
    c.ecx = R32(0x921CC8u);  // 00455CD3 mov ecx, [0x00921CC8]
    ua = c.ecx; ub = c.esi;
    W32(0x921CC4u, c.esi);  // 00455CDB mov [0x00921CC4], esi
    W32(0x921CBCu, c.esi);  // 00455CE1 mov [0x00921CBC], esi
    W32(0x922EF8u, c.esi);  // 00455CE7 mov [0x00922EF8], esi
    W32(0x922EE0u, c.esi);  // 00455CED mov [0x00922EE0], esi
    if (ua != ub) {  // 00455CF3 jz 0x00455CFB
        c.edx = R32(c.ecx);  // 00455CF5 mov edx, [ecx]
        Push(c, 0x1u);  // 00455CF7 push 0x01
        CallAt(c, R32(c.edx), 0x00455CFB);  // 00455CF9 call [edx]
    }
    Push(c, 0x1u);  // 00455CFB push 0x01
    W32(0x921CC8u, c.esi);  // 00455CFD mov [0x00921CC8], esi
    W32(0x921CC0u, c.esi);  // 00455D03 mov [0x00921CC0], esi
    W32(0x922EFCu, c.esi);  // 00455D09 mov [0x00922EFC], esi
    W32(0x922EE4u, c.esi);  // 00455D0F mov [0x00922EE4], esi
    CallAt(c, 0x00464490, 0x00455D1A);  // 00455D15 call 0x00464490
    Push(c, 0x1u);  // 00455D1A push 0x01
    CallAt(c, 0x00465390, 0x00455D21);  // 00455D1C call 0x00465390
    Push(c, 0x1u);  // 00455D21 push 0x01
    CallAt(c, 0x00465440, 0x00455D28);  // 00455D23 call 0x00465440
    Push(c, 0x1u);  // 00455D28 push 0x01
    CallAt(c, 0x00464540, 0x00455D2F);  // 00455D2A call 0x00464540
    Push(c, 0x1u);  // 00455D2F push 0x01
    CallAt(c, 0x004645F0, 0x00455D36);  // 00455D31 call 0x004645F0
    Push(c, 0x1u);  // 00455D36 push 0x01
    CallAt(c, 0x004646A0, 0x00455D3D);  // 00455D38 call 0x004646A0
    Push(c, 0x1u);  // 00455D3D push 0x01
    CallAt(c, 0x00464750, 0x00455D44);  // 00455D3F call 0x00464750
    Push(c, 0x1u);  // 00455D44 push 0x01
    CallAt(c, 0x004654F0, 0x00455D4B);  // 00455D46 call 0x004654F0
    Push(c, 0x1u);  // 00455D4B push 0x01
    CallAt(c, 0x00464800, 0x00455D52);  // 00455D4D call 0x00464800
    Push(c, 0x1u);  // 00455D52 push 0x01
    CallAt(c, 0x004655A0, 0x00455D59);  // 00455D54 call 0x004655A0
    Push(c, 0x1u);  // 00455D59 push 0x01
    CallAt(c, 0x004648B0, 0x00455D60);  // 00455D5B call 0x004648B0
    Push(c, 0x1u);  // 00455D60 push 0x01
    CallAt(c, 0x00464960, 0x00455D67);  // 00455D62 call 0x00464960
    c.esp = c.esp + 0x30u;  // 00455D67 add esp, 0x30
    c.esi = Pop(c);  // 00455D6A pop esi
    return Ret(c);  // 00455D6B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0045F4F5) { decomp::std_list_InsertRange_Catch_PROLOGUE(ctx); }
DECOMP_FUNC(0045F5A5) { decomp::std_list_InsertRange_Catch_PROLOGUE_45F5A5(ctx); }
DECOMP_FUNC(0045F760) { decomp::HashMap_CopyFrom_PROLOGUE(ctx); }
DECOMP_FUNC(0045F82C) { decomp::HashMap_CopyFrom_Catch_PROLOGUE(ctx); }
DECOMP_FUNC(0045FD30) { decomp::HashMap_CopyFrom_PROLOGUE_45FD30(ctx); }
DECOMP_FUNC(0045FDFC) { decomp::HashMap_CopyFrom_Catch_PROLOGUE_45FDFC(ctx); }
DECOMP_FUNC(004608A0) { decomp::HashMap_Insert_PROLOGUE(ctx); }
DECOMP_FUNC(00461588) { decomp::AllocAndConstruct_Catch_PROLOGUE(ctx); }
DECOMP_FUNC(00461618) { decomp::AllocAndConstruct_Catch_PROLOGUE_461618(ctx); }
DECOMP_FUNC(004616A8) { decomp::AllocAndConstruct_Catch_PROLOGUE_4616A8(ctx); }
DECOMP_FUNC(00461738) { decomp::AllocAndConstruct_Catch_PROLOGUE_461738(ctx); }
DECOMP_FUNC(004617C8) { decomp::AllocAndConstruct_Catch_PROLOGUE_4617C8(ctx); }
DECOMP_FUNC(004618B8) { decomp::AllocAndConstruct_Catch_PROLOGUE_4618B8(ctx); }
DECOMP_FUNC(00461948) { decomp::AllocAndConstruct_Catch_PROLOGUE_461948(ctx); }
DECOMP_FUNC(004619D8) { decomp::AllocAndConstruct_Catch_PROLOGUE_4619D8(ctx); }
DECOMP_FUNC(00461A68) { decomp::AllocAndConstruct_Catch_PROLOGUE_461A68(ctx); }
DECOMP_FUNC(004627C0) { decomp::HashMap_InsertSigned_PROLOGUE(ctx); }
DECOMP_FUNC(00462A10) { decomp::HashMap_InsertSigned_PROLOGUE_462A10(ctx); }
DECOMP_FUNC(00462EB0) { decomp::HashMap_InsertSigned_PROLOGUE_462EB0(ctx); }
DECOMP_FUNC(00463270) { decomp::HashMap_Insert_PROLOGUE_463270(ctx); }
DECOMP_FUNC(00463710) { decomp::HashMap_Insert_PROLOGUE_463710(ctx); }
DECOMP_FUNC(00455CC0) { decomp::BroLvl_prologue_Shutdown(ctx); }
