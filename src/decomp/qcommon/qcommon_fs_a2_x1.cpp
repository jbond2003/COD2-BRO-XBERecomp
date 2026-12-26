// qcommon/qcommon_fs: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Alloc12Fill (001E4520)
// DynArray_Alloc12_FillUndefined: count 12-byte slots, each {undefined, undefined, 0}
void Alloc12Fill(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 001E4520 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001E4524 push esi
    c.esi = c.eax + c.eax * 2;  // 001E4525 lea esi, [eax+eax*2]
    c.esi = c.esi << 2u;  // 001E4528 shl esi, 0x02
    Push(c, 0x4u);  // 001E452B push 0x04
    Push(c, c.esi);  // 001E452D push esi
    CallAt(c, 0x002FB3D0, 0x001E4533);  // 001E452E call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 001E4533 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 001E4536 add esp, 0x08
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 001E453B mov ecx, eax
    if (ua == ub) goto loc_001E4562;  // 001E453D jz 0x001E4562
    c.esi = 0u;  // 001E453F xor esi, esi
    Push(c, c.edi);  // 001E4541 push edi
loc_001E4542:
    if (c.ecx != c.esi) {  // 001E4544 jz 0x001E455A
        c.edi = R32(0x922EC0u);  // 001E4546 mov edi, [0x00922EC0]
        W32(c.ecx, c.edi);  // 001E454C mov [ecx], edi
        c.edi = R32(0x922EC0u);  // 001E454E mov edi, [0x00922EC0]
        W32(c.ecx + 0x4u, c.edi);  // 001E4554 mov [ecx+0x04], edi
        W32(c.ecx + 0x8u, c.esi);  // 001E4557 mov [ecx+0x08], esi
    }
    c.ecx = c.ecx + 0xCu;  // 001E455A add ecx, 0x0C
    if (c.ecx != c.edx) goto loc_001E4542;  // 001E455F jnz 0x001E4542
    c.edi = Pop(c);  // 001E4561 pop edi
loc_001E4562:
    c.esi = Pop(c);  // 001E4562 pop esi
    return Ret(c, 0x8);  // 001E4563 ret 0x08
}

// PushBackWords (001E47E0)
// DynArray_PushBack12_2, DynArray_PushBack24, DynArray_PushBack24_2: a slot of n words copied in at the end (eax, ecx
// as the game leaves them: the slot's last word, the new capacity when it grew or else the array)
void PushBackWords(X86Context& c) {
    Push(c, c.ecx);  // 001E47E0 push ecx
    Push(c, c.esi);  // 001E47E1 push esi
    c.esi = c.ecx;  // 001E47E2 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 001E47E4 mov eax, [esi+0x08]
    if (c.eax < R32(c.esi + 0x4u)) goto loc_001E484D;  // 001E47EA jb 0x001E484D
    Push(c, c.ebx);  // 001E47EC push ebx
    c.ebx = c.eax + 0x4u;  // 001E47ED lea ebx, [eax+0x04]
    Push(c, c.edi);  // 001E47F0 push edi
    c.eax = c.eax + 1u;  // 001E47F1 inc eax
    Push(c, c.eax);  // 001E47F2 push eax
    Push(c, c.ebx);  // 001E47F3 push ebx
    c.ecx = c.esi;  // 001E47F4 mov ecx, esi
    W32(c.esp + 0x14u, c.ebx);  // 001E47F6 mov [esp+0x14], ebx
    CallAt(c, 0x001E4520, 0x001E47FF);  // 001E47FA call 0x001E4520
    c.edi = c.eax;  // 001E47FF mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 001E4801 mov eax, [esi+0x08]
    c.ecx = 0u;  // 001E4804 xor ecx, ecx
    if (int32_t(c.eax) == 0) goto loc_001E4837;  // 001E4808 jbe 0x001E4837
    c.eax = 0u;  // 001E480A xor eax, eax
    Push(c, c.ebp);  // 001E480C push ebp
    // 001E480D lea ecx, [ecx] (filler)
loc_001E4810:
    c.edx = R32(c.esi);  // 001E4810 mov edx, [esi]
    c.edx = c.edx + c.eax;  // 001E4812 add edx, eax
    c.ebp = R32(c.edx);  // 001E4814 mov ebp, [edx]
    c.ebx = c.eax + c.edi * 1;  // 001E4816 lea ebx, [eax+edi*1]
    W32(c.ebx, c.ebp);  // 001E4819 mov [ebx], ebp
    c.ebp = R32(c.edx + 0x4u);  // 001E481B mov ebp, [edx+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 001E481E mov [ebx+0x04], ebp
    c.edx = R32(c.edx + 0x8u);  // 001E4821 mov edx, [edx+0x08]
    W32(c.ebx + 0x8u, c.edx);  // 001E4824 mov [ebx+0x08], edx
    c.edx = R32(c.esi + 0x8u);  // 001E4827 mov edx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 001E482A inc ecx
    c.eax = c.eax + 0xCu;  // 001E482B add eax, 0x0C
    if (c.ecx < c.edx) goto loc_001E4810;  // 001E4830 jb 0x001E4810
    c.ebx = R32(c.esp + 0x10u);  // 001E4832 mov ebx, [esp+0x10]
    c.ebp = Pop(c);  // 001E4836 pop ebp
loc_001E4837:
    c.eax = R32(c.esi);  // 001E4837 mov eax, [esi]
    if (c.eax != 0) {  // 001E483B jz 0x001E4846
        Push(c, c.eax);  // 001E483D push eax
        CallAt(c, 0x002F5E10, 0x001E4843);  // 001E483E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001E4843 add esp, 0x04
    }
    W32(c.esi, c.edi);  // 001E4846 mov [esi], edi
    c.edi = Pop(c);  // 001E4848 pop edi
    W32(c.esi + 0x4u, c.ebx);  // 001E4849 mov [esi+0x04], ebx
    c.ebx = Pop(c);  // 001E484C pop ebx
loc_001E484D:
    c.eax = R32(c.esi + 0x8u);  // 001E484D mov eax, [esi+0x08]
    c.ecx = R32(c.esi);  // 001E4850 mov ecx, [esi]
    c.eax = c.eax + c.eax * 2;  // 001E4852 lea eax, [eax+eax*2]
    c.edx = c.ecx + c.eax * 4;  // 001E4855 lea edx, [ecx+eax*4]
    c.eax = R32(c.esp + 0xCu);  // 001E4858 mov eax, [esp+0x0C]
    c.ecx = R32(c.eax);  // 001E485C mov ecx, [eax]
    W32(c.edx, c.ecx);  // 001E485E mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 001E4860 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 001E4863 mov [edx+0x04], ecx
    c.eax = R32(c.eax + 0x8u);  // 001E4866 mov eax, [eax+0x08]
    W32(c.edx + 0x8u, c.eax);  // 001E4869 mov [edx+0x08], eax
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 001E486C inc [esi+0x08]
    c.esi = Pop(c);  // 001E486F pop esi
    c.ecx = Pop(c);  // 001E4870 pop ecx
    return Ret(c, 0x4);  // 001E4871 ret 0x04
}

// Alloc52Fill (001E5920)
// DynArray_Alloc52_FillUndefined: count 52-byte slots, each an undefined word, two zeros, an undefined word, three
// undefined floats and six of the second undefined float
void Alloc52Fill(X86Context& c) {
    Push(c, c.esi);  // 001E5920 push esi
    c.esi = R32(c.esp + 0x8u);  // 001E5921 mov esi, [esp+0x08]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x34u));  // 001E5925 imul esi, esi, 0x34
    Push(c, 0x4u);  // 001E5928 push 0x04
    Push(c, c.esi);  // 001E592A push esi
    CallAt(c, 0x002FB3D0, 0x001E5930);  // 001E592B call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 001E5930 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 001E5933 add esp, 0x08
    if (c.eax == c.edx) goto loc_001E59EA;  // 001E5938 jz 0x001E59EA
    c.ecx = c.eax + 0x24u;  // 001E593E lea ecx, [eax+0x24]
    c.esi = 0u;  // 001E5941 xor esi, esi
    Push(c, c.edi);  // 001E5943 push edi
loc_001E5944:
    c.edi = c.ecx - 0x24u;  // 001E5944 lea edi, [ecx-0x24]
    if (c.edi != 0) {  // 001E5949 jz 0x001E59DB
        c.edi = R32(0x922EC0u);  // 001E594F mov edi, [0x00922EC0]
        W32(c.ecx - 0x24u, c.edi);  // 001E5955 mov [ecx-0x24], edi
        W32(c.ecx - 0x20u, c.esi);  // 001E5958 mov [ecx-0x20], esi
        W32(c.ecx - 0x1Cu, c.esi);  // 001E595B mov [ecx-0x1C], esi
        c.edi = R32(0x922EB4u);  // 001E595E mov edi, [0x00922EB4]
        W32(c.ecx - 0x18u, c.edi);  // 001E5964 mov [ecx-0x18], edi
        LoadSS(c, 0, R32(0x922EACu));  // 001E5967 movss xmm0, dword ptr [0x00922EAC]
        W32(c.ecx - 0x14u, c.xmm[0].u[0]);  // 001E596F movss [ecx-0x14], xmm0
        LoadSS(c, 0, R32(0x922EACu));  // 001E5974 movss xmm0, dword ptr [0x00922EAC]
        W32(c.ecx - 0x10u, c.xmm[0].u[0]);  // 001E597C movss [ecx-0x10], xmm0
        LoadSS(c, 0, R32(0x922EACu));  // 001E5981 movss xmm0, dword ptr [0x00922EAC]
        W32(c.ecx - 0xCu, c.xmm[0].u[0]);  // 001E5989 movss [ecx-0x0C], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 001E598E movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0x8u, c.xmm[0].u[0]);  // 001E5996 movss [ecx-0x08], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 001E599B movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0x4u, c.xmm[0].u[0]);  // 001E59A3 movss [ecx-0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 001E59A8 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx, c.xmm[0].u[0]);  // 001E59B0 movss [ecx], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 001E59B4 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 001E59BC movss [ecx+0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 001E59C1 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 001E59C9 movss [ecx+0x08], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 001E59CE movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 001E59D6 movss [ecx+0x0C], xmm0
    }
    c.ecx = c.ecx + 0x34u;  // 001E59DB add ecx, 0x34
    c.edi = c.ecx - 0x24u;  // 001E59DE lea edi, [ecx-0x24]
    if (c.edi != c.edx) goto loc_001E5944;  // 001E59E3 jnz 0x001E5944
    c.edi = Pop(c);  // 001E59E9 pop edi
loc_001E59EA:
    c.esi = Pop(c);  // 001E59EA pop esi
    return Ret(c, 0x8);  // 001E59EB ret 0x08
}

// Push52 (001E5E30)
// DynArray_Push52: a 52-byte slot copied in at the end; eax the new count, ecx as PushBackWords
void Push52(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 001E5E30 push ecx
    Push(c, c.ebx);  // 001E5E31 push ebx
    c.ebx = c.ecx;  // 001E5E32 mov ebx, ecx
    c.eax = R32(c.ebx + 0x8u);  // 001E5E34 mov eax, [ebx+0x08]
    ua = c.eax; ub = R32(c.ebx + 0x4u);
    Push(c, c.esi);  // 001E5E3A push esi
    Push(c, c.edi);  // 001E5E3B push edi
    if (ua < ub) goto loc_001E5E92;  // 001E5E3C jb 0x001E5E92
    c.esi = c.eax + 0x4u;  // 001E5E3E lea esi, [eax+0x04]
    Push(c, c.ebp);  // 001E5E41 push ebp
    c.eax = c.eax + 1u;  // 001E5E42 inc eax
    Push(c, c.eax);  // 001E5E43 push eax
    Push(c, c.esi);  // 001E5E44 push esi
    c.ecx = c.ebx;  // 001E5E45 mov ecx, ebx
    W32(c.esp + 0x18u, c.esi);  // 001E5E47 mov [esp+0x18], esi
    CallAt(c, 0x001E5920, 0x001E5E50);  // 001E5E4B call 0x001E5920
    c.ebp = c.eax;  // 001E5E50 mov ebp, eax
    c.eax = R32(c.ebx + 0x8u);  // 001E5E52 mov eax, [ebx+0x08]
    c.edx = 0u;  // 001E5E55 xor edx, edx
    if (int32_t(c.eax) == 0) goto loc_001E5E7D;  // 001E5E59 jbe 0x001E5E7D
    c.eax = 0u;  // 001E5E5B xor eax, eax
    // 001E5E5D lea ecx, [ecx] (filler)
loc_001E5E60:
    c.esi = R32(c.ebx);  // 001E5E60 mov esi, [ebx]
    c.esi = c.esi + c.eax;  // 001E5E62 add esi, eax
    c.edi = c.eax + c.ebp * 1;  // 001E5E64 lea edi, [eax+ebp*1]
    c.ecx = 0xDu;  // 001E5E67 mov ecx, 0x0D
    x86_rep_movs(c, kernel::g_base, 4);  // 001E5E6C rep movsd
    c.ecx = R32(c.ebx + 0x8u);  // 001E5E6E mov ecx, [ebx+0x08]
    c.edx = c.edx + 1u;  // 001E5E71 inc edx
    c.eax = c.eax + 0x34u;  // 001E5E72 add eax, 0x34
    if (c.edx < c.ecx) goto loc_001E5E60;  // 001E5E77 jb 0x001E5E60
    c.esi = R32(c.esp + 0x10u);  // 001E5E79 mov esi, [esp+0x10]
loc_001E5E7D:
    c.eax = R32(c.ebx);  // 001E5E7D mov eax, [ebx]
    if (c.eax != 0) {  // 001E5E81 jz 0x001E5E8C
        Push(c, c.eax);  // 001E5E83 push eax
        CallAt(c, 0x002F5E10, 0x001E5E89);  // 001E5E84 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001E5E89 add esp, 0x04
    }
    W32(c.ebx, c.ebp);  // 001E5E8C mov [ebx], ebp
    W32(c.ebx + 0x4u, c.esi);  // 001E5E8E mov [ebx+0x04], esi
    c.ebp = Pop(c);  // 001E5E91 pop ebp
loc_001E5E92:
    c.edi = R32(c.ebx + 0x8u);  // 001E5E92 mov edi, [ebx+0x08]
    c.ecx = R32(c.ebx);  // 001E5E95 mov ecx, [ebx]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0x34u));  // 001E5E97 imul edi, edi, 0x34
    c.esi = R32(c.esp + 0x14u);  // 001E5E9A mov esi, [esp+0x14]
    c.edi = c.edi + c.ecx;  // 001E5E9E add edi, ecx
    c.ecx = 0xDu;  // 001E5EA0 mov ecx, 0x0D
    x86_rep_movs(c, kernel::g_base, 4);  // 001E5EA5 rep movsd
    c.eax = R32(c.ebx + 0x8u);  // 001E5EA7 mov eax, [ebx+0x08]
    c.edi = Pop(c);  // 001E5EAA pop edi
    c.eax = c.eax + 1u;  // 001E5EAB inc eax
    c.esi = Pop(c);  // 001E5EAC pop esi
    W32(c.ebx + 0x8u, c.eax);  // 001E5EAD mov [ebx+0x08], eax
    c.ebx = Pop(c);  // 001E5EB0 pop ebx
    c.ecx = Pop(c);  // 001E5EB1 pop ecx
    return Ret(c, 0x4);  // 001E5EB2 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(001E4520) { decomp::exact::Alloc12Fill(ctx); }
DECOMP_FUNC(001E47E0) { decomp::exact::PushBackWords(ctx); }
DECOMP_FUNC(001E5920) { decomp::exact::Alloc52Fill(ctx); }
DECOMP_FUNC(001E5E30) { decomp::exact::Push52(ctx); }
