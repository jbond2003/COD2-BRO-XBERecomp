// script / PROLOGUE mission section, agent 2 round 49: prologue level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// HashMap_Insert_PROLOGUE_460AF0 (00460AF0): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_PROLOGUE_460AF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00460AF0 push ecx
    Push(c, c.ebx);  // 00460AF1 push ebx
    Push(c, c.ebp);  // 00460AF2 push ebp
    Push(c, c.esi);  // 00460AF3 push esi
    c.esi = c.ecx;  // 00460AF4 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 00460AF6 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 00460AF9 push edi
    c.edi = R32(c.esi + 0x24u);  // 00460AFA mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 00460AFD shr eax, 0x02
    if (c.edi > c.eax) goto loc_00460C59;  // 00460B02 jnbe 0x00460C59
    c.edx = R32(c.esi + 0x14u);  // 00460B08 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 00460B0D lea ecx, [esi+0x10]
    if (ua == 0) {  // 00460B10 jnz 0x00460B16
        c.eax = 0u;  // 00460B12 xor eax, eax
        goto loc_00460B1E;  // 00460B14 jmp 0x00460B1E
    }
    c.eax = R32(c.ecx + 0x8u);  // 00460B16 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00460B19 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00460B1B sar eax, 0x02
loc_00460B1E:
    c.eax = c.eax - 1u;  // 00460B1E dec eax
    if (c.eax > c.edi) goto loc_00460B4C;  // 00460B21 jnbe 0x00460B4C
    c.edx = R32(c.ecx + 0x4u);  // 00460B23 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 00460B28 jnz 0x00460B2E
        c.eax = 0u;  // 00460B2A xor eax, eax
        goto loc_00460B36;  // 00460B2C jmp 0x00460B36
    }
    c.eax = R32(c.ecx + 0x8u);  // 00460B2E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00460B31 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00460B33 sar eax, 0x02
loc_00460B36:
    c.edx = R32(c.esi + 0x8u);  // 00460B36 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 00460B39 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 00460B3D mov [esi+0x20], eax
    Push(c, c.edx);  // 00460B40 push edx
    c.eax = c.eax + 0x2u;  // 00460B41 add eax, 0x02
    Push(c, c.eax);  // 00460B44 push eax
    CallAt(c, 0x0045F250, 0x00460B4A);  // 00460B45 call 0x0045F250
    goto loc_00460B5A;  // 00460B4A jmp 0x00460B5A
loc_00460B4C:
    c.eax = R32(c.esi + 0x20u);  // 00460B4C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_00460B5A;  // 00460B51 jnb 0x00460B5A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 00460B53 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 00460B57 mov [esi+0x20], ecx
loc_00460B5A:
    c.eax = R32(c.esi + 0x20u);  // 00460B5A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 00460B5D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 00460B60 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 00460B63 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 00460B65 sub edx, eax
    c.edx = c.edx - 1u;  // 00460B67 dec edx
    c.ebx = c.edx * 4;  // 00460B68 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 00460B6F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 00460B72 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 00460B78 mov [esp+0x10], edx
    if (ua == ub) goto loc_00460C56;  // 00460B7C jz 0x00460C56
loc_00460B82:
    c.eax = R32(c.edi + 0x8u);  // 00460B82 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00460B85 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00460B88 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 00460B8D and eax, ebp
    if (c.eax == c.edx) {  // 00460B91 jnz 0x00460B9A
        c.edi = R32(c.edi);  // 00460B93 mov edi, [edi]
        goto loc_00460C3C;  // 00460B95 jmp 0x00460C3C
    }
    c.ebp = R32(c.edi);  // 00460B9A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00460C12;  // 00460B9F jz 0x00460C12
    c.ecx = R32(c.esi + 0x14u);  // 00460BA1 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00460BA4 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00460BA8 mov eax, edx
    if (ua != ub) goto loc_00460BCA;  // 00460BAA jnz 0x00460BCA
    c.esp = c.esp;  // 00460BAC lea esp, [esp]
loc_00460BB0:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00460BB2 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00460BB5 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00460BB8 mov [ecx], ebp
    if (ua == 0) goto loc_00460BCA;  // 00460BBA jz 0x00460BCA
    c.ecx = R32(c.esi + 0x14u);  // 00460BBC mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 00460BBF dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 00460BC0 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 00460BC5 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00460BB0;  // 00460BC8 jz 0x00460BB0
loc_00460BCA:
    c.ebx = R32(c.esi + 0x8u);  // 00460BCA mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 00460BCD lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 00460BD2 jz 0x00460BDF
        Push(c, 0x0u);  // 00460BD4 push 0x00
        CallAt(c, 0x0045EFB0, 0x00460BDB);  // 00460BD6 call 0x0045EFB0
        c.edx = R32(c.esp + 0x10u);  // 00460BDB mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 00460BDF mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 00460BE2 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 00460BE4 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 00460BE7 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 00460BE9 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 00460BEC mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 00460BEE mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 00460BF1 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 00460BF4 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 00460BF7 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 00460BFA mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 00460BFD mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 00460C00 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 00460C03 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 00460C06 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 00460C09 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 00460C0C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 00460C10 mov [ecx], eax
loc_00460C12:
    c.eax = R32(c.esi + 0x24u);  // 00460C12 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_00460C35;  // 00460C17 jnb 0x00460C35
    c.esp = c.esp;  // 00460C19 lea esp, [esp]
loc_00460C20:
    c.ecx = R32(c.esi + 0x14u);  // 00460C20 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 00460C23 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 00460C29 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_00460C35;  // 00460C2C jnz 0x00460C35
    c.eax = c.eax - 1u;  // 00460C2E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 00460C31 mov [ecx], edi
    if (ua < ub) goto loc_00460C20;  // 00460C33 jb 0x00460C20
loc_00460C35:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00460C56;  // 00460C38 jz 0x00460C56
    c.edi = c.ebp;  // 00460C3A mov edi, ebp
loc_00460C3C:
    c.eax = R32(c.esi + 0x14u);  // 00460C3C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 00460C3F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 00460C46 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 00460C4C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00460B82;  // 00460C50 jnz 0x00460B82
loc_00460C56:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 00460C56 inc [esi+0x24]
loc_00460C59:
    c.ebp = R32(c.esp + 0x1Cu);  // 00460C59 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 00460C5D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 00460C60 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 00460C63 mov edi, [esi+0x24]
    c.eax = c.edx;  // 00460C66 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00460C68 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 00460C6D and eax, ecx
    if (c.edi <= c.eax) {  // 00460C71 jnbe 0x00460C7C
        c.ecx = c.ecx >> 1u;  // 00460C73 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 00460C75 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 00460C78 sub edi, ecx
        c.eax = c.eax + c.edi;  // 00460C7A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 00460C7C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 00460C7F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 00460C86 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 00460C8A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 00460C8E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00460CA9;  // 00460C93 jz 0x00460CA9
loc_00460C95:
    c.edi = R32(c.edi + 0x4u);  // 00460C95 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_00460D19;  // 00460C9B jbe 0x00460D19
    c.eax = R32(c.esi + 0x14u);  // 00460C9D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00460CA0 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00460CA3 add eax, ebx
    if (c.edi != c.ecx) goto loc_00460C95;  // 00460CA7 jnz 0x00460C95
loc_00460CA9:
    c.edx = R32(c.edi + 0x4u);  // 00460CA9 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 00460CAC push ebp
    Push(c, c.edx);  // 00460CAD push edx
    c.ecx = c.esi + 0x4u;  // 00460CAE lea ecx, [esi+0x04]
    Push(c, c.edi);  // 00460CB1 push edi
    CallAt(c, 0x0045EA30, 0x00460CB7);  // 00460CB2 call 0x0045EA30
    Push(c, 0x1u);  // 00460CB7 push 0x01
    c.ecx = c.esi + 0x4u;  // 00460CB9 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 00460CBC mov ebp, eax
    CallAt(c, 0x0045EFB0, 0x00460CC3);  // 00460CBE call 0x0045EFB0
    W32(c.edi + 0x4u, c.ebp);  // 00460CC3 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 00460CC6 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 00460CC9 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 00460CCB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 00460CCE mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 00460CD1 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 00460CD4 add eax, ebx
    if (c.edi != c.edx) goto loc_00460D07;  // 00460CD8 jnz 0x00460D07
    c.ebx = c.ebx;  // 00460CDA lea ebx, [ebx]
loc_00460CE0:
    c.eax = R32(c.esi + 0x14u);  // 00460CE0 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 00460CE3 add eax, ebx
    W32(c.eax, c.ecx);  // 00460CE5 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 00460CE7 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_00460D07;  // 00460CED jz 0x00460D07
    c.eax = c.eax - 1u;  // 00460CEF dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 00460CF0 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 00460CF4 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 00460CFB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 00460CFE mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00460D01 add eax, ebx
    if (c.edi == c.edx) goto loc_00460CE0;  // 00460D05 jz 0x00460CE0
loc_00460D07:
    c.eax = R32(c.esp + 0x18u);  // 00460D07 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 00460D0B pop edi
    c.esi = Pop(c);  // 00460D0C pop esi
    c.ebp = Pop(c);  // 00460D0D pop ebp
    W32(c.eax, c.ecx);  // 00460D0E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00460D10 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 00460D14 pop ebx
    c.ecx = Pop(c);  // 00460D15 pop ecx
    return Ret(c, 0x8);  // 00460D16 ret 0x08
loc_00460D19:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_00460D1F;  // 00460D19 jnb 0x00460D1F (reached only from 00460C9B jbe 0x00460D19 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 00460D1B mov edi, [edi]
    goto loc_00460CA9;  // 00460D1D jmp 0x00460CA9
loc_00460D1F:
    c.eax = R32(c.esp + 0x18u);  // 00460D1F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 00460D23 mov [eax], edi
    c.edi = Pop(c);  // 00460D25 pop edi
    c.esi = Pop(c);  // 00460D26 pop esi
    c.ebp = Pop(c);  // 00460D27 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 00460D28 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 00460D2C pop ebx
    c.ecx = Pop(c);  // 00460D2D pop ecx
    return Ret(c, 0x8);  // 00460D2E ret 0x08
}

// HashMap_InsertSigned_PROLOGUE_462570 (00462570): (ecx map, out, value; ret 8) as HashMap_Insert_PROLOGUE with signed key compares: the node found or inserted, out = {node, inserted} (the same code as HashMap_InsertSigned_PROLOGUE, 0x00460650, of PROLOGUE)
void HashMap_InsertSigned_PROLOGUE_462570(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00462570 push ecx
    Push(c, c.ebx);  // 00462571 push ebx
    Push(c, c.ebp);  // 00462572 push ebp
    Push(c, c.esi);  // 00462573 push esi
    c.esi = c.ecx;  // 00462574 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 00462576 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 00462579 push edi
    c.edi = R32(c.esi + 0x24u);  // 0046257A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0046257D shr eax, 0x02
    if (c.edi > c.eax) goto loc_004626D9;  // 00462582 jnbe 0x004626D9
    c.edx = R32(c.esi + 0x14u);  // 00462588 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0046258D lea ecx, [esi+0x10]
    if (ua == 0) {  // 00462590 jnz 0x00462596
        c.eax = 0u;  // 00462592 xor eax, eax
        goto loc_0046259E;  // 00462594 jmp 0x0046259E
    }
    c.eax = R32(c.ecx + 0x8u);  // 00462596 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00462599 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0046259B sar eax, 0x02
loc_0046259E:
    c.eax = c.eax - 1u;  // 0046259E dec eax
    if (c.eax > c.edi) goto loc_004625CC;  // 004625A1 jnbe 0x004625CC
    c.edx = R32(c.ecx + 0x4u);  // 004625A3 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 004625A8 jnz 0x004625AE
        c.eax = 0u;  // 004625AA xor eax, eax
        goto loc_004625B6;  // 004625AC jmp 0x004625B6
    }
    c.eax = R32(c.ecx + 0x8u);  // 004625AE mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 004625B1 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004625B3 sar eax, 0x02
loc_004625B6:
    c.edx = R32(c.esi + 0x8u);  // 004625B6 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 004625B9 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 004625BD mov [esi+0x20], eax
    Push(c, c.edx);  // 004625C0 push edx
    c.eax = c.eax + 0x2u;  // 004625C1 add eax, 0x02
    Push(c, c.eax);  // 004625C4 push eax
    CallAt(c, 0x0045F250, 0x004625CA);  // 004625C5 call 0x0045F250
    goto loc_004625DA;  // 004625CA jmp 0x004625DA
loc_004625CC:
    c.eax = R32(c.esi + 0x20u);  // 004625CC mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_004625DA;  // 004625D1 jnb 0x004625DA
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 004625D3 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 004625D7 mov [esi+0x20], ecx
loc_004625DA:
    c.eax = R32(c.esi + 0x20u);  // 004625DA mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 004625DD mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 004625E0 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 004625E3 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 004625E5 sub edx, eax
    c.edx = c.edx - 1u;  // 004625E7 dec edx
    c.ebx = c.edx * 4;  // 004625E8 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 004625EF mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 004625F2 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 004625F8 mov [esp+0x10], edx
    if (ua == ub) goto loc_004626D6;  // 004625FC jz 0x004626D6
loc_00462602:
    c.eax = R32(c.edi + 0x8u);  // 00462602 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00462605 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00462608 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0046260D and eax, ebp
    if (c.eax == c.edx) {  // 00462611 jnz 0x0046261A
        c.edi = R32(c.edi);  // 00462613 mov edi, [edi]
        goto loc_004626BC;  // 00462615 jmp 0x004626BC
    }
    c.ebp = R32(c.edi);  // 0046261A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00462692;  // 0046261F jz 0x00462692
    c.ecx = R32(c.esi + 0x14u);  // 00462621 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00462624 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00462628 mov eax, edx
    if (ua != ub) goto loc_0046264A;  // 0046262A jnz 0x0046264A
    c.esp = c.esp;  // 0046262C lea esp, [esp]
loc_00462630:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00462632 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00462635 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00462638 mov [ecx], ebp
    if (ua == 0) goto loc_0046264A;  // 0046263A jz 0x0046264A
    c.ecx = R32(c.esi + 0x14u);  // 0046263C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0046263F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 00462640 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 00462645 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00462630;  // 00462648 jz 0x00462630
loc_0046264A:
    c.ebx = R32(c.esi + 0x8u);  // 0046264A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0046264D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 00462652 jz 0x0046265F
        Push(c, 0x0u);  // 00462654 push 0x00
        CallAt(c, 0x0045EF10, 0x0046265B);  // 00462656 call 0x0045EF10
        c.edx = R32(c.esp + 0x10u);  // 0046265B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0046265F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 00462662 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 00462664 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 00462667 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 00462669 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0046266C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0046266E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 00462671 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 00462674 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 00462677 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0046267A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0046267D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 00462680 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 00462683 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 00462686 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 00462689 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0046268C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 00462690 mov [ecx], eax
loc_00462692:
    c.eax = R32(c.esi + 0x24u);  // 00462692 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_004626B5;  // 00462697 jnb 0x004626B5
    c.esp = c.esp;  // 00462699 lea esp, [esp]
loc_004626A0:
    c.ecx = R32(c.esi + 0x14u);  // 004626A0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 004626A3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 004626A9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_004626B5;  // 004626AC jnz 0x004626B5
    c.eax = c.eax - 1u;  // 004626AE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 004626B1 mov [ecx], edi
    if (ua < ub) goto loc_004626A0;  // 004626B3 jb 0x004626A0
loc_004626B5:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_004626D6;  // 004626B8 jz 0x004626D6
    c.edi = c.ebp;  // 004626BA mov edi, ebp
loc_004626BC:
    c.eax = R32(c.esi + 0x14u);  // 004626BC mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 004626BF lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 004626C6 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 004626CC lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00462602;  // 004626D0 jnz 0x00462602
loc_004626D6:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 004626D6 inc [esi+0x24]
loc_004626D9:
    c.ebp = R32(c.esp + 0x1Cu);  // 004626D9 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 004626DD mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 004626E0 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 004626E3 mov edi, [esi+0x24]
    c.eax = c.edx;  // 004626E6 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 004626E8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 004626ED and eax, ecx
    if (c.edi <= c.eax) {  // 004626F1 jnbe 0x004626FC
        c.ecx = c.ecx >> 1u;  // 004626F3 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 004626F5 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 004626F8 sub edi, ecx
        c.eax = c.eax + c.edi;  // 004626FA add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 004626FC mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 004626FF lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 00462706 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0046270A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0046270E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00462729;  // 00462713 jz 0x00462729
loc_00462715:
    c.edi = R32(c.edi + 0x4u);  // 00462715 mov edi, [edi+0x04]
    if (int32_t(R32(c.edi + 0x8u)) <= int32_t(c.edx)) goto loc_00462799;  // 0046271B jle 0x00462799
    c.eax = R32(c.esi + 0x14u);  // 0046271D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00462720 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00462723 add eax, ebx
    if (c.edi != c.ecx) goto loc_00462715;  // 00462727 jnz 0x00462715
loc_00462729:
    c.edx = R32(c.edi + 0x4u);  // 00462729 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0046272C push ebp
    Push(c, c.edx);  // 0046272D push edx
    c.ecx = c.esi + 0x4u;  // 0046272E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 00462731 push edi
    CallAt(c, 0x00461510, 0x00462737);  // 00462732 call 0x00461510
    Push(c, 0x1u);  // 00462737 push 0x01
    c.ecx = c.esi + 0x4u;  // 00462739 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0046273C mov ebp, eax
    CallAt(c, 0x0045EF10, 0x00462743);  // 0046273E call 0x0045EF10
    W32(c.edi + 0x4u, c.ebp);  // 00462743 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 00462746 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 00462749 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0046274B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0046274E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 00462751 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 00462754 add eax, ebx
    if (c.edi != c.edx) goto loc_00462787;  // 00462758 jnz 0x00462787
    c.ebx = c.ebx;  // 0046275A lea ebx, [ebx]
loc_00462760:
    c.eax = R32(c.esi + 0x14u);  // 00462760 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 00462763 add eax, ebx
    W32(c.eax, c.ecx);  // 00462765 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 00462767 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_00462787;  // 0046276D jz 0x00462787
    c.eax = c.eax - 1u;  // 0046276F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 00462770 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 00462774 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0046277B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0046277E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00462781 add eax, ebx
    if (c.edi == c.edx) goto loc_00462760;  // 00462785 jz 0x00462760
loc_00462787:
    c.eax = R32(c.esp + 0x18u);  // 00462787 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0046278B pop edi
    c.esi = Pop(c);  // 0046278C pop esi
    c.ebp = Pop(c);  // 0046278D pop ebp
    W32(c.eax, c.ecx);  // 0046278E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00462790 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 00462794 pop ebx
    c.ecx = Pop(c);  // 00462795 pop ecx
    return Ret(c, 0x8);  // 00462796 ret 0x08
loc_00462799:
    if (int32_t(R32(c.edi+0x08u)) >= int32_t(c.edx)) goto loc_0046279F;  // 00462799 jnl 0x0046279F (reached only from 0046271B jle 0x00462799 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 0046279B mov edi, [edi]
    goto loc_00462729;  // 0046279D jmp 0x00462729
loc_0046279F:
    c.eax = R32(c.esp + 0x18u);  // 0046279F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 004627A3 mov [eax], edi
    c.edi = Pop(c);  // 004627A5 pop edi
    c.esi = Pop(c);  // 004627A6 pop esi
    c.ebp = Pop(c);  // 004627A7 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 004627A8 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 004627AC pop ebx
    c.ecx = Pop(c);  // 004627AD pop ecx
    return Ret(c, 0x8);  // 004627AE ret 0x08
}

// HashMap_InsertSigned_PROLOGUE_462C60 (00462C60): (ecx map, out, value; ret 8) as HashMap_Insert_PROLOGUE with signed key compares: the node found or inserted, out = {node, inserted} (the same code as HashMap_InsertSigned_PROLOGUE, 0x00460650, of PROLOGUE)
void HashMap_InsertSigned_PROLOGUE_462C60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00462C60 push ecx
    Push(c, c.ebx);  // 00462C61 push ebx
    Push(c, c.ebp);  // 00462C62 push ebp
    Push(c, c.esi);  // 00462C63 push esi
    c.esi = c.ecx;  // 00462C64 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 00462C66 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 00462C69 push edi
    c.edi = R32(c.esi + 0x24u);  // 00462C6A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 00462C6D shr eax, 0x02
    if (c.edi > c.eax) goto loc_00462DC9;  // 00462C72 jnbe 0x00462DC9
    c.edx = R32(c.esi + 0x14u);  // 00462C78 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 00462C7D lea ecx, [esi+0x10]
    if (ua == 0) {  // 00462C80 jnz 0x00462C86
        c.eax = 0u;  // 00462C82 xor eax, eax
        goto loc_00462C8E;  // 00462C84 jmp 0x00462C8E
    }
    c.eax = R32(c.ecx + 0x8u);  // 00462C86 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00462C89 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00462C8B sar eax, 0x02
loc_00462C8E:
    c.eax = c.eax - 1u;  // 00462C8E dec eax
    if (c.eax > c.edi) goto loc_00462CBC;  // 00462C91 jnbe 0x00462CBC
    c.edx = R32(c.ecx + 0x4u);  // 00462C93 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 00462C98 jnz 0x00462C9E
        c.eax = 0u;  // 00462C9A xor eax, eax
        goto loc_00462CA6;  // 00462C9C jmp 0x00462CA6
    }
    c.eax = R32(c.ecx + 0x8u);  // 00462C9E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00462CA1 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00462CA3 sar eax, 0x02
loc_00462CA6:
    c.edx = R32(c.esi + 0x8u);  // 00462CA6 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 00462CA9 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 00462CAD mov [esi+0x20], eax
    Push(c, c.edx);  // 00462CB0 push edx
    c.eax = c.eax + 0x2u;  // 00462CB1 add eax, 0x02
    Push(c, c.eax);  // 00462CB4 push eax
    CallAt(c, 0x0045F250, 0x00462CBA);  // 00462CB5 call 0x0045F250
    goto loc_00462CCA;  // 00462CBA jmp 0x00462CCA
loc_00462CBC:
    c.eax = R32(c.esi + 0x20u);  // 00462CBC mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_00462CCA;  // 00462CC1 jnb 0x00462CCA
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 00462CC3 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 00462CC7 mov [esi+0x20], ecx
loc_00462CCA:
    c.eax = R32(c.esi + 0x20u);  // 00462CCA mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 00462CCD mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 00462CD0 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 00462CD3 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 00462CD5 sub edx, eax
    c.edx = c.edx - 1u;  // 00462CD7 dec edx
    c.ebx = c.edx * 4;  // 00462CD8 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 00462CDF mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 00462CE2 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 00462CE8 mov [esp+0x10], edx
    if (ua == ub) goto loc_00462DC6;  // 00462CEC jz 0x00462DC6
loc_00462CF2:
    c.eax = R32(c.edi + 0x8u);  // 00462CF2 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00462CF5 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00462CF8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 00462CFD and eax, ebp
    if (c.eax == c.edx) {  // 00462D01 jnz 0x00462D0A
        c.edi = R32(c.edi);  // 00462D03 mov edi, [edi]
        goto loc_00462DAC;  // 00462D05 jmp 0x00462DAC
    }
    c.ebp = R32(c.edi);  // 00462D0A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00462D82;  // 00462D0F jz 0x00462D82
    c.ecx = R32(c.esi + 0x14u);  // 00462D11 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00462D14 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00462D18 mov eax, edx
    if (ua != ub) goto loc_00462D3A;  // 00462D1A jnz 0x00462D3A
    c.esp = c.esp;  // 00462D1C lea esp, [esp]
loc_00462D20:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00462D22 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00462D25 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00462D28 mov [ecx], ebp
    if (ua == 0) goto loc_00462D3A;  // 00462D2A jz 0x00462D3A
    c.ecx = R32(c.esi + 0x14u);  // 00462D2C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 00462D2F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 00462D30 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 00462D35 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00462D20;  // 00462D38 jz 0x00462D20
loc_00462D3A:
    c.ebx = R32(c.esi + 0x8u);  // 00462D3A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 00462D3D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 00462D42 jz 0x00462D4F
        Push(c, 0x0u);  // 00462D44 push 0x00
        CallAt(c, 0x0045EF10, 0x00462D4B);  // 00462D46 call 0x0045EF10
        c.edx = R32(c.esp + 0x10u);  // 00462D4B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 00462D4F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 00462D52 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 00462D54 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 00462D57 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 00462D59 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 00462D5C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 00462D5E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 00462D61 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 00462D64 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 00462D67 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 00462D6A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 00462D6D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 00462D70 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 00462D73 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 00462D76 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 00462D79 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 00462D7C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 00462D80 mov [ecx], eax
loc_00462D82:
    c.eax = R32(c.esi + 0x24u);  // 00462D82 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_00462DA5;  // 00462D87 jnb 0x00462DA5
    c.esp = c.esp;  // 00462D89 lea esp, [esp]
loc_00462D90:
    c.ecx = R32(c.esi + 0x14u);  // 00462D90 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 00462D93 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 00462D99 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_00462DA5;  // 00462D9C jnz 0x00462DA5
    c.eax = c.eax - 1u;  // 00462D9E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 00462DA1 mov [ecx], edi
    if (ua < ub) goto loc_00462D90;  // 00462DA3 jb 0x00462D90
loc_00462DA5:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00462DC6;  // 00462DA8 jz 0x00462DC6
    c.edi = c.ebp;  // 00462DAA mov edi, ebp
loc_00462DAC:
    c.eax = R32(c.esi + 0x14u);  // 00462DAC mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 00462DAF lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 00462DB6 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 00462DBC lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00462CF2;  // 00462DC0 jnz 0x00462CF2
loc_00462DC6:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 00462DC6 inc [esi+0x24]
loc_00462DC9:
    c.ebp = R32(c.esp + 0x1Cu);  // 00462DC9 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 00462DCD mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 00462DD0 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 00462DD3 mov edi, [esi+0x24]
    c.eax = c.edx;  // 00462DD6 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00462DD8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 00462DDD and eax, ecx
    if (c.edi <= c.eax) {  // 00462DE1 jnbe 0x00462DEC
        c.ecx = c.ecx >> 1u;  // 00462DE3 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 00462DE5 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 00462DE8 sub edi, ecx
        c.eax = c.eax + c.edi;  // 00462DEA add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 00462DEC mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 00462DEF lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 00462DF6 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 00462DFA mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 00462DFE lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00462E19;  // 00462E03 jz 0x00462E19
loc_00462E05:
    c.edi = R32(c.edi + 0x4u);  // 00462E05 mov edi, [edi+0x04]
    if (int32_t(R32(c.edi + 0x8u)) <= int32_t(c.edx)) goto loc_00462E89;  // 00462E0B jle 0x00462E89
    c.eax = R32(c.esi + 0x14u);  // 00462E0D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00462E10 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00462E13 add eax, ebx
    if (c.edi != c.ecx) goto loc_00462E05;  // 00462E17 jnz 0x00462E05
loc_00462E19:
    c.edx = R32(c.edi + 0x4u);  // 00462E19 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 00462E1C push ebp
    Push(c, c.edx);  // 00462E1D push edx
    c.ecx = c.esi + 0x4u;  // 00462E1E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 00462E21 push edi
    CallAt(c, 0x004616C0, 0x00462E27);  // 00462E22 call 0x004616C0
    Push(c, 0x1u);  // 00462E27 push 0x01
    c.ecx = c.esi + 0x4u;  // 00462E29 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 00462E2C mov ebp, eax
    CallAt(c, 0x0045EF10, 0x00462E33);  // 00462E2E call 0x0045EF10
    W32(c.edi + 0x4u, c.ebp);  // 00462E33 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 00462E36 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 00462E39 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 00462E3B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 00462E3E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 00462E41 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 00462E44 add eax, ebx
    if (c.edi != c.edx) goto loc_00462E77;  // 00462E48 jnz 0x00462E77
    c.ebx = c.ebx;  // 00462E4A lea ebx, [ebx]
loc_00462E50:
    c.eax = R32(c.esi + 0x14u);  // 00462E50 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 00462E53 add eax, ebx
    W32(c.eax, c.ecx);  // 00462E55 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 00462E57 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_00462E77;  // 00462E5D jz 0x00462E77
    c.eax = c.eax - 1u;  // 00462E5F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 00462E60 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 00462E64 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 00462E6B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 00462E6E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00462E71 add eax, ebx
    if (c.edi == c.edx) goto loc_00462E50;  // 00462E75 jz 0x00462E50
loc_00462E77:
    c.eax = R32(c.esp + 0x18u);  // 00462E77 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 00462E7B pop edi
    c.esi = Pop(c);  // 00462E7C pop esi
    c.ebp = Pop(c);  // 00462E7D pop ebp
    W32(c.eax, c.ecx);  // 00462E7E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00462E80 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 00462E84 pop ebx
    c.ecx = Pop(c);  // 00462E85 pop ecx
    return Ret(c, 0x8);  // 00462E86 ret 0x08
loc_00462E89:
    if (int32_t(R32(c.edi+0x08u)) >= int32_t(c.edx)) goto loc_00462E8F;  // 00462E89 jnl 0x00462E8F (reached only from 00462E0B jle 0x00462E89 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 00462E8B mov edi, [edi]
    goto loc_00462E19;  // 00462E8D jmp 0x00462E19
loc_00462E8F:
    c.eax = R32(c.esp + 0x18u);  // 00462E8F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 00462E93 mov [eax], edi
    c.edi = Pop(c);  // 00462E95 pop edi
    c.esi = Pop(c);  // 00462E96 pop esi
    c.ebp = Pop(c);  // 00462E97 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 00462E98 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 00462E9C pop ebx
    c.ecx = Pop(c);  // 00462E9D pop ecx
    return Ret(c, 0x8);  // 00462E9E ret 0x08
}

// HashMap_Insert_PROLOGUE_4634C0 (004634C0): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_PROLOGUE_4634C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 004634C0 push ecx
    Push(c, c.ebx);  // 004634C1 push ebx
    Push(c, c.ebp);  // 004634C2 push ebp
    Push(c, c.esi);  // 004634C3 push esi
    c.esi = c.ecx;  // 004634C4 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 004634C6 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 004634C9 push edi
    c.edi = R32(c.esi + 0x24u);  // 004634CA mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 004634CD shr eax, 0x02
    if (c.edi > c.eax) goto loc_00463629;  // 004634D2 jnbe 0x00463629
    c.edx = R32(c.esi + 0x14u);  // 004634D8 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 004634DD lea ecx, [esi+0x10]
    if (ua == 0) {  // 004634E0 jnz 0x004634E6
        c.eax = 0u;  // 004634E2 xor eax, eax
        goto loc_004634EE;  // 004634E4 jmp 0x004634EE
    }
    c.eax = R32(c.ecx + 0x8u);  // 004634E6 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 004634E9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004634EB sar eax, 0x02
loc_004634EE:
    c.eax = c.eax - 1u;  // 004634EE dec eax
    if (c.eax > c.edi) goto loc_0046351C;  // 004634F1 jnbe 0x0046351C
    c.edx = R32(c.ecx + 0x4u);  // 004634F3 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 004634F8 jnz 0x004634FE
        c.eax = 0u;  // 004634FA xor eax, eax
        goto loc_00463506;  // 004634FC jmp 0x00463506
    }
    c.eax = R32(c.ecx + 0x8u);  // 004634FE mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00463501 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00463503 sar eax, 0x02
loc_00463506:
    c.edx = R32(c.esi + 0x8u);  // 00463506 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 00463509 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0046350D mov [esi+0x20], eax
    Push(c, c.edx);  // 00463510 push edx
    c.eax = c.eax + 0x2u;  // 00463511 add eax, 0x02
    Push(c, c.eax);  // 00463514 push eax
    CallAt(c, 0x0045F250, 0x0046351A);  // 00463515 call 0x0045F250
    goto loc_0046352A;  // 0046351A jmp 0x0046352A
loc_0046351C:
    c.eax = R32(c.esi + 0x20u);  // 0046351C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0046352A;  // 00463521 jnb 0x0046352A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 00463523 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 00463527 mov [esi+0x20], ecx
loc_0046352A:
    c.eax = R32(c.esi + 0x20u);  // 0046352A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0046352D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 00463530 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 00463533 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 00463535 sub edx, eax
    c.edx = c.edx - 1u;  // 00463537 dec edx
    c.ebx = c.edx * 4;  // 00463538 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0046353F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 00463542 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 00463548 mov [esp+0x10], edx
    if (ua == ub) goto loc_00463626;  // 0046354C jz 0x00463626
loc_00463552:
    c.eax = R32(c.edi + 0x8u);  // 00463552 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00463555 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00463558 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0046355D and eax, ebp
    if (c.eax == c.edx) {  // 00463561 jnz 0x0046356A
        c.edi = R32(c.edi);  // 00463563 mov edi, [edi]
        goto loc_0046360C;  // 00463565 jmp 0x0046360C
    }
    c.ebp = R32(c.edi);  // 0046356A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_004635E2;  // 0046356F jz 0x004635E2
    c.ecx = R32(c.esi + 0x14u);  // 00463571 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00463574 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00463578 mov eax, edx
    if (ua != ub) goto loc_0046359A;  // 0046357A jnz 0x0046359A
    c.esp = c.esp;  // 0046357C lea esp, [esp]
loc_00463580:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00463582 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00463585 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00463588 mov [ecx], ebp
    if (ua == 0) goto loc_0046359A;  // 0046358A jz 0x0046359A
    c.ecx = R32(c.esi + 0x14u);  // 0046358C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0046358F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 00463590 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 00463595 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00463580;  // 00463598 jz 0x00463580
loc_0046359A:
    c.ebx = R32(c.esi + 0x8u);  // 0046359A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0046359D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 004635A2 jz 0x004635AF
        Push(c, 0x0u);  // 004635A4 push 0x00
        CallAt(c, 0x0045EF10, 0x004635AB);  // 004635A6 call 0x0045EF10
        c.edx = R32(c.esp + 0x10u);  // 004635AB mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 004635AF mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 004635B2 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 004635B4 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 004635B7 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 004635B9 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 004635BC mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 004635BE mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 004635C1 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 004635C4 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 004635C7 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 004635CA mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 004635CD mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 004635D0 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 004635D3 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 004635D6 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 004635D9 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 004635DC lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 004635E0 mov [ecx], eax
loc_004635E2:
    c.eax = R32(c.esi + 0x24u);  // 004635E2 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_00463605;  // 004635E7 jnb 0x00463605
    c.esp = c.esp;  // 004635E9 lea esp, [esp]
loc_004635F0:
    c.ecx = R32(c.esi + 0x14u);  // 004635F0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 004635F3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 004635F9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_00463605;  // 004635FC jnz 0x00463605
    c.eax = c.eax - 1u;  // 004635FE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 00463601 mov [ecx], edi
    if (ua < ub) goto loc_004635F0;  // 00463603 jb 0x004635F0
loc_00463605:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00463626;  // 00463608 jz 0x00463626
    c.edi = c.ebp;  // 0046360A mov edi, ebp
loc_0046360C:
    c.eax = R32(c.esi + 0x14u);  // 0046360C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0046360F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 00463616 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0046361C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00463552;  // 00463620 jnz 0x00463552
loc_00463626:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 00463626 inc [esi+0x24]
loc_00463629:
    c.ebp = R32(c.esp + 0x1Cu);  // 00463629 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0046362D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 00463630 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 00463633 mov edi, [esi+0x24]
    c.eax = c.edx;  // 00463636 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00463638 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0046363D and eax, ecx
    if (c.edi <= c.eax) {  // 00463641 jnbe 0x0046364C
        c.ecx = c.ecx >> 1u;  // 00463643 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 00463645 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 00463648 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0046364A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0046364C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0046364F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 00463656 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0046365A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0046365E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00463679;  // 00463663 jz 0x00463679
loc_00463665:
    c.edi = R32(c.edi + 0x4u);  // 00463665 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_004636E9;  // 0046366B jbe 0x004636E9
    c.eax = R32(c.esi + 0x14u);  // 0046366D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00463670 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00463673 add eax, ebx
    if (c.edi != c.ecx) goto loc_00463665;  // 00463677 jnz 0x00463665
loc_00463679:
    c.edx = R32(c.edi + 0x4u);  // 00463679 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0046367C push ebp
    Push(c, c.edx);  // 0046367D push edx
    c.ecx = c.esi + 0x4u;  // 0046367E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 00463681 push edi
    CallAt(c, 0x004618D0, 0x00463687);  // 00463682 call 0x004618D0
    Push(c, 0x1u);  // 00463687 push 0x01
    c.ecx = c.esi + 0x4u;  // 00463689 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0046368C mov ebp, eax
    CallAt(c, 0x0045EF10, 0x00463693);  // 0046368E call 0x0045EF10
    W32(c.edi + 0x4u, c.ebp);  // 00463693 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 00463696 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 00463699 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0046369B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0046369E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 004636A1 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 004636A4 add eax, ebx
    if (c.edi != c.edx) goto loc_004636D7;  // 004636A8 jnz 0x004636D7
    c.ebx = c.ebx;  // 004636AA lea ebx, [ebx]
loc_004636B0:
    c.eax = R32(c.esi + 0x14u);  // 004636B0 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 004636B3 add eax, ebx
    W32(c.eax, c.ecx);  // 004636B5 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 004636B7 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_004636D7;  // 004636BD jz 0x004636D7
    c.eax = c.eax - 1u;  // 004636BF dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 004636C0 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 004636C4 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 004636CB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 004636CE mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004636D1 add eax, ebx
    if (c.edi == c.edx) goto loc_004636B0;  // 004636D5 jz 0x004636B0
loc_004636D7:
    c.eax = R32(c.esp + 0x18u);  // 004636D7 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 004636DB pop edi
    c.esi = Pop(c);  // 004636DC pop esi
    c.ebp = Pop(c);  // 004636DD pop ebp
    W32(c.eax, c.ecx);  // 004636DE mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 004636E0 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 004636E4 pop ebx
    c.ecx = Pop(c);  // 004636E5 pop ecx
    return Ret(c, 0x8);  // 004636E6 ret 0x08
loc_004636E9:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_004636EF;  // 004636E9 jnb 0x004636EF (reached only from 0046366B jbe 0x004636E9 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 004636EB mov edi, [edi]
    goto loc_00463679;  // 004636ED jmp 0x00463679
loc_004636EF:
    c.eax = R32(c.esp + 0x18u);  // 004636EF mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 004636F3 mov [eax], edi
    c.edi = Pop(c);  // 004636F5 pop edi
    c.esi = Pop(c);  // 004636F6 pop esi
    c.ebp = Pop(c);  // 004636F7 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 004636F8 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 004636FC pop ebx
    c.ecx = Pop(c);  // 004636FD pop ecx
    return Ret(c, 0x8);  // 004636FE ret 0x08
}

// HashMap_Insert_PROLOGUE_4639E0 (004639E0): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted} (the same code as HashMap_Insert_PROLOGUE, 0x00460400, of PROLOGUE)
void HashMap_Insert_PROLOGUE_4639E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 004639E0 push ecx
    Push(c, c.ebx);  // 004639E1 push ebx
    Push(c, c.ebp);  // 004639E2 push ebp
    Push(c, c.esi);  // 004639E3 push esi
    c.esi = c.ecx;  // 004639E4 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 004639E6 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 004639E9 push edi
    c.edi = R32(c.esi + 0x24u);  // 004639EA mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 004639ED shr eax, 0x02
    if (c.edi > c.eax) goto loc_00463B49;  // 004639F2 jnbe 0x00463B49
    c.edx = R32(c.esi + 0x14u);  // 004639F8 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 004639FD lea ecx, [esi+0x10]
    if (ua == 0) {  // 00463A00 jnz 0x00463A06
        c.eax = 0u;  // 00463A02 xor eax, eax
        goto loc_00463A0E;  // 00463A04 jmp 0x00463A0E
    }
    c.eax = R32(c.ecx + 0x8u);  // 00463A06 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00463A09 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00463A0B sar eax, 0x02
loc_00463A0E:
    c.eax = c.eax - 1u;  // 00463A0E dec eax
    if (c.eax > c.edi) goto loc_00463A3C;  // 00463A11 jnbe 0x00463A3C
    c.edx = R32(c.ecx + 0x4u);  // 00463A13 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 00463A18 jnz 0x00463A1E
        c.eax = 0u;  // 00463A1A xor eax, eax
        goto loc_00463A26;  // 00463A1C jmp 0x00463A26
    }
    c.eax = R32(c.ecx + 0x8u);  // 00463A1E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00463A21 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00463A23 sar eax, 0x02
loc_00463A26:
    c.edx = R32(c.esi + 0x8u);  // 00463A26 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 00463A29 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 00463A2D mov [esi+0x20], eax
    Push(c, c.edx);  // 00463A30 push edx
    c.eax = c.eax + 0x2u;  // 00463A31 add eax, 0x02
    Push(c, c.eax);  // 00463A34 push eax
    CallAt(c, 0x0045F250, 0x00463A3A);  // 00463A35 call 0x0045F250
    goto loc_00463A4A;  // 00463A3A jmp 0x00463A4A
loc_00463A3C:
    c.eax = R32(c.esi + 0x20u);  // 00463A3C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_00463A4A;  // 00463A41 jnb 0x00463A4A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 00463A43 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 00463A47 mov [esi+0x20], ecx
loc_00463A4A:
    c.eax = R32(c.esi + 0x20u);  // 00463A4A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 00463A4D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 00463A50 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 00463A53 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 00463A55 sub edx, eax
    c.edx = c.edx - 1u;  // 00463A57 dec edx
    c.ebx = c.edx * 4;  // 00463A58 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 00463A5F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 00463A62 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 00463A68 mov [esp+0x10], edx
    if (ua == ub) goto loc_00463B46;  // 00463A6C jz 0x00463B46
loc_00463A72:
    c.eax = R32(c.edi + 0x8u);  // 00463A72 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00463A75 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00463A78 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 00463A7D and eax, ebp
    if (c.eax == c.edx) {  // 00463A81 jnz 0x00463A8A
        c.edi = R32(c.edi);  // 00463A83 mov edi, [edi]
        goto loc_00463B2C;  // 00463A85 jmp 0x00463B2C
    }
    c.ebp = R32(c.edi);  // 00463A8A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00463B02;  // 00463A8F jz 0x00463B02
    c.ecx = R32(c.esi + 0x14u);  // 00463A91 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00463A94 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00463A98 mov eax, edx
    if (ua != ub) goto loc_00463ABA;  // 00463A9A jnz 0x00463ABA
    c.esp = c.esp;  // 00463A9C lea esp, [esp]
loc_00463AA0:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00463AA2 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00463AA5 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00463AA8 mov [ecx], ebp
    if (ua == 0) goto loc_00463ABA;  // 00463AAA jz 0x00463ABA
    c.ecx = R32(c.esi + 0x14u);  // 00463AAC mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 00463AAF dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 00463AB0 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 00463AB5 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00463AA0;  // 00463AB8 jz 0x00463AA0
loc_00463ABA:
    c.ebx = R32(c.esi + 0x8u);  // 00463ABA mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 00463ABD lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 00463AC2 jz 0x00463ACF
        Push(c, 0x0u);  // 00463AC4 push 0x00
        CallAt(c, 0x0045EF10, 0x00463ACB);  // 00463AC6 call 0x0045EF10
        c.edx = R32(c.esp + 0x10u);  // 00463ACB mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 00463ACF mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 00463AD2 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 00463AD4 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 00463AD7 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 00463AD9 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 00463ADC mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 00463ADE mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 00463AE1 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 00463AE4 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 00463AE7 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 00463AEA mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 00463AED mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 00463AF0 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 00463AF3 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 00463AF6 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 00463AF9 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 00463AFC lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 00463B00 mov [ecx], eax
loc_00463B02:
    c.eax = R32(c.esi + 0x24u);  // 00463B02 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_00463B25;  // 00463B07 jnb 0x00463B25
    c.esp = c.esp;  // 00463B09 lea esp, [esp]
loc_00463B10:
    c.ecx = R32(c.esi + 0x14u);  // 00463B10 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 00463B13 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 00463B19 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_00463B25;  // 00463B1C jnz 0x00463B25
    c.eax = c.eax - 1u;  // 00463B1E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 00463B21 mov [ecx], edi
    if (ua < ub) goto loc_00463B10;  // 00463B23 jb 0x00463B10
loc_00463B25:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00463B46;  // 00463B28 jz 0x00463B46
    c.edi = c.ebp;  // 00463B2A mov edi, ebp
loc_00463B2C:
    c.eax = R32(c.esi + 0x14u);  // 00463B2C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 00463B2F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 00463B36 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 00463B3C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00463A72;  // 00463B40 jnz 0x00463A72
loc_00463B46:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 00463B46 inc [esi+0x24]
loc_00463B49:
    c.ebp = R32(c.esp + 0x1Cu);  // 00463B49 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 00463B4D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 00463B50 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 00463B53 mov edi, [esi+0x24]
    c.eax = c.edx;  // 00463B56 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00463B58 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 00463B5D and eax, ecx
    if (c.edi <= c.eax) {  // 00463B61 jnbe 0x00463B6C
        c.ecx = c.ecx >> 1u;  // 00463B63 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 00463B65 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 00463B68 sub edi, ecx
        c.eax = c.eax + c.edi;  // 00463B6A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 00463B6C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 00463B6F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 00463B76 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 00463B7A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 00463B7E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00463B99;  // 00463B83 jz 0x00463B99
loc_00463B85:
    c.edi = R32(c.edi + 0x4u);  // 00463B85 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_00463C09;  // 00463B8B jbe 0x00463C09
    c.eax = R32(c.esi + 0x14u);  // 00463B8D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00463B90 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00463B93 add eax, ebx
    if (c.edi != c.ecx) goto loc_00463B85;  // 00463B97 jnz 0x00463B85
loc_00463B99:
    c.edx = R32(c.edi + 0x4u);  // 00463B99 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 00463B9C push ebp
    Push(c, c.edx);  // 00463B9D push edx
    c.ecx = c.esi + 0x4u;  // 00463B9E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 00463BA1 push edi
    CallAt(c, 0x004619F0, 0x00463BA7);  // 00463BA2 call 0x004619F0
    Push(c, 0x1u);  // 00463BA7 push 0x01
    c.ecx = c.esi + 0x4u;  // 00463BA9 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 00463BAC mov ebp, eax
    CallAt(c, 0x0045EF10, 0x00463BB3);  // 00463BAE call 0x0045EF10
    W32(c.edi + 0x4u, c.ebp);  // 00463BB3 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 00463BB6 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 00463BB9 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 00463BBB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 00463BBE mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 00463BC1 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 00463BC4 add eax, ebx
    if (c.edi != c.edx) goto loc_00463BF7;  // 00463BC8 jnz 0x00463BF7
    c.ebx = c.ebx;  // 00463BCA lea ebx, [ebx]
loc_00463BD0:
    c.eax = R32(c.esi + 0x14u);  // 00463BD0 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 00463BD3 add eax, ebx
    W32(c.eax, c.ecx);  // 00463BD5 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 00463BD7 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_00463BF7;  // 00463BDD jz 0x00463BF7
    c.eax = c.eax - 1u;  // 00463BDF dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 00463BE0 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 00463BE4 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 00463BEB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 00463BEE mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00463BF1 add eax, ebx
    if (c.edi == c.edx) goto loc_00463BD0;  // 00463BF5 jz 0x00463BD0
loc_00463BF7:
    c.eax = R32(c.esp + 0x18u);  // 00463BF7 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 00463BFB pop edi
    c.esi = Pop(c);  // 00463BFC pop esi
    c.ebp = Pop(c);  // 00463BFD pop ebp
    W32(c.eax, c.ecx);  // 00463BFE mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00463C00 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 00463C04 pop ebx
    c.ecx = Pop(c);  // 00463C05 pop ecx
    return Ret(c, 0x8);  // 00463C06 ret 0x08
loc_00463C09:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_00463C0F;  // 00463C09 jnb 0x00463C0F (reached only from 00463B8B jbe 0x00463C09 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 00463C0B mov edi, [edi]
    goto loc_00463B99;  // 00463C0D jmp 0x00463B99
loc_00463C0F:
    c.eax = R32(c.esp + 0x18u);  // 00463C0F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 00463C13 mov [eax], edi
    c.edi = Pop(c);  // 00463C15 pop edi
    c.esi = Pop(c);  // 00463C16 pop esi
    c.ebp = Pop(c);  // 00463C17 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 00463C18 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 00463C1C pop ebx
    c.ecx = Pop(c);  // 00463C1D pop ecx
    return Ret(c, 0x8);  // 00463C1E ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00460AF0) { decomp::HashMap_Insert_PROLOGUE_460AF0(ctx); }
DECOMP_FUNC(00462570) { decomp::HashMap_InsertSigned_PROLOGUE_462570(ctx); }
DECOMP_FUNC(00462C60) { decomp::HashMap_InsertSigned_PROLOGUE_462C60(ctx); }
DECOMP_FUNC(004634C0) { decomp::HashMap_Insert_PROLOGUE_4634C0(ctx); }
DECOMP_FUNC(004639E0) { decomp::HashMap_Insert_PROLOGUE_4639E0(ctx); }
