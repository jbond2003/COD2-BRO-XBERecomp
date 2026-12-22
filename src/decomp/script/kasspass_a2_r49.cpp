// script / KASSPASS mission section, agent 2 round 49: kasspass level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// HashMap_Insert_KASSPASS_52EF40 (0052EF40): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_KASSPASS_52EF40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0052EF40 push ecx
    Push(c, c.ebx);  // 0052EF41 push ebx
    Push(c, c.ebp);  // 0052EF42 push ebp
    Push(c, c.esi);  // 0052EF43 push esi
    c.esi = c.ecx;  // 0052EF44 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0052EF46 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0052EF49 push edi
    c.edi = R32(c.esi + 0x24u);  // 0052EF4A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0052EF4D shr eax, 0x02
    if (c.edi > c.eax) goto loc_0052F0A9;  // 0052EF52 jnbe 0x0052F0A9
    c.edx = R32(c.esi + 0x14u);  // 0052EF58 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0052EF5D lea ecx, [esi+0x10]
    if (ua == 0) {  // 0052EF60 jnz 0x0052EF66
        c.eax = 0u;  // 0052EF62 xor eax, eax
        goto loc_0052EF6E;  // 0052EF64 jmp 0x0052EF6E
    }
    c.eax = R32(c.ecx + 0x8u);  // 0052EF66 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0052EF69 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052EF6B sar eax, 0x02
loc_0052EF6E:
    c.eax = c.eax - 1u;  // 0052EF6E dec eax
    if (c.eax > c.edi) goto loc_0052EF9C;  // 0052EF71 jnbe 0x0052EF9C
    c.edx = R32(c.ecx + 0x4u);  // 0052EF73 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0052EF78 jnz 0x0052EF7E
        c.eax = 0u;  // 0052EF7A xor eax, eax
        goto loc_0052EF86;  // 0052EF7C jmp 0x0052EF86
    }
    c.eax = R32(c.ecx + 0x8u);  // 0052EF7E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0052EF81 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052EF83 sar eax, 0x02
loc_0052EF86:
    c.edx = R32(c.esi + 0x8u);  // 0052EF86 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 0052EF89 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0052EF8D mov [esi+0x20], eax
    Push(c, c.edx);  // 0052EF90 push edx
    c.eax = c.eax + 0x2u;  // 0052EF91 add eax, 0x02
    Push(c, c.eax);  // 0052EF94 push eax
    CallAt(c, 0x0052E7F0, 0x0052EF9A);  // 0052EF95 call 0x0052E7F0
    goto loc_0052EFAA;  // 0052EF9A jmp 0x0052EFAA
loc_0052EF9C:
    c.eax = R32(c.esi + 0x20u);  // 0052EF9C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0052EFAA;  // 0052EFA1 jnb 0x0052EFAA
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 0052EFA3 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 0052EFA7 mov [esi+0x20], ecx
loc_0052EFAA:
    c.eax = R32(c.esi + 0x20u);  // 0052EFAA mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0052EFAD mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 0052EFB0 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 0052EFB3 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 0052EFB5 sub edx, eax
    c.edx = c.edx - 1u;  // 0052EFB7 dec edx
    c.ebx = c.edx * 4;  // 0052EFB8 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0052EFBF mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 0052EFC2 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 0052EFC8 mov [esp+0x10], edx
    if (ua == ub) goto loc_0052F0A6;  // 0052EFCC jz 0x0052F0A6
loc_0052EFD2:
    c.eax = R32(c.edi + 0x8u);  // 0052EFD2 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 0052EFD5 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0052EFD8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0052EFDD and eax, ebp
    if (c.eax == c.edx) {  // 0052EFE1 jnz 0x0052EFEA
        c.edi = R32(c.edi);  // 0052EFE3 mov edi, [edi]
        goto loc_0052F08C;  // 0052EFE5 jmp 0x0052F08C
    }
    c.ebp = R32(c.edi);  // 0052EFEA mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0052F062;  // 0052EFEF jz 0x0052F062
    c.ecx = R32(c.esi + 0x14u);  // 0052EFF1 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 0052EFF4 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 0052EFF8 mov eax, edx
    if (ua != ub) goto loc_0052F01A;  // 0052EFFA jnz 0x0052F01A
    c.esp = c.esp;  // 0052EFFC lea esp, [esp]
loc_0052F000:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 0052F002 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 0052F005 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 0052F008 mov [ecx], ebp
    if (ua == 0) goto loc_0052F01A;  // 0052F00A jz 0x0052F01A
    c.ecx = R32(c.esi + 0x14u);  // 0052F00C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0052F00F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 0052F010 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 0052F015 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_0052F000;  // 0052F018 jz 0x0052F000
loc_0052F01A:
    c.ebx = R32(c.esi + 0x8u);  // 0052F01A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0052F01D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 0052F022 jz 0x0052F02F
        Push(c, 0x0u);  // 0052F024 push 0x00
        CallAt(c, 0x0052E330, 0x0052F02B);  // 0052F026 call 0x0052E330
        c.edx = R32(c.esp + 0x10u);  // 0052F02B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0052F02F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 0052F032 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 0052F034 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 0052F037 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 0052F039 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0052F03C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0052F03E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 0052F041 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 0052F044 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 0052F047 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0052F04A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0052F04D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 0052F050 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 0052F053 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 0052F056 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 0052F059 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0052F05C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 0052F060 mov [ecx], eax
loc_0052F062:
    c.eax = R32(c.esi + 0x24u);  // 0052F062 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_0052F085;  // 0052F067 jnb 0x0052F085
    c.esp = c.esp;  // 0052F069 lea esp, [esp]
loc_0052F070:
    c.ecx = R32(c.esi + 0x14u);  // 0052F070 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 0052F073 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 0052F079 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_0052F085;  // 0052F07C jnz 0x0052F085
    c.eax = c.eax - 1u;  // 0052F07E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 0052F081 mov [ecx], edi
    if (ua < ub) goto loc_0052F070;  // 0052F083 jb 0x0052F070
loc_0052F085:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0052F0A6;  // 0052F088 jz 0x0052F0A6
    c.edi = c.ebp;  // 0052F08A mov edi, ebp
loc_0052F08C:
    c.eax = R32(c.esi + 0x14u);  // 0052F08C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0052F08F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 0052F096 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0052F09C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_0052EFD2;  // 0052F0A0 jnz 0x0052EFD2
loc_0052F0A6:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 0052F0A6 inc [esi+0x24]
loc_0052F0A9:
    c.ebp = R32(c.esp + 0x1Cu);  // 0052F0A9 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0052F0AD mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 0052F0B0 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 0052F0B3 mov edi, [esi+0x24]
    c.eax = c.edx;  // 0052F0B6 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0052F0B8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0052F0BD and eax, ecx
    if (c.edi <= c.eax) {  // 0052F0C1 jnbe 0x0052F0CC
        c.ecx = c.ecx >> 1u;  // 0052F0C3 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0052F0C5 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 0052F0C8 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0052F0CA add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0052F0CC mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0052F0CF lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 0052F0D6 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0052F0DA mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0052F0DE lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_0052F0F9;  // 0052F0E3 jz 0x0052F0F9
loc_0052F0E5:
    c.edi = R32(c.edi + 0x4u);  // 0052F0E5 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_0052F169;  // 0052F0EB jbe 0x0052F169
    c.eax = R32(c.esi + 0x14u);  // 0052F0ED mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0052F0F0 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0052F0F3 add eax, ebx
    if (c.edi != c.ecx) goto loc_0052F0E5;  // 0052F0F7 jnz 0x0052F0E5
loc_0052F0F9:
    c.edx = R32(c.edi + 0x4u);  // 0052F0F9 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0052F0FC push ebp
    Push(c, c.edx);  // 0052F0FD push edx
    c.ecx = c.esi + 0x4u;  // 0052F0FE lea ecx, [esi+0x04]
    Push(c, c.edi);  // 0052F101 push edi
    CallAt(c, 0x0052D7C0, 0x0052F107);  // 0052F102 call 0x0052D7C0
    Push(c, 0x1u);  // 0052F107 push 0x01
    c.ecx = c.esi + 0x4u;  // 0052F109 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0052F10C mov ebp, eax
    CallAt(c, 0x0052E330, 0x0052F113);  // 0052F10E call 0x0052E330
    W32(c.edi + 0x4u, c.ebp);  // 0052F113 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 0052F116 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 0052F119 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0052F11B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0052F11E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 0052F121 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 0052F124 add eax, ebx
    if (c.edi != c.edx) goto loc_0052F157;  // 0052F128 jnz 0x0052F157
    c.ebx = c.ebx;  // 0052F12A lea ebx, [ebx]
loc_0052F130:
    c.eax = R32(c.esi + 0x14u);  // 0052F130 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 0052F133 add eax, ebx
    W32(c.eax, c.ecx);  // 0052F135 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 0052F137 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_0052F157;  // 0052F13D jz 0x0052F157
    c.eax = c.eax - 1u;  // 0052F13F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 0052F140 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 0052F144 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0052F14B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0052F14E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0052F151 add eax, ebx
    if (c.edi == c.edx) goto loc_0052F130;  // 0052F155 jz 0x0052F130
loc_0052F157:
    c.eax = R32(c.esp + 0x18u);  // 0052F157 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0052F15B pop edi
    c.esi = Pop(c);  // 0052F15C pop esi
    c.ebp = Pop(c);  // 0052F15D pop ebp
    W32(c.eax, c.ecx);  // 0052F15E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 0052F160 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 0052F164 pop ebx
    c.ecx = Pop(c);  // 0052F165 pop ecx
    return Ret(c, 0x8);  // 0052F166 ret 0x08
loc_0052F169:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_0052F16F;  // 0052F169 jnb 0x0052F16F (reached only from 0052F0EB jbe 0x0052F169 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 0052F16B mov edi, [edi]
    goto loc_0052F0F9;  // 0052F16D jmp 0x0052F0F9
loc_0052F16F:
    c.eax = R32(c.esp + 0x18u);  // 0052F16F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 0052F173 mov [eax], edi
    c.edi = Pop(c);  // 0052F175 pop edi
    c.esi = Pop(c);  // 0052F176 pop esi
    c.ebp = Pop(c);  // 0052F177 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 0052F178 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0052F17C pop ebx
    c.ecx = Pop(c);  // 0052F17D pop ecx
    return Ret(c, 0x8);  // 0052F17E ret 0x08
}

// HashMap_Insert_KASSPASS_52F3E0 (0052F3E0): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_KASSPASS_52F3E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0052F3E0 push ecx
    Push(c, c.ebx);  // 0052F3E1 push ebx
    Push(c, c.ebp);  // 0052F3E2 push ebp
    Push(c, c.esi);  // 0052F3E3 push esi
    c.esi = c.ecx;  // 0052F3E4 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0052F3E6 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0052F3E9 push edi
    c.edi = R32(c.esi + 0x24u);  // 0052F3EA mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0052F3ED shr eax, 0x02
    if (c.edi > c.eax) goto loc_0052F549;  // 0052F3F2 jnbe 0x0052F549
    c.edx = R32(c.esi + 0x14u);  // 0052F3F8 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0052F3FD lea ecx, [esi+0x10]
    if (ua == 0) {  // 0052F400 jnz 0x0052F406
        c.eax = 0u;  // 0052F402 xor eax, eax
        goto loc_0052F40E;  // 0052F404 jmp 0x0052F40E
    }
    c.eax = R32(c.ecx + 0x8u);  // 0052F406 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0052F409 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052F40B sar eax, 0x02
loc_0052F40E:
    c.eax = c.eax - 1u;  // 0052F40E dec eax
    if (c.eax > c.edi) goto loc_0052F43C;  // 0052F411 jnbe 0x0052F43C
    c.edx = R32(c.ecx + 0x4u);  // 0052F413 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0052F418 jnz 0x0052F41E
        c.eax = 0u;  // 0052F41A xor eax, eax
        goto loc_0052F426;  // 0052F41C jmp 0x0052F426
    }
    c.eax = R32(c.ecx + 0x8u);  // 0052F41E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0052F421 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052F423 sar eax, 0x02
loc_0052F426:
    c.edx = R32(c.esi + 0x8u);  // 0052F426 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 0052F429 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0052F42D mov [esi+0x20], eax
    Push(c, c.edx);  // 0052F430 push edx
    c.eax = c.eax + 0x2u;  // 0052F431 add eax, 0x02
    Push(c, c.eax);  // 0052F434 push eax
    CallAt(c, 0x0052E7F0, 0x0052F43A);  // 0052F435 call 0x0052E7F0
    goto loc_0052F44A;  // 0052F43A jmp 0x0052F44A
loc_0052F43C:
    c.eax = R32(c.esi + 0x20u);  // 0052F43C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0052F44A;  // 0052F441 jnb 0x0052F44A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 0052F443 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 0052F447 mov [esi+0x20], ecx
loc_0052F44A:
    c.eax = R32(c.esi + 0x20u);  // 0052F44A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0052F44D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 0052F450 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 0052F453 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 0052F455 sub edx, eax
    c.edx = c.edx - 1u;  // 0052F457 dec edx
    c.ebx = c.edx * 4;  // 0052F458 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0052F45F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 0052F462 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 0052F468 mov [esp+0x10], edx
    if (ua == ub) goto loc_0052F546;  // 0052F46C jz 0x0052F546
loc_0052F472:
    c.eax = R32(c.edi + 0x8u);  // 0052F472 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 0052F475 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0052F478 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0052F47D and eax, ebp
    if (c.eax == c.edx) {  // 0052F481 jnz 0x0052F48A
        c.edi = R32(c.edi);  // 0052F483 mov edi, [edi]
        goto loc_0052F52C;  // 0052F485 jmp 0x0052F52C
    }
    c.ebp = R32(c.edi);  // 0052F48A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0052F502;  // 0052F48F jz 0x0052F502
    c.ecx = R32(c.esi + 0x14u);  // 0052F491 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 0052F494 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 0052F498 mov eax, edx
    if (ua != ub) goto loc_0052F4BA;  // 0052F49A jnz 0x0052F4BA
    c.esp = c.esp;  // 0052F49C lea esp, [esp]
loc_0052F4A0:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 0052F4A2 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 0052F4A5 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 0052F4A8 mov [ecx], ebp
    if (ua == 0) goto loc_0052F4BA;  // 0052F4AA jz 0x0052F4BA
    c.ecx = R32(c.esi + 0x14u);  // 0052F4AC mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0052F4AF dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 0052F4B0 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 0052F4B5 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_0052F4A0;  // 0052F4B8 jz 0x0052F4A0
loc_0052F4BA:
    c.ebx = R32(c.esi + 0x8u);  // 0052F4BA mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0052F4BD lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 0052F4C2 jz 0x0052F4CF
        Push(c, 0x0u);  // 0052F4C4 push 0x00
        CallAt(c, 0x0052E620, 0x0052F4CB);  // 0052F4C6 call 0x0052E620
        c.edx = R32(c.esp + 0x10u);  // 0052F4CB mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0052F4CF mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 0052F4D2 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 0052F4D4 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 0052F4D7 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 0052F4D9 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0052F4DC mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0052F4DE mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 0052F4E1 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 0052F4E4 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 0052F4E7 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0052F4EA mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0052F4ED mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 0052F4F0 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 0052F4F3 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 0052F4F6 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 0052F4F9 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0052F4FC lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 0052F500 mov [ecx], eax
loc_0052F502:
    c.eax = R32(c.esi + 0x24u);  // 0052F502 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_0052F525;  // 0052F507 jnb 0x0052F525
    c.esp = c.esp;  // 0052F509 lea esp, [esp]
loc_0052F510:
    c.ecx = R32(c.esi + 0x14u);  // 0052F510 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 0052F513 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 0052F519 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_0052F525;  // 0052F51C jnz 0x0052F525
    c.eax = c.eax - 1u;  // 0052F51E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 0052F521 mov [ecx], edi
    if (ua < ub) goto loc_0052F510;  // 0052F523 jb 0x0052F510
loc_0052F525:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0052F546;  // 0052F528 jz 0x0052F546
    c.edi = c.ebp;  // 0052F52A mov edi, ebp
loc_0052F52C:
    c.eax = R32(c.esi + 0x14u);  // 0052F52C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0052F52F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 0052F536 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0052F53C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_0052F472;  // 0052F540 jnz 0x0052F472
loc_0052F546:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 0052F546 inc [esi+0x24]
loc_0052F549:
    c.ebp = R32(c.esp + 0x1Cu);  // 0052F549 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0052F54D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 0052F550 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 0052F553 mov edi, [esi+0x24]
    c.eax = c.edx;  // 0052F556 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0052F558 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0052F55D and eax, ecx
    if (c.edi <= c.eax) {  // 0052F561 jnbe 0x0052F56C
        c.ecx = c.ecx >> 1u;  // 0052F563 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0052F565 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 0052F568 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0052F56A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0052F56C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0052F56F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 0052F576 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0052F57A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0052F57E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_0052F599;  // 0052F583 jz 0x0052F599
loc_0052F585:
    c.edi = R32(c.edi + 0x4u);  // 0052F585 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_0052F609;  // 0052F58B jbe 0x0052F609
    c.eax = R32(c.esi + 0x14u);  // 0052F58D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0052F590 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0052F593 add eax, ebx
    if (c.edi != c.ecx) goto loc_0052F585;  // 0052F597 jnz 0x0052F585
loc_0052F599:
    c.edx = R32(c.edi + 0x4u);  // 0052F599 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0052F59C push ebp
    Push(c, c.edx);  // 0052F59D push edx
    c.ecx = c.esi + 0x4u;  // 0052F59E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 0052F5A1 push edi
    CallAt(c, 0x0052DDE0, 0x0052F5A7);  // 0052F5A2 call 0x0052DDE0
    Push(c, 0x1u);  // 0052F5A7 push 0x01
    c.ecx = c.esi + 0x4u;  // 0052F5A9 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0052F5AC mov ebp, eax
    CallAt(c, 0x0052E620, 0x0052F5B3);  // 0052F5AE call 0x0052E620
    W32(c.edi + 0x4u, c.ebp);  // 0052F5B3 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 0052F5B6 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 0052F5B9 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0052F5BB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0052F5BE mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 0052F5C1 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 0052F5C4 add eax, ebx
    if (c.edi != c.edx) goto loc_0052F5F7;  // 0052F5C8 jnz 0x0052F5F7
    c.ebx = c.ebx;  // 0052F5CA lea ebx, [ebx]
loc_0052F5D0:
    c.eax = R32(c.esi + 0x14u);  // 0052F5D0 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 0052F5D3 add eax, ebx
    W32(c.eax, c.ecx);  // 0052F5D5 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 0052F5D7 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_0052F5F7;  // 0052F5DD jz 0x0052F5F7
    c.eax = c.eax - 1u;  // 0052F5DF dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 0052F5E0 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 0052F5E4 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0052F5EB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0052F5EE mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0052F5F1 add eax, ebx
    if (c.edi == c.edx) goto loc_0052F5D0;  // 0052F5F5 jz 0x0052F5D0
loc_0052F5F7:
    c.eax = R32(c.esp + 0x18u);  // 0052F5F7 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0052F5FB pop edi
    c.esi = Pop(c);  // 0052F5FC pop esi
    c.ebp = Pop(c);  // 0052F5FD pop ebp
    W32(c.eax, c.ecx);  // 0052F5FE mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 0052F600 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 0052F604 pop ebx
    c.ecx = Pop(c);  // 0052F605 pop ecx
    return Ret(c, 0x8);  // 0052F606 ret 0x08
loc_0052F609:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_0052F60F;  // 0052F609 jnb 0x0052F60F (reached only from 0052F58B jbe 0x0052F609 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 0052F60B mov edi, [edi]
    goto loc_0052F599;  // 0052F60D jmp 0x0052F599
loc_0052F60F:
    c.eax = R32(c.esp + 0x18u);  // 0052F60F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 0052F613 mov [eax], edi
    c.edi = Pop(c);  // 0052F615 pop edi
    c.esi = Pop(c);  // 0052F616 pop esi
    c.ebp = Pop(c);  // 0052F617 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 0052F618 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0052F61C pop ebx
    c.ecx = Pop(c);  // 0052F61D pop ecx
    return Ret(c, 0x8);  // 0052F61E ret 0x08
}

// HashMap_Insert_KASSPASS_52FE40 (0052FE40): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_KASSPASS_52FE40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0052FE40 push ecx
    Push(c, c.ebx);  // 0052FE41 push ebx
    Push(c, c.ebp);  // 0052FE42 push ebp
    Push(c, c.esi);  // 0052FE43 push esi
    c.esi = c.ecx;  // 0052FE44 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0052FE46 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0052FE49 push edi
    c.edi = R32(c.esi + 0x24u);  // 0052FE4A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0052FE4D shr eax, 0x02
    if (c.edi > c.eax) goto loc_0052FFA9;  // 0052FE52 jnbe 0x0052FFA9
    c.edx = R32(c.esi + 0x14u);  // 0052FE58 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0052FE5D lea ecx, [esi+0x10]
    if (ua == 0) {  // 0052FE60 jnz 0x0052FE66
        c.eax = 0u;  // 0052FE62 xor eax, eax
        goto loc_0052FE6E;  // 0052FE64 jmp 0x0052FE6E
    }
    c.eax = R32(c.ecx + 0x8u);  // 0052FE66 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0052FE69 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052FE6B sar eax, 0x02
loc_0052FE6E:
    c.eax = c.eax - 1u;  // 0052FE6E dec eax
    if (c.eax > c.edi) goto loc_0052FE9C;  // 0052FE71 jnbe 0x0052FE9C
    c.edx = R32(c.ecx + 0x4u);  // 0052FE73 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0052FE78 jnz 0x0052FE7E
        c.eax = 0u;  // 0052FE7A xor eax, eax
        goto loc_0052FE86;  // 0052FE7C jmp 0x0052FE86
    }
    c.eax = R32(c.ecx + 0x8u);  // 0052FE7E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0052FE81 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052FE83 sar eax, 0x02
loc_0052FE86:
    c.edx = R32(c.esi + 0x8u);  // 0052FE86 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 0052FE89 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0052FE8D mov [esi+0x20], eax
    Push(c, c.edx);  // 0052FE90 push edx
    c.eax = c.eax + 0x2u;  // 0052FE91 add eax, 0x02
    Push(c, c.eax);  // 0052FE94 push eax
    CallAt(c, 0x0052E780, 0x0052FE9A);  // 0052FE95 call 0x0052E780
    goto loc_0052FEAA;  // 0052FE9A jmp 0x0052FEAA
loc_0052FE9C:
    c.eax = R32(c.esi + 0x20u);  // 0052FE9C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0052FEAA;  // 0052FEA1 jnb 0x0052FEAA
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 0052FEA3 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 0052FEA7 mov [esi+0x20], ecx
loc_0052FEAA:
    c.eax = R32(c.esi + 0x20u);  // 0052FEAA mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0052FEAD mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 0052FEB0 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 0052FEB3 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 0052FEB5 sub edx, eax
    c.edx = c.edx - 1u;  // 0052FEB7 dec edx
    c.ebx = c.edx * 4;  // 0052FEB8 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0052FEBF mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 0052FEC2 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 0052FEC8 mov [esp+0x10], edx
    if (ua == ub) goto loc_0052FFA6;  // 0052FECC jz 0x0052FFA6
loc_0052FED2:
    c.eax = R32(c.edi + 0x8u);  // 0052FED2 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 0052FED5 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0052FED8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0052FEDD and eax, ebp
    if (c.eax == c.edx) {  // 0052FEE1 jnz 0x0052FEEA
        c.edi = R32(c.edi);  // 0052FEE3 mov edi, [edi]
        goto loc_0052FF8C;  // 0052FEE5 jmp 0x0052FF8C
    }
    c.ebp = R32(c.edi);  // 0052FEEA mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0052FF62;  // 0052FEEF jz 0x0052FF62
    c.ecx = R32(c.esi + 0x14u);  // 0052FEF1 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 0052FEF4 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 0052FEF8 mov eax, edx
    if (ua != ub) goto loc_0052FF1A;  // 0052FEFA jnz 0x0052FF1A
    c.esp = c.esp;  // 0052FEFC lea esp, [esp]
loc_0052FF00:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 0052FF02 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 0052FF05 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 0052FF08 mov [ecx], ebp
    if (ua == 0) goto loc_0052FF1A;  // 0052FF0A jz 0x0052FF1A
    c.ecx = R32(c.esi + 0x14u);  // 0052FF0C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0052FF0F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 0052FF10 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 0052FF15 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_0052FF00;  // 0052FF18 jz 0x0052FF00
loc_0052FF1A:
    c.ebx = R32(c.esi + 0x8u);  // 0052FF1A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0052FF1D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 0052FF22 jz 0x0052FF2F
        Push(c, 0x0u);  // 0052FF24 push 0x00
        CallAt(c, 0x0052E040, 0x0052FF2B);  // 0052FF26 call 0x0052E040
        c.edx = R32(c.esp + 0x10u);  // 0052FF2B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0052FF2F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 0052FF32 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 0052FF34 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 0052FF37 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 0052FF39 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0052FF3C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0052FF3E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 0052FF41 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 0052FF44 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 0052FF47 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0052FF4A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0052FF4D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 0052FF50 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 0052FF53 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 0052FF56 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 0052FF59 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0052FF5C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 0052FF60 mov [ecx], eax
loc_0052FF62:
    c.eax = R32(c.esi + 0x24u);  // 0052FF62 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_0052FF85;  // 0052FF67 jnb 0x0052FF85
    c.esp = c.esp;  // 0052FF69 lea esp, [esp]
loc_0052FF70:
    c.ecx = R32(c.esi + 0x14u);  // 0052FF70 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 0052FF73 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 0052FF79 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_0052FF85;  // 0052FF7C jnz 0x0052FF85
    c.eax = c.eax - 1u;  // 0052FF7E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 0052FF81 mov [ecx], edi
    if (ua < ub) goto loc_0052FF70;  // 0052FF83 jb 0x0052FF70
loc_0052FF85:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0052FFA6;  // 0052FF88 jz 0x0052FFA6
    c.edi = c.ebp;  // 0052FF8A mov edi, ebp
loc_0052FF8C:
    c.eax = R32(c.esi + 0x14u);  // 0052FF8C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0052FF8F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 0052FF96 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0052FF9C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_0052FED2;  // 0052FFA0 jnz 0x0052FED2
loc_0052FFA6:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 0052FFA6 inc [esi+0x24]
loc_0052FFA9:
    c.ebp = R32(c.esp + 0x1Cu);  // 0052FFA9 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0052FFAD mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 0052FFB0 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 0052FFB3 mov edi, [esi+0x24]
    c.eax = c.edx;  // 0052FFB6 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0052FFB8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0052FFBD and eax, ecx
    if (c.edi <= c.eax) {  // 0052FFC1 jnbe 0x0052FFCC
        c.ecx = c.ecx >> 1u;  // 0052FFC3 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0052FFC5 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 0052FFC8 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0052FFCA add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0052FFCC mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0052FFCF lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 0052FFD6 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0052FFDA mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0052FFDE lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_0052FFF9;  // 0052FFE3 jz 0x0052FFF9
loc_0052FFE5:
    c.edi = R32(c.edi + 0x4u);  // 0052FFE5 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_00530069;  // 0052FFEB jbe 0x00530069
    c.eax = R32(c.esi + 0x14u);  // 0052FFED mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0052FFF0 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0052FFF3 add eax, ebx
    if (c.edi != c.ecx) goto loc_0052FFE5;  // 0052FFF7 jnz 0x0052FFE5
loc_0052FFF9:
    c.edx = R32(c.edi + 0x4u);  // 0052FFF9 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0052FFFC push ebp
    Push(c, c.edx);  // 0052FFFD push edx
    c.ecx = c.esi + 0x4u;  // 0052FFFE lea ecx, [esi+0x04]
    Push(c, c.edi);  // 00530001 push edi
    CallAt(c, 0x0052FDB0, 0x00530007);  // 00530002 call 0x0052FDB0
    Push(c, 0x1u);  // 00530007 push 0x01
    c.ecx = c.esi + 0x4u;  // 00530009 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0053000C mov ebp, eax
    CallAt(c, 0x0052E040, 0x00530013);  // 0053000E call 0x0052E040
    W32(c.edi + 0x4u, c.ebp);  // 00530013 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 00530016 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 00530019 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0053001B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0053001E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 00530021 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 00530024 add eax, ebx
    if (c.edi != c.edx) goto loc_00530057;  // 00530028 jnz 0x00530057
    c.ebx = c.ebx;  // 0053002A lea ebx, [ebx]
loc_00530030:
    c.eax = R32(c.esi + 0x14u);  // 00530030 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 00530033 add eax, ebx
    W32(c.eax, c.ecx);  // 00530035 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 00530037 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_00530057;  // 0053003D jz 0x00530057
    c.eax = c.eax - 1u;  // 0053003F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 00530040 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 00530044 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0053004B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0053004E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00530051 add eax, ebx
    if (c.edi == c.edx) goto loc_00530030;  // 00530055 jz 0x00530030
loc_00530057:
    c.eax = R32(c.esp + 0x18u);  // 00530057 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0053005B pop edi
    c.esi = Pop(c);  // 0053005C pop esi
    c.ebp = Pop(c);  // 0053005D pop ebp
    W32(c.eax, c.ecx);  // 0053005E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00530060 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 00530064 pop ebx
    c.ecx = Pop(c);  // 00530065 pop ecx
    return Ret(c, 0x8);  // 00530066 ret 0x08
loc_00530069:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_0053006F;  // 00530069 jnb 0x0053006F (reached only from 0052FFEB jbe 0x00530069 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 0053006B mov edi, [edi]
    goto loc_0052FFF9;  // 0053006D jmp 0x0052FFF9
loc_0053006F:
    c.eax = R32(c.esp + 0x18u);  // 0053006F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 00530073 mov [eax], edi
    c.edi = Pop(c);  // 00530075 pop edi
    c.esi = Pop(c);  // 00530076 pop esi
    c.ebp = Pop(c);  // 00530077 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 00530078 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0053007C pop ebx
    c.ecx = Pop(c);  // 0053007D pop ecx
    return Ret(c, 0x8);  // 0053007E ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0052EF40) { decomp::HashMap_Insert_KASSPASS_52EF40(ctx); }
DECOMP_FUNC(0052F3E0) { decomp::HashMap_Insert_KASSPASS_52F3E0(ctx); }
DECOMP_FUNC(0052FE40) { decomp::HashMap_Insert_KASSPASS_52FE40(ctx); }
