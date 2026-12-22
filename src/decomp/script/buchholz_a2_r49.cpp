// script / BUCHHOLZ mission section, agent 2 round 49: buchholz level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// HashMap_Insert_BUCHHOLZ_78CBA0 (0078CBA0): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_BUCHHOLZ_78CBA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0078CBA0 push ecx
    Push(c, c.ebx);  // 0078CBA1 push ebx
    Push(c, c.ebp);  // 0078CBA2 push ebp
    Push(c, c.esi);  // 0078CBA3 push esi
    c.esi = c.ecx;  // 0078CBA4 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0078CBA6 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0078CBA9 push edi
    c.edi = R32(c.esi + 0x24u);  // 0078CBAA mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0078CBAD shr eax, 0x02
    if (c.edi > c.eax) goto loc_0078CD09;  // 0078CBB2 jnbe 0x0078CD09
    c.edx = R32(c.esi + 0x14u);  // 0078CBB8 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0078CBBD lea ecx, [esi+0x10]
    if (ua == 0) {  // 0078CBC0 jnz 0x0078CBC6
        c.eax = 0u;  // 0078CBC2 xor eax, eax
        goto loc_0078CBCE;  // 0078CBC4 jmp 0x0078CBCE
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078CBC6 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078CBC9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078CBCB sar eax, 0x02
loc_0078CBCE:
    c.eax = c.eax - 1u;  // 0078CBCE dec eax
    if (c.eax > c.edi) goto loc_0078CBFC;  // 0078CBD1 jnbe 0x0078CBFC
    c.edx = R32(c.ecx + 0x4u);  // 0078CBD3 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0078CBD8 jnz 0x0078CBDE
        c.eax = 0u;  // 0078CBDA xor eax, eax
        goto loc_0078CBE6;  // 0078CBDC jmp 0x0078CBE6
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078CBDE mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078CBE1 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078CBE3 sar eax, 0x02
loc_0078CBE6:
    c.edx = R32(c.esi + 0x8u);  // 0078CBE6 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 0078CBE9 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0078CBED mov [esi+0x20], eax
    Push(c, c.edx);  // 0078CBF0 push edx
    c.eax = c.eax + 0x2u;  // 0078CBF1 add eax, 0x02
    Push(c, c.eax);  // 0078CBF4 push eax
    CallAt(c, 0x0078C630, 0x0078CBFA);  // 0078CBF5 call 0x0078C630
    goto loc_0078CC0A;  // 0078CBFA jmp 0x0078CC0A
loc_0078CBFC:
    c.eax = R32(c.esi + 0x20u);  // 0078CBFC mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0078CC0A;  // 0078CC01 jnb 0x0078CC0A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 0078CC03 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 0078CC07 mov [esi+0x20], ecx
loc_0078CC0A:
    c.eax = R32(c.esi + 0x20u);  // 0078CC0A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0078CC0D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 0078CC10 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 0078CC13 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 0078CC15 sub edx, eax
    c.edx = c.edx - 1u;  // 0078CC17 dec edx
    c.ebx = c.edx * 4;  // 0078CC18 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0078CC1F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 0078CC22 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 0078CC28 mov [esp+0x10], edx
    if (ua == ub) goto loc_0078CD06;  // 0078CC2C jz 0x0078CD06
loc_0078CC32:
    c.eax = R32(c.edi + 0x8u);  // 0078CC32 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 0078CC35 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0078CC38 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0078CC3D and eax, ebp
    if (c.eax == c.edx) {  // 0078CC41 jnz 0x0078CC4A
        c.edi = R32(c.edi);  // 0078CC43 mov edi, [edi]
        goto loc_0078CCEC;  // 0078CC45 jmp 0x0078CCEC
    }
    c.ebp = R32(c.edi);  // 0078CC4A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0078CCC2;  // 0078CC4F jz 0x0078CCC2
    c.ecx = R32(c.esi + 0x14u);  // 0078CC51 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 0078CC54 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 0078CC58 mov eax, edx
    if (ua != ub) goto loc_0078CC7A;  // 0078CC5A jnz 0x0078CC7A
    c.esp = c.esp;  // 0078CC5C lea esp, [esp]
loc_0078CC60:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 0078CC62 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 0078CC65 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 0078CC68 mov [ecx], ebp
    if (ua == 0) goto loc_0078CC7A;  // 0078CC6A jz 0x0078CC7A
    c.ecx = R32(c.esi + 0x14u);  // 0078CC6C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0078CC6F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 0078CC70 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 0078CC75 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_0078CC60;  // 0078CC78 jz 0x0078CC60
loc_0078CC7A:
    c.ebx = R32(c.esi + 0x8u);  // 0078CC7A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0078CC7D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 0078CC82 jz 0x0078CC8F
        Push(c, 0x0u);  // 0078CC84 push 0x00
        CallAt(c, 0x0078BD30, 0x0078CC8B);  // 0078CC86 call 0x0078BD30
        c.edx = R32(c.esp + 0x10u);  // 0078CC8B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0078CC8F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 0078CC92 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 0078CC94 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 0078CC97 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 0078CC99 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0078CC9C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0078CC9E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 0078CCA1 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 0078CCA4 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 0078CCA7 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0078CCAA mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0078CCAD mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 0078CCB0 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 0078CCB3 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 0078CCB6 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 0078CCB9 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0078CCBC lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 0078CCC0 mov [ecx], eax
loc_0078CCC2:
    c.eax = R32(c.esi + 0x24u);  // 0078CCC2 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_0078CCE5;  // 0078CCC7 jnb 0x0078CCE5
    c.esp = c.esp;  // 0078CCC9 lea esp, [esp]
loc_0078CCD0:
    c.ecx = R32(c.esi + 0x14u);  // 0078CCD0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 0078CCD3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 0078CCD9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_0078CCE5;  // 0078CCDC jnz 0x0078CCE5
    c.eax = c.eax - 1u;  // 0078CCDE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 0078CCE1 mov [ecx], edi
    if (ua < ub) goto loc_0078CCD0;  // 0078CCE3 jb 0x0078CCD0
loc_0078CCE5:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0078CD06;  // 0078CCE8 jz 0x0078CD06
    c.edi = c.ebp;  // 0078CCEA mov edi, ebp
loc_0078CCEC:
    c.eax = R32(c.esi + 0x14u);  // 0078CCEC mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0078CCEF lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 0078CCF6 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0078CCFC lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_0078CC32;  // 0078CD00 jnz 0x0078CC32
loc_0078CD06:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 0078CD06 inc [esi+0x24]
loc_0078CD09:
    c.ebp = R32(c.esp + 0x1Cu);  // 0078CD09 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0078CD0D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 0078CD10 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 0078CD13 mov edi, [esi+0x24]
    c.eax = c.edx;  // 0078CD16 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0078CD18 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0078CD1D and eax, ecx
    if (c.edi <= c.eax) {  // 0078CD21 jnbe 0x0078CD2C
        c.ecx = c.ecx >> 1u;  // 0078CD23 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0078CD25 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 0078CD28 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0078CD2A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0078CD2C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0078CD2F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 0078CD36 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0078CD3A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0078CD3E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_0078CD59;  // 0078CD43 jz 0x0078CD59
loc_0078CD45:
    c.edi = R32(c.edi + 0x4u);  // 0078CD45 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_0078CDC9;  // 0078CD4B jbe 0x0078CDC9
    c.eax = R32(c.esi + 0x14u);  // 0078CD4D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0078CD50 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0078CD53 add eax, ebx
    if (c.edi != c.ecx) goto loc_0078CD45;  // 0078CD57 jnz 0x0078CD45
loc_0078CD59:
    c.edx = R32(c.edi + 0x4u);  // 0078CD59 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0078CD5C push ebp
    Push(c, c.edx);  // 0078CD5D push edx
    c.ecx = c.esi + 0x4u;  // 0078CD5E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 0078CD61 push edi
    CallAt(c, 0x0078AEC0, 0x0078CD67);  // 0078CD62 call 0x0078AEC0
    Push(c, 0x1u);  // 0078CD67 push 0x01
    c.ecx = c.esi + 0x4u;  // 0078CD69 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0078CD6C mov ebp, eax
    CallAt(c, 0x0078BD30, 0x0078CD73);  // 0078CD6E call 0x0078BD30
    W32(c.edi + 0x4u, c.ebp);  // 0078CD73 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 0078CD76 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 0078CD79 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0078CD7B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0078CD7E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 0078CD81 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 0078CD84 add eax, ebx
    if (c.edi != c.edx) goto loc_0078CDB7;  // 0078CD88 jnz 0x0078CDB7
    c.ebx = c.ebx;  // 0078CD8A lea ebx, [ebx]
loc_0078CD90:
    c.eax = R32(c.esi + 0x14u);  // 0078CD90 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 0078CD93 add eax, ebx
    W32(c.eax, c.ecx);  // 0078CD95 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 0078CD97 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_0078CDB7;  // 0078CD9D jz 0x0078CDB7
    c.eax = c.eax - 1u;  // 0078CD9F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 0078CDA0 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 0078CDA4 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0078CDAB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0078CDAE mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0078CDB1 add eax, ebx
    if (c.edi == c.edx) goto loc_0078CD90;  // 0078CDB5 jz 0x0078CD90
loc_0078CDB7:
    c.eax = R32(c.esp + 0x18u);  // 0078CDB7 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0078CDBB pop edi
    c.esi = Pop(c);  // 0078CDBC pop esi
    c.ebp = Pop(c);  // 0078CDBD pop ebp
    W32(c.eax, c.ecx);  // 0078CDBE mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 0078CDC0 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 0078CDC4 pop ebx
    c.ecx = Pop(c);  // 0078CDC5 pop ecx
    return Ret(c, 0x8);  // 0078CDC6 ret 0x08
loc_0078CDC9:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_0078CDCF;  // 0078CDC9 jnb 0x0078CDCF (reached only from 0078CD4B jbe 0x0078CDC9 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 0078CDCB mov edi, [edi]
    goto loc_0078CD59;  // 0078CDCD jmp 0x0078CD59
loc_0078CDCF:
    c.eax = R32(c.esp + 0x18u);  // 0078CDCF mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 0078CDD3 mov [eax], edi
    c.edi = Pop(c);  // 0078CDD5 pop edi
    c.esi = Pop(c);  // 0078CDD6 pop esi
    c.ebp = Pop(c);  // 0078CDD7 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 0078CDD8 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0078CDDC pop ebx
    c.ecx = Pop(c);  // 0078CDDD pop ecx
    return Ret(c, 0x8);  // 0078CDDE ret 0x08
}

// HashMap_Insert_BUCHHOLZ_78CDF0 (0078CDF0): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_BUCHHOLZ_78CDF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0078CDF0 push ecx
    Push(c, c.ebx);  // 0078CDF1 push ebx
    Push(c, c.ebp);  // 0078CDF2 push ebp
    Push(c, c.esi);  // 0078CDF3 push esi
    c.esi = c.ecx;  // 0078CDF4 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0078CDF6 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0078CDF9 push edi
    c.edi = R32(c.esi + 0x24u);  // 0078CDFA mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0078CDFD shr eax, 0x02
    if (c.edi > c.eax) goto loc_0078CF59;  // 0078CE02 jnbe 0x0078CF59
    c.edx = R32(c.esi + 0x14u);  // 0078CE08 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0078CE0D lea ecx, [esi+0x10]
    if (ua == 0) {  // 0078CE10 jnz 0x0078CE16
        c.eax = 0u;  // 0078CE12 xor eax, eax
        goto loc_0078CE1E;  // 0078CE14 jmp 0x0078CE1E
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078CE16 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078CE19 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078CE1B sar eax, 0x02
loc_0078CE1E:
    c.eax = c.eax - 1u;  // 0078CE1E dec eax
    if (c.eax > c.edi) goto loc_0078CE4C;  // 0078CE21 jnbe 0x0078CE4C
    c.edx = R32(c.ecx + 0x4u);  // 0078CE23 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0078CE28 jnz 0x0078CE2E
        c.eax = 0u;  // 0078CE2A xor eax, eax
        goto loc_0078CE36;  // 0078CE2C jmp 0x0078CE36
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078CE2E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078CE31 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078CE33 sar eax, 0x02
loc_0078CE36:
    c.edx = R32(c.esi + 0x8u);  // 0078CE36 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 0078CE39 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0078CE3D mov [esi+0x20], eax
    Push(c, c.edx);  // 0078CE40 push edx
    c.eax = c.eax + 0x2u;  // 0078CE41 add eax, 0x02
    Push(c, c.eax);  // 0078CE44 push eax
    CallAt(c, 0x0078C630, 0x0078CE4A);  // 0078CE45 call 0x0078C630
    goto loc_0078CE5A;  // 0078CE4A jmp 0x0078CE5A
loc_0078CE4C:
    c.eax = R32(c.esi + 0x20u);  // 0078CE4C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0078CE5A;  // 0078CE51 jnb 0x0078CE5A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 0078CE53 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 0078CE57 mov [esi+0x20], ecx
loc_0078CE5A:
    c.eax = R32(c.esi + 0x20u);  // 0078CE5A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0078CE5D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 0078CE60 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 0078CE63 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 0078CE65 sub edx, eax
    c.edx = c.edx - 1u;  // 0078CE67 dec edx
    c.ebx = c.edx * 4;  // 0078CE68 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0078CE6F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 0078CE72 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 0078CE78 mov [esp+0x10], edx
    if (ua == ub) goto loc_0078CF56;  // 0078CE7C jz 0x0078CF56
loc_0078CE82:
    c.eax = R32(c.edi + 0x8u);  // 0078CE82 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 0078CE85 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0078CE88 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0078CE8D and eax, ebp
    if (c.eax == c.edx) {  // 0078CE91 jnz 0x0078CE9A
        c.edi = R32(c.edi);  // 0078CE93 mov edi, [edi]
        goto loc_0078CF3C;  // 0078CE95 jmp 0x0078CF3C
    }
    c.ebp = R32(c.edi);  // 0078CE9A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0078CF12;  // 0078CE9F jz 0x0078CF12
    c.ecx = R32(c.esi + 0x14u);  // 0078CEA1 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 0078CEA4 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 0078CEA8 mov eax, edx
    if (ua != ub) goto loc_0078CECA;  // 0078CEAA jnz 0x0078CECA
    c.esp = c.esp;  // 0078CEAC lea esp, [esp]
loc_0078CEB0:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 0078CEB2 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 0078CEB5 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 0078CEB8 mov [ecx], ebp
    if (ua == 0) goto loc_0078CECA;  // 0078CEBA jz 0x0078CECA
    c.ecx = R32(c.esi + 0x14u);  // 0078CEBC mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0078CEBF dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 0078CEC0 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 0078CEC5 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_0078CEB0;  // 0078CEC8 jz 0x0078CEB0
loc_0078CECA:
    c.ebx = R32(c.esi + 0x8u);  // 0078CECA mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0078CECD lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 0078CED2 jz 0x0078CEDF
        Push(c, 0x0u);  // 0078CED4 push 0x00
        CallAt(c, 0x0078BE70, 0x0078CEDB);  // 0078CED6 call 0x0078BE70
        c.edx = R32(c.esp + 0x10u);  // 0078CEDB mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0078CEDF mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 0078CEE2 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 0078CEE4 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 0078CEE7 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 0078CEE9 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0078CEEC mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0078CEEE mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 0078CEF1 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 0078CEF4 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 0078CEF7 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0078CEFA mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0078CEFD mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 0078CF00 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 0078CF03 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 0078CF06 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 0078CF09 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0078CF0C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 0078CF10 mov [ecx], eax
loc_0078CF12:
    c.eax = R32(c.esi + 0x24u);  // 0078CF12 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_0078CF35;  // 0078CF17 jnb 0x0078CF35
    c.esp = c.esp;  // 0078CF19 lea esp, [esp]
loc_0078CF20:
    c.ecx = R32(c.esi + 0x14u);  // 0078CF20 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 0078CF23 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 0078CF29 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_0078CF35;  // 0078CF2C jnz 0x0078CF35
    c.eax = c.eax - 1u;  // 0078CF2E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 0078CF31 mov [ecx], edi
    if (ua < ub) goto loc_0078CF20;  // 0078CF33 jb 0x0078CF20
loc_0078CF35:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0078CF56;  // 0078CF38 jz 0x0078CF56
    c.edi = c.ebp;  // 0078CF3A mov edi, ebp
loc_0078CF3C:
    c.eax = R32(c.esi + 0x14u);  // 0078CF3C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0078CF3F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 0078CF46 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0078CF4C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_0078CE82;  // 0078CF50 jnz 0x0078CE82
loc_0078CF56:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 0078CF56 inc [esi+0x24]
loc_0078CF59:
    c.ebp = R32(c.esp + 0x1Cu);  // 0078CF59 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0078CF5D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 0078CF60 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 0078CF63 mov edi, [esi+0x24]
    c.eax = c.edx;  // 0078CF66 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0078CF68 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0078CF6D and eax, ecx
    if (c.edi <= c.eax) {  // 0078CF71 jnbe 0x0078CF7C
        c.ecx = c.ecx >> 1u;  // 0078CF73 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0078CF75 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 0078CF78 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0078CF7A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0078CF7C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0078CF7F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 0078CF86 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0078CF8A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0078CF8E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_0078CFA9;  // 0078CF93 jz 0x0078CFA9
loc_0078CF95:
    c.edi = R32(c.edi + 0x4u);  // 0078CF95 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_0078D019;  // 0078CF9B jbe 0x0078D019
    c.eax = R32(c.esi + 0x14u);  // 0078CF9D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0078CFA0 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0078CFA3 add eax, ebx
    if (c.edi != c.ecx) goto loc_0078CF95;  // 0078CFA7 jnz 0x0078CF95
loc_0078CFA9:
    c.edx = R32(c.edi + 0x4u);  // 0078CFA9 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0078CFAC push ebp
    Push(c, c.edx);  // 0078CFAD push edx
    c.ecx = c.esi + 0x4u;  // 0078CFAE lea ecx, [esi+0x04]
    Push(c, c.edi);  // 0078CFB1 push edi
    CallAt(c, 0x0078B840, 0x0078CFB7);  // 0078CFB2 call 0x0078B840
    Push(c, 0x1u);  // 0078CFB7 push 0x01
    c.ecx = c.esi + 0x4u;  // 0078CFB9 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0078CFBC mov ebp, eax
    CallAt(c, 0x0078BE70, 0x0078CFC3);  // 0078CFBE call 0x0078BE70
    W32(c.edi + 0x4u, c.ebp);  // 0078CFC3 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 0078CFC6 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 0078CFC9 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0078CFCB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0078CFCE mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 0078CFD1 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 0078CFD4 add eax, ebx
    if (c.edi != c.edx) goto loc_0078D007;  // 0078CFD8 jnz 0x0078D007
    c.ebx = c.ebx;  // 0078CFDA lea ebx, [ebx]
loc_0078CFE0:
    c.eax = R32(c.esi + 0x14u);  // 0078CFE0 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 0078CFE3 add eax, ebx
    W32(c.eax, c.ecx);  // 0078CFE5 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 0078CFE7 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_0078D007;  // 0078CFED jz 0x0078D007
    c.eax = c.eax - 1u;  // 0078CFEF dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 0078CFF0 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 0078CFF4 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0078CFFB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0078CFFE mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0078D001 add eax, ebx
    if (c.edi == c.edx) goto loc_0078CFE0;  // 0078D005 jz 0x0078CFE0
loc_0078D007:
    c.eax = R32(c.esp + 0x18u);  // 0078D007 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0078D00B pop edi
    c.esi = Pop(c);  // 0078D00C pop esi
    c.ebp = Pop(c);  // 0078D00D pop ebp
    W32(c.eax, c.ecx);  // 0078D00E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 0078D010 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 0078D014 pop ebx
    c.ecx = Pop(c);  // 0078D015 pop ecx
    return Ret(c, 0x8);  // 0078D016 ret 0x08
loc_0078D019:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_0078D01F;  // 0078D019 jnb 0x0078D01F (reached only from 0078CF9B jbe 0x0078D019 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 0078D01B mov edi, [edi]
    goto loc_0078CFA9;  // 0078D01D jmp 0x0078CFA9
loc_0078D01F:
    c.eax = R32(c.esp + 0x18u);  // 0078D01F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 0078D023 mov [eax], edi
    c.edi = Pop(c);  // 0078D025 pop edi
    c.esi = Pop(c);  // 0078D026 pop esi
    c.ebp = Pop(c);  // 0078D027 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 0078D028 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0078D02C pop ebx
    c.ecx = Pop(c);  // 0078D02D pop ecx
    return Ret(c, 0x8);  // 0078D02E ret 0x08
}

// HashMap_Insert_BUCHHOLZ_78DB90 (0078DB90): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_BUCHHOLZ_78DB90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0078DB90 push ecx
    Push(c, c.ebx);  // 0078DB91 push ebx
    Push(c, c.ebp);  // 0078DB92 push ebp
    Push(c, c.esi);  // 0078DB93 push esi
    c.esi = c.ecx;  // 0078DB94 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0078DB96 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0078DB99 push edi
    c.edi = R32(c.esi + 0x24u);  // 0078DB9A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0078DB9D shr eax, 0x02
    if (c.edi > c.eax) goto loc_0078DCF9;  // 0078DBA2 jnbe 0x0078DCF9
    c.edx = R32(c.esi + 0x14u);  // 0078DBA8 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0078DBAD lea ecx, [esi+0x10]
    if (ua == 0) {  // 0078DBB0 jnz 0x0078DBB6
        c.eax = 0u;  // 0078DBB2 xor eax, eax
        goto loc_0078DBBE;  // 0078DBB4 jmp 0x0078DBBE
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078DBB6 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078DBB9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078DBBB sar eax, 0x02
loc_0078DBBE:
    c.eax = c.eax - 1u;  // 0078DBBE dec eax
    if (c.eax > c.edi) goto loc_0078DBEC;  // 0078DBC1 jnbe 0x0078DBEC
    c.edx = R32(c.ecx + 0x4u);  // 0078DBC3 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0078DBC8 jnz 0x0078DBCE
        c.eax = 0u;  // 0078DBCA xor eax, eax
        goto loc_0078DBD6;  // 0078DBCC jmp 0x0078DBD6
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078DBCE mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078DBD1 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078DBD3 sar eax, 0x02
loc_0078DBD6:
    c.edx = R32(c.esi + 0x8u);  // 0078DBD6 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 0078DBD9 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0078DBDD mov [esi+0x20], eax
    Push(c, c.edx);  // 0078DBE0 push edx
    c.eax = c.eax + 0x2u;  // 0078DBE1 add eax, 0x02
    Push(c, c.eax);  // 0078DBE4 push eax
    CallAt(c, 0x0078C0E0, 0x0078DBEA);  // 0078DBE5 call 0x0078C0E0
    goto loc_0078DBFA;  // 0078DBEA jmp 0x0078DBFA
loc_0078DBEC:
    c.eax = R32(c.esi + 0x20u);  // 0078DBEC mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0078DBFA;  // 0078DBF1 jnb 0x0078DBFA
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 0078DBF3 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 0078DBF7 mov [esi+0x20], ecx
loc_0078DBFA:
    c.eax = R32(c.esi + 0x20u);  // 0078DBFA mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0078DBFD mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 0078DC00 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 0078DC03 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 0078DC05 sub edx, eax
    c.edx = c.edx - 1u;  // 0078DC07 dec edx
    c.ebx = c.edx * 4;  // 0078DC08 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0078DC0F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 0078DC12 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 0078DC18 mov [esp+0x10], edx
    if (ua == ub) goto loc_0078DCF6;  // 0078DC1C jz 0x0078DCF6
loc_0078DC22:
    c.eax = R32(c.edi + 0x8u);  // 0078DC22 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 0078DC25 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0078DC28 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0078DC2D and eax, ebp
    if (c.eax == c.edx) {  // 0078DC31 jnz 0x0078DC3A
        c.edi = R32(c.edi);  // 0078DC33 mov edi, [edi]
        goto loc_0078DCDC;  // 0078DC35 jmp 0x0078DCDC
    }
    c.ebp = R32(c.edi);  // 0078DC3A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0078DCB2;  // 0078DC3F jz 0x0078DCB2
    c.ecx = R32(c.esi + 0x14u);  // 0078DC41 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 0078DC44 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 0078DC48 mov eax, edx
    if (ua != ub) goto loc_0078DC6A;  // 0078DC4A jnz 0x0078DC6A
    c.esp = c.esp;  // 0078DC4C lea esp, [esp]
loc_0078DC50:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 0078DC52 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 0078DC55 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 0078DC58 mov [ecx], ebp
    if (ua == 0) goto loc_0078DC6A;  // 0078DC5A jz 0x0078DC6A
    c.ecx = R32(c.esi + 0x14u);  // 0078DC5C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0078DC5F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 0078DC60 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 0078DC65 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_0078DC50;  // 0078DC68 jz 0x0078DC50
loc_0078DC6A:
    c.ebx = R32(c.esi + 0x8u);  // 0078DC6A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0078DC6D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 0078DC72 jz 0x0078DC7F
        Push(c, 0x0u);  // 0078DC74 push 0x00
        CallAt(c, 0x0078BA40, 0x0078DC7B);  // 0078DC76 call 0x0078BA40
        c.edx = R32(c.esp + 0x10u);  // 0078DC7B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0078DC7F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 0078DC82 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 0078DC84 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 0078DC87 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 0078DC89 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0078DC8C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0078DC8E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 0078DC91 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 0078DC94 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 0078DC97 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0078DC9A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0078DC9D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 0078DCA0 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 0078DCA3 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 0078DCA6 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 0078DCA9 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0078DCAC lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 0078DCB0 mov [ecx], eax
loc_0078DCB2:
    c.eax = R32(c.esi + 0x24u);  // 0078DCB2 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_0078DCD5;  // 0078DCB7 jnb 0x0078DCD5
    c.esp = c.esp;  // 0078DCB9 lea esp, [esp]
loc_0078DCC0:
    c.ecx = R32(c.esi + 0x14u);  // 0078DCC0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 0078DCC3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 0078DCC9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_0078DCD5;  // 0078DCCC jnz 0x0078DCD5
    c.eax = c.eax - 1u;  // 0078DCCE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 0078DCD1 mov [ecx], edi
    if (ua < ub) goto loc_0078DCC0;  // 0078DCD3 jb 0x0078DCC0
loc_0078DCD5:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0078DCF6;  // 0078DCD8 jz 0x0078DCF6
    c.edi = c.ebp;  // 0078DCDA mov edi, ebp
loc_0078DCDC:
    c.eax = R32(c.esi + 0x14u);  // 0078DCDC mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0078DCDF lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 0078DCE6 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0078DCEC lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_0078DC22;  // 0078DCF0 jnz 0x0078DC22
loc_0078DCF6:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 0078DCF6 inc [esi+0x24]
loc_0078DCF9:
    c.ebp = R32(c.esp + 0x1Cu);  // 0078DCF9 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0078DCFD mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 0078DD00 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 0078DD03 mov edi, [esi+0x24]
    c.eax = c.edx;  // 0078DD06 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0078DD08 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0078DD0D and eax, ecx
    if (c.edi <= c.eax) {  // 0078DD11 jnbe 0x0078DD1C
        c.ecx = c.ecx >> 1u;  // 0078DD13 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0078DD15 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 0078DD18 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0078DD1A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0078DD1C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0078DD1F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 0078DD26 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0078DD2A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0078DD2E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_0078DD49;  // 0078DD33 jz 0x0078DD49
loc_0078DD35:
    c.edi = R32(c.edi + 0x4u);  // 0078DD35 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_0078DDB9;  // 0078DD3B jbe 0x0078DDB9
    c.eax = R32(c.esi + 0x14u);  // 0078DD3D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0078DD40 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0078DD43 add eax, ebx
    if (c.edi != c.ecx) goto loc_0078DD35;  // 0078DD47 jnz 0x0078DD35
loc_0078DD49:
    c.edx = R32(c.edi + 0x4u);  // 0078DD49 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0078DD4C push ebp
    Push(c, c.edx);  // 0078DD4D push edx
    c.ecx = c.esi + 0x4u;  // 0078DD4E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 0078DD51 push edi
    CallAt(c, 0x0078D680, 0x0078DD57);  // 0078DD52 call 0x0078D680
    Push(c, 0x1u);  // 0078DD57 push 0x01
    c.ecx = c.esi + 0x4u;  // 0078DD59 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0078DD5C mov ebp, eax
    CallAt(c, 0x0078BA40, 0x0078DD63);  // 0078DD5E call 0x0078BA40
    W32(c.edi + 0x4u, c.ebp);  // 0078DD63 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 0078DD66 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 0078DD69 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0078DD6B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0078DD6E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 0078DD71 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 0078DD74 add eax, ebx
    if (c.edi != c.edx) goto loc_0078DDA7;  // 0078DD78 jnz 0x0078DDA7
    c.ebx = c.ebx;  // 0078DD7A lea ebx, [ebx]
loc_0078DD80:
    c.eax = R32(c.esi + 0x14u);  // 0078DD80 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 0078DD83 add eax, ebx
    W32(c.eax, c.ecx);  // 0078DD85 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 0078DD87 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_0078DDA7;  // 0078DD8D jz 0x0078DDA7
    c.eax = c.eax - 1u;  // 0078DD8F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 0078DD90 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 0078DD94 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0078DD9B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0078DD9E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0078DDA1 add eax, ebx
    if (c.edi == c.edx) goto loc_0078DD80;  // 0078DDA5 jz 0x0078DD80
loc_0078DDA7:
    c.eax = R32(c.esp + 0x18u);  // 0078DDA7 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0078DDAB pop edi
    c.esi = Pop(c);  // 0078DDAC pop esi
    c.ebp = Pop(c);  // 0078DDAD pop ebp
    W32(c.eax, c.ecx);  // 0078DDAE mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 0078DDB0 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 0078DDB4 pop ebx
    c.ecx = Pop(c);  // 0078DDB5 pop ecx
    return Ret(c, 0x8);  // 0078DDB6 ret 0x08
loc_0078DDB9:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_0078DDBF;  // 0078DDB9 jnb 0x0078DDBF (reached only from 0078DD3B jbe 0x0078DDB9 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 0078DDBB mov edi, [edi]
    goto loc_0078DD49;  // 0078DDBD jmp 0x0078DD49
loc_0078DDBF:
    c.eax = R32(c.esp + 0x18u);  // 0078DDBF mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 0078DDC3 mov [eax], edi
    c.edi = Pop(c);  // 0078DDC5 pop edi
    c.esi = Pop(c);  // 0078DDC6 pop esi
    c.ebp = Pop(c);  // 0078DDC7 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 0078DDC8 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0078DDCC pop ebx
    c.ecx = Pop(c);  // 0078DDCD pop ecx
    return Ret(c, 0x8);  // 0078DDCE ret 0x08
}

// HashMap_Insert_BUCHHOLZ_78E4F0 (0078E4F0): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_BUCHHOLZ_78E4F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0078E4F0 push ecx
    Push(c, c.ebx);  // 0078E4F1 push ebx
    Push(c, c.ebp);  // 0078E4F2 push ebp
    Push(c, c.esi);  // 0078E4F3 push esi
    c.esi = c.ecx;  // 0078E4F4 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0078E4F6 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0078E4F9 push edi
    c.edi = R32(c.esi + 0x24u);  // 0078E4FA mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0078E4FD shr eax, 0x02
    if (c.edi > c.eax) goto loc_0078E659;  // 0078E502 jnbe 0x0078E659
    c.edx = R32(c.esi + 0x14u);  // 0078E508 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0078E50D lea ecx, [esi+0x10]
    if (ua == 0) {  // 0078E510 jnz 0x0078E516
        c.eax = 0u;  // 0078E512 xor eax, eax
        goto loc_0078E51E;  // 0078E514 jmp 0x0078E51E
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078E516 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078E519 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078E51B sar eax, 0x02
loc_0078E51E:
    c.eax = c.eax - 1u;  // 0078E51E dec eax
    if (c.eax > c.edi) goto loc_0078E54C;  // 0078E521 jnbe 0x0078E54C
    c.edx = R32(c.ecx + 0x4u);  // 0078E523 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0078E528 jnz 0x0078E52E
        c.eax = 0u;  // 0078E52A xor eax, eax
        goto loc_0078E536;  // 0078E52C jmp 0x0078E536
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078E52E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078E531 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078E533 sar eax, 0x02
loc_0078E536:
    c.edx = R32(c.esi + 0x8u);  // 0078E536 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 0078E539 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0078E53D mov [esi+0x20], eax
    Push(c, c.edx);  // 0078E540 push edx
    c.eax = c.eax + 0x2u;  // 0078E541 add eax, 0x02
    Push(c, c.eax);  // 0078E544 push eax
    CallAt(c, 0x0078C630, 0x0078E54A);  // 0078E545 call 0x0078C630
    goto loc_0078E55A;  // 0078E54A jmp 0x0078E55A
loc_0078E54C:
    c.eax = R32(c.esi + 0x20u);  // 0078E54C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0078E55A;  // 0078E551 jnb 0x0078E55A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 0078E553 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 0078E557 mov [esi+0x20], ecx
loc_0078E55A:
    c.eax = R32(c.esi + 0x20u);  // 0078E55A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0078E55D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 0078E560 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 0078E563 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 0078E565 sub edx, eax
    c.edx = c.edx - 1u;  // 0078E567 dec edx
    c.ebx = c.edx * 4;  // 0078E568 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0078E56F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 0078E572 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 0078E578 mov [esp+0x10], edx
    if (ua == ub) goto loc_0078E656;  // 0078E57C jz 0x0078E656
loc_0078E582:
    c.eax = R32(c.edi + 0x8u);  // 0078E582 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 0078E585 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0078E588 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0078E58D and eax, ebp
    if (c.eax == c.edx) {  // 0078E591 jnz 0x0078E59A
        c.edi = R32(c.edi);  // 0078E593 mov edi, [edi]
        goto loc_0078E63C;  // 0078E595 jmp 0x0078E63C
    }
    c.ebp = R32(c.edi);  // 0078E59A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0078E612;  // 0078E59F jz 0x0078E612
    c.ecx = R32(c.esi + 0x14u);  // 0078E5A1 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 0078E5A4 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 0078E5A8 mov eax, edx
    if (ua != ub) goto loc_0078E5CA;  // 0078E5AA jnz 0x0078E5CA
    c.esp = c.esp;  // 0078E5AC lea esp, [esp]
loc_0078E5B0:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 0078E5B2 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 0078E5B5 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 0078E5B8 mov [ecx], ebp
    if (ua == 0) goto loc_0078E5CA;  // 0078E5BA jz 0x0078E5CA
    c.ecx = R32(c.esi + 0x14u);  // 0078E5BC mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0078E5BF dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 0078E5C0 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 0078E5C5 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_0078E5B0;  // 0078E5C8 jz 0x0078E5B0
loc_0078E5CA:
    c.ebx = R32(c.esi + 0x8u);  // 0078E5CA mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0078E5CD lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 0078E5D2 jz 0x0078E5DF
        Push(c, 0x0u);  // 0078E5D4 push 0x00
        CallAt(c, 0x0078BDD0, 0x0078E5DB);  // 0078E5D6 call 0x0078BDD0
        c.edx = R32(c.esp + 0x10u);  // 0078E5DB mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0078E5DF mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 0078E5E2 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 0078E5E4 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 0078E5E7 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 0078E5E9 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0078E5EC mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0078E5EE mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 0078E5F1 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 0078E5F4 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 0078E5F7 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0078E5FA mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0078E5FD mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 0078E600 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 0078E603 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 0078E606 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 0078E609 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0078E60C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 0078E610 mov [ecx], eax
loc_0078E612:
    c.eax = R32(c.esi + 0x24u);  // 0078E612 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_0078E635;  // 0078E617 jnb 0x0078E635
    c.esp = c.esp;  // 0078E619 lea esp, [esp]
loc_0078E620:
    c.ecx = R32(c.esi + 0x14u);  // 0078E620 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 0078E623 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 0078E629 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_0078E635;  // 0078E62C jnz 0x0078E635
    c.eax = c.eax - 1u;  // 0078E62E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 0078E631 mov [ecx], edi
    if (ua < ub) goto loc_0078E620;  // 0078E633 jb 0x0078E620
loc_0078E635:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0078E656;  // 0078E638 jz 0x0078E656
    c.edi = c.ebp;  // 0078E63A mov edi, ebp
loc_0078E63C:
    c.eax = R32(c.esi + 0x14u);  // 0078E63C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0078E63F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 0078E646 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0078E64C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_0078E582;  // 0078E650 jnz 0x0078E582
loc_0078E656:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 0078E656 inc [esi+0x24]
loc_0078E659:
    c.ebp = R32(c.esp + 0x1Cu);  // 0078E659 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0078E65D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 0078E660 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 0078E663 mov edi, [esi+0x24]
    c.eax = c.edx;  // 0078E666 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0078E668 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0078E66D and eax, ecx
    if (c.edi <= c.eax) {  // 0078E671 jnbe 0x0078E67C
        c.ecx = c.ecx >> 1u;  // 0078E673 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0078E675 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 0078E678 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0078E67A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0078E67C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0078E67F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 0078E686 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0078E68A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0078E68E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_0078E6A9;  // 0078E693 jz 0x0078E6A9
loc_0078E695:
    c.edi = R32(c.edi + 0x4u);  // 0078E695 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_0078E719;  // 0078E69B jbe 0x0078E719
    c.eax = R32(c.esi + 0x14u);  // 0078E69D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0078E6A0 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0078E6A3 add eax, ebx
    if (c.edi != c.ecx) goto loc_0078E695;  // 0078E6A7 jnz 0x0078E695
loc_0078E6A9:
    c.edx = R32(c.edi + 0x4u);  // 0078E6A9 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0078E6AC push ebp
    Push(c, c.edx);  // 0078E6AD push edx
    c.ecx = c.esi + 0x4u;  // 0078E6AE lea ecx, [esi+0x04]
    Push(c, c.edi);  // 0078E6B1 push edi
    CallAt(c, 0x0078DB00, 0x0078E6B7);  // 0078E6B2 call 0x0078DB00
    Push(c, 0x1u);  // 0078E6B7 push 0x01
    c.ecx = c.esi + 0x4u;  // 0078E6B9 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0078E6BC mov ebp, eax
    CallAt(c, 0x0078BDD0, 0x0078E6C3);  // 0078E6BE call 0x0078BDD0
    W32(c.edi + 0x4u, c.ebp);  // 0078E6C3 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 0078E6C6 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 0078E6C9 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0078E6CB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0078E6CE mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 0078E6D1 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 0078E6D4 add eax, ebx
    if (c.edi != c.edx) goto loc_0078E707;  // 0078E6D8 jnz 0x0078E707
    c.ebx = c.ebx;  // 0078E6DA lea ebx, [ebx]
loc_0078E6E0:
    c.eax = R32(c.esi + 0x14u);  // 0078E6E0 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 0078E6E3 add eax, ebx
    W32(c.eax, c.ecx);  // 0078E6E5 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 0078E6E7 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_0078E707;  // 0078E6ED jz 0x0078E707
    c.eax = c.eax - 1u;  // 0078E6EF dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 0078E6F0 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 0078E6F4 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0078E6FB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0078E6FE mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0078E701 add eax, ebx
    if (c.edi == c.edx) goto loc_0078E6E0;  // 0078E705 jz 0x0078E6E0
loc_0078E707:
    c.eax = R32(c.esp + 0x18u);  // 0078E707 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0078E70B pop edi
    c.esi = Pop(c);  // 0078E70C pop esi
    c.ebp = Pop(c);  // 0078E70D pop ebp
    W32(c.eax, c.ecx);  // 0078E70E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 0078E710 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 0078E714 pop ebx
    c.ecx = Pop(c);  // 0078E715 pop ecx
    return Ret(c, 0x8);  // 0078E716 ret 0x08
loc_0078E719:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_0078E71F;  // 0078E719 jnb 0x0078E71F (reached only from 0078E69B jbe 0x0078E719 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 0078E71B mov edi, [edi]
    goto loc_0078E6A9;  // 0078E71D jmp 0x0078E6A9
loc_0078E71F:
    c.eax = R32(c.esp + 0x18u);  // 0078E71F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 0078E723 mov [eax], edi
    c.edi = Pop(c);  // 0078E725 pop edi
    c.esi = Pop(c);  // 0078E726 pop esi
    c.ebp = Pop(c);  // 0078E727 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 0078E728 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0078E72C pop ebx
    c.ecx = Pop(c);  // 0078E72D pop ecx
    return Ret(c, 0x8);  // 0078E72E ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0078CBA0) { decomp::HashMap_Insert_BUCHHOLZ_78CBA0(ctx); }
DECOMP_FUNC(0078CDF0) { decomp::HashMap_Insert_BUCHHOLZ_78CDF0(ctx); }
DECOMP_FUNC(0078DB90) { decomp::HashMap_Insert_BUCHHOLZ_78DB90(ctx); }
DECOMP_FUNC(0078E4F0) { decomp::HashMap_Insert_BUCHHOLZ_78E4F0(ctx); }
