// qcommon / zlib, agent 1 round 87: zlib 1.1's decoder (inflate, its block and code machines, the table build, the
// fast loop), the lazy matcher and the tree writer
// Drafted by tools/decomp/draft.py and reviewed against the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// inflate (00058020): zlib's inflate (stack the stream, the flush mode): a jump table on the state's mode reads the header (method, window size, header check, the four bytes of a preset dictionary's id), runs the blocks (inflate_blocks) and compares the four check bytes at the end; the stream's message set for a bad header or check
void inflate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00058020 push esi
    c.esi = R32(c.esp + 0x8u);  // 00058021 mov esi, [esp+0x08]
    if (c.esi == 0) goto loc_000583DA;  // 00058027 jz 0x000583DA
    c.eax = R32(c.esi + 0x1Cu);  // 0005802D mov eax, [esi+0x1C]
    if (c.eax == 0) goto loc_000583DA;  // 00058032 jz 0x000583DA
    if (R32(c.esi) == 0x0u) goto loc_000583DA;  // 0005803B jz 0x000583DA
    c.eax = R32(c.eax);  // 00058041 mov eax, [eax]
    Push(c, c.ebx);  // 00058043 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00058044 mov ebx, [esp+0x10]
    c.ecx = 0u;  // 00058048 xor ecx, ecx
    SetLow8(c.ecx, (c.ebx != 0x4u) ? 1u : 0u);  // 0005804D setnz cl
    Push(c, c.ebp);  // 00058050 push ebp
    Push(c, c.edi);  // 00058051 push edi
    c.edi = 0xFFFFFFFBu;  // 00058052 mov edi, 0xFFFFFFFB
    c.ecx = c.ecx - 1u;  // 00058057 dec ecx
    c.ecx = c.ecx & 0xFFFFFFFBu;  // 00058058 and ecx, 0xFFFFFFFB
    ua = c.eax; ub = 0xDu;
    c.ebp = c.ecx;  // 0005805E mov ebp, ecx
    if (ua > ub) goto loc_000583B3;  // 00058060 jnbe 0x000583B3
    c.ebx = 0x5u;  // 00058066 mov ebx, 0x05
    goto loc_00058070;  // 0005806B jmp 0x00058070
loc_00058070:
    switch (R32(c.eax * 4 + 0x583E4u)) {  // 00058070 jmp [eax*4+0x583E4]
    case 0x58077u: goto loc_00058077;
    case 0x580EDu: goto loc_000580ED;
    case 0x582D1u: goto loc_000582D1;
    case 0x58301u: goto loc_00058301;
    case 0x58333u: goto loc_00058333;
    case 0x5835Du: goto loc_0005835D;
    case 0x58399u: goto loc_00058399;
    case 0x58158u: goto loc_00058158;
    case 0x581C7u: goto loc_000581C7;
    case 0x581FBu: goto loc_000581FB;
    case 0x58230u: goto loc_00058230;
    case 0x58266u: goto loc_00058266;
    case 0x583C6u: goto loc_000583C6;
    case 0x583D0u: goto loc_000583D0;
    default: return Jump(c, R32(c.eax * 4 + 0x583E4u));
    }
loc_00058077:
    c.eax = R32(c.esi + 0x4u);  // 00058077 mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_000582C1;  // 0005807C jz 0x000582C1
    c.edx = R32(c.esi + 0x8u);  // 00058082 mov edx, [esi+0x08]
    c.ecx = R32(c.esi + 0x1Cu);  // 00058085 mov ecx, [esi+0x1C]
    c.eax = c.eax - 1u;  // 00058088 dec eax
    c.edx = c.edx + 1u;  // 00058089 inc edx
    W32(c.esi + 0x8u, c.edx);  // 0005808A mov [esi+0x08], edx
    c.edx = R32(c.esi);  // 0005808D mov edx, [esi]
    W32(c.esi + 0x4u, c.eax);  // 0005808F mov [esi+0x04], eax
    c.eax = uint32_t(R8(c.edx));  // 00058092 movzx eax, byte ptr [edx]
    W32(c.ecx + 0x4u, c.eax);  // 00058095 mov [ecx+0x04], eax
    c.eax = R32(c.esi + 0x1Cu);  // 00058098 mov eax, [esi+0x1C]
    c.edx = R32(c.eax + 0x4u);  // 0005809B mov edx, [eax+0x04]
    c.ecx = R32(c.esi);  // 0005809E mov ecx, [esi]
    SetLow8(c.edx, (c.edx & 0xFF) & 0xFu);  // 000580A0 and dl, 0x0F
    c.ecx = c.ecx + 1u;  // 000580A3 inc ecx
    ua = (c.edx & 0xFF); ub = 0x8u;
    c.edi = c.ebp;  // 000580A7 mov edi, ebp
    W32(c.esi, c.ecx);  // 000580A9 mov [esi], ecx
    if (ua != ub) {  // 000580AB jz 0x000580C5
        W32(c.eax, 0xDu);  // 000580AD mov dword ptr [eax], 0x0D
        c.eax = R32(c.esi + 0x1Cu);  // 000580B3 mov eax, [esi+0x1C]
        W32(c.esi + 0x18u, 0x7BAE3Cu);  // 000580B6 mov dword ptr [esi+0x18], 0x7BAE3C
        W32(c.eax + 0x4u, c.ebx);  // 000580BD mov [eax+0x04], ebx
        goto loc_000582A9;  // 000580C0 jmp 0x000582A9
    }
    c.ecx = R32(c.eax + 0x4u);  // 000580C5 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0x10u);  // 000580C8 mov edx, [eax+0x10]
    c.ecx = c.ecx >> 4u;  // 000580CB shr ecx, 0x04
    c.ecx = c.ecx + 0x8u;  // 000580CE add ecx, 0x08
    if (c.ecx > c.edx) {  // 000580D3 jbe 0x000580E7
        W32(c.eax, 0xDu);  // 000580D5 mov dword ptr [eax], 0x0D
        W32(c.esi + 0x18u, 0x7BAE28u);  // 000580DB mov dword ptr [esi+0x18], 0x7BAE28
        goto loc_000582A3;  // 000580E2 jmp 0x000582A3
    }
    W32(c.eax, 0x1u);  // 000580E7 mov dword ptr [eax], 0x01
loc_000580ED:
    c.eax = R32(c.esi + 0x4u);  // 000580ED mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_000582C1;  // 000580F2 jz 0x000582C1
    c.ecx = R32(c.esi + 0x1Cu);  // 000580F8 mov ecx, [esi+0x1C]
    c.eax = c.eax - 1u;  // 000580FB dec eax
    W32(c.esi + 0x4u, c.eax);  // 000580FC mov [esi+0x04], eax
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 000580FF inc [esi+0x08]
    c.eax = R32(c.esi);  // 00058102 mov eax, [esi]
    c.edx = uint32_t(R8(c.eax));  // 00058104 movzx edx, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00058107 inc eax
    W32(c.esi, c.eax);  // 00058108 mov [esi], eax
    c.eax = R32(c.ecx + 0x4u);  // 0005810A mov eax, [ecx+0x04]
    c.eax = c.eax << 8u;  // 0005810D shl eax, 0x08
    c.eax = c.eax + c.edx;  // 00058110 add eax, edx
    W32(c.esp + 0x14u, c.edx);  // 00058112 mov [esp+0x14], edx
    c.edx = 0u;  // 00058116 xor edx, edx
    c.ebx = 0x1Fu;  // 00058118 mov ebx, 0x1F
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.ebx; if (!d) x86_trap(c, 0x5811D, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x5811D, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0005811D div ebx
    c.edi = c.ebp;  // 0005811F mov edi, ebp
    c.ebx = 0x5u;  // 00058121 mov ebx, 0x05
    if (c.edx != 0) {  // 00058128 jz 0x00058142
        W32(c.ecx, 0xDu);  // 0005812A mov dword ptr [ecx], 0x0D
        c.eax = R32(c.esi + 0x1Cu);  // 00058130 mov eax, [esi+0x1C]
        W32(c.esi + 0x18u, 0x7BAE10u);  // 00058133 mov dword ptr [esi+0x18], 0x7BAE10
        W32(c.eax + 0x4u, c.ebx);  // 0005813A mov [eax+0x04], ebx
        goto loc_000582A9;  // 0005813D jmp 0x000582A9
    }
    if ((uint32_t(R8(c.esp + 0x14u)) & 0x20u) != 0) goto loc_000582C8;  // 00058147 jnz 0x000582C8
    W32(c.ecx, 0x7u);  // 0005814D mov dword ptr [ecx], 0x07
    goto loc_000582A9;  // 00058153 jmp 0x000582A9
loc_00058158:
    c.ecx = R32(c.esi + 0x1Cu);  // 00058158 mov ecx, [esi+0x1C]
    c.edx = R32(c.ecx + 0x14u);  // 0005815B mov edx, [ecx+0x14]
    Push(c, c.edi);  // 0005815E push edi
    Push(c, c.esi);  // 0005815F push esi
    Push(c, c.edx);  // 00058160 push edx
    CallAt(c, 0x0005A130, 0x00058166);  // 00058161 call 0x0005A130
    c.edi = c.eax;  // 00058166 mov edi, eax
    c.esp = c.esp + 0xCu;  // 00058168 add esp, 0x0C
    if (c.edi == 0xFFFFFFFDu) {  // 0005816E jnz 0x00058188
        c.eax = R32(c.esi + 0x1Cu);  // 00058170 mov eax, [esi+0x1C]
        W32(c.eax, 0xDu);  // 00058173 mov dword ptr [eax], 0x0D
        c.ecx = R32(c.esi + 0x1Cu);  // 00058179 mov ecx, [esi+0x1C]
        W32(c.ecx + 0x4u, 0x0u);  // 0005817C mov dword ptr [ecx+0x04], 0x00
        goto loc_000582A9;  // 00058183 jmp 0x000582A9
    }
    if (c.edi == 0) c.edi = c.ebp;  // 0005818A cmovz edi, ebp
    if (c.edi != 0x1u) goto loc_000582C1;  // 00058190 jnz 0x000582C1
    c.eax = R32(c.esi + 0x1Cu);  // 00058196 mov eax, [esi+0x1C]
    c.edx = c.eax + 0x4u;  // 00058199 lea edx, [eax+0x04]
    c.eax = R32(c.eax + 0x14u);  // 0005819C mov eax, [eax+0x14]
    Push(c, c.edx);  // 0005819F push edx
    Push(c, c.esi);  // 000581A0 push esi
    Push(c, c.eax);  // 000581A1 push eax
    c.edi = c.ebp;  // 000581A2 mov edi, ebp
    CallAt(c, 0x0005A010, 0x000581A9);  // 000581A4 call 0x0005A010
    c.eax = R32(c.esi + 0x1Cu);  // 000581A9 mov eax, [esi+0x1C]
    c.ecx = R32(c.eax + 0xCu);  // 000581AC mov ecx, [eax+0x0C]
    c.esp = c.esp + 0xCu;  // 000581AF add esp, 0x0C
    if (c.ecx != 0) {  // 000581B4 jz 0x000581C1
        W32(c.eax, 0xCu);  // 000581B6 mov dword ptr [eax], 0x0C
        goto loc_000582A9;  // 000581BC jmp 0x000582A9
    }
    W32(c.eax, 0x8u);  // 000581C1 mov dword ptr [eax], 0x08
loc_000581C7:
    c.eax = R32(c.esi + 0x4u);  // 000581C7 mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_000582C1;  // 000581CC jz 0x000582C1
    c.edx = R32(c.esi + 0x8u);  // 000581D2 mov edx, [esi+0x08]
    c.ecx = R32(c.esi);  // 000581D5 mov ecx, [esi]
    c.eax = c.eax - 1u;  // 000581D7 dec eax
    W32(c.esi + 0x4u, c.eax);  // 000581D8 mov [esi+0x04], eax
    c.eax = R32(c.esi + 0x1Cu);  // 000581DB mov eax, [esi+0x1C]
    c.edx = c.edx + 1u;  // 000581DE inc edx
    W32(c.esi + 0x8u, c.edx);  // 000581DF mov [esi+0x08], edx
    c.edx = uint32_t(R8(c.ecx));  // 000581E2 movzx edx, byte ptr [ecx]
    c.edx = c.edx << 24u;  // 000581E5 shl edx, 0x18
    W32(c.eax + 0x8u, c.edx);  // 000581E8 mov [eax+0x08], edx
    c.eax = R32(c.esi);  // 000581EB mov eax, [esi]
    c.ecx = R32(c.esi + 0x1Cu);  // 000581ED mov ecx, [esi+0x1C]
    c.eax = c.eax + 1u;  // 000581F0 inc eax
    W32(c.esi, c.eax);  // 000581F1 mov [esi], eax
    c.edi = c.ebp;  // 000581F3 mov edi, ebp
    W32(c.ecx, 0x9u);  // 000581F5 mov dword ptr [ecx], 0x09
loc_000581FB:
    c.eax = R32(c.esi + 0x4u);  // 000581FB mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_000582C1;  // 00058200 jz 0x000582C1
    c.edx = R32(c.esi);  // 00058206 mov edx, [esi]
    c.eax = c.eax - 1u;  // 00058208 dec eax
    W32(c.esi + 0x4u, c.eax);  // 00058209 mov [esi+0x04], eax
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 0005820C inc [esi+0x08]
    c.ecx = uint32_t(R8(c.edx));  // 0005820F movzx ecx, byte ptr [edx]
    c.eax = R32(c.esi + 0x1Cu);  // 00058212 mov eax, [esi+0x1C]
    c.edx = R32(c.eax + 0x8u);  // 00058215 mov edx, [eax+0x08]
    c.ecx = c.ecx << 16u;  // 00058218 shl ecx, 0x10
    c.edx = c.edx + c.ecx;  // 0005821B add edx, ecx
    W32(c.eax + 0x8u, c.edx);  // 0005821D mov [eax+0x08], edx
    c.eax = R32(c.esi);  // 00058220 mov eax, [esi]
    c.edx = R32(c.esi + 0x1Cu);  // 00058222 mov edx, [esi+0x1C]
    c.eax = c.eax + 1u;  // 00058225 inc eax
    W32(c.esi, c.eax);  // 00058226 mov [esi], eax
    c.edi = c.ebp;  // 00058228 mov edi, ebp
    W32(c.edx, 0xAu);  // 0005822A mov dword ptr [edx], 0x0A
loc_00058230:
    c.eax = R32(c.esi + 0x4u);  // 00058230 mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_000582C1;  // 00058235 jz 0x000582C1
    c.edx = R32(c.esi + 0x8u);  // 0005823B mov edx, [esi+0x08]
    c.ecx = R32(c.esi);  // 0005823E mov ecx, [esi]
    c.eax = c.eax - 1u;  // 00058240 dec eax
    W32(c.esi + 0x4u, c.eax);  // 00058241 mov [esi+0x04], eax
    c.eax = R32(c.esi + 0x1Cu);  // 00058244 mov eax, [esi+0x1C]
    c.edx = c.edx + 1u;  // 00058247 inc edx
    W32(c.esi + 0x8u, c.edx);  // 00058248 mov [esi+0x08], edx
    c.edx = uint32_t(R8(c.ecx));  // 0005824B movzx edx, byte ptr [ecx]
    c.ecx = R32(c.eax + 0x8u);  // 0005824E mov ecx, [eax+0x08]
    c.edx = c.edx << 8u;  // 00058251 shl edx, 0x08
    c.ecx = c.ecx + c.edx;  // 00058254 add ecx, edx
    W32(c.eax + 0x8u, c.ecx);  // 00058256 mov [eax+0x08], ecx
    W32(c.esi, R32(c.esi) + 1u);  // 00058259 inc [esi]
    c.eax = R32(c.esi + 0x1Cu);  // 0005825B mov eax, [esi+0x1C]
    c.edi = c.ebp;  // 0005825E mov edi, ebp
    W32(c.eax, 0xBu);  // 00058260 mov dword ptr [eax], 0x0B
loc_00058266:
    c.eax = R32(c.esi + 0x4u);  // 00058266 mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_000582C1;  // 0005826B jz 0x000582C1
    c.edx = R32(c.esi + 0x8u);  // 0005826D mov edx, [esi+0x08]
    c.ecx = R32(c.esi);  // 00058270 mov ecx, [esi]
    c.eax = c.eax - 1u;  // 00058272 dec eax
    W32(c.esi + 0x4u, c.eax);  // 00058273 mov [esi+0x04], eax
    c.eax = R32(c.esi + 0x1Cu);  // 00058276 mov eax, [esi+0x1C]
    c.edx = c.edx + 1u;  // 00058279 inc edx
    W32(c.esi + 0x8u, c.edx);  // 0005827A mov [esi+0x08], edx
    c.edx = uint32_t(R8(c.ecx));  // 0005827D movzx edx, byte ptr [ecx]
    W32(c.eax + 0x8u, R32(c.eax + 0x8u) + c.edx);  // 00058280 add [eax+0x08], edx
    W32(c.esi, R32(c.esi) + 1u);  // 00058283 inc [esi]
    c.eax = R32(c.esi + 0x1Cu);  // 00058285 mov eax, [esi+0x1C]
    c.ecx = R32(c.eax + 0x4u);  // 00058288 mov ecx, [eax+0x04]
    ua = c.ecx; ub = R32(c.eax + 0x8u);
    c.edi = c.ebp;  // 0005828E mov edi, ebp
    if (ua == ub) goto loc_000583BD;  // 00058290 jz 0x000583BD
    W32(c.eax, 0xDu);  // 00058296 mov dword ptr [eax], 0x0D
    W32(c.esi + 0x18u, 0x7BADF8u);  // 0005829C mov dword ptr [esi+0x18], 0x7BADF8
loc_000582A3:
    c.edx = R32(c.esi + 0x1Cu);  // 000582A3 mov edx, [esi+0x1C]
    W32(c.edx + 0x4u, c.ebx);  // 000582A6 mov [edx+0x04], ebx
loc_000582A9:
    c.eax = R32(c.esi + 0x1Cu);  // 000582A9 mov eax, [esi+0x1C]
    c.eax = R32(c.eax);  // 000582AC mov eax, [eax]
    if (c.eax <= 0xDu) goto loc_00058070;  // 000582B1 jbe 0x00058070
    c.edi = Pop(c);  // 000582B7 pop edi
    c.ebp = Pop(c);  // 000582B8 pop ebp
    c.ebx = Pop(c);  // 000582B9 pop ebx
    c.eax = 0xFFFFFFFEu;  // 000582BA mov eax, 0xFFFFFFFE
    c.esi = Pop(c);  // 000582BF pop esi
    return Ret(c);  // 000582C0 ret
loc_000582C1:
    c.eax = c.edi;  // 000582C1 mov eax, edi
    c.edi = Pop(c);  // 000582C3 pop edi
    c.ebp = Pop(c);  // 000582C4 pop ebp
    c.ebx = Pop(c);  // 000582C5 pop ebx
    c.esi = Pop(c);  // 000582C6 pop esi
    return Ret(c);  // 000582C7 ret
loc_000582C8:
    c.ecx = R32(c.esi + 0x1Cu);  // 000582C8 mov ecx, [esi+0x1C]
    W32(c.ecx, 0x2u);  // 000582CB mov dword ptr [ecx], 0x02
loc_000582D1:
    c.eax = R32(c.esi + 0x4u);  // 000582D1 mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_000582C1;  // 000582D6 jz 0x000582C1
    c.edx = R32(c.esi + 0x8u);  // 000582D8 mov edx, [esi+0x08]
    c.ecx = R32(c.esi + 0x1Cu);  // 000582DB mov ecx, [esi+0x1C]
    c.eax = c.eax - 1u;  // 000582DE dec eax
    c.edx = c.edx + 1u;  // 000582DF inc edx
    W32(c.esi + 0x8u, c.edx);  // 000582E0 mov [esi+0x08], edx
    c.edx = R32(c.esi);  // 000582E3 mov edx, [esi]
    W32(c.esi + 0x4u, c.eax);  // 000582E5 mov [esi+0x04], eax
    c.eax = uint32_t(R8(c.edx));  // 000582E8 movzx eax, byte ptr [edx]
    c.eax = c.eax << 24u;  // 000582EB shl eax, 0x18
    W32(c.ecx + 0x8u, c.eax);  // 000582EE mov [ecx+0x08], eax
    c.eax = R32(c.esi);  // 000582F1 mov eax, [esi]
    c.edx = R32(c.esi + 0x1Cu);  // 000582F3 mov edx, [esi+0x1C]
    c.eax = c.eax + 1u;  // 000582F6 inc eax
    W32(c.esi, c.eax);  // 000582F7 mov [esi], eax
    c.edi = c.ebp;  // 000582F9 mov edi, ebp
    W32(c.edx, 0x3u);  // 000582FB mov dword ptr [edx], 0x03
loc_00058301:
    c.eax = R32(c.esi + 0x4u);  // 00058301 mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_000582C1;  // 00058306 jz 0x000582C1
    c.edx = R32(c.esi + 0x8u);  // 00058308 mov edx, [esi+0x08]
    c.ecx = R32(c.esi);  // 0005830B mov ecx, [esi]
    c.eax = c.eax - 1u;  // 0005830D dec eax
    W32(c.esi + 0x4u, c.eax);  // 0005830E mov [esi+0x04], eax
    c.eax = R32(c.esi + 0x1Cu);  // 00058311 mov eax, [esi+0x1C]
    c.edx = c.edx + 1u;  // 00058314 inc edx
    W32(c.esi + 0x8u, c.edx);  // 00058315 mov [esi+0x08], edx
    c.edx = uint32_t(R8(c.ecx));  // 00058318 movzx edx, byte ptr [ecx]
    c.ecx = R32(c.eax + 0x8u);  // 0005831B mov ecx, [eax+0x08]
    c.edx = c.edx << 16u;  // 0005831E shl edx, 0x10
    c.ecx = c.ecx + c.edx;  // 00058321 add ecx, edx
    W32(c.eax + 0x8u, c.ecx);  // 00058323 mov [eax+0x08], ecx
    W32(c.esi, R32(c.esi) + 1u);  // 00058326 inc [esi]
    c.eax = R32(c.esi + 0x1Cu);  // 00058328 mov eax, [esi+0x1C]
    c.edi = c.ebp;  // 0005832B mov edi, ebp
    W32(c.eax, 0x4u);  // 0005832D mov dword ptr [eax], 0x04
loc_00058333:
    c.eax = R32(c.esi + 0x4u);  // 00058333 mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_000582C1;  // 00058338 jz 0x000582C1
    c.ecx = R32(c.esi);  // 0005833A mov ecx, [esi]
    c.eax = c.eax - 1u;  // 0005833C dec eax
    W32(c.esi + 0x4u, c.eax);  // 0005833D mov [esi+0x04], eax
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 00058340 inc [esi+0x08]
    c.edx = uint32_t(R8(c.ecx));  // 00058343 movzx edx, byte ptr [ecx]
    c.eax = R32(c.esi + 0x1Cu);  // 00058346 mov eax, [esi+0x1C]
    c.ecx = R32(c.eax + 0x8u);  // 00058349 mov ecx, [eax+0x08]
    c.edx = c.edx << 8u;  // 0005834C shl edx, 0x08
    c.ecx = c.ecx + c.edx;  // 0005834F add ecx, edx
    W32(c.eax + 0x8u, c.ecx);  // 00058351 mov [eax+0x08], ecx
    W32(c.esi, R32(c.esi) + 1u);  // 00058354 inc [esi]
    c.eax = R32(c.esi + 0x1Cu);  // 00058356 mov eax, [esi+0x1C]
    c.edi = c.ebp;  // 00058359 mov edi, ebp
    W32(c.eax, c.ebx);  // 0005835B mov [eax], ebx
loc_0005835D:
    c.eax = R32(c.esi + 0x4u);  // 0005835D mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_000582C1;  // 00058362 jz 0x000582C1
    c.edx = R32(c.esi + 0x8u);  // 00058368 mov edx, [esi+0x08]
    c.ecx = R32(c.esi);  // 0005836B mov ecx, [esi]
    c.eax = c.eax - 1u;  // 0005836D dec eax
    W32(c.esi + 0x4u, c.eax);  // 0005836E mov [esi+0x04], eax
    c.eax = R32(c.esi + 0x1Cu);  // 00058371 mov eax, [esi+0x1C]
    c.edx = c.edx + 1u;  // 00058374 inc edx
    W32(c.esi + 0x8u, c.edx);  // 00058375 mov [esi+0x08], edx
    c.edx = uint32_t(R8(c.ecx));  // 00058378 movzx edx, byte ptr [ecx]
    W32(c.eax + 0x8u, R32(c.eax + 0x8u) + c.edx);  // 0005837B add [eax+0x08], edx
    W32(c.esi, R32(c.esi) + 1u);  // 0005837E inc [esi]
    c.eax = R32(c.esi + 0x1Cu);  // 00058380 mov eax, [esi+0x1C]
    c.ecx = R32(c.eax + 0x8u);  // 00058383 mov ecx, [eax+0x08]
    c.edi = Pop(c);  // 00058386 pop edi
    c.ebp = Pop(c);  // 00058387 pop ebp
    W32(c.esi + 0x30u, c.ecx);  // 00058388 mov [esi+0x30], ecx
    c.ebx = Pop(c);  // 0005838B pop ebx
    W32(c.eax, 0x6u);  // 0005838C mov dword ptr [eax], 0x06
    c.eax = 0x2u;  // 00058392 mov eax, 0x02
    c.esi = Pop(c);  // 00058397 pop esi
    return Ret(c);  // 00058398 ret
loc_00058399:
    c.edx = R32(c.esi + 0x1Cu);  // 00058399 mov edx, [esi+0x1C]
    W32(c.edx, 0xDu);  // 0005839C mov dword ptr [edx], 0x0D
    c.eax = R32(c.esi + 0x1Cu);  // 000583A2 mov eax, [esi+0x1C]
    W32(c.esi + 0x18u, 0x7BADE8u);  // 000583A5 mov dword ptr [esi+0x18], 0x7BADE8
    W32(c.eax + 0x4u, 0x0u);  // 000583AC mov dword ptr [eax+0x04], 0x00
loc_000583B3:
    c.edi = Pop(c);  // 000583B3 pop edi
    c.ebp = Pop(c);  // 000583B4 pop ebp
    c.ebx = Pop(c);  // 000583B5 pop ebx
    c.eax = 0xFFFFFFFEu;  // 000583B6 mov eax, 0xFFFFFFFE
    c.esi = Pop(c);  // 000583BB pop esi
    return Ret(c);  // 000583BC ret
loc_000583BD:
    c.ecx = R32(c.esi + 0x1Cu);  // 000583BD mov ecx, [esi+0x1C]
    W32(c.ecx, 0xCu);  // 000583C0 mov dword ptr [ecx], 0x0C
loc_000583C6:
    c.edi = Pop(c);  // 000583C6 pop edi
    c.ebp = Pop(c);  // 000583C7 pop ebp
    c.ebx = Pop(c);  // 000583C8 pop ebx
    c.eax = 0x1u;  // 000583C9 mov eax, 0x01
    c.esi = Pop(c);  // 000583CE pop esi
    return Ret(c);  // 000583CF ret
loc_000583D0:
    c.edi = Pop(c);  // 000583D0 pop edi
    c.ebp = Pop(c);  // 000583D1 pop ebp
    c.ebx = Pop(c);  // 000583D2 pop ebx
    c.eax = 0xFFFFFFFDu;  // 000583D3 mov eax, 0xFFFFFFFD
    c.esi = Pop(c);  // 000583D8 pop esi
    return Ret(c);  // 000583D9 ret
loc_000583DA:
    c.eax = 0xFFFFFFFEu;  // 000583DA mov eax, 0xFFFFFFFE
    c.esi = Pop(c);  // 000583DF pop esi
    return Ret(c);  // 000583E0 ret
}

// deflate_slow (00059700): zlib's lazy matching (ebx the deflate state, stack the flush mode): the window filled (fill_window), the hash chains kept, a match held back one byte to see whether the next is longer (longest_match), literals and matches put in the literal and distance buffers with their frequencies, and a block flushed (_tr_flush_block, flush_pending) when the buffer is full or at the end
void deflate_slow(X86Context& c) {
    bool f_5995D = false;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00059700 push ebx
    Push(c, c.ebp);  // 00059701 push ebp
    Push(c, c.esi);  // 00059702 push esi
    c.esi = R32(c.esp + 0x10u);  // 00059703 mov esi, [esp+0x10]
    Push(c, c.edi);  // 00059707 push edi
    c.ebp = 0u;  // 00059708 xor ebp, ebp
    // 0005970A lea ebx, [ebx] (filler)
loc_00059710:
    c.eax = R32(c.esi + 0x6Cu);  // 00059710 mov eax, [esi+0x6C]
    if (c.eax < 0x106u) {  // 00059718 jnb 0x0005973F
        c.ebx = c.esi;  // 0005971A mov ebx, esi
        CallAt(c, 0x00058FF0, 0x00059721);  // 0005971C call 0x00058FF0
        c.eax = R32(c.esi + 0x6Cu);  // 00059721 mov eax, [esi+0x6C]
        ua = c.eax; ub = 0x106u;
        c.edi = R32(c.esp + 0x18u);  // 00059729 mov edi, [esp+0x18]
        if (ua < ub) {  // 0005972D jnb 0x00059737
            if (c.edi == 0) goto loc_00059963;  // 00059731 jz 0x00059963
        }
        if (c.eax == 0) goto loc_00059A2E;  // 00059739 jz 0x00059A2E
    }
    if (c.eax >= 0x3u) {  // 00059742 jb 0x00059782
        c.eax = R32(c.esi + 0x40u);  // 00059744 mov eax, [esi+0x40]
        c.ecx = R32(c.esi + 0x50u);  // 00059747 mov ecx, [esi+0x50]
        c.edx = R32(c.esi + 0x64u);  // 0005974A mov edx, [esi+0x64]
        c.edi = R32(c.esi + 0x4Cu);  // 0005974D mov edi, [esi+0x4C]
        c.eax = c.eax << (c.ecx & 31);  // 00059750 shl eax, cl
        c.ecx = R32(c.esi + 0x30u);  // 00059752 mov ecx, [esi+0x30]
        c.ecx = uint32_t(R8(c.ecx + c.edx * 1 + 0x2u));  // 00059755 movzx ecx, byte ptr [ecx+edx*1+0x02]
        c.eax = c.eax ^ c.ecx;  // 0005975A xor eax, ecx
        c.ecx = R32(c.esi + 0x3Cu);  // 0005975C mov ecx, [esi+0x3C]
        c.eax = c.eax & c.edi;  // 0005975F and eax, edi
        W32(c.esi + 0x40u, c.eax);  // 00059761 mov [esi+0x40], eax
        c.ebp = uint32_t(R16(c.ecx + c.eax * 2));  // 00059764 movzx ebp, word ptr [ecx+eax*2]
        c.eax = R32(c.esi + 0x2Cu);  // 00059768 mov eax, [esi+0x2C]
        c.ecx = R32(c.esi + 0x38u);  // 0005976B mov ecx, [esi+0x38]
        c.eax = c.eax & c.edx;  // 0005976E and eax, edx
        W16(c.ecx + c.eax * 2, uint16_t((c.ebp & 0xFFFF)));  // 00059770 mov word ptr [ecx+eax*2], bp
        c.edx = R32(c.esi + 0x40u);  // 00059774 mov edx, [esi+0x40]
        c.eax = R32(c.esi + 0x3Cu);  // 00059777 mov eax, [esi+0x3C]
        SetLow16(c.ecx, uint32_t(R16(c.esi + 0x64u)));  // 0005977A mov cx, word ptr [esi+0x64]
        W16(c.eax + c.edx * 2, uint16_t((c.ecx & 0xFFFF)));  // 0005977E mov word ptr [eax+edx*2], cx
    }
    ua = c.ebp;
    c.edx = R32(c.esi + 0x58u);  // 00059784 mov edx, [esi+0x58]
    c.eax = R32(c.esi + 0x68u);  // 00059787 mov eax, [esi+0x68]
    c.edi = 0x2u;  // 0005978A mov edi, 0x02
    W32(c.esi + 0x70u, c.edx);  // 0005978F mov [esi+0x70], edx
    W32(c.esi + 0x5Cu, c.eax);  // 00059792 mov [esi+0x5C], eax
    W32(c.esi + 0x58u, c.edi);  // 00059795 mov [esi+0x58], edi
    if (ua == 0) goto loc_000597ED;  // 00059798 jz 0x000597ED
    c.eax = R32(c.esi + 0x78u);  // 0005979A mov eax, [esi+0x78]
    c.ecx = c.edx;  // 0005979D mov ecx, edx
    if (c.ecx >= c.eax) goto loc_000597ED;  // 000597A1 jnb 0x000597ED
    c.edx = R32(c.esi + 0x64u);  // 000597A3 mov edx, [esi+0x64]
    c.eax = R32(c.esi + 0x24u);  // 000597A6 mov eax, [esi+0x24]
    c.edx = c.edx - c.ebp;  // 000597A9 sub edx, ebp
    c.eax = c.eax - 0x106u;  // 000597AB sub eax, 0x106
    if (c.edx > c.eax) goto loc_000597ED;  // 000597B2 jnbe 0x000597ED
    if (R32(c.esi + 0x80u) != c.edi) {  // 000597BA jz 0x000597C6
        c.eax = c.ebp;  // 000597BC mov eax, ebp
        CallAt(c, 0x00058E80, 0x000597C3);  // 000597BE call 0x00058E80
        W32(c.esi + 0x58u, c.eax);  // 000597C3 mov [esi+0x58], eax
    }
    c.eax = R32(c.esi + 0x58u);  // 000597C6 mov eax, [esi+0x58]
    if (c.eax > 0x5u) goto loc_000597ED;  // 000597CC jnbe 0x000597ED
    if (R32(c.esi + 0x80u) != 0x1u) {  // 000597D5 jz 0x000597EA
        if (c.eax != 0x3u) goto loc_000597ED;  // 000597DA jnz 0x000597ED
        c.ecx = R32(c.esi + 0x64u);  // 000597DC mov ecx, [esi+0x64]
        c.ecx = c.ecx - R32(c.esi + 0x68u);  // 000597DF sub ecx, [esi+0x68]
        if (c.ecx <= 0x1000u) goto loc_000597ED;  // 000597E8 jbe 0x000597ED
    }
    W32(c.esi + 0x58u, c.edi);  // 000597EA mov [esi+0x58], edi
loc_000597ED:
    c.eax = R32(c.esi + 0x70u);  // 000597ED mov eax, [esi+0x70]
    if (c.eax < 0x3u) goto loc_0005996A;  // 000597F3 jb 0x0005996A
    if (R32(c.esi + 0x58u) > c.eax) goto loc_0005996A;  // 000597FC jnbe 0x0005996A
    c.edx = R32(c.esi + 0x64u);  // 00059802 mov edx, [esi+0x64]
    c.eax = R32(c.esi + 0x6Cu);  // 00059805 mov eax, [esi+0x6C]
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x70u)));  // 00059808 mov cl, byte ptr [esi+0x70]
    c.ebx = R32(c.esi + 0x169Cu);  // 0005980B mov ebx, [esi+0x169C]
    c.edi = c.edx + c.eax * 1 - 0x3u;  // 00059811 lea edi, [edx+eax*1-0x03]
    c.eax = 0u;  // 00059815 xor eax, eax
    SetLow16(c.eax, (c.edx & 0xFFFF));  // 00059817 mov ax, dx
    SetLow16(c.eax, (c.eax & 0xFFFF) - uint32_t(R16(c.esi + 0x5Cu)));  // 0005981A sub ax, word ptr [esi+0x5C]
    c.edx = R32(c.esi + 0x1698u);  // 0005981E mov edx, [esi+0x1698]
    SetLow8(c.ecx, (c.ecx & 0xFF) - 0x3u);  // 00059824 sub cl, 0x03
    c.eax = c.eax - 1u;  // 00059827 dec eax
    W16(c.ebx + c.edx * 2, uint16_t((c.eax & 0xFFFF)));  // 00059828 mov word ptr [ebx+edx*2], ax
    c.edx = R32(c.esi + 0x1690u);  // 0005982C mov edx, [esi+0x1690]
    c.ebx = R32(c.esi + 0x1698u);  // 00059832 mov ebx, [esi+0x1698]
    W8(c.edx + c.ebx * 1, uint8_t((c.ecx & 0xFF)));  // 00059838 mov byte ptr [edx+ebx*1], cl
    c.edx = R32(c.esi + 0x1698u);  // 0005983B mov edx, [esi+0x1698]
    c.edx = c.edx + 1u;  // 00059841 inc edx
    c.ecx = (c.ecx & 0xFF);  // 00059842 movzx ecx, cl
    W32(c.esi + 0x1698u, c.edx);  // 00059845 mov [esi+0x1698], edx
    c.edx = uint32_t(R8(c.ecx + 0x7BBC80u));  // 0005984B movzx edx, byte ptr [ecx+0x7BBC80]
    c.eax = c.eax + 0xFFFFu;  // 00059852 add eax, 0xFFFF
    W16(c.esi + c.edx * 4 + 0x490u, uint16_t(uint32_t(R16(c.esi + c.edx * 4 + 0x490u)) + 1u));  // 00059857 inc word ptr [esi+edx*4+0x490]
    ua = (c.eax & 0xFFFF); ub = 0x100u;
    c.ecx = c.esi + c.edx * 4 + 0x490u;  // 00059863 lea ecx, [esi+edx*4+0x490]
    if (ua < ub) {  // 0005986A jnb 0x00059878
        c.eax = (c.eax & 0xFFFF);  // 0005986C movzx eax, ax
        c.eax = uint32_t(R8(c.eax + 0x7BBA80u));  // 0005986F movzx eax, byte ptr [eax+0x7BBA80]
        goto loc_00059885;  // 00059876 jmp 0x00059885
    }
    c.ecx = (c.eax & 0xFFFF);  // 00059878 movzx ecx, ax
    c.ecx = c.ecx >> 7u;  // 0005987B shr ecx, 0x07
    c.eax = uint32_t(R8(c.ecx + 0x7BBB80u));  // 0005987E movzx eax, byte ptr [ecx+0x7BBB80]
loc_00059885:
    W16(c.esi + c.eax * 4 + 0x980u, uint16_t(uint32_t(R16(c.esi + c.eax * 4 + 0x980u)) + 1u));  // 00059885 inc word ptr [esi+eax*4+0x980]
    c.edx = R32(c.esi + 0x1694u);  // 0005988D mov edx, [esi+0x1694]
    c.eax = R32(c.esi + 0x1698u);  // 00059893 mov eax, [esi+0x1698]
    c.edx = c.edx - 1u;  // 00059899 dec edx
    c.ebx = 0u;  // 0005989A xor ebx, ebx
    ua = c.eax; ub = c.edx;
    c.eax = R32(c.esi + 0x70u);  // 0005989E mov eax, [esi+0x70]
    c.edx = R32(c.esi + 0x6Cu);  // 000598A1 mov edx, [esi+0x6C]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 000598A4 setz bl
    c.ecx = 0x1u;  // 000598A7 mov ecx, 0x01
    c.ecx = c.ecx - c.eax;  // 000598AC sub ecx, eax
    c.edx = c.edx + c.ecx;  // 000598AE add edx, ecx
    c.eax = c.eax + 0xFFFFFFFEu;  // 000598B0 add eax, 0xFFFFFFFE
    W32(c.esi + 0x6Cu, c.edx);  // 000598B3 mov [esi+0x6C], edx
    W32(c.esi + 0x70u, c.eax);  // 000598B6 mov [esi+0x70], eax
    // 000598B9 lea esp, [esp] (filler)
loc_000598C0:
    c.ecx = R32(c.esi + 0x64u);  // 000598C0 mov ecx, [esi+0x64]
    c.ecx = c.ecx + 1u;  // 000598C3 inc ecx
    c.edx = c.ecx;  // 000598C4 mov edx, ecx
    ua = c.edx; ub = c.edi;
    W32(c.esi + 0x64u, c.ecx);  // 000598C8 mov [esi+0x64], ecx
    if (ua <= ub) {  // 000598CB jnbe 0x00059908
        c.eax = R32(c.esi + 0x40u);  // 000598CD mov eax, [esi+0x40]
        c.ecx = R32(c.esi + 0x50u);  // 000598D0 mov ecx, [esi+0x50]
        c.ebp = R32(c.esi + 0x4Cu);  // 000598D3 mov ebp, [esi+0x4C]
        c.eax = c.eax << (c.ecx & 31);  // 000598D6 shl eax, cl
        c.ecx = R32(c.esi + 0x30u);  // 000598D8 mov ecx, [esi+0x30]
        c.ecx = uint32_t(R8(c.ecx + c.edx * 1 + 0x2u));  // 000598DB movzx ecx, byte ptr [ecx+edx*1+0x02]
        c.eax = c.eax ^ c.ecx;  // 000598E0 xor eax, ecx
        c.ecx = R32(c.esi + 0x3Cu);  // 000598E2 mov ecx, [esi+0x3C]
        c.eax = c.eax & c.ebp;  // 000598E5 and eax, ebp
        W32(c.esi + 0x40u, c.eax);  // 000598E7 mov [esi+0x40], eax
        c.ebp = uint32_t(R16(c.ecx + c.eax * 2));  // 000598EA movzx ebp, word ptr [ecx+eax*2]
        c.eax = R32(c.esi + 0x2Cu);  // 000598EE mov eax, [esi+0x2C]
        c.ecx = R32(c.esi + 0x38u);  // 000598F1 mov ecx, [esi+0x38]
        c.eax = c.eax & c.edx;  // 000598F4 and eax, edx
        W16(c.ecx + c.eax * 2, uint16_t((c.ebp & 0xFFFF)));  // 000598F6 mov word ptr [ecx+eax*2], bp
        c.edx = R32(c.esi + 0x40u);  // 000598FA mov edx, [esi+0x40]
        c.eax = R32(c.esi + 0x3Cu);  // 000598FD mov eax, [esi+0x3C]
        SetLow16(c.ecx, uint32_t(R16(c.esi + 0x64u)));  // 00059900 mov cx, word ptr [esi+0x64]
        W16(c.eax + c.edx * 2, uint16_t((c.ecx & 0xFFFF)));  // 00059904 mov word ptr [eax+edx*2], cx
    }
    W32(c.esi + 0x70u, R32(c.esi + 0x70u) - 1u);  // 00059908 dec [esi+0x70]
    if (R32(c.esi + 0x70u) != 0) goto loc_000598C0;  // 0005990B jnz 0x000598C0
    c.ecx = R32(c.esi + 0x64u);  // 0005990D mov ecx, [esi+0x64]
    c.ecx = c.ecx + 1u;  // 00059910 inc ecx
    ua = c.ebx;
    W32(c.esi + 0x60u, 0x0u);  // 00059913 mov dword ptr [esi+0x60], 0x00
    W32(c.esi + 0x58u, 0x2u);  // 0005991A mov dword ptr [esi+0x58], 0x02
    W32(c.esi + 0x64u, c.ecx);  // 00059921 mov [esi+0x64], ecx
    if (ua == 0) goto loc_00059710;  // 00059924 jz 0x00059710
    c.edx = R32(c.esi + 0x54u);  // 0005992A mov edx, [esi+0x54]
    if (int32_t(c.edx) >= 0) {  // 0005992F jl 0x00059938
        c.eax = R32(c.esi + 0x30u);  // 00059931 mov eax, [esi+0x30]
        c.eax = c.eax + c.edx;  // 00059934 add eax, edx
        goto loc_0005993A;  // 00059936 jmp 0x0005993A
    }
    c.eax = 0u;  // 00059938 xor eax, eax
loc_0005993A:
    Push(c, 0x0u);  // 0005993A push 0x00
    c.ecx = c.ecx - c.edx;  // 0005993C sub ecx, edx
    Push(c, c.ecx);  // 0005993E push ecx
    Push(c, c.eax);  // 0005993F push eax
    Push(c, c.esi);  // 00059940 push esi
    CallAt(c, 0x0005C820, 0x00059946);  // 00059941 call 0x0005C820
    c.edx = R32(c.esi + 0x64u);  // 00059946 mov edx, [esi+0x64]
    c.eax = R32(c.esi);  // 00059949 mov eax, [esi]
    c.esp = c.esp + 0x10u;  // 0005994B add esp, 0x10
    W32(c.esi + 0x54u, c.edx);  // 0005994E mov [esi+0x54], edx
    CallAt(c, 0x00058810, 0x00059956);  // 00059951 call 0x00058810
    c.eax = R32(c.esi);  // 00059956 mov eax, [esi]
    c.ecx = R32(c.eax + 0x10u);  // 00059958 mov ecx, [eax+0x10]
    f_5995D = c.ecx != 0;  // 0005995B test ecx, ecx (the flags 0005995D uses)
loc_0005995D:
    if (f_5995D) goto loc_00059710;  // 0005995D jnz 0x00059710
loc_00059963:
    c.edi = Pop(c);  // 00059963 pop edi
    c.esi = Pop(c);  // 00059964 pop esi
    c.ebp = Pop(c);  // 00059965 pop ebp
    c.eax = 0u;  // 00059966 xor eax, eax
    c.ebx = Pop(c);  // 00059968 pop ebx
    return Ret(c);  // 00059969 ret
loc_0005996A:
    c.eax = R32(c.esi + 0x60u);  // 0005996A mov eax, [esi+0x60]
    if (c.eax == 0) goto loc_00059A14;  // 0005996F jz 0x00059A14
    c.ecx = R32(c.esi + 0x64u);  // 00059975 mov ecx, [esi+0x64]
    c.edx = R32(c.esi + 0x30u);  // 00059978 mov edx, [esi+0x30]
    SetLow8(c.eax, uint32_t(R8(c.ecx + c.edx * 1 - 0x1u)));  // 0005997B mov al, byte ptr [ecx+edx*1-0x01]
    c.ecx = R32(c.esi + 0x1698u);  // 0005997F mov ecx, [esi+0x1698]
    c.edx = R32(c.esi + 0x169Cu);  // 00059985 mov edx, [esi+0x169C]
    W16(c.edx + c.ecx * 2, uint16_t(0x0u));  // 0005998B mov word ptr [edx+ecx*2], 0x00
    c.ecx = R32(c.esi + 0x1690u);  // 00059991 mov ecx, [esi+0x1690]
    c.edx = R32(c.esi + 0x1698u);  // 00059997 mov edx, [esi+0x1698]
    W8(c.ecx + c.edx * 1, uint8_t((c.eax & 0xFF)));  // 0005999D mov byte ptr [ecx+edx*1], al
    c.ebx = R32(c.esi + 0x1698u);  // 000599A0 mov ebx, [esi+0x1698]
    c.eax = (c.eax & 0xFF);  // 000599A6 movzx eax, al
    c.ebx = c.ebx + 1u;  // 000599A9 inc ebx
    c.eax = c.esi + c.eax * 4 + 0x8Cu;  // 000599AA lea eax, [esi+eax*4+0x8C]
    W32(c.esi + 0x1698u, c.ebx);  // 000599B1 mov [esi+0x1698], ebx
    W16(c.eax, uint16_t(uint32_t(R16(c.eax)) + 1u));  // 000599B7 inc word ptr [eax]
    c.ecx = R32(c.esi + 0x1694u);  // 000599BA mov ecx, [esi+0x1694]
    c.eax = R32(c.esi + 0x1698u);  // 000599C0 mov eax, [esi+0x1698]
    c.ecx = c.ecx - 1u;  // 000599C6 dec ecx
    if (c.eax != c.ecx) goto loc_000599FA;  // 000599C9 jnz 0x000599FA
    c.ecx = R32(c.esi + 0x54u);  // 000599CB mov ecx, [esi+0x54]
    if (int32_t(c.ecx) >= 0) {  // 000599D0 jl 0x000599D9
        c.eax = R32(c.esi + 0x30u);  // 000599D2 mov eax, [esi+0x30]
        c.eax = c.eax + c.ecx;  // 000599D5 add eax, ecx
        goto loc_000599DB;  // 000599D7 jmp 0x000599DB
    }
    c.eax = 0u;  // 000599D9 xor eax, eax
loc_000599DB:
    c.edx = R32(c.esi + 0x64u);  // 000599DB mov edx, [esi+0x64]
    Push(c, 0x0u);  // 000599DE push 0x00
    c.edx = c.edx - c.ecx;  // 000599E0 sub edx, ecx
    Push(c, c.edx);  // 000599E2 push edx
    Push(c, c.eax);  // 000599E3 push eax
    Push(c, c.esi);  // 000599E4 push esi
    CallAt(c, 0x0005C820, 0x000599EA);  // 000599E5 call 0x0005C820
    c.eax = R32(c.esi + 0x64u);  // 000599EA mov eax, [esi+0x64]
    W32(c.esi + 0x54u, c.eax);  // 000599ED mov [esi+0x54], eax
    c.eax = R32(c.esi);  // 000599F0 mov eax, [esi]
    c.esp = c.esp + 0x10u;  // 000599F2 add esp, 0x10
    CallAt(c, 0x00058810, 0x000599FA);  // 000599F5 call 0x00058810
loc_000599FA:
    c.edx = R32(c.esi + 0x64u);  // 000599FA mov edx, [esi+0x64]
    c.ecx = R32(c.esi + 0x6Cu);  // 000599FD mov ecx, [esi+0x6C]
    c.edx = c.edx + 1u;  // 00059A00 inc edx
    c.ecx = c.ecx - 1u;  // 00059A01 dec ecx
    W32(c.esi + 0x6Cu, c.ecx);  // 00059A02 mov [esi+0x6C], ecx
    c.ecx = R32(c.esi);  // 00059A05 mov ecx, [esi]
    W32(c.esi + 0x64u, c.edx);  // 00059A07 mov [esi+0x64], edx
    c.eax = R32(c.ecx + 0x10u);  // 00059A0A mov eax, [ecx+0x10]
    f_5995D = c.eax != 0;  // 00059A0D test eax, eax (the flags 0005995D uses)
    goto loc_0005995D;  // 00059A0F jmp 0x0005995D
loc_00059A14:
    c.ecx = R32(c.esi + 0x64u);  // 00059A14 mov ecx, [esi+0x64]
    c.eax = R32(c.esi + 0x6Cu);  // 00059A17 mov eax, [esi+0x6C]
    c.ecx = c.ecx + 1u;  // 00059A1A inc ecx
    c.eax = c.eax - 1u;  // 00059A1B dec eax
    W32(c.esi + 0x60u, 0x1u);  // 00059A1C mov dword ptr [esi+0x60], 0x01
    W32(c.esi + 0x64u, c.ecx);  // 00059A23 mov [esi+0x64], ecx
    W32(c.esi + 0x6Cu, c.eax);  // 00059A26 mov [esi+0x6C], eax
    goto loc_00059710;  // 00059A29 jmp 0x00059710
loc_00059A2E:
    c.eax = R32(c.esi + 0x60u);  // 00059A2E mov eax, [esi+0x60]
    if (c.eax != 0) {  // 00059A33 jz 0x00059A81
        c.edx = R32(c.esi + 0x64u);  // 00059A35 mov edx, [esi+0x64]
        c.eax = R32(c.esi + 0x30u);  // 00059A38 mov eax, [esi+0x30]
        SetLow8(c.eax, uint32_t(R8(c.edx + c.eax * 1 - 0x1u)));  // 00059A3B mov al, byte ptr [edx+eax*1-0x01]
        c.ecx = R32(c.esi + 0x1698u);  // 00059A3F mov ecx, [esi+0x1698]
        c.edx = R32(c.esi + 0x169Cu);  // 00059A45 mov edx, [esi+0x169C]
        W16(c.edx + c.ecx * 2, uint16_t(0x0u));  // 00059A4B mov word ptr [edx+ecx*2], 0x00
        c.edx = R32(c.esi + 0x1698u);  // 00059A51 mov edx, [esi+0x1698]
        c.ecx = R32(c.esi + 0x1690u);  // 00059A57 mov ecx, [esi+0x1690]
        W8(c.ecx + c.edx * 1, uint8_t((c.eax & 0xFF)));  // 00059A5D mov byte ptr [ecx+edx*1], al
        c.edx = R32(c.esi + 0x1698u);  // 00059A60 mov edx, [esi+0x1698]
        c.eax = (c.eax & 0xFF);  // 00059A66 movzx eax, al
        c.edx = c.edx + 1u;  // 00059A69 inc edx
        c.eax = c.esi + c.eax * 4 + 0x8Cu;  // 00059A6A lea eax, [esi+eax*4+0x8C]
        W32(c.esi + 0x1698u, c.edx);  // 00059A71 mov [esi+0x1698], edx
        W16(c.eax, uint16_t(uint32_t(R16(c.eax)) + 1u));  // 00059A77 inc word ptr [eax]
        W32(c.esi + 0x60u, 0x0u);  // 00059A7A mov dword ptr [esi+0x60], 0x00
    }
    c.ecx = R32(c.esi + 0x54u);  // 00059A81 mov ecx, [esi+0x54]
    if (int32_t(c.ecx) >= 0) {  // 00059A86 jl 0x00059A8F
        c.eax = R32(c.esi + 0x30u);  // 00059A88 mov eax, [esi+0x30]
        c.eax = c.eax + c.ecx;  // 00059A8B add eax, ecx
        goto loc_00059A91;  // 00059A8D jmp 0x00059A91
    }
    c.eax = 0u;  // 00059A8F xor eax, eax
loc_00059A91:
    c.edx = 0u;  // 00059A91 xor edx, edx
    SetLow8(c.edx, (c.edi == 0x4u) ? 1u : 0u);  // 00059A96 setz dl
    Push(c, c.edx);  // 00059A99 push edx
    c.edx = R32(c.esi + 0x64u);  // 00059A9A mov edx, [esi+0x64]
    c.edx = c.edx - c.ecx;  // 00059A9D sub edx, ecx
    Push(c, c.edx);  // 00059A9F push edx
    Push(c, c.eax);  // 00059AA0 push eax
    Push(c, c.esi);  // 00059AA1 push esi
    CallAt(c, 0x0005C820, 0x00059AA7);  // 00059AA2 call 0x0005C820
    c.eax = R32(c.esi + 0x64u);  // 00059AA7 mov eax, [esi+0x64]
    W32(c.esi + 0x54u, c.eax);  // 00059AAA mov [esi+0x54], eax
    c.eax = R32(c.esi);  // 00059AAD mov eax, [esi]
    c.esp = c.esp + 0x10u;  // 00059AAF add esp, 0x10
    CallAt(c, 0x00058810, 0x00059AB7);  // 00059AB2 call 0x00058810
    c.ecx = R32(c.esi);  // 00059AB7 mov ecx, [esi]
    c.eax = R32(c.ecx + 0x10u);  // 00059AB9 mov eax, [ecx+0x10]
    if (c.eax == 0) {  // 00059ABE jnz 0x00059AD1
        c.eax = 0u;  // 00059AC0 xor eax, eax
        SetLow8(c.eax, (c.edi != 0x4u) ? 1u : 0u);  // 00059AC5 setnz al
        c.edi = Pop(c);  // 00059AC8 pop edi
        c.esi = Pop(c);  // 00059AC9 pop esi
        c.ebp = Pop(c);  // 00059ACA pop ebp
        c.ebx = Pop(c);  // 00059ACB pop ebx
        c.eax = c.eax - 1u;  // 00059ACC dec eax
        c.eax = c.eax & 0x2u;  // 00059ACD and eax, 0x02
        return Ret(c);  // 00059AD0 ret
    }
    c.eax = 0u;  // 00059AD1 xor eax, eax
    SetLow8(c.eax, (c.edi == 0x4u) ? 1u : 0u);  // 00059AD6 setz al
    c.edi = Pop(c);  // 00059AD9 pop edi
    c.esi = Pop(c);  // 00059ADA pop esi
    c.ebp = Pop(c);  // 00059ADB pop ebp
    c.ebx = Pop(c);  // 00059ADC pop ebx
    c.eax = c.eax + c.eax * 1 + 0x1u;  // 00059ADD lea eax, [eax+eax*1+0x01]
    return Ret(c);  // 00059AE1 ret
}

// inflate_blocks (0005A130): zlib's block decoder (stack the block state, the stream, the result so far): a jump table on the mode reads a block's type, a stored block's length and bytes, or the table lengths, the bit length and the literal and distance trees of a dynamic block (inflate_trees_bits, inflate_trees_dynamic, inflate_trees_fixed), decodes the codes (inflate_codes) and flushes the window (inflate_flush)
void inflate_blocks(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x34u;  // 0005A130 sub esp, 0x34
    Push(c, c.ebx);  // 0005A133 push ebx
    c.ebx = R32(c.esp + 0x3Cu);  // 0005A134 mov ebx, [esp+0x3C]
    c.ecx = R32(c.ebx + 0x20u);  // 0005A138 mov ecx, [ebx+0x20]
    Push(c, c.ebp);  // 0005A13B push ebp
    c.ebp = R32(c.ebx + 0x1Cu);  // 0005A13C mov ebp, [ebx+0x1C]
    Push(c, c.esi);  // 0005A13F push esi
    c.esi = R32(c.esp + 0x48u);  // 0005A140 mov esi, [esp+0x48]
    c.eax = R32(c.esi + 0x4u);  // 0005A144 mov eax, [esi+0x04]
    W32(c.esp + 0xCu, c.eax);  // 0005A147 mov [esp+0x0C], eax
    c.eax = R32(c.ebx + 0x34u);  // 0005A14B mov eax, [ebx+0x34]
    W32(c.esp + 0x44u, c.ecx);  // 0005A14E mov [esp+0x44], ecx
    c.ecx = R32(c.ebx + 0x30u);  // 0005A152 mov ecx, [ebx+0x30]
    ua = c.eax; ub = c.ecx;
    Push(c, c.edi);  // 0005A157 push edi
    c.edi = R32(c.esi);  // 0005A158 mov edi, [esi]
    W32(c.esp + 0x1Cu, c.edi);  // 0005A15A mov [esp+0x1C], edi
    W32(c.esp + 0x14u, c.eax);  // 0005A15E mov [esp+0x14], eax
    if (ua < ub) {  // 0005A162 jnb 0x0005A169
        c.ecx = c.ecx - c.eax;  // 0005A164 sub ecx, eax
        c.ecx = c.ecx - 1u;  // 0005A166 dec ecx
        goto loc_0005A16E;  // 0005A167 jmp 0x0005A16E
    }
    c.ecx = R32(c.ebx + 0x2Cu);  // 0005A169 mov ecx, [ebx+0x2C]
    c.ecx = c.ecx - c.eax;  // 0005A16C sub ecx, eax
loc_0005A16E:
    c.edx = R32(c.ebx);  // 0005A16E mov edx, [ebx]
    ua = c.edx; ub = 0x9u;
    W32(c.esp + 0x18u, c.ecx);  // 0005A173 mov [esp+0x18], ecx
    if (ua <= ub) goto loc_0005A1B9;  // 0005A177 jbe 0x0005A1B9
loc_0005A179:
    Push(c, 0xFFFFFFFEu);  // 0005A179 push 0xFFFFFFFE
loc_0005A17B:
    c.ecx = R32(c.esp + 0x4Cu);  // 0005A17B mov ecx, [esp+0x4C]
    c.edx = R32(c.esp + 0x14u);  // 0005A17F mov edx, [esp+0x14]
    W32(c.ebx + 0x20u, c.ecx);  // 0005A183 mov [ebx+0x20], ecx
    W32(c.ebx + 0x1Cu, c.ebp);  // 0005A186 mov [ebx+0x1C], ebp
    W32(c.esi + 0x4u, c.edx);  // 0005A189 mov [esi+0x04], edx
    c.edx = R32(c.esi);  // 0005A18C mov edx, [esi]
    c.eax = c.edi;  // 0005A18E mov eax, edi
    c.eax = c.eax - c.edx;  // 0005A190 sub eax, edx
loc_0005A192:
    c.ecx = R32(c.esi + 0x8u);  // 0005A192 mov ecx, [esi+0x08]
    c.ecx = c.ecx + c.eax;  // 0005A195 add ecx, eax
loc_0005A197:
    W32(c.esi + 0x8u, c.ecx);  // 0005A197 mov [esi+0x08], ecx
    c.ecx = R32(c.esp + 0x18u);  // 0005A19A mov ecx, [esp+0x18]
    Push(c, c.esi);  // 0005A19E push esi
    W32(c.esi, c.edi);  // 0005A19F mov [esi], edi
    Push(c, c.ebx);  // 0005A1A1 push ebx
    W32(c.ebx + 0x34u, c.ecx);  // 0005A1A2 mov [ebx+0x34], ecx
    CallAt(c, 0x0005D8F0, 0x0005A1AA);  // 0005A1A5 call 0x0005D8F0
    c.esp = c.esp + 0xCu;  // 0005A1AA add esp, 0x0C
    c.edi = Pop(c);  // 0005A1AD pop edi
    c.esi = Pop(c);  // 0005A1AE pop esi
    c.ebp = Pop(c);  // 0005A1AF pop ebp
    c.ebx = Pop(c);  // 0005A1B0 pop ebx
    c.esp = c.esp + 0x34u;  // 0005A1B1 add esp, 0x34
    return Ret(c);  // 0005A1B4 ret
loc_0005A1B5:
    c.ecx = R32(c.esp + 0x18u);  // 0005A1B5 mov ecx, [esp+0x18]
loc_0005A1B9:
    c.eax = R32(c.esp + 0x48u);  // 0005A1B9 mov eax, [esp+0x48]
    switch (R32(c.edx * 4 + 0x5AC88u)) {  // 0005A1BD jmp [edx*4+0x5AC88]
    case 0x5A1C4u: goto loc_0005A1C4;
    case 0x5A2ACu: goto loc_0005A2AC;
    case 0x5A31Au: goto loc_0005A31A;
    case 0x5A4E2u: goto loc_0005A4E2;
    case 0x5A5D9u: goto loc_0005A5D9;
    case 0x5A831u: goto loc_0005A831;
    case 0x5ABC1u: goto loc_0005ABC1;
    case 0x5AC0Du: goto loc_0005AC0D;
    case 0x5AC49u: goto loc_0005AC49;
    case 0x5A224u: goto loc_0005A224;
    case 0x5A242u: goto loc_0005A242;
    case 0x5A297u: goto loc_0005A297;
    case 0x5A925u: goto loc_0005A925;
    default: return Jump(c, R32(c.edx * 4 + 0x5AC88u));
    }
loc_0005A1C4:
    if (c.ebp >= 0x3u) goto loc_0005A205;  // 0005A1C7 jnb 0x0005A205
    // 0005A1C9 lea esp, [esp] (filler)
loc_0005A1D0:
    c.ecx = R32(c.esp + 0x10u);  // 0005A1D0 mov ecx, [esp+0x10]
    if (c.ecx == 0) goto loc_0005A8E6;  // 0005A1D6 jz 0x0005A8E6
    c.edx = c.ecx;  // 0005A1DC mov edx, ecx
    c.edx = c.edx - 1u;  // 0005A1DE dec edx
    W32(c.esp + 0x10u, c.edx);  // 0005A1DF mov [esp+0x10], edx
    c.edx = uint32_t(R8(c.edi));  // 0005A1E3 movzx edx, byte ptr [edi]
    c.ecx = c.ebp;  // 0005A1E6 mov ecx, ebp
    c.edx = c.edx << (c.ecx & 31);  // 0005A1E8 shl edx, cl
    c.ebp = c.ebp + 0x8u;  // 0005A1EA add ebp, 0x08
    W32(c.esp + 0x50u, 0x0u);  // 0005A1ED mov dword ptr [esp+0x50], 0x00
    c.eax = c.eax | c.edx;  // 0005A1F5 or eax, edx
    c.edi = c.edi + 1u;  // 0005A1F7 inc edi
    ua = c.ebp; ub = 0x3u;
    W32(c.esp + 0x48u, c.eax);  // 0005A1FB mov [esp+0x48], eax
    W32(c.esp + 0x1Cu, c.edi);  // 0005A1FF mov [esp+0x1C], edi
    if (ua < ub) goto loc_0005A1D0;  // 0005A203 jb 0x0005A1D0
loc_0005A205:
    c.ecx = c.eax;  // 0005A205 mov ecx, eax
    c.ecx = c.ecx & 0x7u;  // 0005A207 and ecx, 0x07
    c.edx = c.ecx;  // 0005A20A mov edx, ecx
    c.edx = c.edx & 0x1u;  // 0005A20C and edx, 0x01
    c.ecx = c.ecx >> 1u;  // 0005A20F shr ecx, 0x01
    ua = c.ecx; ub = 0x3u;
    W32(c.ebx + 0x18u, c.edx);  // 0005A214 mov [ebx+0x18], edx
    if (ua > ub) goto loc_0005A8CE;  // 0005A217 jnbe 0x0005A8CE
    switch (R32(c.ecx * 4 + 0x5ACB0u)) {  // 0005A21D jmp [ecx*4+0x5ACB0]
    case 0x5A224u: goto loc_0005A224;
    case 0x5A242u: goto loc_0005A242;
    case 0x5A297u: goto loc_0005A297;
    case 0x5A925u: goto loc_0005A925;
    default: return Jump(c, R32(c.ecx * 4 + 0x5ACB0u));
    }
loc_0005A224:
    c.ebp = c.ebp - 0x3u;  // 0005A224 sub ebp, 0x03
    c.ecx = c.ebp;  // 0005A227 mov ecx, ebp
    c.ecx = c.ecx & 0x7u;  // 0005A229 and ecx, 0x07
    c.eax = c.eax >> 3u;  // 0005A22C shr eax, 0x03
    c.eax = c.eax >> (c.ecx & 31);  // 0005A22F shr eax, cl
    c.ebp = c.ebp - c.ecx;  // 0005A231 sub ebp, ecx
    W32(c.ebx, 0x1u);  // 0005A233 mov dword ptr [ebx], 0x01
    W32(c.esp + 0x48u, c.eax);  // 0005A239 mov [esp+0x48], eax
    goto loc_0005A8CE;  // 0005A23D jmp 0x0005A8CE
loc_0005A242:
    Push(c, c.esi);  // 0005A242 push esi
    c.eax = c.esp + 0x28u;  // 0005A243 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0005A247 push eax
    c.ecx = c.esp + 0x30u;  // 0005A248 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0005A24C push ecx
    c.edx = c.esp + 0x38u;  // 0005A24D lea edx, [esp+0x38]
    Push(c, c.edx);  // 0005A251 push edx
    c.eax = c.esp + 0x40u;  // 0005A252 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0005A256 push eax
    CallAt(c, 0x0005D8C0, 0x0005A25C);  // 0005A257 call 0x0005D8C0
    c.ecx = R32(c.esp + 0x38u);  // 0005A25C mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 0005A260 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 0005A264 mov eax, [esp+0x40]
    Push(c, c.esi);  // 0005A268 push esi
    Push(c, c.ecx);  // 0005A269 push ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 0005A26A mov ecx, [esp+0x4C]
    Push(c, c.edx);  // 0005A26E push edx
    Push(c, c.eax);  // 0005A26F push eax
    Push(c, c.ecx);  // 0005A270 push ecx
    CallAt(c, 0x0005CA10, 0x0005A276);  // 0005A271 call 0x0005CA10
    c.esp = c.esp + 0x28u;  // 0005A276 add esp, 0x28
    ua = c.eax;
    W32(c.ebx + 0x4u, c.eax);  // 0005A27B mov [ebx+0x04], eax
    if (ua == 0) goto loc_0005AB7F;  // 0005A27E jz 0x0005AB7F
    W32(c.esp + 0x48u, R32(c.esp + 0x48u) >> 3u);  // 0005A284 shr dword ptr [esp+0x48], 0x03
    c.ebp = c.ebp - 0x3u;  // 0005A289 sub ebp, 0x03
    W32(c.ebx, 0x6u);  // 0005A28C mov dword ptr [ebx], 0x06
    goto loc_0005A8CE;  // 0005A292 jmp 0x0005A8CE
loc_0005A297:
    c.eax = c.eax >> 3u;  // 0005A297 shr eax, 0x03
    W32(c.esp + 0x48u, c.eax);  // 0005A29A mov [esp+0x48], eax
    c.ebp = c.ebp - 0x3u;  // 0005A29E sub ebp, 0x03
    W32(c.ebx, 0x3u);  // 0005A2A1 mov dword ptr [ebx], 0x03
    goto loc_0005A8CE;  // 0005A2A7 jmp 0x0005A8CE
loc_0005A2AC:
    if (c.ebp >= 0x20u) goto loc_0005A2E6;  // 0005A2AF jnb 0x0005A2E6
loc_0005A2B1:
    c.ecx = R32(c.esp + 0x10u);  // 0005A2B1 mov ecx, [esp+0x10]
    if (c.ecx == 0) goto loc_0005AA92;  // 0005A2B7 jz 0x0005AA92
    c.edx = c.ecx;  // 0005A2BD mov edx, ecx
    c.edx = c.edx - 1u;  // 0005A2BF dec edx
    W32(c.esp + 0x10u, c.edx);  // 0005A2C0 mov [esp+0x10], edx
    c.edx = uint32_t(R8(c.edi));  // 0005A2C4 movzx edx, byte ptr [edi]
    c.ecx = c.ebp;  // 0005A2C7 mov ecx, ebp
    c.edx = c.edx << (c.ecx & 31);  // 0005A2C9 shl edx, cl
    c.ebp = c.ebp + 0x8u;  // 0005A2CB add ebp, 0x08
    W32(c.esp + 0x50u, 0x0u);  // 0005A2CE mov dword ptr [esp+0x50], 0x00
    c.eax = c.eax | c.edx;  // 0005A2D6 or eax, edx
    c.edi = c.edi + 1u;  // 0005A2D8 inc edi
    ua = c.ebp; ub = 0x20u;
    W32(c.esp + 0x48u, c.eax);  // 0005A2DC mov [esp+0x48], eax
    W32(c.esp + 0x1Cu, c.edi);  // 0005A2E0 mov [esp+0x1C], edi
    if (ua < ub) goto loc_0005A2B1;  // 0005A2E4 jb 0x0005A2B1
loc_0005A2E6:
    c.ecx = c.eax;  // 0005A2E6 mov ecx, eax
    c.eax = ~c.eax;  // 0005A2E8 not eax
    c.ecx = c.ecx & 0xFFFFu;  // 0005A2EA and ecx, 0xFFFF
    c.eax = c.eax >> 16u;  // 0005A2F0 shr eax, 0x10
    if (c.eax != c.ecx) goto loc_0005A974;  // 0005A2F5 jnz 0x0005A974
    c.ebp = 0u;  // 0005A2FB xor ebp, ebp
    c.eax = c.ecx;  // 0005A2FD mov eax, ecx
    ua = c.eax; ub = c.ebp;
    W32(c.ebx + 0x4u, c.ecx);  // 0005A301 mov [ebx+0x04], ecx
    W32(c.esp + 0x48u, c.ebp);  // 0005A304 mov [esp+0x48], ebp
    if (ua == ub) goto loc_0005A43A;  // 0005A308 jz 0x0005A43A
    c.eax = 0x2u;  // 0005A30E mov eax, 0x02
    W32(c.ebx, c.eax);  // 0005A313 mov [ebx], eax
    goto loc_0005A8CE;  // 0005A315 jmp 0x0005A8CE
loc_0005A31A:
    c.eax = R32(c.esp + 0x10u);  // 0005A31A mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_0005AA71;  // 0005A320 jz 0x0005AA71
    if (c.ecx != 0) goto loc_0005A3D3;  // 0005A328 jnz 0x0005A3D3
    c.edx = R32(c.ebx + 0x2Cu);  // 0005A32E mov edx, [ebx+0x2C]
    if (R32(c.esp + 0x14u) != c.edx) goto loc_0005A35A;  // 0005A335 jnz 0x0005A35A
    c.eax = R32(c.ebx + 0x30u);  // 0005A337 mov eax, [ebx+0x30]
    c.ecx = R32(c.ebx + 0x28u);  // 0005A33A mov ecx, [ebx+0x28]
    ua = c.ecx; ub = c.eax;
    if (c.ecx == c.eax) goto loc_0005A35A;  // 0005A33F jz 0x0005A35A
    W32(c.esp + 0x14u, c.ecx);  // 0005A341 mov [esp+0x14], ecx
    if (ua < ub) {  // 0005A345 jnb 0x0005A34E
        c.eax = c.eax - c.ecx;  // 0005A347 sub eax, ecx
        c.eax = c.eax - 1u;  // 0005A349 dec eax
        c.ecx = c.eax;  // 0005A34A mov ecx, eax
        goto loc_0005A352;  // 0005A34C jmp 0x0005A352
    }
    c.edx = c.edx - c.ecx;  // 0005A34E sub edx, ecx
    c.ecx = c.edx;  // 0005A350 mov ecx, edx
loc_0005A352:
    ua = c.ecx;
    W32(c.esp + 0x18u, c.ecx);  // 0005A354 mov [esp+0x18], ecx
    if (ua != 0) goto loc_0005A3D3;  // 0005A358 jnz 0x0005A3D3
loc_0005A35A:
    c.ecx = R32(c.esp + 0x50u);  // 0005A35A mov ecx, [esp+0x50]
    c.eax = R32(c.esp + 0x14u);  // 0005A35E mov eax, [esp+0x14]
    Push(c, c.ecx);  // 0005A362 push ecx
    Push(c, c.esi);  // 0005A363 push esi
    Push(c, c.ebx);  // 0005A364 push ebx
    W32(c.ebx + 0x34u, c.eax);  // 0005A365 mov [ebx+0x34], eax
    CallAt(c, 0x0005D8F0, 0x0005A36D);  // 0005A368 call 0x0005D8F0
    c.ecx = R32(c.ebx + 0x30u);  // 0005A36D mov ecx, [ebx+0x30]
    W32(c.esp + 0x5Cu, c.eax);  // 0005A370 mov [esp+0x5C], eax
    c.eax = R32(c.ebx + 0x34u);  // 0005A374 mov eax, [ebx+0x34]
    c.esp = c.esp + 0xCu;  // 0005A377 add esp, 0x0C
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);  // 0005A37C mov [esp+0x14], eax
    W32(c.esp + 0x20u, c.ecx);  // 0005A380 mov [esp+0x20], ecx
    if (ua < ub) {  // 0005A384 jnb 0x0005A38B
        c.ecx = c.ecx - c.eax;  // 0005A386 sub ecx, eax
        c.ecx = c.ecx - 1u;  // 0005A388 dec ecx
        goto loc_0005A390;  // 0005A389 jmp 0x0005A390
    }
    c.ecx = R32(c.ebx + 0x2Cu);  // 0005A38B mov ecx, [ebx+0x2C]
    c.ecx = c.ecx - c.eax;  // 0005A38E sub ecx, eax
loc_0005A390:
    c.edx = R32(c.ebx + 0x2Cu);  // 0005A390 mov edx, [ebx+0x2C]
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x18u, c.ecx);  // 0005A395 mov [esp+0x18], ecx
    W32(c.esp + 0x34u, c.edx);  // 0005A399 mov [esp+0x34], edx
    if (ua != ub) goto loc_0005A3CB;  // 0005A39D jnz 0x0005A3CB
    c.eax = R32(c.ebx + 0x28u);  // 0005A39F mov eax, [ebx+0x28]
    c.edx = R32(c.esp + 0x20u);  // 0005A3A2 mov edx, [esp+0x20]
    ua = c.eax; ub = c.edx;
    if (c.eax != c.edx) {  // 0005A3A8 jz 0x0005A3C7
        W32(c.esp + 0x14u, c.eax);  // 0005A3AA mov [esp+0x14], eax
        if (ua < ub) {  // 0005A3AE jnb 0x0005A3BB
            c.edx = c.edx - c.eax;  // 0005A3B0 sub edx, eax
            c.edx = c.edx - 1u;  // 0005A3B2 dec edx
            c.ecx = c.edx;  // 0005A3B3 mov ecx, edx
            W32(c.esp + 0x18u, c.ecx);  // 0005A3B5 mov [esp+0x18], ecx
            goto loc_0005A3CB;  // 0005A3B9 jmp 0x0005A3CB
        }
        c.ecx = R32(c.esp + 0x34u);  // 0005A3BB mov ecx, [esp+0x34]
        c.ecx = c.ecx - c.eax;  // 0005A3BF sub ecx, eax
        W32(c.esp + 0x18u, c.ecx);  // 0005A3C1 mov [esp+0x18], ecx
        goto loc_0005A3CB;  // 0005A3C5 jmp 0x0005A3CB
    }
    c.eax = R32(c.esp + 0x14u);  // 0005A3C7 mov eax, [esp+0x14]
loc_0005A3CB:
    if (c.ecx == 0) goto loc_0005A988;  // 0005A3CD jz 0x0005A988
loc_0005A3D3:
    c.eax = R32(c.ebx + 0x4u);  // 0005A3D3 mov eax, [ebx+0x04]
    c.edx = R32(c.esp + 0x10u);  // 0005A3D6 mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0x1Cu);  // 0005A3DA mov esi, [esp+0x1C]
    c.edi = R32(c.esp + 0x14u);  // 0005A3DE mov edi, [esp+0x14]
    if (c.eax > c.edx) c.eax = c.edx;  // 0005A3E4 cmovnbe eax, edx
    if (c.eax > c.ecx) c.eax = c.ecx;  // 0005A3E9 cmovnbe eax, ecx
    c.ecx = c.eax;  // 0005A3EC mov ecx, eax
    c.edx = c.ecx;  // 0005A3EE mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 0005A3F0 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 0005A3F3 rep movsd
    c.ecx = c.edx;  // 0005A3F5 mov ecx, edx
    c.edx = R32(c.esp + 0x18u);  // 0005A3F7 mov edx, [esp+0x18]
    c.ecx = c.ecx & 0x3u;  // 0005A3FB and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0005A3FE rep movsb
    c.ecx = R32(c.esp + 0x1Cu);  // 0005A400 mov ecx, [esp+0x1C]
    c.edi = R32(c.esp + 0x10u);  // 0005A404 mov edi, [esp+0x10]
    c.esi = R32(c.esp + 0x14u);  // 0005A408 mov esi, [esp+0x14]
    c.ecx = c.ecx + c.eax;  // 0005A40C add ecx, eax
    W32(c.esp + 0x1Cu, c.ecx);  // 0005A40E mov [esp+0x1C], ecx
    c.ecx = R32(c.ebx + 0x4u);  // 0005A412 mov ecx, [ebx+0x04]
    c.edi = c.edi - c.eax;  // 0005A415 sub edi, eax
    c.esi = c.esi + c.eax;  // 0005A417 add esi, eax
    c.edx = c.edx - c.eax;  // 0005A419 sub edx, eax
    ua = c.ecx; ub = c.eax;
    c.ecx = c.ecx - c.eax;  // 0005A41B sub ecx, eax
    W32(c.esp + 0x50u, 0x0u);  // 0005A41D mov dword ptr [esp+0x50], 0x00
    W32(c.esp + 0x10u, c.edi);  // 0005A425 mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.esi);  // 0005A429 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.edx);  // 0005A42D mov [esp+0x18], edx
    W32(c.ebx + 0x4u, c.ecx);  // 0005A431 mov [ebx+0x04], ecx
    if (ua != ub) goto loc_0005A8CE;  // 0005A434 jnz 0x0005A8CE
loc_0005A43A:
    c.eax = R32(c.ebx + 0x18u);  // 0005A43A mov eax, [ebx+0x18]
    c.eax = 0u - c.eax;  // 0005A43D neg eax
    c.eax = c.eax ? 0xFFFFFFFFu : 0u;  // 0005A43F sbb eax, eax (the borrow of the neg)
    c.eax = c.eax & 0x7u;  // 0005A441 and eax, 0x07
    W32(c.ebx, c.eax);  // 0005A444 mov [ebx], eax
    goto loc_0005A8CE;  // 0005A446 jmp 0x0005A8CE
    if (c.ebp >= 0xEu) goto loc_0005A481;  // 0005A44E jnb 0x0005A481
loc_0005A450:
    c.ecx = R32(c.esp + 0x10u);  // 0005A450 mov ecx, [esp+0x10]
    if (c.ecx == 0) goto loc_0005AA92;  // 0005A456 jz 0x0005AA92
    c.edx = c.ecx;  // 0005A45C mov edx, ecx
    c.edx = c.edx - 1u;  // 0005A45E dec edx
    W32(c.esp + 0x10u, c.edx);  // 0005A45F mov [esp+0x10], edx
    c.edx = uint32_t(R8(c.edi));  // 0005A463 movzx edx, byte ptr [edi]
    c.ecx = c.ebp;  // 0005A466 mov ecx, ebp
    c.edx = c.edx << (c.ecx & 31);  // 0005A468 shl edx, cl
    c.ebp = c.ebp + 0x8u;  // 0005A46A add ebp, 0x08
    W32(c.esp + 0x50u, 0x0u);  // 0005A46D mov dword ptr [esp+0x50], 0x00
    c.eax = c.eax | c.edx;  // 0005A475 or eax, edx
    c.edi = c.edi + 1u;  // 0005A477 inc edi
    ua = c.ebp; ub = 0xEu;
    W32(c.esp + 0x48u, c.eax);  // 0005A47B mov [esp+0x48], eax
    if (ua < ub) goto loc_0005A450;  // 0005A47F jb 0x0005A450
loc_0005A481:
    c.eax = c.eax & 0x3FFFu;  // 0005A481 and eax, 0x3FFF
    c.ecx = c.eax;  // 0005A486 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 0005A488 and ecx, 0x1F
    ua = c.ecx; ub = 0x1Du;
    W32(c.ebx + 0x4u, c.eax);  // 0005A48E mov [ebx+0x04], eax
    if (ua > ub) goto loc_0005A9CA;  // 0005A491 jnbe 0x0005A9CA
    c.eax = c.eax >> 5u;  // 0005A497 shr eax, 0x05
    c.eax = c.eax & 0x1Fu;  // 0005A49A and eax, 0x1F
    if (c.eax > 0x1Du) goto loc_0005A9CA;  // 0005A4A0 jnbe 0x0005A9CA
    c.eax = c.eax + c.ecx * 1 + 0x102u;  // 0005A4A6 lea eax, [eax+ecx*1+0x102]
    c.ecx = R32(c.esi + 0x28u);  // 0005A4AD mov ecx, [esi+0x28]
    Push(c, 0x4u);  // 0005A4B0 push 0x04
    Push(c, c.eax);  // 0005A4B2 push eax
    Push(c, c.ecx);  // 0005A4B3 push ecx
    CallAt(c, R32(c.esi + 0x20u), 0x0005A4B7);  // 0005A4B4 call [esi+0x20]
    c.esp = c.esp + 0xCu;  // 0005A4B7 add esp, 0x0C
    ua = c.eax;
    W32(c.ebx + 0xCu, c.eax);  // 0005A4BC mov [ebx+0x0C], eax
    if (ua == 0) goto loc_0005A9C3;  // 0005A4BF jz 0x0005A9C3
    c.ecx = R32(c.esp + 0x48u);  // 0005A4C5 mov ecx, [esp+0x48]
    c.ecx = c.ecx >> 14u;  // 0005A4C9 shr ecx, 0x0E
    W32(c.esp + 0x48u, c.ecx);  // 0005A4CC mov [esp+0x48], ecx
    c.ebp = c.ebp - 0xEu;  // 0005A4D0 sub ebp, 0x0E
    W32(c.ebx + 0x8u, 0x0u);  // 0005A4D3 mov dword ptr [ebx+0x08], 0x00
    W32(c.ebx, 0x4u);  // 0005A4DA mov dword ptr [ebx], 0x04
    c.eax = c.ecx;  // 0005A4E0 mov eax, ecx
loc_0005A4E2:
    c.edx = R32(c.ebx + 0x4u);  // 0005A4E2 mov edx, [ebx+0x04]
    c.ecx = R32(c.ebx + 0x8u);  // 0005A4E5 mov ecx, [ebx+0x08]
    c.edx = c.edx >> 10u;  // 0005A4E8 shr edx, 0x0A
    c.edx = c.edx + 0x4u;  // 0005A4EB add edx, 0x04
    if (c.ecx >= c.edx) goto loc_0005A569;  // 0005A4F0 jnb 0x0005A569
loc_0005A4F2:
    if (c.ebp >= 0x3u) goto loc_0005A531;  // 0005A4F5 jnb 0x0005A531
    goto loc_0005A500;  // 0005A4F7 jmp 0x0005A500
loc_0005A500:
    c.ecx = R32(c.esp + 0x10u);  // 0005A500 mov ecx, [esp+0x10]
    if (c.ecx == 0) goto loc_0005AA92;  // 0005A506 jz 0x0005AA92
    c.edx = c.ecx;  // 0005A50C mov edx, ecx
    c.edx = c.edx - 1u;  // 0005A50E dec edx
    W32(c.esp + 0x10u, c.edx);  // 0005A50F mov [esp+0x10], edx
    c.edx = uint32_t(R8(c.edi));  // 0005A513 movzx edx, byte ptr [edi]
    c.ecx = c.ebp;  // 0005A516 mov ecx, ebp
    c.edx = c.edx << (c.ecx & 31);  // 0005A518 shl edx, cl
    c.ebp = c.ebp + 0x8u;  // 0005A51A add ebp, 0x08
    W32(c.esp + 0x50u, 0x0u);  // 0005A51D mov dword ptr [esp+0x50], 0x00
    c.eax = c.eax | c.edx;  // 0005A525 or eax, edx
    c.edi = c.edi + 1u;  // 0005A527 inc edi
    ua = c.ebp; ub = 0x3u;
    W32(c.esp + 0x48u, c.eax);  // 0005A52B mov [esp+0x48], eax
    if (ua < ub) goto loc_0005A500;  // 0005A52F jb 0x0005A500
loc_0005A531:
    c.ecx = R32(c.ebx + 0x8u);  // 0005A531 mov ecx, [ebx+0x08]
    c.edx = R32(c.ecx * 4 + 0x7BB308u);  // 0005A534 mov edx, [ecx*4+0x7BB308]
    c.ecx = R32(c.ebx + 0xCu);  // 0005A53B mov ecx, [ebx+0x0C]
    c.eax = c.eax & 0x7u;  // 0005A53E and eax, 0x07
    W32(c.ecx + c.edx * 4, c.eax);  // 0005A541 mov [ecx+edx*4], eax
    c.edx = R32(c.ebx + 0x8u);  // 0005A544 mov edx, [ebx+0x08]
    c.eax = R32(c.esp + 0x48u);  // 0005A547 mov eax, [esp+0x48]
    c.edx = c.edx + 1u;  // 0005A54B inc edx
    W32(c.ebx + 0x8u, c.edx);  // 0005A54C mov [ebx+0x08], edx
    c.edx = R32(c.ebx + 0x4u);  // 0005A54F mov edx, [ebx+0x04]
    c.ecx = R32(c.ebx + 0x8u);  // 0005A552 mov ecx, [ebx+0x08]
    c.edx = c.edx >> 10u;  // 0005A555 shr edx, 0x0A
    c.eax = c.eax >> 3u;  // 0005A558 shr eax, 0x03
    c.edx = c.edx + 0x4u;  // 0005A55B add edx, 0x04
    c.ebp = c.ebp - 0x3u;  // 0005A55E sub ebp, 0x03
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x48u, c.eax);  // 0005A563 mov [esp+0x48], eax
    if (ua < ub) goto loc_0005A4F2;  // 0005A567 jb 0x0005A4F2
loc_0005A569:
    c.ecx = R32(c.ebx + 0x8u);  // 0005A569 mov ecx, [ebx+0x08]
    c.eax = 0x13u;  // 0005A56C mov eax, 0x13
    if (c.ecx >= c.eax) goto loc_0005A5A1;  // 0005A573 jnb 0x0005A5A1
    goto loc_0005A580;  // 0005A575 jmp 0x0005A580
loc_0005A580:
    c.ecx = R32(c.ebx + 0x8u);  // 0005A580 mov ecx, [ebx+0x08]
    c.edx = R32(c.ecx * 4 + 0x7BB308u);  // 0005A583 mov edx, [ecx*4+0x7BB308]
    c.ecx = R32(c.ebx + 0xCu);  // 0005A58A mov ecx, [ebx+0x0C]
    W32(c.ecx + c.edx * 4, 0x0u);  // 0005A58D mov dword ptr [ecx+edx*4], 0x00
    c.edx = R32(c.ebx + 0x8u);  // 0005A594 mov edx, [ebx+0x08]
    c.edx = c.edx + 1u;  // 0005A597 inc edx
    c.ecx = c.edx;  // 0005A598 mov ecx, edx
    ua = c.ecx; ub = c.eax;
    W32(c.ebx + 0x8u, c.edx);  // 0005A59C mov [ebx+0x08], edx
    if (ua < ub) goto loc_0005A580;  // 0005A59F jb 0x0005A580
loc_0005A5A1:
    c.edx = R32(c.ebx + 0x24u);  // 0005A5A1 mov edx, [ebx+0x24]
    Push(c, c.esi);  // 0005A5A4 push esi
    Push(c, c.edx);  // 0005A5A5 push edx
    c.edx = R32(c.ebx + 0xCu);  // 0005A5A6 mov edx, [ebx+0x0C]
    c.ecx = c.ebx + 0x14u;  // 0005A5A9 lea ecx, [ebx+0x14]
    c.eax = c.ebx + 0x10u;  // 0005A5AC lea eax, [ebx+0x10]
    Push(c, c.ecx);  // 0005A5AF push ecx
    Push(c, c.eax);  // 0005A5B0 push eax
    Push(c, c.edx);  // 0005A5B1 push edx
    W32(c.eax, 0x7u);  // 0005A5B2 mov dword ptr [eax], 0x07
    CallAt(c, 0x0005D680, 0x0005A5BD);  // 0005A5B8 call 0x0005D680
    c.esp = c.esp + 0x14u;  // 0005A5BD add esp, 0x14
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0005A5C2 mov [esp+0x18], eax
    if (ua != 0) goto loc_0005AA13;  // 0005A5C6 jnz 0x0005AA13
    W32(c.ebx + 0x8u, c.eax);  // 0005A5CC mov [ebx+0x08], eax
    c.eax = R32(c.esp + 0x48u);  // 0005A5CF mov eax, [esp+0x48]
    W32(c.ebx, 0x5u);  // 0005A5D3 mov dword ptr [ebx], 0x05
loc_0005A5D9:
    c.ecx = R32(c.ebx + 0x4u);  // 0005A5D9 mov ecx, [ebx+0x04]
    c.edx = c.ecx;  // 0005A5DC mov edx, ecx
    c.edx = c.edx >> 5u;  // 0005A5DE shr edx, 0x05
    c.edx = c.edx & 0x1Fu;  // 0005A5E1 and edx, 0x1F
    c.ecx = c.ecx & 0x1Fu;  // 0005A5E4 and ecx, 0x1F
    c.ecx = c.edx + c.ecx * 1 + 0x102u;  // 0005A5E7 lea ecx, [edx+ecx*1+0x102]
    if (R32(c.ebx + 0x8u) >= c.ecx) goto loc_0005A797;  // 0005A5F1 jnb 0x0005A797
    goto loc_0005A600;  // 0005A5F7 jmp 0x0005A600
loc_0005A5F9:
    c.eax = R32(c.esp + 0x48u);  // 0005A5F9 mov eax, [esp+0x48]
    // 0005A5FD lea ecx, [ecx] (filler)
loc_0005A600:
    c.ecx = R32(c.ebx + 0x10u);  // 0005A600 mov ecx, [ebx+0x10]
    if (c.ebp >= c.ecx) goto loc_0005A643;  // 0005A605 jnb 0x0005A643
    goto loc_0005A610;  // 0005A607 jmp 0x0005A610
loc_0005A610:
    c.ecx = R32(c.esp + 0x10u);  // 0005A610 mov ecx, [esp+0x10]
    if (c.ecx == 0) goto loc_0005AA71;  // 0005A616 jz 0x0005AA71
    c.edx = c.ecx;  // 0005A61C mov edx, ecx
    c.edx = c.edx - 1u;  // 0005A61E dec edx
    W32(c.esp + 0x10u, c.edx);  // 0005A61F mov [esp+0x10], edx
    c.edx = uint32_t(R8(c.edi));  // 0005A623 movzx edx, byte ptr [edi]
    c.ecx = c.ebp;  // 0005A626 mov ecx, ebp
    c.edx = c.edx << (c.ecx & 31);  // 0005A628 shl edx, cl
    c.ecx = R32(c.ebx + 0x10u);  // 0005A62A mov ecx, [ebx+0x10]
    c.ebp = c.ebp + 0x8u;  // 0005A62D add ebp, 0x08
    W32(c.esp + 0x50u, 0x0u);  // 0005A630 mov dword ptr [esp+0x50], 0x00
    c.eax = c.eax | c.edx;  // 0005A638 or eax, edx
    c.edi = c.edi + 1u;  // 0005A63A inc edi
    ua = c.ebp; ub = c.ecx;
    W32(c.esp + 0x48u, c.eax);  // 0005A63D mov [esp+0x48], eax
    if (ua < ub) goto loc_0005A610;  // 0005A641 jb 0x0005A610
loc_0005A643:
    c.ecx = R32(c.ecx * 4 + 0x8A1D80u);  // 0005A643 mov ecx, [ecx*4+0x8A1D80]
    c.edx = R32(c.ebx + 0x14u);  // 0005A64A mov edx, [ebx+0x14]
    c.ecx = c.ecx & c.eax;  // 0005A64D and ecx, eax
    c.edx = c.edx + c.ecx * 8;  // 0005A64F lea edx, [edx+ecx*8]
    c.ecx = uint32_t(R8(c.edx + 0x1u));  // 0005A652 movzx ecx, byte ptr [edx+0x01]
    c.edx = R32(c.edx + 0x4u);  // 0005A656 mov edx, [edx+0x04]
    ua = c.edx; ub = 0x10u;
    W32(c.esp + 0x18u, c.ecx);  // 0005A65C mov [esp+0x18], ecx
    W32(c.esp + 0x38u, c.edx);  // 0005A660 mov [esp+0x38], edx
    if (ua < ub) {  // 0005A664 jnb 0x0005A67F
        c.eax = c.eax >> (c.ecx & 31);  // 0005A666 shr eax, cl
        c.ebp = c.ebp - c.ecx;  // 0005A668 sub ebp, ecx
        c.ecx = R32(c.ebx + 0xCu);  // 0005A66A mov ecx, [ebx+0x0C]
        W32(c.esp + 0x48u, c.eax);  // 0005A66D mov [esp+0x48], eax
        c.eax = R32(c.ebx + 0x8u);  // 0005A671 mov eax, [ebx+0x08]
        W32(c.ecx + c.eax * 4, c.edx);  // 0005A674 mov [ecx+eax*4], edx
        W32(c.ebx + 0x8u, R32(c.ebx + 0x8u) + 1u);  // 0005A677 inc [ebx+0x08]
        goto loc_0005A779;  // 0005A67A jmp 0x0005A779
    }
    if (c.edx == 0x12u) {  // 0005A682 jnz 0x0005A68E
        W32(c.esp + 0x20u, 0x7u);  // 0005A684 mov dword ptr [esp+0x20], 0x07
        goto loc_0005A695;  // 0005A68C jmp 0x0005A695
    }
    c.ecx = c.edx - 0xEu;  // 0005A68E lea ecx, [edx-0x0E]
    W32(c.esp + 0x20u, c.ecx);  // 0005A691 mov [esp+0x20], ecx
loc_0005A695:
    c.ecx = 0u;  // 0005A695 xor ecx, ecx
    ua = c.edx; ub = 0x12u;
    c.edx = R32(c.esp + 0x20u);  // 0005A69A mov edx, [esp+0x20]
    SetLow8(c.ecx, (ua == ub) ? 1u : 0u);  // 0005A69E setz cl
    c.ecx = c.ecx * 8 + 0x3u;  // 0005A6A1 lea ecx, [ecx*8+0x03]
    W32(c.esp + 0x1Cu, c.ecx);  // 0005A6A8 mov [esp+0x1C], ecx
    c.ecx = R32(c.esp + 0x18u);  // 0005A6AC mov ecx, [esp+0x18]
    c.ecx = c.ecx + c.edx;  // 0005A6B0 add ecx, edx
    ua = c.ebp; ub = c.ecx;
    W32(c.esp + 0x34u, c.ecx);  // 0005A6B4 mov [esp+0x34], ecx
    if (ua >= ub) goto loc_0005A6F4;  // 0005A6B8 jnb 0x0005A6F4
    // 0005A6BA lea ebx, [ebx] (filler)
loc_0005A6C0:
    c.ecx = R32(c.esp + 0x10u);  // 0005A6C0 mov ecx, [esp+0x10]
    if (c.ecx == 0) goto loc_0005AA92;  // 0005A6C6 jz 0x0005AA92
    c.edx = c.ecx;  // 0005A6CC mov edx, ecx
    c.edx = c.edx - 1u;  // 0005A6CE dec edx
    W32(c.esp + 0x10u, c.edx);  // 0005A6CF mov [esp+0x10], edx
    c.edx = uint32_t(R8(c.edi));  // 0005A6D3 movzx edx, byte ptr [edi]
    c.ecx = c.ebp;  // 0005A6D6 mov ecx, ebp
    c.edx = c.edx << (c.ecx & 31);  // 0005A6D8 shl edx, cl
    c.ecx = R32(c.esp + 0x34u);  // 0005A6DA mov ecx, [esp+0x34]
    c.ebp = c.ebp + 0x8u;  // 0005A6DE add ebp, 0x08
    W32(c.esp + 0x50u, 0x0u);  // 0005A6E1 mov dword ptr [esp+0x50], 0x00
    c.eax = c.eax | c.edx;  // 0005A6E9 or eax, edx
    c.edi = c.edi + 1u;  // 0005A6EB inc edi
    ua = c.ebp; ub = c.ecx;
    W32(c.esp + 0x48u, c.eax);  // 0005A6EE mov [esp+0x48], eax
    if (ua < ub) goto loc_0005A6C0;  // 0005A6F2 jb 0x0005A6C0
loc_0005A6F4:
    c.ecx = R32(c.esp + 0x18u);  // 0005A6F4 mov ecx, [esp+0x18]
    c.eax = c.eax >> (c.ecx & 31);  // 0005A6F8 shr eax, cl
    c.ecx = R32(c.esp + 0x20u);  // 0005A6FA mov ecx, [esp+0x20]
    c.edx = R32(c.ecx * 4 + 0x8A1D80u);  // 0005A6FE mov edx, [ecx*4+0x8A1D80]
    c.ecx = R32(c.esp + 0x1Cu);  // 0005A705 mov ecx, [esp+0x1C]
    c.edx = c.edx & c.eax;  // 0005A709 and edx, eax
    c.ecx = c.ecx + c.edx;  // 0005A70B add ecx, edx
    W32(c.esp + 0x1Cu, c.ecx);  // 0005A70D mov [esp+0x1C], ecx
    c.ecx = R32(c.esp + 0x20u);  // 0005A711 mov ecx, [esp+0x20]
    c.eax = c.eax >> (c.ecx & 31);  // 0005A715 shr eax, cl
    W32(c.esp + 0x48u, c.eax);  // 0005A717 mov [esp+0x48], eax
    c.eax = R32(c.esp + 0x18u);  // 0005A71B mov eax, [esp+0x18]
    c.ecx = c.ecx + c.eax;  // 0005A71F add ecx, eax
    c.eax = R32(c.ebx + 0x4u);  // 0005A721 mov eax, [ebx+0x04]
    c.edx = c.eax;  // 0005A724 mov edx, eax
    c.edx = c.edx >> 5u;  // 0005A726 shr edx, 0x05
    c.edx = c.edx & 0x1Fu;  // 0005A729 and edx, 0x1F
    c.eax = c.eax & 0x1Fu;  // 0005A72C and eax, 0x1F
    c.eax = c.edx + c.eax * 1 + 0x102u;  // 0005A72F lea eax, [edx+eax*1+0x102]
    c.edx = R32(c.esp + 0x1Cu);  // 0005A736 mov edx, [esp+0x1C]
    c.ebp = c.ebp - c.ecx;  // 0005A73A sub ebp, ecx
    c.ecx = R32(c.ebx + 0x8u);  // 0005A73C mov ecx, [ebx+0x08]
    c.edx = c.edx + c.ecx;  // 0005A73F add edx, ecx
    if (c.edx > c.eax) goto loc_0005AAD1;  // 0005A743 jnbe 0x0005AAD1
    if (R32(c.esp + 0x38u) == 0x10u) {  // 0005A74E jnz 0x0005A762
        if (c.ecx < 0x1u) goto loc_0005AAD1;  // 0005A753 jb 0x0005AAD1
        c.eax = R32(c.ebx + 0xCu);  // 0005A759 mov eax, [ebx+0x0C]
        c.eax = R32(c.eax + c.ecx * 4 - 0x4u);  // 0005A75C mov eax, [eax+ecx*4-0x04]
        goto loc_0005A764;  // 0005A760 jmp 0x0005A764
    }
    c.eax = 0u;  // 0005A762 xor eax, eax
loc_0005A764:
    c.edx = R32(c.ebx + 0xCu);  // 0005A764 mov edx, [ebx+0x0C]
    W32(c.edx + c.ecx * 4, c.eax);  // 0005A767 mov [edx+ecx*4], eax
    c.edx = R32(c.esp + 0x1Cu);  // 0005A76A mov edx, [esp+0x1C]
    c.ecx = c.ecx + 1u;  // 0005A76E inc ecx
    c.edx = c.edx - 1u;  // 0005A76F dec edx
    ua = c.edx;
    W32(c.esp + 0x1Cu, c.edx);  // 0005A770 mov [esp+0x1C], edx
    if (ua != 0) goto loc_0005A764;  // 0005A774 jnz 0x0005A764
    W32(c.ebx + 0x8u, c.ecx);  // 0005A776 mov [ebx+0x08], ecx
loc_0005A779:
    c.eax = R32(c.ebx + 0x4u);  // 0005A779 mov eax, [ebx+0x04]
    c.ecx = c.eax;  // 0005A77C mov ecx, eax
    c.ecx = c.ecx >> 5u;  // 0005A77E shr ecx, 0x05
    c.eax = c.eax & 0x1Fu;  // 0005A781 and eax, 0x1F
    c.ecx = c.ecx & 0x1Fu;  // 0005A784 and ecx, 0x1F
    c.edx = c.ecx + c.eax * 1 + 0x102u;  // 0005A787 lea edx, [ecx+eax*1+0x102]
    if (R32(c.ebx + 0x8u) < c.edx) goto loc_0005A5F9;  // 0005A791 jb 0x0005A5F9
loc_0005A797:
    c.ecx = R32(c.ebx + 0x24u);  // 0005A797 mov ecx, [ebx+0x24]
    c.eax = R32(c.ebx + 0x4u);  // 0005A79A mov eax, [ebx+0x04]
    Push(c, c.esi);  // 0005A79D push esi
    Push(c, c.ecx);  // 0005A79E push ecx
    c.edx = c.esp + 0x44u;  // 0005A79F lea edx, [esp+0x44]
    Push(c, c.edx);  // 0005A7A3 push edx
    c.ecx = c.esp + 0x4Cu;  // 0005A7A4 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0005A7A8 push ecx
    c.edx = c.esp + 0x30u;  // 0005A7A9 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0005A7AD push edx
    c.edx = R32(c.ebx + 0xCu);  // 0005A7AE mov edx, [ebx+0x0C]
    c.ecx = c.esp + 0x30u;  // 0005A7B1 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0005A7B5 push ecx
    c.ecx = c.eax;  // 0005A7B6 mov ecx, eax
    c.ecx = c.ecx >> 5u;  // 0005A7B8 shr ecx, 0x05
    c.ecx = c.ecx & 0x1Fu;  // 0005A7BB and ecx, 0x1F
    Push(c, c.edx);  // 0005A7BE push edx
    c.ecx = c.ecx + 1u;  // 0005A7BF inc ecx
    c.eax = c.eax & 0x1Fu;  // 0005A7C0 and eax, 0x1F
    Push(c, c.ecx);  // 0005A7C3 push ecx
    c.eax = c.eax + 0x101u;  // 0005A7C4 add eax, 0x101
    Push(c, c.eax);  // 0005A7C9 push eax
    W32(c.ebx + 0x14u, 0x0u);  // 0005A7CA mov dword ptr [ebx+0x14], 0x00
    W32(c.esp + 0x40u, 0x9u);  // 0005A7D1 mov dword ptr [esp+0x40], 0x09
    W32(c.esp + 0x44u, 0x6u);  // 0005A7D9 mov dword ptr [esp+0x44], 0x06
    CallAt(c, 0x0005D730, 0x0005A7E6);  // 0005A7E1 call 0x0005D730
    c.esp = c.esp + 0x24u;  // 0005A7E6 add esp, 0x24
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0005A7EB mov [esp+0x18], eax
    if (ua != 0) goto loc_0005AB25;  // 0005A7EF jnz 0x0005AB25
    c.edx = R32(c.esp + 0x3Cu);  // 0005A7F5 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 0005A7F9 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x20u);  // 0005A7FD mov ecx, [esp+0x20]
    Push(c, c.esi);  // 0005A801 push esi
    Push(c, c.edx);  // 0005A802 push edx
    c.edx = R32(c.esp + 0x24u);  // 0005A803 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0005A807 push eax
    Push(c, c.ecx);  // 0005A808 push ecx
    Push(c, c.edx);  // 0005A809 push edx
    CallAt(c, 0x0005CA10, 0x0005A80F);  // 0005A80A call 0x0005CA10
    c.esp = c.esp + 0x14u;  // 0005A80F add esp, 0x14
    if (c.eax == 0) goto loc_0005AB7F;  // 0005A814 jz 0x0005AB7F
    W32(c.ebx + 0x4u, c.eax);  // 0005A81A mov [ebx+0x04], eax
    c.eax = R32(c.ebx + 0xCu);  // 0005A81D mov eax, [ebx+0x0C]
    c.ecx = R32(c.esi + 0x28u);  // 0005A820 mov ecx, [esi+0x28]
    Push(c, c.eax);  // 0005A823 push eax
    Push(c, c.ecx);  // 0005A824 push ecx
    CallAt(c, R32(c.esi + 0x24u), 0x0005A828);  // 0005A825 call [esi+0x24]
    c.esp = c.esp + 0x8u;  // 0005A828 add esp, 0x08
    W32(c.ebx, 0x6u);  // 0005A82B mov dword ptr [ebx], 0x06
loc_0005A831:
    c.edx = R32(c.esp + 0x48u);  // 0005A831 mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x10u);  // 0005A835 mov eax, [esp+0x10]
    W32(c.ebx + 0x20u, c.edx);  // 0005A839 mov [ebx+0x20], edx
    W32(c.ebx + 0x1Cu, c.ebp);  // 0005A83C mov [ebx+0x1C], ebp
    c.ebp = R32(c.esi);  // 0005A83F mov ebp, [esi]
    c.edx = R32(c.esi + 0x8u);  // 0005A841 mov edx, [esi+0x08]
    W32(c.esi + 0x4u, c.eax);  // 0005A844 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x50u);  // 0005A847 mov eax, [esp+0x50]
    c.ecx = c.edi;  // 0005A84B mov ecx, edi
    c.ecx = c.ecx - c.ebp;  // 0005A84D sub ecx, ebp
    c.edx = c.edx + c.ecx;  // 0005A84F add edx, ecx
    Push(c, c.eax);  // 0005A851 push eax
    W32(c.esi + 0x8u, c.edx);  // 0005A852 mov [esi+0x08], edx
    c.edx = R32(c.esp + 0x18u);  // 0005A855 mov edx, [esp+0x18]
    Push(c, c.esi);  // 0005A859 push esi
    W32(c.esi, c.edi);  // 0005A85A mov [esi], edi
    Push(c, c.ebx);  // 0005A85C push ebx
    W32(c.ebx + 0x34u, c.edx);  // 0005A85D mov [ebx+0x34], edx
    CallAt(c, 0x0005CA50, 0x0005A865);  // 0005A860 call 0x0005CA50
    c.esp = c.esp + 0xCu;  // 0005A865 add esp, 0x0C
    if (c.eax != 0x1u) goto loc_0005AABE;  // 0005A86B jnz 0x0005AABE
    c.ecx = R32(c.ebx + 0x4u);  // 0005A871 mov ecx, [ebx+0x04]
    Push(c, c.esi);  // 0005A874 push esi
    Push(c, c.ecx);  // 0005A875 push ecx
    W32(c.esp + 0x58u, 0x0u);  // 0005A876 mov dword ptr [esp+0x58], 0x00
    CallAt(c, 0x0005D170, 0x0005A883);  // 0005A87E call 0x0005D170
    c.eax = R32(c.ebx + 0x20u);  // 0005A883 mov eax, [ebx+0x20]
    c.ecx = R32(c.ebx + 0x34u);  // 0005A886 mov ecx, [ebx+0x34]
    c.edi = R32(c.esi);  // 0005A889 mov edi, [esi]
    c.edx = R32(c.esi + 0x4u);  // 0005A88B mov edx, [esi+0x04]
    c.ebp = R32(c.ebx + 0x1Cu);  // 0005A88E mov ebp, [ebx+0x1C]
    W32(c.esp + 0x50u, c.eax);  // 0005A891 mov [esp+0x50], eax
    c.eax = R32(c.ebx + 0x30u);  // 0005A895 mov eax, [ebx+0x30]
    c.esp = c.esp + 0x8u;  // 0005A898 add esp, 0x08
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x1Cu, c.edi);  // 0005A89D mov [esp+0x1C], edi
    W32(c.esp + 0x10u, c.edx);  // 0005A8A1 mov [esp+0x10], edx
    W32(c.esp + 0x14u, c.ecx);  // 0005A8A5 mov [esp+0x14], ecx
    if (ua < ub) {  // 0005A8A9 jnb 0x0005A8B2
        c.edx = c.ecx;  // 0005A8AB mov edx, ecx
        c.eax = c.eax - c.edx;  // 0005A8AD sub eax, edx
        c.eax = c.eax - 1u;  // 0005A8AF dec eax
        goto loc_0005A8B9;  // 0005A8B0 jmp 0x0005A8B9
    }
    c.eax = R32(c.ebx + 0x2Cu);  // 0005A8B2 mov eax, [ebx+0x2C]
    c.eax = c.eax - R32(c.esp + 0x14u);  // 0005A8B5 sub eax, [esp+0x14]
loc_0005A8B9:
    W32(c.esp + 0x18u, c.eax);  // 0005A8B9 mov [esp+0x18], eax
    c.eax = R32(c.ebx + 0x18u);  // 0005A8BD mov eax, [ebx+0x18]
    if (c.eax != 0) goto loc_0005ABBB;  // 0005A8C2 jnz 0x0005ABBB
    W32(c.ebx, 0x0u);  // 0005A8C8 mov dword ptr [ebx], 0x00
loc_0005A8CE:
    c.edx = R32(c.ebx);  // 0005A8CE mov edx, [ebx]
    ua = c.edx; ub = 0x9u;
    c.esi = R32(c.esp + 0x4Cu);  // 0005A8D3 mov esi, [esp+0x4C]
    c.edi = R32(c.esp + 0x1Cu);  // 0005A8D7 mov edi, [esp+0x1C]
    if (ua <= ub) goto loc_0005A1B5;  // 0005A8DB jbe 0x0005A1B5
    goto loc_0005A179;  // 0005A8E1 jmp 0x0005A179
loc_0005A8E6:
    c.ecx = R32(c.esp + 0x48u);  // 0005A8E6 mov ecx, [esp+0x48]
    W32(c.ebx + 0x20u, c.ecx);  // 0005A8EA mov [ebx+0x20], ecx
    W32(c.ebx + 0x1Cu, c.ebp);  // 0005A8ED mov [ebx+0x1C], ebp
    c.ecx = R32(c.esi);  // 0005A8F0 mov ecx, [esi]
    c.eax = R32(c.esi + 0x8u);  // 0005A8F2 mov eax, [esi+0x08]
    c.edx = c.edi;  // 0005A8F5 mov edx, edi
    c.edx = c.edx - c.ecx;  // 0005A8F7 sub edx, ecx
    c.ecx = R32(c.esp + 0x50u);  // 0005A8F9 mov ecx, [esp+0x50]
    c.eax = c.eax + c.edx;  // 0005A8FD add eax, edx
    Push(c, c.ecx);  // 0005A8FF push ecx
    W32(c.esi + 0x8u, c.eax);  // 0005A900 mov [esi+0x08], eax
    c.eax = R32(c.esp + 0x18u);  // 0005A903 mov eax, [esp+0x18]
    Push(c, c.esi);  // 0005A907 push esi
    W32(c.esi + 0x4u, 0x0u);  // 0005A908 mov dword ptr [esi+0x04], 0x00
    W32(c.esi, c.edi);  // 0005A90F mov [esi], edi
    Push(c, c.ebx);  // 0005A911 push ebx
    W32(c.ebx + 0x34u, c.eax);  // 0005A912 mov [ebx+0x34], eax
    CallAt(c, 0x0005D8F0, 0x0005A91A);  // 0005A915 call 0x0005D8F0
    c.esp = c.esp + 0xCu;  // 0005A91A add esp, 0x0C
    c.edi = Pop(c);  // 0005A91D pop edi
    c.esi = Pop(c);  // 0005A91E pop esi
    c.ebp = Pop(c);  // 0005A91F pop ebp
    c.ebx = Pop(c);  // 0005A920 pop ebx
    c.esp = c.esp + 0x34u;  // 0005A921 add esp, 0x34
    return Ret(c);  // 0005A924 ret
loc_0005A925:
    c.eax = R32(c.esp + 0x48u);  // 0005A925 mov eax, [esp+0x48]
    W32(c.ebx, 0x9u);  // 0005A929 mov dword ptr [ebx], 0x09
    c.eax = c.eax >> 3u;  // 0005A92F shr eax, 0x03
    W32(c.esi + 0x18u, 0x7BB3B4u);  // 0005A932 mov dword ptr [esi+0x18], 0x7BB3B4
    W32(c.ebx + 0x20u, c.eax);  // 0005A939 mov [ebx+0x20], eax
    c.eax = R32(c.esp + 0x10u);  // 0005A93C mov eax, [esp+0x10]
    c.ebp = c.ebp + 0xFFFFFFFDu;  // 0005A940 add ebp, 0xFFFFFFFD
    W32(c.ebx + 0x1Cu, c.ebp);  // 0005A943 mov [ebx+0x1C], ebp
    c.edx = R32(c.esi);  // 0005A946 mov edx, [esi]
    W32(c.esi + 0x4u, c.eax);  // 0005A948 mov [esi+0x04], eax
    c.eax = R32(c.esi + 0x8u);  // 0005A94B mov eax, [esi+0x08]
    c.ecx = c.edi;  // 0005A94E mov ecx, edi
    c.ecx = c.ecx - c.edx;  // 0005A950 sub ecx, edx
    c.edx = R32(c.esp + 0x14u);  // 0005A952 mov edx, [esp+0x14]
    Push(c, 0xFFFFFFFDu);  // 0005A956 push 0xFFFFFFFD
    c.eax = c.eax + c.ecx;  // 0005A958 add eax, ecx
    Push(c, c.esi);  // 0005A95A push esi
    W32(c.esi + 0x8u, c.eax);  // 0005A95B mov [esi+0x08], eax
    W32(c.esi, c.edi);  // 0005A95E mov [esi], edi
    Push(c, c.ebx);  // 0005A960 push ebx
    W32(c.ebx + 0x34u, c.edx);  // 0005A961 mov [ebx+0x34], edx
    CallAt(c, 0x0005D8F0, 0x0005A969);  // 0005A964 call 0x0005D8F0
    c.esp = c.esp + 0xCu;  // 0005A969 add esp, 0x0C
    c.edi = Pop(c);  // 0005A96C pop edi
    c.esi = Pop(c);  // 0005A96D pop esi
    c.ebp = Pop(c);  // 0005A96E pop ebp
    c.ebx = Pop(c);  // 0005A96F pop ebx
    c.esp = c.esp + 0x34u;  // 0005A970 add esp, 0x34
    return Ret(c);  // 0005A973 ret
loc_0005A974:
    W32(c.ebx, 0x9u);  // 0005A974 mov dword ptr [ebx], 0x09
    W32(c.esi + 0x18u, 0x7BB394u);  // 0005A97A mov dword ptr [esi+0x18], 0x7BB394
    Push(c, 0xFFFFFFFDu);  // 0005A981 push 0xFFFFFFFD
    goto loc_0005A17B;  // 0005A983 jmp 0x0005A17B
loc_0005A988:
    c.ecx = R32(c.esp + 0x48u);  // 0005A988 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x10u);  // 0005A98C mov edx, [esp+0x10]
    W32(c.ebx + 0x20u, c.ecx);  // 0005A990 mov [ebx+0x20], ecx
    W32(c.ebx + 0x1Cu, c.ebp);  // 0005A993 mov [ebx+0x1C], ebp
    c.ebp = R32(c.esi);  // 0005A996 mov ebp, [esi]
    W32(c.esi + 0x4u, c.edx);  // 0005A998 mov [esi+0x04], edx
    c.edx = R32(c.esi + 0x8u);  // 0005A99B mov edx, [esi+0x08]
    c.ecx = c.edi;  // 0005A99E mov ecx, edi
    c.ecx = c.ecx - c.ebp;  // 0005A9A0 sub ecx, ebp
    c.edx = c.edx + c.ecx;  // 0005A9A2 add edx, ecx
    W32(c.esi + 0x8u, c.edx);  // 0005A9A4 mov [esi+0x08], edx
    c.edx = R32(c.esp + 0x50u);  // 0005A9A7 mov edx, [esp+0x50]
    Push(c, c.edx);  // 0005A9AB push edx
    Push(c, c.esi);  // 0005A9AC push esi
    W32(c.esi, c.edi);  // 0005A9AD mov [esi], edi
    Push(c, c.ebx);  // 0005A9AF push ebx
    W32(c.ebx + 0x34u, c.eax);  // 0005A9B0 mov [ebx+0x34], eax
    CallAt(c, 0x0005D8F0, 0x0005A9B8);  // 0005A9B3 call 0x0005D8F0
    c.esp = c.esp + 0xCu;  // 0005A9B8 add esp, 0x0C
    c.edi = Pop(c);  // 0005A9BB pop edi
    c.esi = Pop(c);  // 0005A9BC pop esi
    c.ebp = Pop(c);  // 0005A9BD pop ebp
    c.ebx = Pop(c);  // 0005A9BE pop ebx
    c.esp = c.esp + 0x34u;  // 0005A9BF add esp, 0x34
    return Ret(c);  // 0005A9C2 ret
loc_0005A9C3:
    Push(c, 0xFFFFFFFCu);  // 0005A9C3 push 0xFFFFFFFC
    goto loc_0005A17B;  // 0005A9C5 jmp 0x0005A17B
loc_0005A9CA:
    c.edx = R32(c.esp + 0x48u);  // 0005A9CA mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x10u);  // 0005A9CE mov eax, [esp+0x10]
    W32(c.ebx, 0x9u);  // 0005A9D2 mov dword ptr [ebx], 0x09
    W32(c.esi + 0x18u, 0x7BB370u);  // 0005A9D8 mov dword ptr [esi+0x18], 0x7BB370
    W32(c.ebx + 0x20u, c.edx);  // 0005A9DF mov [ebx+0x20], edx
    W32(c.ebx + 0x1Cu, c.ebp);  // 0005A9E2 mov [ebx+0x1C], ebp
    c.edx = R32(c.esi);  // 0005A9E5 mov edx, [esi]
    W32(c.esi + 0x4u, c.eax);  // 0005A9E7 mov [esi+0x04], eax
    c.eax = R32(c.esi + 0x8u);  // 0005A9EA mov eax, [esi+0x08]
    c.ecx = c.edi;  // 0005A9ED mov ecx, edi
    c.ecx = c.ecx - c.edx;  // 0005A9EF sub ecx, edx
    c.edx = R32(c.esp + 0x14u);  // 0005A9F1 mov edx, [esp+0x14]
    Push(c, 0xFFFFFFFDu);  // 0005A9F5 push 0xFFFFFFFD
    c.eax = c.eax + c.ecx;  // 0005A9F7 add eax, ecx
    Push(c, c.esi);  // 0005A9F9 push esi
    W32(c.esi + 0x8u, c.eax);  // 0005A9FA mov [esi+0x08], eax
    W32(c.esi, c.edi);  // 0005A9FD mov [esi], edi
    Push(c, c.ebx);  // 0005A9FF push ebx
    W32(c.ebx + 0x34u, c.edx);  // 0005AA00 mov [ebx+0x34], edx
    CallAt(c, 0x0005D8F0, 0x0005AA08);  // 0005AA03 call 0x0005D8F0
    c.esp = c.esp + 0xCu;  // 0005AA08 add esp, 0x0C
    c.edi = Pop(c);  // 0005AA0B pop edi
    c.esi = Pop(c);  // 0005AA0C pop esi
    c.ebp = Pop(c);  // 0005AA0D pop ebp
    c.ebx = Pop(c);  // 0005AA0E pop ebx
    c.esp = c.esp + 0x34u;  // 0005AA0F add esp, 0x34
    return Ret(c);  // 0005AA12 ret
loc_0005AA13:
    if (R32(c.esp + 0x18u) != 0xFFFFFFFDu) goto loc_0005AB40;  // 0005AA18 jnz 0x0005AB40
    c.ecx = R32(c.ebx + 0xCu);  // 0005AA1E mov ecx, [ebx+0x0C]
    c.edx = R32(c.esi + 0x28u);  // 0005AA21 mov edx, [esi+0x28]
    Push(c, c.ecx);  // 0005AA24 push ecx
    Push(c, c.edx);  // 0005AA25 push edx
    CallAt(c, R32(c.esi + 0x24u), 0x0005AA29);  // 0005AA26 call [esi+0x24]
    c.eax = R32(c.esp + 0x50u);  // 0005AA29 mov eax, [esp+0x50]
    c.ecx = R32(c.esp + 0x18u);  // 0005AA2D mov ecx, [esp+0x18]
    W32(c.ebx + 0x20u, c.eax);  // 0005AA31 mov [ebx+0x20], eax
    W32(c.ebx, 0x9u);  // 0005AA34 mov dword ptr [ebx], 0x09
    W32(c.ebx + 0x1Cu, c.ebp);  // 0005AA3A mov [ebx+0x1C], ebp
    c.eax = R32(c.esi + 0x8u);  // 0005AA3D mov eax, [esi+0x08]
    W32(c.esi + 0x4u, c.ecx);  // 0005AA40 mov [esi+0x04], ecx
    c.ecx = R32(c.esi);  // 0005AA43 mov ecx, [esi]
    c.edx = c.edi;  // 0005AA45 mov edx, edi
    c.edx = c.edx - c.ecx;  // 0005AA47 sub edx, ecx
    c.ecx = R32(c.esp + 0x20u);  // 0005AA49 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0005AA4D add esp, 0x08
    c.eax = c.eax + c.edx;  // 0005AA50 add eax, edx
    Push(c, c.ecx);  // 0005AA52 push ecx
    W32(c.esi + 0x8u, c.eax);  // 0005AA53 mov [esi+0x08], eax
    c.eax = R32(c.esp + 0x18u);  // 0005AA56 mov eax, [esp+0x18]
    Push(c, c.esi);  // 0005AA5A push esi
    W32(c.esi, c.edi);  // 0005AA5B mov [esi], edi
    Push(c, c.ebx);  // 0005AA5D push ebx
    W32(c.ebx + 0x34u, c.eax);  // 0005AA5E mov [ebx+0x34], eax
    CallAt(c, 0x0005D8F0, 0x0005AA66);  // 0005AA61 call 0x0005D8F0
    c.esp = c.esp + 0xCu;  // 0005AA66 add esp, 0x0C
    c.edi = Pop(c);  // 0005AA69 pop edi
    c.esi = Pop(c);  // 0005AA6A pop esi
    c.ebp = Pop(c);  // 0005AA6B pop ebp
    c.ebx = Pop(c);  // 0005AA6C pop ebx
    c.esp = c.esp + 0x34u;  // 0005AA6D add esp, 0x34
    return Ret(c);  // 0005AA70 ret
loc_0005AA71:
    c.edx = R32(c.esp + 0x48u);  // 0005AA71 mov edx, [esp+0x48]
    W32(c.ebx + 0x20u, c.edx);  // 0005AA75 mov [ebx+0x20], edx
    W32(c.ebx + 0x1Cu, c.ebp);  // 0005AA78 mov [ebx+0x1C], ebp
    c.edx = R32(c.esi);  // 0005AA7B mov edx, [esi]
    c.eax = c.edi;  // 0005AA7D mov eax, edi
    c.eax = c.eax - c.edx;  // 0005AA7F sub eax, edx
    c.edx = R32(c.esp + 0x50u);  // 0005AA81 mov edx, [esp+0x50]
    W32(c.esi + 0x4u, 0x0u);  // 0005AA85 mov dword ptr [esi+0x04], 0x00
    Push(c, c.edx);  // 0005AA8C push edx
    goto loc_0005A192;  // 0005AA8D jmp 0x0005A192
loc_0005AA92:
    c.eax = R32(c.esp + 0x48u);  // 0005AA92 mov eax, [esp+0x48]
    W32(c.ebx + 0x20u, c.eax);  // 0005AA96 mov [ebx+0x20], eax
    W32(c.ebx + 0x1Cu, c.ebp);  // 0005AA99 mov [ebx+0x1C], ebp
    c.edx = R32(c.esi);  // 0005AA9C mov edx, [esi]
    c.eax = R32(c.esi + 0x8u);  // 0005AA9E mov eax, [esi+0x08]
    c.ecx = c.edi;  // 0005AAA1 mov ecx, edi
    c.ecx = c.ecx - c.edx;  // 0005AAA3 sub ecx, edx
    c.edx = R32(c.esp + 0x14u);  // 0005AAA5 mov edx, [esp+0x14]
    c.eax = c.eax + c.ecx;  // 0005AAA9 add eax, ecx
    W32(c.esi + 0x8u, c.eax);  // 0005AAAB mov [esi+0x08], eax
    c.eax = R32(c.esp + 0x50u);  // 0005AAAE mov eax, [esp+0x50]
    W32(c.esi + 0x4u, 0x0u);  // 0005AAB2 mov dword ptr [esi+0x04], 0x00
    W32(c.esi, c.edi);  // 0005AAB9 mov [esi], edi
    W32(c.ebx + 0x34u, c.edx);  // 0005AABB mov [ebx+0x34], edx
loc_0005AABE:
    Push(c, c.eax);  // 0005AABE push eax
    Push(c, c.esi);  // 0005AABF push esi
    Push(c, c.ebx);  // 0005AAC0 push ebx
    CallAt(c, 0x0005D8F0, 0x0005AAC6);  // 0005AAC1 call 0x0005D8F0
    c.esp = c.esp + 0xCu;  // 0005AAC6 add esp, 0x0C
    c.edi = Pop(c);  // 0005AAC9 pop edi
    c.esi = Pop(c);  // 0005AACA pop esi
    c.ebp = Pop(c);  // 0005AACB pop ebp
    c.ebx = Pop(c);  // 0005AACC pop ebx
    c.esp = c.esp + 0x34u;  // 0005AACD add esp, 0x34
    return Ret(c);  // 0005AAD0 ret
loc_0005AAD1:
    c.ecx = R32(c.ebx + 0xCu);  // 0005AAD1 mov ecx, [ebx+0x0C]
    c.edx = R32(c.esi + 0x28u);  // 0005AAD4 mov edx, [esi+0x28]
    Push(c, c.ecx);  // 0005AAD7 push ecx
    Push(c, c.edx);  // 0005AAD8 push edx
    CallAt(c, R32(c.esi + 0x24u), 0x0005AADC);  // 0005AAD9 call [esi+0x24]
    c.eax = R32(c.esp + 0x50u);  // 0005AADC mov eax, [esp+0x50]
    c.ecx = R32(c.esp + 0x18u);  // 0005AAE0 mov ecx, [esp+0x18]
    W32(c.ebx, 0x9u);  // 0005AAE4 mov dword ptr [ebx], 0x09
    W32(c.esi + 0x18u, 0x7BB354u);  // 0005AAEA mov dword ptr [esi+0x18], 0x7BB354
    W32(c.ebx + 0x20u, c.eax);  // 0005AAF1 mov [ebx+0x20], eax
    W32(c.ebx + 0x1Cu, c.ebp);  // 0005AAF4 mov [ebx+0x1C], ebp
    c.eax = R32(c.esi + 0x8u);  // 0005AAF7 mov eax, [esi+0x08]
    W32(c.esi + 0x4u, c.ecx);  // 0005AAFA mov [esi+0x04], ecx
    c.ecx = R32(c.esi);  // 0005AAFD mov ecx, [esi]
    c.edx = c.edi;  // 0005AAFF mov edx, edi
    c.edx = c.edx - c.ecx;  // 0005AB01 sub edx, ecx
    c.eax = c.eax + c.edx;  // 0005AB03 add eax, edx
    Push(c, 0xFFFFFFFDu);  // 0005AB05 push 0xFFFFFFFD
    W32(c.esi + 0x8u, c.eax);  // 0005AB07 mov [esi+0x08], eax
    c.eax = R32(c.esp + 0x20u);  // 0005AB0A mov eax, [esp+0x20]
    Push(c, c.esi);  // 0005AB0E push esi
    W32(c.esi, c.edi);  // 0005AB0F mov [esi], edi
    Push(c, c.ebx);  // 0005AB11 push ebx
    W32(c.ebx + 0x34u, c.eax);  // 0005AB12 mov [ebx+0x34], eax
    CallAt(c, 0x0005D8F0, 0x0005AB1A);  // 0005AB15 call 0x0005D8F0
    c.esp = c.esp + 0x14u;  // 0005AB1A add esp, 0x14
    c.edi = Pop(c);  // 0005AB1D pop edi
    c.esi = Pop(c);  // 0005AB1E pop esi
    c.ebp = Pop(c);  // 0005AB1F pop ebp
    c.ebx = Pop(c);  // 0005AB20 pop ebx
    c.esp = c.esp + 0x34u;  // 0005AB21 add esp, 0x34
    return Ret(c);  // 0005AB24 ret
loc_0005AB25:
    if (R32(c.esp + 0x18u) != 0xFFFFFFFDu) goto loc_0005AB40;  // 0005AB2A jnz 0x0005AB40
    c.ecx = R32(c.ebx + 0xCu);  // 0005AB2C mov ecx, [ebx+0x0C]
    c.edx = R32(c.esi + 0x28u);  // 0005AB2F mov edx, [esi+0x28]
    Push(c, c.ecx);  // 0005AB32 push ecx
    Push(c, c.edx);  // 0005AB33 push edx
    CallAt(c, R32(c.esi + 0x24u), 0x0005AB37);  // 0005AB34 call [esi+0x24]
    c.esp = c.esp + 0x8u;  // 0005AB37 add esp, 0x08
    W32(c.ebx, 0x9u);  // 0005AB3A mov dword ptr [ebx], 0x09
loc_0005AB40:
    c.eax = R32(c.esp + 0x48u);  // 0005AB40 mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x10u);  // 0005AB44 mov ecx, [esp+0x10]
    W32(c.ebx + 0x20u, c.eax);  // 0005AB48 mov [ebx+0x20], eax
    W32(c.ebx + 0x1Cu, c.ebp);  // 0005AB4B mov [ebx+0x1C], ebp
    c.eax = R32(c.esi + 0x8u);  // 0005AB4E mov eax, [esi+0x08]
    W32(c.esi + 0x4u, c.ecx);  // 0005AB51 mov [esi+0x04], ecx
    c.ecx = R32(c.esi);  // 0005AB54 mov ecx, [esi]
    c.edx = c.edi;  // 0005AB56 mov edx, edi
    c.edx = c.edx - c.ecx;  // 0005AB58 sub edx, ecx
    c.ecx = R32(c.esp + 0x18u);  // 0005AB5A mov ecx, [esp+0x18]
    c.eax = c.eax + c.edx;  // 0005AB5E add eax, edx
    Push(c, c.ecx);  // 0005AB60 push ecx
    W32(c.esi + 0x8u, c.eax);  // 0005AB61 mov [esi+0x08], eax
    c.eax = R32(c.esp + 0x18u);  // 0005AB64 mov eax, [esp+0x18]
    Push(c, c.esi);  // 0005AB68 push esi
    W32(c.esi, c.edi);  // 0005AB69 mov [esi], edi
    Push(c, c.ebx);  // 0005AB6B push ebx
    W32(c.ebx + 0x34u, c.eax);  // 0005AB6C mov [ebx+0x34], eax
    CallAt(c, 0x0005D8F0, 0x0005AB74);  // 0005AB6F call 0x0005D8F0
    c.esp = c.esp + 0xCu;  // 0005AB74 add esp, 0x0C
    c.edi = Pop(c);  // 0005AB77 pop edi
    c.esi = Pop(c);  // 0005AB78 pop esi
    c.ebp = Pop(c);  // 0005AB79 pop ebp
    c.ebx = Pop(c);  // 0005AB7A pop ebx
    c.esp = c.esp + 0x34u;  // 0005AB7B add esp, 0x34
    return Ret(c);  // 0005AB7E ret
loc_0005AB7F:
    c.edx = R32(c.esp + 0x48u);  // 0005AB7F mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x10u);  // 0005AB83 mov eax, [esp+0x10]
    W32(c.ebx + 0x20u, c.edx);  // 0005AB87 mov [ebx+0x20], edx
    W32(c.ebx + 0x1Cu, c.ebp);  // 0005AB8A mov [ebx+0x1C], ebp
    c.edx = R32(c.esi);  // 0005AB8D mov edx, [esi]
    W32(c.esi + 0x4u, c.eax);  // 0005AB8F mov [esi+0x04], eax
    c.eax = R32(c.esi + 0x8u);  // 0005AB92 mov eax, [esi+0x08]
    c.ecx = c.edi;  // 0005AB95 mov ecx, edi
    c.ecx = c.ecx - c.edx;  // 0005AB97 sub ecx, edx
    c.edx = R32(c.esp + 0x14u);  // 0005AB99 mov edx, [esp+0x14]
    Push(c, 0xFFFFFFFCu);  // 0005AB9D push 0xFFFFFFFC
    c.eax = c.eax + c.ecx;  // 0005AB9F add eax, ecx
    Push(c, c.esi);  // 0005ABA1 push esi
    W32(c.esi + 0x8u, c.eax);  // 0005ABA2 mov [esi+0x08], eax
    W32(c.esi, c.edi);  // 0005ABA5 mov [esi], edi
    Push(c, c.ebx);  // 0005ABA7 push ebx
    W32(c.ebx + 0x34u, c.edx);  // 0005ABA8 mov [ebx+0x34], edx
    CallAt(c, 0x0005D8F0, 0x0005ABB0);  // 0005ABAB call 0x0005D8F0
    c.esp = c.esp + 0xCu;  // 0005ABB0 add esp, 0x0C
    c.edi = Pop(c);  // 0005ABB3 pop edi
    c.esi = Pop(c);  // 0005ABB4 pop esi
    c.ebp = Pop(c);  // 0005ABB5 pop ebp
    c.ebx = Pop(c);  // 0005ABB6 pop ebx
    c.esp = c.esp + 0x34u;  // 0005ABB7 add esp, 0x34
    return Ret(c);  // 0005ABBA ret
loc_0005ABBB:
    W32(c.ebx, 0x7u);  // 0005ABBB mov dword ptr [ebx], 0x07
loc_0005ABC1:
    c.ecx = R32(c.esp + 0x50u);  // 0005ABC1 mov ecx, [esp+0x50]
    c.eax = R32(c.esp + 0x14u);  // 0005ABC5 mov eax, [esp+0x14]
    Push(c, c.ecx);  // 0005ABC9 push ecx
    Push(c, c.esi);  // 0005ABCA push esi
    Push(c, c.ebx);  // 0005ABCB push ebx
    W32(c.ebx + 0x34u, c.eax);  // 0005ABCC mov [ebx+0x34], eax
    CallAt(c, 0x0005D8F0, 0x0005ABD4);  // 0005ABCF call 0x0005D8F0
    c.ecx = R32(c.ebx + 0x34u);  // 0005ABD4 mov ecx, [ebx+0x34]
    c.edx = R32(c.ebx + 0x30u);  // 0005ABD7 mov edx, [ebx+0x30]
    c.esp = c.esp + 0xCu;  // 0005ABDA add esp, 0x0C
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x14u, c.ecx);  // 0005ABDF mov [esp+0x14], ecx
    if (ua != ub) {  // 0005ABE3 jz 0x0005AC07
        c.edx = R32(c.esp + 0x48u);  // 0005ABE5 mov edx, [esp+0x48]
        c.ecx = R32(c.esp + 0x10u);  // 0005ABE9 mov ecx, [esp+0x10]
        W32(c.ebx + 0x20u, c.edx);  // 0005ABED mov [ebx+0x20], edx
        W32(c.ebx + 0x1Cu, c.ebp);  // 0005ABF0 mov [ebx+0x1C], ebp
        c.ebp = R32(c.esi);  // 0005ABF3 mov ebp, [esi]
        W32(c.esi + 0x4u, c.ecx);  // 0005ABF5 mov [esi+0x04], ecx
        c.ecx = R32(c.esi + 0x8u);  // 0005ABF8 mov ecx, [esi+0x08]
        c.edx = c.edi;  // 0005ABFB mov edx, edi
        c.edx = c.edx - c.ebp;  // 0005ABFD sub edx, ebp
        c.ecx = c.ecx + c.edx;  // 0005ABFF add ecx, edx
        Push(c, c.eax);  // 0005AC01 push eax
        goto loc_0005A197;  // 0005AC02 jmp 0x0005A197
    }
    W32(c.ebx, 0x8u);  // 0005AC07 mov dword ptr [ebx], 0x08
loc_0005AC0D:
    c.edx = R32(c.esp + 0x48u);  // 0005AC0D mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x10u);  // 0005AC11 mov eax, [esp+0x10]
    W32(c.ebx + 0x20u, c.edx);  // 0005AC15 mov [ebx+0x20], edx
    W32(c.ebx + 0x1Cu, c.ebp);  // 0005AC18 mov [ebx+0x1C], ebp
    c.edx = R32(c.esi);  // 0005AC1B mov edx, [esi]
    W32(c.esi + 0x4u, c.eax);  // 0005AC1D mov [esi+0x04], eax
    c.eax = R32(c.esi + 0x8u);  // 0005AC20 mov eax, [esi+0x08]
    c.ecx = c.edi;  // 0005AC23 mov ecx, edi
    c.ecx = c.ecx - c.edx;  // 0005AC25 sub ecx, edx
    c.edx = R32(c.esp + 0x14u);  // 0005AC27 mov edx, [esp+0x14]
    Push(c, 0x1u);  // 0005AC2B push 0x01
    c.eax = c.eax + c.ecx;  // 0005AC2D add eax, ecx
    Push(c, c.esi);  // 0005AC2F push esi
    W32(c.esi + 0x8u, c.eax);  // 0005AC30 mov [esi+0x08], eax
    W32(c.esi, c.edi);  // 0005AC33 mov [esi], edi
    Push(c, c.ebx);  // 0005AC35 push ebx
    W32(c.ebx + 0x34u, c.edx);  // 0005AC36 mov [ebx+0x34], edx
    CallAt(c, 0x0005D8F0, 0x0005AC3E);  // 0005AC39 call 0x0005D8F0
    c.esp = c.esp + 0xCu;  // 0005AC3E add esp, 0x0C
    c.edi = Pop(c);  // 0005AC41 pop edi
    c.esi = Pop(c);  // 0005AC42 pop esi
    c.ebp = Pop(c);  // 0005AC43 pop ebp
    c.ebx = Pop(c);  // 0005AC44 pop ebx
    c.esp = c.esp + 0x34u;  // 0005AC45 add esp, 0x34
    return Ret(c);  // 0005AC48 ret
loc_0005AC49:
    c.eax = R32(c.esp + 0x48u);  // 0005AC49 mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x10u);  // 0005AC4D mov ecx, [esp+0x10]
    W32(c.ebx + 0x20u, c.eax);  // 0005AC51 mov [ebx+0x20], eax
    W32(c.ebx + 0x1Cu, c.ebp);  // 0005AC54 mov [ebx+0x1C], ebp
    c.eax = R32(c.esi + 0x8u);  // 0005AC57 mov eax, [esi+0x08]
    W32(c.esi + 0x4u, c.ecx);  // 0005AC5A mov [esi+0x04], ecx
    c.ecx = R32(c.esi);  // 0005AC5D mov ecx, [esi]
    c.edx = c.edi;  // 0005AC5F mov edx, edi
    c.edx = c.edx - c.ecx;  // 0005AC61 sub edx, ecx
    c.eax = c.eax + c.edx;  // 0005AC63 add eax, edx
    Push(c, 0xFFFFFFFDu);  // 0005AC65 push 0xFFFFFFFD
    W32(c.esi + 0x8u, c.eax);  // 0005AC67 mov [esi+0x08], eax
    c.eax = R32(c.esp + 0x18u);  // 0005AC6A mov eax, [esp+0x18]
    Push(c, c.esi);  // 0005AC6E push esi
    W32(c.esi, c.edi);  // 0005AC6F mov [esi], edi
    Push(c, c.ebx);  // 0005AC71 push ebx
    W32(c.ebx + 0x34u, c.eax);  // 0005AC72 mov [ebx+0x34], eax
    CallAt(c, 0x0005D8F0, 0x0005AC7A);  // 0005AC75 call 0x0005D8F0
    c.esp = c.esp + 0xCu;  // 0005AC7A add esp, 0x0C
    c.edi = Pop(c);  // 0005AC7D pop edi
    c.esi = Pop(c);  // 0005AC7E pop esi
    c.ebp = Pop(c);  // 0005AC7F pop ebp
    c.ebx = Pop(c);  // 0005AC80 pop ebx
    c.esp = c.esp + 0x34u;  // 0005AC81 add esp, 0x34
    return Ret(c);  // 0005AC84 ret
}

// send_tree (0005B3A0): zlib's compressed tree (ecx the deflate state, eax the tree, stack its greatest code): the run lengths of the code lengths written to the bit buffer with the bit length tree's codes and the repeat codes 16, 17 and 18
void send_tree(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 0005B3A0 sub esp, 0x0C
    Push(c, c.ebx);  // 0005B3A3 push ebx
    Push(c, c.ebp);  // 0005B3A4 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0005B3A5 mov ebp, [esp+0x18]
    Push(c, c.esi);  // 0005B3A9 push esi
    Push(c, c.edi);  // 0005B3AA push edi
    c.edi = c.ecx;  // 0005B3AB mov edi, ecx
    c.ecx = uint32_t(R16(c.edi + 0x2u));  // 0005B3AD movzx ecx, word ptr [edi+0x02]
    W32(c.esp + 0x10u, c.ecx);  // 0005B3B1 mov [esp+0x10], ecx
    c.esi = 0u;  // 0005B3B5 xor esi, esi
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0005B3B7 or ebx, 0xFFFFFFFF
    ua = R32(c.esp + 0x10u); ub = c.esi;
    c.ecx = 0x7u;  // 0005B3BE mov ecx, 0x07
    c.edx = 0x4u;  // 0005B3C3 mov edx, 0x04
    if (ua == ub) {  // 0005B3C8 jnz 0x0005B3D4
        c.ecx = 0x8Au;  // 0005B3CA mov ecx, 0x8A
        c.edx = 0x3u;  // 0005B3CF mov edx, 0x03
    }
    if (int32_t(c.ebp) < 0) goto loc_0005B8A2;  // 0005B3D6 jl 0x0005B8A2
    c.edi = c.edi + 0x6u;  // 0005B3DC add edi, 0x06
    c.ebp = c.ebp + 1u;  // 0005B3DF inc ebp
    W32(c.esp + 0x14u, c.edi);  // 0005B3E0 mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.ebp);  // 0005B3E4 mov [esp+0x18], ebp
    goto loc_0005B3F0;  // 0005B3E8 jmp 0x0005B3F0
loc_0005B3F0:
    c.edi = R32(c.esp + 0x14u);  // 0005B3F0 mov edi, [esp+0x14]
    c.edi = uint32_t(R16(c.edi));  // 0005B3F4 movzx edi, word ptr [edi]
    c.ebp = R32(c.esp + 0x10u);  // 0005B3F7 mov ebp, [esp+0x10]
    c.esi = c.esi + 1u;  // 0005B3FB inc esi
    ua = c.esi; ub = c.ecx;
    W32(c.esp + 0x10u, c.edi);  // 0005B3FE mov [esp+0x10], edi
    W32(c.esp + 0x20u, c.esi);  // 0005B402 mov [esp+0x20], esi
    if (int32_t(ua) < int32_t(ub)) {  // 0005B406 jnl 0x0005B410
        if (c.ebp == c.edi) goto loc_0005B888;  // 0005B40A jz 0x0005B888
    }
    if (int32_t(c.esi) >= int32_t(c.edx)) goto loc_0005B4BF;  // 0005B412 jnl 0x0005B4BF
    goto loc_0005B420;  // 0005B418 jmp 0x0005B420
loc_0005B420:
    c.edi = uint32_t(R16(c.eax + c.ebp * 4 + 0xA76u));  // 0005B420 movzx edi, word ptr [eax+ebp*4+0xA76]
    c.ecx = R32(c.eax + 0x16B4u);  // 0005B428 mov ecx, [eax+0x16B4]
    c.edx = 0x10u;  // 0005B42E mov edx, 0x10
    c.edx = c.edx - c.edi;  // 0005B433 sub edx, edi
    if (int32_t(c.ecx) > int32_t(c.edx)) {  // 0005B437 jle 0x0005B495
        c.esi = uint32_t(R16(c.eax + c.ebp * 4 + 0xA74u));  // 0005B439 movzx esi, word ptr [eax+ebp*4+0xA74]
        c.edx = c.esi;  // 0005B441 mov edx, esi
        c.edx = c.edx << (c.ecx & 31);  // 0005B443 shl edx, cl
        c.ecx = R32(c.eax + 0x8u);  // 0005B445 mov ecx, [eax+0x08]
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B448 or word ptr [eax+0x16B0], dx
        c.edx = R32(c.eax + 0x14u);  // 0005B44F mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005B452 mov bl, byte ptr [eax+0x16B0]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B458 mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x14u);  // 0005B45B mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005B45E mov bl, byte ptr [eax+0x16B1]
        c.edx = c.edx + 1u;  // 0005B464 inc edx
        W32(c.eax + 0x14u, c.edx);  // 0005B465 mov [eax+0x14], edx
        c.ecx = c.edx;  // 0005B468 mov ecx, edx
        c.edx = R32(c.eax + 0x8u);  // 0005B46A mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B46D mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005B470 mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x16B4u);  // 0005B473 mov edx, [eax+0x16B4]
        c.ecx = c.ecx + 1u;  // 0005B479 inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005B47A mov [eax+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005B47D mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005B47F sub cl, dl
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005B481 shr si, cl
        c.ecx = c.edx + c.edi * 1 - 0x10u;  // 0005B484 lea ecx, [edx+edi*1-0x10]
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005B488 mov word ptr [eax+0x16B0], si
        c.esi = R32(c.esp + 0x20u);  // 0005B48F mov esi, [esp+0x20]
        goto loc_0005B4A9;  // 0005B493 jmp 0x0005B4A9
    }
    SetLow16(c.edx, uint32_t(R16(c.eax + c.ebp * 4 + 0xA74u)));  // 0005B495 mov dx, word ptr [eax+ebp*4+0xA74]
    SetLow16(c.edx, (c.edx & 0xFFFF) << (c.ecx & 31));  // 0005B49D shl dx, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B4A0 or word ptr [eax+0x16B0], dx
    c.ecx = c.ecx + c.edi;  // 0005B4A7 add ecx, edi
loc_0005B4A9:
    c.esi = c.esi - 1u;  // 0005B4A9 dec esi
    ua = c.esi;
    W32(c.eax + 0x16B4u, c.ecx);  // 0005B4AA mov [eax+0x16B4], ecx
    W32(c.esp + 0x20u, c.esi);  // 0005B4B0 mov [esp+0x20], esi
    if (ua != 0) goto loc_0005B420;  // 0005B4B4 jnz 0x0005B420
    goto loc_0005B856;  // 0005B4BA jmp 0x0005B856
loc_0005B4BF:
    if (c.ebp == 0) goto loc_0005B660;  // 0005B4C1 jz 0x0005B660
    if (c.ebp == c.ebx) goto loc_0005B563;  // 0005B4C9 jz 0x0005B563
    c.edi = uint32_t(R16(c.eax + c.ebp * 4 + 0xA76u));  // 0005B4CF movzx edi, word ptr [eax+ebp*4+0xA76]
    c.ecx = R32(c.eax + 0x16B4u);  // 0005B4D7 mov ecx, [eax+0x16B4]
    c.edx = 0x10u;  // 0005B4DD mov edx, 0x10
    c.edx = c.edx - c.edi;  // 0005B4E2 sub edx, edi
    if (int32_t(c.ecx) > int32_t(c.edx)) {  // 0005B4E6 jle 0x0005B544
        c.esi = uint32_t(R16(c.eax + c.ebp * 4 + 0xA74u));  // 0005B4E8 movzx esi, word ptr [eax+ebp*4+0xA74]
        c.edx = c.esi;  // 0005B4F0 mov edx, esi
        c.edx = c.edx << (c.ecx & 31);  // 0005B4F2 shl edx, cl
        c.ecx = R32(c.eax + 0x8u);  // 0005B4F4 mov ecx, [eax+0x08]
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B4F7 or word ptr [eax+0x16B0], dx
        c.edx = R32(c.eax + 0x14u);  // 0005B4FE mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005B501 mov bl, byte ptr [eax+0x16B0]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B507 mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x14u);  // 0005B50A mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005B50D mov bl, byte ptr [eax+0x16B1]
        c.edx = c.edx + 1u;  // 0005B513 inc edx
        W32(c.eax + 0x14u, c.edx);  // 0005B514 mov [eax+0x14], edx
        c.ecx = c.edx;  // 0005B517 mov ecx, edx
        c.edx = R32(c.eax + 0x8u);  // 0005B519 mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B51C mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005B51F mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x16B4u);  // 0005B522 mov edx, [eax+0x16B4]
        c.ecx = c.ecx + 1u;  // 0005B528 inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005B529 mov [eax+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005B52C mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005B52E sub cl, dl
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005B530 shr si, cl
        c.ecx = c.edx + c.edi * 1 - 0x10u;  // 0005B533 lea ecx, [edx+edi*1-0x10]
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005B537 mov word ptr [eax+0x16B0], si
        c.esi = R32(c.esp + 0x20u);  // 0005B53E mov esi, [esp+0x20]
        goto loc_0005B558;  // 0005B542 jmp 0x0005B558
    }
    SetLow16(c.edx, uint32_t(R16(c.eax + c.ebp * 4 + 0xA74u)));  // 0005B544 mov dx, word ptr [eax+ebp*4+0xA74]
    SetLow16(c.edx, (c.edx & 0xFFFF) << (c.ecx & 31));  // 0005B54C shl dx, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B54F or word ptr [eax+0x16B0], dx
    c.ecx = c.ecx + c.edi;  // 0005B556 add ecx, edi
loc_0005B558:
    c.esi = c.esi - 1u;  // 0005B558 dec esi
    W32(c.eax + 0x16B4u, c.ecx);  // 0005B559 mov [eax+0x16B4], ecx
    W32(c.esp + 0x20u, c.esi);  // 0005B55F mov [esp+0x20], esi
loc_0005B563:
    c.edi = uint32_t(R16(c.eax + 0xAB6u));  // 0005B563 movzx edi, word ptr [eax+0xAB6]
    c.ecx = R32(c.eax + 0x16B4u);  // 0005B56A mov ecx, [eax+0x16B4]
    c.edx = 0x10u;  // 0005B570 mov edx, 0x10
    c.edx = c.edx - c.edi;  // 0005B575 sub edx, edi
    if (int32_t(c.ecx) > int32_t(c.edx)) {  // 0005B579 jle 0x0005B5D6
        c.esi = uint32_t(R16(c.eax + 0xAB4u));  // 0005B57B movzx esi, word ptr [eax+0xAB4]
        c.edx = c.esi;  // 0005B582 mov edx, esi
        c.edx = c.edx << (c.ecx & 31);  // 0005B584 shl edx, cl
        c.ecx = R32(c.eax + 0x8u);  // 0005B586 mov ecx, [eax+0x08]
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B589 or word ptr [eax+0x16B0], dx
        c.edx = R32(c.eax + 0x14u);  // 0005B590 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005B593 mov bl, byte ptr [eax+0x16B0]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B599 mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x14u);  // 0005B59C mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005B59F mov bl, byte ptr [eax+0x16B1]
        c.edx = c.edx + 1u;  // 0005B5A5 inc edx
        W32(c.eax + 0x14u, c.edx);  // 0005B5A6 mov [eax+0x14], edx
        c.ecx = c.edx;  // 0005B5A9 mov ecx, edx
        c.edx = R32(c.eax + 0x8u);  // 0005B5AB mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B5AE mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005B5B1 mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x16B4u);  // 0005B5B4 mov edx, [eax+0x16B4]
        c.ecx = c.ecx + 1u;  // 0005B5BA inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005B5BB mov [eax+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005B5BE mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005B5C0 sub cl, dl
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005B5C2 shr si, cl
        c.ecx = c.edx + c.edi * 1 - 0x10u;  // 0005B5C5 lea ecx, [edx+edi*1-0x10]
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005B5C9 mov word ptr [eax+0x16B0], si
        c.esi = R32(c.esp + 0x20u);  // 0005B5D0 mov esi, [esp+0x20]
        goto loc_0005B5E9;  // 0005B5D4 jmp 0x0005B5E9
    }
    SetLow16(c.edx, uint32_t(R16(c.eax + 0xAB4u)));  // 0005B5D6 mov dx, word ptr [eax+0xAB4]
    SetLow16(c.edx, (c.edx & 0xFFFF) << (c.ecx & 31));  // 0005B5DD shl dx, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B5E0 or word ptr [eax+0x16B0], dx
    c.ecx = c.ecx + c.edi;  // 0005B5E7 add ecx, edi
loc_0005B5E9:
    c.esi = c.esi + 0xFFFFFFFDu;  // 0005B5E9 add esi, 0xFFFFFFFD
    ua = c.ecx; ub = 0xEu;
    W32(c.eax + 0x16B4u, c.ecx);  // 0005B5EF mov [eax+0x16B4], ecx
    if (int32_t(ua) > int32_t(ub)) {  // 0005B5F5 jle 0x0005B64F
        c.edx = c.esi;  // 0005B5F7 mov edx, esi
        c.edx = c.edx << (c.ecx & 31);  // 0005B5F9 shl edx, cl
        c.ecx = R32(c.eax + 0x8u);  // 0005B5FB mov ecx, [eax+0x08]
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B5FE or word ptr [eax+0x16B0], dx
        c.edx = R32(c.eax + 0x14u);  // 0005B605 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005B608 mov bl, byte ptr [eax+0x16B0]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B60E mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x14u);  // 0005B611 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005B614 mov bl, byte ptr [eax+0x16B1]
        c.edx = c.edx + 1u;  // 0005B61A inc edx
        W32(c.eax + 0x14u, c.edx);  // 0005B61B mov [eax+0x14], edx
        c.ecx = c.edx;  // 0005B61E mov ecx, edx
        c.edx = R32(c.eax + 0x8u);  // 0005B620 mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B623 mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005B626 mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x16B4u);  // 0005B629 mov edx, [eax+0x16B4]
        c.ecx = c.ecx + 1u;  // 0005B62F inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005B630 mov [eax+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005B633 mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005B635 sub cl, dl
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005B637 shr si, cl
        c.edx = c.edx + 0xFFFFFFF2u;  // 0005B63A add edx, 0xFFFFFFF2
        W32(c.eax + 0x16B4u, c.edx);  // 0005B63D mov [eax+0x16B4], edx
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005B643 mov word ptr [eax+0x16B0], si
        goto loc_0005B856;  // 0005B64A jmp 0x0005B856
    }
    c.esi = c.esi << (c.ecx & 31);  // 0005B64F shl esi, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.esi & 0xFFFF)));  // 0005B651 or word ptr [eax+0x16B0], si
    c.ecx = c.ecx + 0x2u;  // 0005B658 add ecx, 0x02
    goto loc_0005B850;  // 0005B65B jmp 0x0005B850
loc_0005B660:
    ua = c.esi; ub = 0xAu;
    c.ecx = R32(c.eax + 0x16B4u);  // 0005B663 mov ecx, [eax+0x16B4]
    c.edx = 0x10u;  // 0005B669 mov edx, 0x10
    if (int32_t(ua) > int32_t(ub)) goto loc_0005B766;  // 0005B66E jnle 0x0005B766
    c.edi = uint32_t(R16(c.eax + 0xABAu));  // 0005B674 movzx edi, word ptr [eax+0xABA]
    c.edx = c.edx - c.edi;  // 0005B67B sub edx, edi
    if (int32_t(c.ecx) > int32_t(c.edx)) {  // 0005B67F jle 0x0005B6DC
        c.esi = uint32_t(R16(c.eax + 0xAB8u));  // 0005B681 movzx esi, word ptr [eax+0xAB8]
        c.edx = c.esi;  // 0005B688 mov edx, esi
        c.edx = c.edx << (c.ecx & 31);  // 0005B68A shl edx, cl
        c.ecx = R32(c.eax + 0x8u);  // 0005B68C mov ecx, [eax+0x08]
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B68F or word ptr [eax+0x16B0], dx
        c.edx = R32(c.eax + 0x14u);  // 0005B696 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005B699 mov bl, byte ptr [eax+0x16B0]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B69F mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x14u);  // 0005B6A2 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005B6A5 mov bl, byte ptr [eax+0x16B1]
        c.edx = c.edx + 1u;  // 0005B6AB inc edx
        W32(c.eax + 0x14u, c.edx);  // 0005B6AC mov [eax+0x14], edx
        c.ecx = c.edx;  // 0005B6AF mov ecx, edx
        c.edx = R32(c.eax + 0x8u);  // 0005B6B1 mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B6B4 mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005B6B7 mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x16B4u);  // 0005B6BA mov edx, [eax+0x16B4]
        c.ecx = c.ecx + 1u;  // 0005B6C0 inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005B6C1 mov [eax+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005B6C4 mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005B6C6 sub cl, dl
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005B6C8 shr si, cl
        c.ecx = c.edx + c.edi * 1 - 0x10u;  // 0005B6CB lea ecx, [edx+edi*1-0x10]
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005B6CF mov word ptr [eax+0x16B0], si
        c.esi = R32(c.esp + 0x20u);  // 0005B6D6 mov esi, [esp+0x20]
        goto loc_0005B6EF;  // 0005B6DA jmp 0x0005B6EF
    }
    SetLow16(c.edx, uint32_t(R16(c.eax + 0xAB8u)));  // 0005B6DC mov dx, word ptr [eax+0xAB8]
    SetLow16(c.edx, (c.edx & 0xFFFF) << (c.ecx & 31));  // 0005B6E3 shl dx, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B6E6 or word ptr [eax+0x16B0], dx
    c.ecx = c.ecx + c.edi;  // 0005B6ED add ecx, edi
loc_0005B6EF:
    c.esi = c.esi + 0xFFFFFFFDu;  // 0005B6EF add esi, 0xFFFFFFFD
    ua = c.ecx; ub = 0xDu;
    W32(c.eax + 0x16B4u, c.ecx);  // 0005B6F5 mov [eax+0x16B4], ecx
    if (int32_t(ua) > int32_t(ub)) {  // 0005B6FB jle 0x0005B755
        c.edx = c.esi;  // 0005B6FD mov edx, esi
        c.edx = c.edx << (c.ecx & 31);  // 0005B6FF shl edx, cl
        c.ecx = R32(c.eax + 0x8u);  // 0005B701 mov ecx, [eax+0x08]
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B704 or word ptr [eax+0x16B0], dx
        c.edx = R32(c.eax + 0x14u);  // 0005B70B mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005B70E mov bl, byte ptr [eax+0x16B0]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B714 mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x14u);  // 0005B717 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005B71A mov bl, byte ptr [eax+0x16B1]
        c.edx = c.edx + 1u;  // 0005B720 inc edx
        W32(c.eax + 0x14u, c.edx);  // 0005B721 mov [eax+0x14], edx
        c.ecx = c.edx;  // 0005B724 mov ecx, edx
        c.edx = R32(c.eax + 0x8u);  // 0005B726 mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B729 mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005B72C mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x16B4u);  // 0005B72F mov edx, [eax+0x16B4]
        c.ecx = c.ecx + 1u;  // 0005B735 inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005B736 mov [eax+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005B739 mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005B73B sub cl, dl
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005B73D shr si, cl
        c.edx = c.edx + 0xFFFFFFF3u;  // 0005B740 add edx, 0xFFFFFFF3
        W32(c.eax + 0x16B4u, c.edx);  // 0005B743 mov [eax+0x16B4], edx
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005B749 mov word ptr [eax+0x16B0], si
        goto loc_0005B856;  // 0005B750 jmp 0x0005B856
    }
    c.esi = c.esi << (c.ecx & 31);  // 0005B755 shl esi, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.esi & 0xFFFF)));  // 0005B757 or word ptr [eax+0x16B0], si
    c.ecx = c.ecx + 0x3u;  // 0005B75E add ecx, 0x03
    goto loc_0005B850;  // 0005B761 jmp 0x0005B850
loc_0005B766:
    c.edi = uint32_t(R16(c.eax + 0xABEu));  // 0005B766 movzx edi, word ptr [eax+0xABE]
    c.edx = c.edx - c.edi;  // 0005B76D sub edx, edi
    if (int32_t(c.ecx) > int32_t(c.edx)) {  // 0005B771 jle 0x0005B7CE
        c.esi = uint32_t(R16(c.eax + 0xABCu));  // 0005B773 movzx esi, word ptr [eax+0xABC]
        c.edx = c.esi;  // 0005B77A mov edx, esi
        c.edx = c.edx << (c.ecx & 31);  // 0005B77C shl edx, cl
        c.ecx = R32(c.eax + 0x8u);  // 0005B77E mov ecx, [eax+0x08]
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B781 or word ptr [eax+0x16B0], dx
        c.edx = R32(c.eax + 0x14u);  // 0005B788 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005B78B mov bl, byte ptr [eax+0x16B0]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B791 mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x14u);  // 0005B794 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005B797 mov bl, byte ptr [eax+0x16B1]
        c.edx = c.edx + 1u;  // 0005B79D inc edx
        W32(c.eax + 0x14u, c.edx);  // 0005B79E mov [eax+0x14], edx
        c.ecx = c.edx;  // 0005B7A1 mov ecx, edx
        c.edx = R32(c.eax + 0x8u);  // 0005B7A3 mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B7A6 mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005B7A9 mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x16B4u);  // 0005B7AC mov edx, [eax+0x16B4]
        c.ecx = c.ecx + 1u;  // 0005B7B2 inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005B7B3 mov [eax+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005B7B6 mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005B7B8 sub cl, dl
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005B7BA shr si, cl
        c.ecx = c.edx + c.edi * 1 - 0x10u;  // 0005B7BD lea ecx, [edx+edi*1-0x10]
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005B7C1 mov word ptr [eax+0x16B0], si
        c.esi = R32(c.esp + 0x20u);  // 0005B7C8 mov esi, [esp+0x20]
        goto loc_0005B7E1;  // 0005B7CC jmp 0x0005B7E1
    }
    SetLow16(c.edx, uint32_t(R16(c.eax + 0xABCu)));  // 0005B7CE mov dx, word ptr [eax+0xABC]
    SetLow16(c.edx, (c.edx & 0xFFFF) << (c.ecx & 31));  // 0005B7D5 shl dx, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B7D8 or word ptr [eax+0x16B0], dx
    c.ecx = c.ecx + c.edi;  // 0005B7DF add ecx, edi
loc_0005B7E1:
    c.esi = c.esi + 0xFFFFFFF5u;  // 0005B7E1 add esi, 0xFFFFFFF5
    ua = c.ecx; ub = 0x9u;
    W32(c.eax + 0x16B4u, c.ecx);  // 0005B7E7 mov [eax+0x16B4], ecx
    if (int32_t(ua) > int32_t(ub)) {  // 0005B7ED jle 0x0005B844
        c.edx = c.esi;  // 0005B7EF mov edx, esi
        c.edx = c.edx << (c.ecx & 31);  // 0005B7F1 shl edx, cl
        c.ecx = R32(c.eax + 0x8u);  // 0005B7F3 mov ecx, [eax+0x08]
        W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.edx & 0xFFFF)));  // 0005B7F6 or word ptr [eax+0x16B0], dx
        c.edx = R32(c.eax + 0x14u);  // 0005B7FD mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B0u)));  // 0005B800 mov bl, byte ptr [eax+0x16B0]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B806 mov byte ptr [ecx+edx*1], bl
        c.edx = R32(c.eax + 0x14u);  // 0005B809 mov edx, [eax+0x14]
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x16B1u)));  // 0005B80C mov bl, byte ptr [eax+0x16B1]
        c.edx = c.edx + 1u;  // 0005B812 inc edx
        W32(c.eax + 0x14u, c.edx);  // 0005B813 mov [eax+0x14], edx
        c.ecx = c.edx;  // 0005B816 mov ecx, edx
        c.edx = R32(c.eax + 0x8u);  // 0005B818 mov edx, [eax+0x08]
        W8(c.ecx + c.edx * 1, uint8_t((c.ebx & 0xFF)));  // 0005B81B mov byte ptr [ecx+edx*1], bl
        c.ecx = R32(c.eax + 0x14u);  // 0005B81E mov ecx, [eax+0x14]
        c.edx = R32(c.eax + 0x16B4u);  // 0005B821 mov edx, [eax+0x16B4]
        c.ecx = c.ecx + 1u;  // 0005B827 inc ecx
        W32(c.eax + 0x14u, c.ecx);  // 0005B828 mov [eax+0x14], ecx
        SetLow8(c.ecx, 0x10u);  // 0005B82B mov cl, 0x10
        SetLow8(c.ecx, (c.ecx & 0xFF) - (c.edx & 0xFF));  // 0005B82D sub cl, dl
        SetLow16(c.esi, (c.esi & 0xFFFF) >> (c.ecx & 31));  // 0005B82F shr si, cl
        c.edx = c.edx + 0xFFFFFFF7u;  // 0005B832 add edx, 0xFFFFFFF7
        W32(c.eax + 0x16B4u, c.edx);  // 0005B835 mov [eax+0x16B4], edx
        W16(c.eax + 0x16B0u, uint16_t((c.esi & 0xFFFF)));  // 0005B83B mov word ptr [eax+0x16B0], si
        goto loc_0005B856;  // 0005B842 jmp 0x0005B856
    }
    c.esi = c.esi << (c.ecx & 31);  // 0005B844 shl esi, cl
    W16(c.eax + 0x16B0u, uint16_t(uint32_t(R16(c.eax + 0x16B0u)) | (c.esi & 0xFFFF)));  // 0005B846 or word ptr [eax+0x16B0], si
    c.ecx = c.ecx + 0x7u;  // 0005B84D add ecx, 0x07
loc_0005B850:
    W32(c.eax + 0x16B4u, c.ecx);  // 0005B850 mov [eax+0x16B4], ecx
loc_0005B856:
    c.ecx = R32(c.esp + 0x10u);  // 0005B856 mov ecx, [esp+0x10]
    c.esi = 0u;  // 0005B85A xor esi, esi
    ua = c.ecx;
    c.ebx = c.ebp;  // 0005B85E mov ebx, ebp
    if (ua == 0) {  // 0005B860 jnz 0x0005B86E
        c.ecx = 0x8Au;  // 0005B862 mov ecx, 0x8A
        c.edx = 0x3u;  // 0005B867 mov edx, 0x03
        goto loc_0005B888;  // 0005B86C jmp 0x0005B888
    }
    if (c.ebp == c.ecx) {  // 0005B870 jnz 0x0005B87E
        c.ecx = 0x6u;  // 0005B872 mov ecx, 0x06
        c.edx = 0x3u;  // 0005B877 mov edx, 0x03
        goto loc_0005B888;  // 0005B87C jmp 0x0005B888
    }
    c.ecx = 0x7u;  // 0005B87E mov ecx, 0x07
    c.edx = 0x4u;  // 0005B883 mov edx, 0x04
loc_0005B888:
    c.ebp = R32(c.esp + 0x14u);  // 0005B888 mov ebp, [esp+0x14]
    c.edi = R32(c.esp + 0x18u);  // 0005B88C mov edi, [esp+0x18]
    c.ebp = c.ebp + 0x4u;  // 0005B890 add ebp, 0x04
    c.edi = c.edi - 1u;  // 0005B893 dec edi
    ua = c.edi;
    W32(c.esp + 0x14u, c.ebp);  // 0005B894 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.edi);  // 0005B898 mov [esp+0x18], edi
    if (ua != 0) goto loc_0005B3F0;  // 0005B89C jnz 0x0005B3F0
loc_0005B8A2:
    c.edi = Pop(c);  // 0005B8A2 pop edi
    c.esi = Pop(c);  // 0005B8A3 pop esi
    c.ebp = Pop(c);  // 0005B8A4 pop ebp
    c.ebx = Pop(c);  // 0005B8A5 pop ebx
    c.esp = c.esp + 0xCu;  // 0005B8A6 add esp, 0x0C
    return Ret(c);  // 0005B8A9 ret
}

// inflate_codes (0005CA50): zlib's code decoder (stack the block state, the stream, the result so far): a jump table on the mode decodes literal, length and distance codes a bit at a time, or by inflate_fast with at least 258 bytes of room and 10 of input, copies the matches out of the window and flushes it when full (inflate_flush)
void inflate_codes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;  // 0005CA50 sub esp, 0x14
    Push(c, c.ebx);  // 0005CA53 push ebx
    Push(c, c.ebp);  // 0005CA54 push ebp
    Push(c, c.esi);  // 0005CA55 push esi
    c.esi = R32(c.esp + 0x24u);  // 0005CA56 mov esi, [esp+0x24]
    c.edx = R32(c.esi + 0x20u);  // 0005CA5A mov edx, [esi+0x20]
    c.ecx = R32(c.esi + 0x4u);  // 0005CA5D mov ecx, [esi+0x04]
    c.ebx = R32(c.esi + 0x1Cu);  // 0005CA60 mov ebx, [esi+0x1C]
    Push(c, c.edi);  // 0005CA63 push edi
    c.edi = R32(c.esp + 0x2Cu);  // 0005CA64 mov edi, [esp+0x2C]
    c.eax = R32(c.edi + 0x4u);  // 0005CA68 mov eax, [edi+0x04]
    c.ebp = R32(c.edi);  // 0005CA6B mov ebp, [edi]
    W32(c.esp + 0x2Cu, c.eax);  // 0005CA6D mov [esp+0x2C], eax
    c.eax = R32(c.esi + 0x30u);  // 0005CA71 mov eax, [esi+0x30]
    W32(c.esp + 0x28u, c.edx);  // 0005CA74 mov [esp+0x28], edx
    c.edx = R32(c.esi + 0x34u);  // 0005CA78 mov edx, [esi+0x34]
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 0005CA7D mov [esp+0x10], ecx
    if (ua < ub) {  // 0005CA81 jnb 0x0005CA88
        c.eax = c.eax - c.edx;  // 0005CA83 sub eax, edx
        c.eax = c.eax - 1u;  // 0005CA85 dec eax
        goto loc_0005CA8D;  // 0005CA86 jmp 0x0005CA8D
    }
    c.eax = R32(c.esi + 0x2Cu);  // 0005CA88 mov eax, [esi+0x2C]
    c.eax = c.eax - c.edx;  // 0005CA8B sub eax, edx
loc_0005CA8D:
    c.ecx = R32(c.ecx);  // 0005CA8D mov ecx, [ecx]
    ua = c.ecx; ub = 0x9u;
    W32(c.esp + 0x14u, c.eax);  // 0005CA92 mov [esp+0x14], eax
    if (ua > ub) goto loc_0005CFF3;  // 0005CA96 jnbe 0x0005CFF3
    // 0005CA9C lea esp, [esp] (filler)
loc_0005CAA0:
    switch (R32(c.ecx * 4 + 0x5D13Cu)) {  // 0005CAA0 jmp [ecx*4+0x5D13C]
    case 0x5CAA7u: goto loc_0005CAA7;
    case 0x5CB66u: goto loc_0005CB66;
    case 0x5CC52u: goto loc_0005CC52;
    case 0x5CCCFu: goto loc_0005CCCF;
    case 0x5CD95u: goto loc_0005CD95;
    case 0x5CE03u: goto loc_0005CE03;
    case 0x5CF2Au: goto loc_0005CF2A;
    case 0x5D0B5u: goto loc_0005D0B5;
    case 0x5D10Du: goto loc_0005D10D;
    case 0x5D114u: goto loc_0005D114;
    default: return Jump(c, R32(c.ecx * 4 + 0x5D13Cu));
    }
loc_0005CAA7:
    if (c.eax < 0x102u) goto loc_0005CB4F;  // 0005CAAC jb 0x0005CB4F
    if (R32(c.esp + 0x2Cu) < 0xAu) goto loc_0005CB4F;  // 0005CAB7 jb 0x0005CB4F
    c.eax = R32(c.esp + 0x28u);  // 0005CABD mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 0005CAC1 mov ecx, [esp+0x2C]
    W32(c.esi + 0x20u, c.eax);  // 0005CAC5 mov [esi+0x20], eax
    W32(c.esi + 0x1Cu, c.ebx);  // 0005CAC8 mov [esi+0x1C], ebx
    c.ebx = R32(c.edi);  // 0005CACB mov ebx, [edi]
    W32(c.edi + 0x4u, c.ecx);  // 0005CACD mov [edi+0x04], ecx
    c.ecx = R32(c.edi + 0x8u);  // 0005CAD0 mov ecx, [edi+0x08]
    c.eax = c.ebp;  // 0005CAD3 mov eax, ebp
    c.eax = c.eax - c.ebx;  // 0005CAD5 sub eax, ebx
    c.ecx = c.ecx + c.eax;  // 0005CAD7 add ecx, eax
    c.eax = R32(c.esp + 0x10u);  // 0005CAD9 mov eax, [esp+0x10]
    W32(c.edi + 0x8u, c.ecx);  // 0005CADD mov [edi+0x08], ecx
    W32(c.edi, c.ebp);  // 0005CAE0 mov [edi], ebp
    Push(c, c.edi);  // 0005CAE2 push edi
    W32(c.esi + 0x34u, c.edx);  // 0005CAE3 mov [esi+0x34], edx
    c.ecx = R32(c.eax + 0x18u);  // 0005CAE6 mov ecx, [eax+0x18]
    c.edx = R32(c.eax + 0x14u);  // 0005CAE9 mov edx, [eax+0x14]
    Push(c, c.esi);  // 0005CAEC push esi
    Push(c, c.ecx);  // 0005CAED push ecx
    c.ecx = uint32_t(R8(c.eax + 0x11u));  // 0005CAEE movzx ecx, byte ptr [eax+0x11]
    Push(c, c.edx);  // 0005CAF2 push edx
    c.edx = uint32_t(R8(c.eax + 0x10u));  // 0005CAF3 movzx edx, byte ptr [eax+0x10]
    Push(c, c.ecx);  // 0005CAF7 push ecx
    Push(c, c.edx);  // 0005CAF8 push edx
    CallAt(c, 0x0005DA20, 0x0005CAFE);  // 0005CAF9 call 0x0005DA20
    c.ecx = R32(c.edi + 0x4u);  // 0005CAFE mov ecx, [edi+0x04]
    c.edx = R32(c.esi + 0x20u);  // 0005CB01 mov edx, [esi+0x20]
    c.ebp = R32(c.edi);  // 0005CB04 mov ebp, [edi]
    c.ebx = R32(c.esi + 0x1Cu);  // 0005CB06 mov ebx, [esi+0x1C]
    W32(c.esp + 0x44u, c.ecx);  // 0005CB09 mov [esp+0x44], ecx
    c.ecx = R32(c.esi + 0x30u);  // 0005CB0D mov ecx, [esi+0x30]
    W32(c.esp + 0x40u, c.edx);  // 0005CB10 mov [esp+0x40], edx
    c.edx = R32(c.esi + 0x34u);  // 0005CB14 mov edx, [esi+0x34]
    c.esp = c.esp + 0x18u;  // 0005CB17 add esp, 0x18
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x30u, c.eax);  // 0005CB1C mov [esp+0x30], eax
    if (ua < ub) {  // 0005CB20 jnb 0x0005CB27
        c.ecx = c.ecx - c.edx;  // 0005CB22 sub ecx, edx
        c.ecx = c.ecx - 1u;  // 0005CB24 dec ecx
        goto loc_0005CB2C;  // 0005CB25 jmp 0x0005CB2C
    }
    c.ecx = R32(c.esi + 0x2Cu);  // 0005CB27 mov ecx, [esi+0x2C]
    c.ecx = c.ecx - c.edx;  // 0005CB2A sub ecx, edx
loc_0005CB2C:
    ua = c.eax;
    W32(c.esp + 0x14u, c.ecx);  // 0005CB2E mov [esp+0x14], ecx
    if (ua == 0) goto loc_0005CB4F;  // 0005CB32 jz 0x0005CB4F
    c.ecx = 0u;  // 0005CB34 xor ecx, ecx
    ua = c.eax; ub = 0x1u;
    c.eax = R32(c.esp + 0x10u);  // 0005CB39 mov eax, [esp+0x10]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0005CB3D setnz cl
    c.ecx = c.ecx + c.ecx * 1 + 0x7u;  // 0005CB40 lea ecx, [ecx+ecx*1+0x07]
    W32(c.eax, c.ecx);  // 0005CB44 mov [eax], ecx
    c.eax = R32(c.esp + 0x14u);  // 0005CB46 mov eax, [esp+0x14]
    goto loc_0005CFE4;  // 0005CB4A jmp 0x0005CFE4
loc_0005CB4F:
    c.eax = R32(c.esp + 0x10u);  // 0005CB4F mov eax, [esp+0x10]
    c.ecx = uint32_t(R8(c.eax + 0x10u));  // 0005CB53 movzx ecx, byte ptr [eax+0x10]
    W32(c.eax + 0xCu, c.ecx);  // 0005CB57 mov [eax+0x0C], ecx
    c.ecx = R32(c.eax + 0x14u);  // 0005CB5A mov ecx, [eax+0x14]
    W32(c.eax + 0x8u, c.ecx);  // 0005CB5D mov [eax+0x08], ecx
    W32(c.eax, 0x1u);  // 0005CB60 mov dword ptr [eax], 0x01
loc_0005CB66:
    c.eax = R32(c.esp + 0x10u);  // 0005CB66 mov eax, [esp+0x10]
    c.eax = R32(c.eax + 0xCu);  // 0005CB6A mov eax, [eax+0x0C]
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0005CB6F mov [esp+0x18], eax
    if (ua >= ub) goto loc_0005CBB7;  // 0005CB73 jnb 0x0005CBB7
    goto loc_0005CB80;  // 0005CB75 jmp 0x0005CB80
loc_0005CB80:
    c.eax = R32(c.esp + 0x2Cu);  // 0005CB80 mov eax, [esp+0x2C]
    if (c.eax == 0) goto loc_0005D051;  // 0005CB86 jz 0x0005D051
    c.eax = c.eax - 1u;  // 0005CB8C dec eax
    W32(c.esp + 0x2Cu, c.eax);  // 0005CB8D mov [esp+0x2C], eax
    c.eax = uint32_t(R8(c.ebp));  // 0005CB91 movzx eax, byte ptr [ebp]
    c.ecx = c.ebx;  // 0005CB95 mov ecx, ebx
    c.eax = c.eax << (c.ecx & 31);  // 0005CB97 shl eax, cl
    c.ecx = R32(c.esp + 0x28u);  // 0005CB99 mov ecx, [esp+0x28]
    c.ebx = c.ebx + 0x8u;  // 0005CB9D add ebx, 0x08
    W32(c.esp + 0x30u, 0x0u);  // 0005CBA0 mov dword ptr [esp+0x30], 0x00
    c.ecx = c.ecx | c.eax;  // 0005CBA8 or ecx, eax
    c.eax = R32(c.esp + 0x18u);  // 0005CBAA mov eax, [esp+0x18]
    c.ebp = c.ebp + 1u;  // 0005CBAE inc ebp
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x28u, c.ecx);  // 0005CBB1 mov [esp+0x28], ecx
    if (ua < ub) goto loc_0005CB80;  // 0005CBB5 jb 0x0005CB80
loc_0005CBB7:
    c.ecx = R32(c.eax * 4 + 0x8A1D80u);  // 0005CBB7 mov ecx, [eax*4+0x8A1D80]
    c.ecx = c.ecx & R32(c.esp + 0x28u);  // 0005CBBE and ecx, [esp+0x28]
    c.eax = R32(c.esp + 0x10u);  // 0005CBC2 mov eax, [esp+0x10]
    c.eax = R32(c.eax + 0x8u);  // 0005CBC6 mov eax, [eax+0x08]
    c.eax = c.eax + c.ecx * 8;  // 0005CBC9 lea eax, [eax+ecx*8]
    c.ecx = uint32_t(R8(c.eax + 0x1u));  // 0005CBCC movzx ecx, byte ptr [eax+0x01]
    W32(c.esp + 0x18u, c.eax);  // 0005CBD0 mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x28u);  // 0005CBD4 mov eax, [esp+0x28]
    c.eax = c.eax >> (c.ecx & 31);  // 0005CBD8 shr eax, cl
    c.ecx = R32(c.esp + 0x18u);  // 0005CBDA mov ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.eax);  // 0005CBDE mov [esp+0x28], eax
    c.eax = uint32_t(R8(c.ecx + 0x1u));  // 0005CBE2 movzx eax, byte ptr [ecx+0x01]
    c.ebx = c.ebx - c.eax;  // 0005CBE6 sub ebx, eax
    c.eax = uint32_t(R8(c.ecx));  // 0005CBE8 movzx eax, byte ptr [ecx]
    if (c.eax == 0) {  // 0005CBED jnz 0x0005CC08
        c.eax = R32(c.esp + 0x10u);  // 0005CBEF mov eax, [esp+0x10]
        c.ecx = R32(c.ecx + 0x4u);  // 0005CBF3 mov ecx, [ecx+0x04]
        W32(c.eax + 0x8u, c.ecx);  // 0005CBF6 mov [eax+0x08], ecx
        W32(c.eax, 0x6u);  // 0005CBF9 mov dword ptr [eax], 0x06
        c.eax = R32(c.esp + 0x14u);  // 0005CBFF mov eax, [esp+0x14]
        goto loc_0005CFE4;  // 0005CC03 jmp 0x0005CFE4
    }
    if (((c.eax & 0xFF) & 0x10u) != 0) {  // 0005CC0A jz 0x0005CC2F
        c.ecx = R32(c.esp + 0x10u);  // 0005CC0C mov ecx, [esp+0x10]
        c.eax = c.eax & 0xFu;  // 0005CC10 and eax, 0x0F
        W32(c.ecx + 0x8u, c.eax);  // 0005CC13 mov [ecx+0x08], eax
        c.eax = R32(c.esp + 0x18u);  // 0005CC16 mov eax, [esp+0x18]
        c.eax = R32(c.eax + 0x4u);  // 0005CC1A mov eax, [eax+0x04]
        W32(c.ecx + 0x4u, c.eax);  // 0005CC1D mov [ecx+0x04], eax
        c.eax = R32(c.esp + 0x14u);  // 0005CC20 mov eax, [esp+0x14]
        W32(c.ecx, 0x2u);  // 0005CC24 mov dword ptr [ecx], 0x02
        goto loc_0005CFE4;  // 0005CC2A jmp 0x0005CFE4
    }
    if (((c.eax & 0xFF) & 0x40u) == 0) goto loc_0005CD74;  // 0005CC31 jz 0x0005CD74
    ua = (c.eax & 0xFF); ub = 0x20u;
    c.eax = R32(c.esp + 0x10u);  // 0005CC39 mov eax, [esp+0x10]
    if ((ua & ub) == 0) goto loc_0005D02B;  // 0005CC3D jz 0x0005D02B
    W32(c.eax, 0x7u);  // 0005CC43 mov dword ptr [eax], 0x07
    c.eax = R32(c.esp + 0x14u);  // 0005CC49 mov eax, [esp+0x14]
    goto loc_0005CFE4;  // 0005CC4D jmp 0x0005CFE4
loc_0005CC52:
    c.ecx = R32(c.esp + 0x10u);  // 0005CC52 mov ecx, [esp+0x10]
    c.eax = R32(c.ecx + 0x8u);  // 0005CC56 mov eax, [ecx+0x08]
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0005CC5B mov [esp+0x18], eax
    if (ua >= ub) goto loc_0005CC98;  // 0005CC5F jnb 0x0005CC98
loc_0005CC61:
    c.eax = R32(c.esp + 0x2Cu);  // 0005CC61 mov eax, [esp+0x2C]
    if (c.eax == 0) goto loc_0005D051;  // 0005CC67 jz 0x0005D051
    c.eax = c.eax - 1u;  // 0005CC6D dec eax
    W32(c.esp + 0x2Cu, c.eax);  // 0005CC6E mov [esp+0x2C], eax
    c.eax = uint32_t(R8(c.ebp));  // 0005CC72 movzx eax, byte ptr [ebp]
    c.ecx = c.ebx;  // 0005CC76 mov ecx, ebx
    c.eax = c.eax << (c.ecx & 31);  // 0005CC78 shl eax, cl
    c.ecx = R32(c.esp + 0x28u);  // 0005CC7A mov ecx, [esp+0x28]
    c.ebx = c.ebx + 0x8u;  // 0005CC7E add ebx, 0x08
    W32(c.esp + 0x30u, 0x0u);  // 0005CC81 mov dword ptr [esp+0x30], 0x00
    c.ecx = c.ecx | c.eax;  // 0005CC89 or ecx, eax
    c.eax = R32(c.esp + 0x18u);  // 0005CC8B mov eax, [esp+0x18]
    c.ebp = c.ebp + 1u;  // 0005CC8F inc ebp
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x28u, c.ecx);  // 0005CC92 mov [esp+0x28], ecx
    if (ua < ub) goto loc_0005CC61;  // 0005CC96 jb 0x0005CC61
loc_0005CC98:
    c.ecx = R32(c.eax * 4 + 0x8A1D80u);  // 0005CC98 mov ecx, [eax*4+0x8A1D80]
    c.ecx = c.ecx & R32(c.esp + 0x28u);  // 0005CC9F and ecx, [esp+0x28]
    c.eax = R32(c.esp + 0x10u);  // 0005CCA3 mov eax, [esp+0x10]
    W32(c.eax + 0x4u, R32(c.eax + 0x4u) + c.ecx);  // 0005CCA7 add [eax+0x04], ecx
    c.ecx = R32(c.esp + 0x18u);  // 0005CCAA mov ecx, [esp+0x18]
    W32(c.esp + 0x28u, R32(c.esp + 0x28u) >> (c.ecx & 31));  // 0005CCAE shr dword ptr [esp+0x28], cl
    c.eax = c.ecx;  // 0005CCB2 mov eax, ecx
    c.ebx = c.ebx - c.eax;  // 0005CCB4 sub ebx, eax
    c.eax = R32(c.esp + 0x10u);  // 0005CCB6 mov eax, [esp+0x10]
    c.ecx = uint32_t(R8(c.eax + 0x11u));  // 0005CCBA movzx ecx, byte ptr [eax+0x11]
    W32(c.eax + 0xCu, c.ecx);  // 0005CCBE mov [eax+0x0C], ecx
    c.ecx = R32(c.eax + 0x18u);  // 0005CCC1 mov ecx, [eax+0x18]
    W32(c.eax + 0x8u, c.ecx);  // 0005CCC4 mov [eax+0x08], ecx
    W32(c.eax, 0x3u);  // 0005CCC7 mov dword ptr [eax], 0x03
    goto loc_0005CCD3;  // 0005CCCD jmp 0x0005CCD3
loc_0005CCCF:
    c.eax = R32(c.esp + 0x10u);  // 0005CCCF mov eax, [esp+0x10]
loc_0005CCD3:
    c.eax = R32(c.eax + 0xCu);  // 0005CCD3 mov eax, [eax+0x0C]
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0005CCD8 mov [esp+0x18], eax
    if (ua >= ub) goto loc_0005CD17;  // 0005CCDC jnb 0x0005CD17
    // 0005CCDE mov edi, edi (filler)
loc_0005CCE0:
    c.eax = R32(c.esp + 0x2Cu);  // 0005CCE0 mov eax, [esp+0x2C]
    if (c.eax == 0) goto loc_0005D051;  // 0005CCE6 jz 0x0005D051
    c.eax = c.eax - 1u;  // 0005CCEC dec eax
    W32(c.esp + 0x2Cu, c.eax);  // 0005CCED mov [esp+0x2C], eax
    c.eax = uint32_t(R8(c.ebp));  // 0005CCF1 movzx eax, byte ptr [ebp]
    c.ecx = c.ebx;  // 0005CCF5 mov ecx, ebx
    c.eax = c.eax << (c.ecx & 31);  // 0005CCF7 shl eax, cl
    c.ecx = R32(c.esp + 0x28u);  // 0005CCF9 mov ecx, [esp+0x28]
    c.ebx = c.ebx + 0x8u;  // 0005CCFD add ebx, 0x08
    W32(c.esp + 0x30u, 0x0u);  // 0005CD00 mov dword ptr [esp+0x30], 0x00
    c.ecx = c.ecx | c.eax;  // 0005CD08 or ecx, eax
    c.eax = R32(c.esp + 0x18u);  // 0005CD0A mov eax, [esp+0x18]
    c.ebp = c.ebp + 1u;  // 0005CD0E inc ebp
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x28u, c.ecx);  // 0005CD11 mov [esp+0x28], ecx
    if (ua < ub) goto loc_0005CCE0;  // 0005CD15 jb 0x0005CCE0
loc_0005CD17:
    c.ecx = R32(c.eax * 4 + 0x8A1D80u);  // 0005CD17 mov ecx, [eax*4+0x8A1D80]
    c.ecx = c.ecx & R32(c.esp + 0x28u);  // 0005CD1E and ecx, [esp+0x28]
    c.eax = R32(c.esp + 0x10u);  // 0005CD22 mov eax, [esp+0x10]
    c.eax = R32(c.eax + 0x8u);  // 0005CD26 mov eax, [eax+0x08]
    c.eax = c.eax + c.ecx * 8;  // 0005CD29 lea eax, [eax+ecx*8]
    c.ecx = uint32_t(R8(c.eax + 0x1u));  // 0005CD2C movzx ecx, byte ptr [eax+0x01]
    W32(c.esp + 0x18u, c.eax);  // 0005CD30 mov [esp+0x18], eax
    W32(c.esp + 0x28u, R32(c.esp + 0x28u) >> (c.ecx & 31));  // 0005CD34 shr dword ptr [esp+0x28], cl
    c.eax = R32(c.esp + 0x18u);  // 0005CD38 mov eax, [esp+0x18]
    c.ecx = uint32_t(R8(c.eax + 0x1u));  // 0005CD3C movzx ecx, byte ptr [eax+0x01]
    c.eax = uint32_t(R8(c.eax));  // 0005CD40 movzx eax, byte ptr [eax]
    c.ebx = c.ebx - c.ecx;  // 0005CD43 sub ebx, ecx
    if (((c.eax & 0xFF) & 0x10u) != 0) {  // 0005CD47 jz 0x0005CD6C
        c.ecx = R32(c.esp + 0x10u);  // 0005CD49 mov ecx, [esp+0x10]
        c.eax = c.eax & 0xFu;  // 0005CD4D and eax, 0x0F
        W32(c.ecx + 0x8u, c.eax);  // 0005CD50 mov [ecx+0x08], eax
        c.eax = R32(c.esp + 0x18u);  // 0005CD53 mov eax, [esp+0x18]
        c.eax = R32(c.eax + 0x4u);  // 0005CD57 mov eax, [eax+0x04]
        W32(c.ecx + 0xCu, c.eax);  // 0005CD5A mov [ecx+0x0C], eax
        c.eax = R32(c.esp + 0x14u);  // 0005CD5D mov eax, [esp+0x14]
        W32(c.ecx, 0x4u);  // 0005CD61 mov dword ptr [ecx], 0x04
        goto loc_0005CFE4;  // 0005CD67 jmp 0x0005CFE4
    }
    if (((c.eax & 0xFF) & 0x40u) != 0) goto loc_0005D03C;  // 0005CD6E jnz 0x0005D03C
loc_0005CD74:
    c.ecx = R32(c.esp + 0x10u);  // 0005CD74 mov ecx, [esp+0x10]
    W32(c.ecx + 0xCu, c.eax);  // 0005CD78 mov [ecx+0x0C], eax
    c.eax = R32(c.esp + 0x18u);  // 0005CD7B mov eax, [esp+0x18]
    c.ecx = R32(c.eax + 0x4u);  // 0005CD7F mov ecx, [eax+0x04]
    c.eax = c.eax + c.ecx * 8;  // 0005CD82 lea eax, [eax+ecx*8]
    c.ecx = R32(c.esp + 0x10u);  // 0005CD85 mov ecx, [esp+0x10]
    W32(c.ecx + 0x8u, c.eax);  // 0005CD89 mov [ecx+0x08], eax
    c.eax = R32(c.esp + 0x14u);  // 0005CD8C mov eax, [esp+0x14]
    goto loc_0005CFE4;  // 0005CD90 jmp 0x0005CFE4
loc_0005CD95:
    c.eax = R32(c.esp + 0x10u);  // 0005CD95 mov eax, [esp+0x10]
    c.eax = R32(c.eax + 0x8u);  // 0005CD99 mov eax, [eax+0x08]
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0005CD9E mov [esp+0x18], eax
    if (ua >= ub) goto loc_0005CDDB;  // 0005CDA2 jnb 0x0005CDDB
loc_0005CDA4:
    c.eax = R32(c.esp + 0x2Cu);  // 0005CDA4 mov eax, [esp+0x2C]
    if (c.eax == 0) goto loc_0005D051;  // 0005CDAA jz 0x0005D051
    c.eax = c.eax - 1u;  // 0005CDB0 dec eax
    W32(c.esp + 0x2Cu, c.eax);  // 0005CDB1 mov [esp+0x2C], eax
    c.eax = uint32_t(R8(c.ebp));  // 0005CDB5 movzx eax, byte ptr [ebp]
    c.ecx = c.ebx;  // 0005CDB9 mov ecx, ebx
    c.eax = c.eax << (c.ecx & 31);  // 0005CDBB shl eax, cl
    c.ecx = R32(c.esp + 0x28u);  // 0005CDBD mov ecx, [esp+0x28]
    c.ebx = c.ebx + 0x8u;  // 0005CDC1 add ebx, 0x08
    W32(c.esp + 0x30u, 0x0u);  // 0005CDC4 mov dword ptr [esp+0x30], 0x00
    c.ecx = c.ecx | c.eax;  // 0005CDCC or ecx, eax
    c.eax = R32(c.esp + 0x18u);  // 0005CDCE mov eax, [esp+0x18]
    c.ebp = c.ebp + 1u;  // 0005CDD2 inc ebp
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x28u, c.ecx);  // 0005CDD5 mov [esp+0x28], ecx
    if (ua < ub) goto loc_0005CDA4;  // 0005CDD9 jb 0x0005CDA4
loc_0005CDDB:
    c.ecx = R32(c.eax * 4 + 0x8A1D80u);  // 0005CDDB mov ecx, [eax*4+0x8A1D80]
    c.ecx = c.ecx & R32(c.esp + 0x28u);  // 0005CDE2 and ecx, [esp+0x28]
    c.eax = R32(c.esp + 0x10u);  // 0005CDE6 mov eax, [esp+0x10]
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) + c.ecx);  // 0005CDEA add [eax+0x0C], ecx
    c.ecx = R32(c.esp + 0x18u);  // 0005CDED mov ecx, [esp+0x18]
    W32(c.esp + 0x28u, R32(c.esp + 0x28u) >> (c.ecx & 31));  // 0005CDF1 shr dword ptr [esp+0x28], cl
    c.eax = c.ecx;  // 0005CDF5 mov eax, ecx
    c.ebx = c.ebx - c.eax;  // 0005CDF7 sub ebx, eax
    c.eax = R32(c.esp + 0x10u);  // 0005CDF9 mov eax, [esp+0x10]
    W32(c.eax, 0x5u);  // 0005CDFD mov dword ptr [eax], 0x05
loc_0005CE03:
    c.ecx = R32(c.esp + 0x10u);  // 0005CE03 mov ecx, [esp+0x10]
    c.eax = c.edx;  // 0005CE07 mov eax, edx
    c.eax = c.eax - R32(c.ecx + 0xCu);  // 0005CE09 sub eax, [ecx+0x0C]
    c.ecx = R32(c.esi + 0x28u);  // 0005CE0C mov ecx, [esi+0x28]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.eax);  // 0005CE11 mov [esp+0x1C], eax
    if (ua >= ub) goto loc_0005CE3B;  // 0005CE15 jnb 0x0005CE3B
    c.eax = R32(c.esi + 0x2Cu);  // 0005CE17 mov eax, [esi+0x2C]
    c.eax = c.eax - c.ecx;  // 0005CE1A sub eax, ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0005CE1C mov ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.eax);  // 0005CE20 mov [esp+0x20], eax
    goto loc_0005CE30;  // 0005CE24 jmp 0x0005CE30
loc_0005CE26:
    c.eax = R32(c.esp + 0x20u);  // 0005CE26 mov eax, [esp+0x20]
    // 0005CE2A lea ebx, [ebx] (filler)
loc_0005CE30:
    c.ecx = c.ecx + c.eax;  // 0005CE30 add ecx, eax
    if (c.ecx < R32(c.esi + 0x28u)) goto loc_0005CE26;  // 0005CE35 jb 0x0005CE26
    W32(c.esp + 0x1Cu, c.ecx);  // 0005CE37 mov [esp+0x1C], ecx
loc_0005CE3B:
    c.ecx = R32(c.esp + 0x10u);  // 0005CE3B mov ecx, [esp+0x10]
    c.eax = R32(c.ecx + 0x4u);  // 0005CE3F mov eax, [ecx+0x04]
    ua = c.eax;
    c.eax = R32(c.esp + 0x14u);  // 0005CE44 mov eax, [esp+0x14]
    if (ua == 0) goto loc_0005CFDE;  // 0005CE48 jz 0x0005CFDE
    // 0005CE4E mov edi, edi (filler)
loc_0005CE50:
    if (c.eax != 0) goto loc_0005CEE9;  // 0005CE52 jnz 0x0005CEE9
    c.eax = R32(c.esi + 0x2Cu);  // 0005CE58 mov eax, [esi+0x2C]
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0005CE5D mov [esp+0x18], eax
    if (ua != ub) goto loc_0005CE82;  // 0005CE61 jnz 0x0005CE82
    c.eax = R32(c.esi + 0x30u);  // 0005CE63 mov eax, [esi+0x30]
    c.ecx = R32(c.esi + 0x28u);  // 0005CE66 mov ecx, [esi+0x28]
    if (c.eax == c.ecx) goto loc_0005CE82;  // 0005CE6B jz 0x0005CE82
    c.edx = c.ecx;  // 0005CE6D mov edx, ecx
    if (c.edx < c.eax) {  // 0005CE71 jnb 0x0005CE78
        c.eax = c.eax - c.edx;  // 0005CE73 sub eax, edx
        c.eax = c.eax - 1u;  // 0005CE75 dec eax
        goto loc_0005CE7E;  // 0005CE76 jmp 0x0005CE7E
    }
    c.eax = R32(c.esp + 0x18u);  // 0005CE78 mov eax, [esp+0x18]
    c.eax = c.eax - c.edx;  // 0005CE7C sub eax, edx
loc_0005CE7E:
    if (c.eax != 0) goto loc_0005CEE9;  // 0005CE80 jnz 0x0005CEE9
loc_0005CE82:
    W32(c.esi + 0x34u, c.edx);  // 0005CE82 mov [esi+0x34], edx
    c.edx = R32(c.esp + 0x30u);  // 0005CE85 mov edx, [esp+0x30]
    Push(c, c.edx);  // 0005CE89 push edx
    Push(c, c.edi);  // 0005CE8A push edi
    Push(c, c.esi);  // 0005CE8B push esi
    CallAt(c, 0x0005D8F0, 0x0005CE91);  // 0005CE8C call 0x0005D8F0
    c.edx = R32(c.esi + 0x34u);  // 0005CE91 mov edx, [esi+0x34]
    W32(c.esp + 0x3Cu, c.eax);  // 0005CE94 mov [esp+0x3C], eax
    c.eax = R32(c.esi + 0x30u);  // 0005CE98 mov eax, [esi+0x30]
    c.esp = c.esp + 0xCu;  // 0005CE9B add esp, 0x0C
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x20u, c.eax);  // 0005CEA0 mov [esp+0x20], eax
    if (ua < ub) {  // 0005CEA4 jnb 0x0005CEAB
        c.eax = c.eax - c.edx;  // 0005CEA6 sub eax, edx
        c.eax = c.eax - 1u;  // 0005CEA8 dec eax
        goto loc_0005CEB0;  // 0005CEA9 jmp 0x0005CEB0
    }
    c.eax = R32(c.esi + 0x2Cu);  // 0005CEAB mov eax, [esi+0x2C]
    c.eax = c.eax - c.edx;  // 0005CEAE sub eax, edx
loc_0005CEB0:
    c.ecx = R32(c.esi + 0x2Cu);  // 0005CEB0 mov ecx, [esi+0x2C]
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);  // 0005CEB5 mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.ecx);  // 0005CEB9 mov [esp+0x18], ecx
    if (ua != ub) goto loc_0005CEE1;  // 0005CEBD jnz 0x0005CEE1
    c.ecx = R32(c.esi + 0x28u);  // 0005CEBF mov ecx, [esi+0x28]
    c.eax = R32(c.esp + 0x20u);  // 0005CEC2 mov eax, [esp+0x20]
    if (c.eax != c.ecx) {  // 0005CEC8 jz 0x0005CEDD
        c.edx = c.ecx;  // 0005CECA mov edx, ecx
        if (c.edx < c.eax) {  // 0005CECE jnb 0x0005CED5
            c.eax = c.eax - c.edx;  // 0005CED0 sub eax, edx
            c.eax = c.eax - 1u;  // 0005CED2 dec eax
            goto loc_0005CEE1;  // 0005CED3 jmp 0x0005CEE1
        }
        c.eax = R32(c.esp + 0x18u);  // 0005CED5 mov eax, [esp+0x18]
        c.eax = c.eax - c.edx;  // 0005CED9 sub eax, edx
        goto loc_0005CEE1;  // 0005CEDB jmp 0x0005CEE1
    }
    c.eax = R32(c.esp + 0x14u);  // 0005CEDD mov eax, [esp+0x14]
loc_0005CEE1:
    if (c.eax == 0) goto loc_0005D08C;  // 0005CEE3 jz 0x0005D08C
loc_0005CEE9:
    c.ecx = R32(c.esp + 0x1Cu);  // 0005CEE9 mov ecx, [esp+0x1C]
    SetLow8(c.ecx, uint32_t(R8(c.ecx)));  // 0005CEED mov cl, byte ptr [ecx]
    W8(c.edx, uint8_t((c.ecx & 0xFF)));  // 0005CEEF mov byte ptr [edx], cl
    c.ecx = R32(c.esp + 0x1Cu);  // 0005CEF1 mov ecx, [esp+0x1C]
    c.edx = c.edx + 1u;  // 0005CEF5 inc edx
    c.ecx = c.ecx + 1u;  // 0005CEF6 inc ecx
    c.eax = c.eax - 1u;  // 0005CEF7 dec eax
    ua = c.ecx; ub = R32(c.esi + 0x2Cu);
    W32(c.esp + 0x30u, 0x0u);  // 0005CEFB mov dword ptr [esp+0x30], 0x00
    W32(c.esp + 0x1Cu, c.ecx);  // 0005CF03 mov [esp+0x1C], ecx
    W32(c.esp + 0x14u, c.eax);  // 0005CF07 mov [esp+0x14], eax
    if (ua == ub) {  // 0005CF0B jnz 0x0005CF14
        c.ecx = R32(c.esi + 0x28u);  // 0005CF0D mov ecx, [esi+0x28]
        W32(c.esp + 0x1Cu, c.ecx);  // 0005CF10 mov [esp+0x1C], ecx
    }
    c.ecx = R32(c.esp + 0x10u);  // 0005CF14 mov ecx, [esp+0x10]
    W32(c.ecx + 0x4u, R32(c.ecx + 0x4u) - 1u);  // 0005CF18 dec [ecx+0x04]
    if (R32(c.ecx + 0x4u) != 0x0u) goto loc_0005CE50;  // 0005CF1F jnz 0x0005CE50
    goto loc_0005CFDE;  // 0005CF25 jmp 0x0005CFDE
loc_0005CF2A:
    if (c.eax != 0) goto loc_0005CFC3;  // 0005CF2C jnz 0x0005CFC3
    c.eax = R32(c.esi + 0x2Cu);  // 0005CF32 mov eax, [esi+0x2C]
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0005CF37 mov [esp+0x18], eax
    if (ua != ub) goto loc_0005CF5C;  // 0005CF3B jnz 0x0005CF5C
    c.eax = R32(c.esi + 0x30u);  // 0005CF3D mov eax, [esi+0x30]
    c.ecx = R32(c.esi + 0x28u);  // 0005CF40 mov ecx, [esi+0x28]
    if (c.eax == c.ecx) goto loc_0005CF5C;  // 0005CF45 jz 0x0005CF5C
    c.edx = c.ecx;  // 0005CF47 mov edx, ecx
    if (c.edx < c.eax) {  // 0005CF4B jnb 0x0005CF52
        c.eax = c.eax - c.edx;  // 0005CF4D sub eax, edx
        c.eax = c.eax - 1u;  // 0005CF4F dec eax
        goto loc_0005CF58;  // 0005CF50 jmp 0x0005CF58
    }
    c.eax = R32(c.esp + 0x18u);  // 0005CF52 mov eax, [esp+0x18]
    c.eax = c.eax - c.edx;  // 0005CF56 sub eax, edx
loc_0005CF58:
    if (c.eax != 0) goto loc_0005CFC3;  // 0005CF5A jnz 0x0005CFC3
loc_0005CF5C:
    W32(c.esi + 0x34u, c.edx);  // 0005CF5C mov [esi+0x34], edx
    c.edx = R32(c.esp + 0x30u);  // 0005CF5F mov edx, [esp+0x30]
    Push(c, c.edx);  // 0005CF63 push edx
    Push(c, c.edi);  // 0005CF64 push edi
    Push(c, c.esi);  // 0005CF65 push esi
    CallAt(c, 0x0005D8F0, 0x0005CF6B);  // 0005CF66 call 0x0005D8F0
    c.edx = R32(c.esi + 0x34u);  // 0005CF6B mov edx, [esi+0x34]
    W32(c.esp + 0x3Cu, c.eax);  // 0005CF6E mov [esp+0x3C], eax
    c.eax = R32(c.esi + 0x30u);  // 0005CF72 mov eax, [esi+0x30]
    c.esp = c.esp + 0xCu;  // 0005CF75 add esp, 0x0C
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x20u, c.eax);  // 0005CF7A mov [esp+0x20], eax
    if (ua < ub) {  // 0005CF7E jnb 0x0005CF85
        c.eax = c.eax - c.edx;  // 0005CF80 sub eax, edx
        c.eax = c.eax - 1u;  // 0005CF82 dec eax
        goto loc_0005CF8A;  // 0005CF83 jmp 0x0005CF8A
    }
    c.eax = R32(c.esi + 0x2Cu);  // 0005CF85 mov eax, [esi+0x2C]
    c.eax = c.eax - c.edx;  // 0005CF88 sub eax, edx
loc_0005CF8A:
    c.ecx = R32(c.esi + 0x2Cu);  // 0005CF8A mov ecx, [esi+0x2C]
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);  // 0005CF8F mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.ecx);  // 0005CF93 mov [esp+0x18], ecx
    if (ua != ub) goto loc_0005CFBB;  // 0005CF97 jnz 0x0005CFBB
    c.ecx = R32(c.esi + 0x28u);  // 0005CF99 mov ecx, [esi+0x28]
    c.eax = R32(c.esp + 0x20u);  // 0005CF9C mov eax, [esp+0x20]
    if (c.eax != c.ecx) {  // 0005CFA2 jz 0x0005CFB7
        c.edx = c.ecx;  // 0005CFA4 mov edx, ecx
        if (c.edx < c.eax) {  // 0005CFA8 jnb 0x0005CFAF
            c.eax = c.eax - c.edx;  // 0005CFAA sub eax, edx
            c.eax = c.eax - 1u;  // 0005CFAC dec eax
            goto loc_0005CFBB;  // 0005CFAD jmp 0x0005CFBB
        }
        c.eax = R32(c.esp + 0x18u);  // 0005CFAF mov eax, [esp+0x18]
        c.eax = c.eax - c.edx;  // 0005CFB3 sub eax, edx
        goto loc_0005CFBB;  // 0005CFB5 jmp 0x0005CFBB
    }
    c.eax = R32(c.esp + 0x14u);  // 0005CFB7 mov eax, [esp+0x14]
loc_0005CFBB:
    if (c.eax == 0) goto loc_0005D08C;  // 0005CFBD jz 0x0005D08C
loc_0005CFC3:
    c.ecx = R32(c.esp + 0x10u);  // 0005CFC3 mov ecx, [esp+0x10]
    SetLow8(c.ecx, uint32_t(R8(c.ecx + 0x8u)));  // 0005CFC7 mov cl, byte ptr [ecx+0x08]
    W8(c.edx, uint8_t((c.ecx & 0xFF)));  // 0005CFCA mov byte ptr [edx], cl
    c.ecx = R32(c.esp + 0x10u);  // 0005CFCC mov ecx, [esp+0x10]
    c.edx = c.edx + 1u;  // 0005CFD0 inc edx
    c.eax = c.eax - 1u;  // 0005CFD1 dec eax
    W32(c.esp + 0x30u, 0x0u);  // 0005CFD2 mov dword ptr [esp+0x30], 0x00
    W32(c.esp + 0x14u, c.eax);  // 0005CFDA mov [esp+0x14], eax
loc_0005CFDE:
    W32(c.ecx, 0x0u);  // 0005CFDE mov dword ptr [ecx], 0x00
loc_0005CFE4:
    c.ecx = R32(c.esp + 0x10u);  // 0005CFE4 mov ecx, [esp+0x10]
    c.ecx = R32(c.ecx);  // 0005CFE8 mov ecx, [ecx]
    if (c.ecx <= 0x9u) goto loc_0005CAA0;  // 0005CFED jbe 0x0005CAA0
loc_0005CFF3:
    Push(c, 0xFFFFFFFEu);  // 0005CFF3 push 0xFFFFFFFE
loc_0005CFF5:
    c.ecx = R32(c.esp + 0x2Cu);  // 0005CFF5 mov ecx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 0005CFF9 mov eax, [esp+0x30]
    W32(c.esi + 0x20u, c.ecx);  // 0005CFFD mov [esi+0x20], ecx
    W32(c.esi + 0x1Cu, c.ebx);  // 0005D000 mov [esi+0x1C], ebx
    c.ebx = R32(c.edi);  // 0005D003 mov ebx, [edi]
    W32(c.edi + 0x4u, c.eax);  // 0005D005 mov [edi+0x04], eax
    c.eax = R32(c.edi + 0x8u);  // 0005D008 mov eax, [edi+0x08]
    c.ecx = c.ebp;  // 0005D00B mov ecx, ebp
    c.ecx = c.ecx - c.ebx;  // 0005D00D sub ecx, ebx
    c.eax = c.eax + c.ecx;  // 0005D00F add eax, ecx
    W32(c.edi + 0x8u, c.eax);  // 0005D011 mov [edi+0x08], eax
loc_0005D014:
    Push(c, c.edi);  // 0005D014 push edi
    W32(c.edi, c.ebp);  // 0005D015 mov [edi], ebp
    Push(c, c.esi);  // 0005D017 push esi
    W32(c.esi + 0x34u, c.edx);  // 0005D018 mov [esi+0x34], edx
    CallAt(c, 0x0005D8F0, 0x0005D020);  // 0005D01B call 0x0005D8F0
    c.esp = c.esp + 0xCu;  // 0005D020 add esp, 0x0C
    c.edi = Pop(c);  // 0005D023 pop edi
    c.esi = Pop(c);  // 0005D024 pop esi
    c.ebp = Pop(c);  // 0005D025 pop ebp
    c.ebx = Pop(c);  // 0005D026 pop ebx
    c.esp = c.esp + 0x14u;  // 0005D027 add esp, 0x14
    return Ret(c);  // 0005D02A ret
loc_0005D02B:
    W32(c.eax, 0x9u);  // 0005D02B mov dword ptr [eax], 0x09
    W32(c.edi + 0x18u, 0x7BBE88u);  // 0005D031 mov dword ptr [edi+0x18], 0x7BBE88
    Push(c, 0xFFFFFFFDu);  // 0005D038 push 0xFFFFFFFD
    goto loc_0005CFF5;  // 0005D03A jmp 0x0005CFF5
loc_0005D03C:
    c.eax = R32(c.esp + 0x10u);  // 0005D03C mov eax, [esp+0x10]
    W32(c.eax, 0x9u);  // 0005D040 mov dword ptr [eax], 0x09
    W32(c.edi + 0x18u, 0x7BBE70u);  // 0005D046 mov dword ptr [edi+0x18], 0x7BBE70
    Push(c, 0xFFFFFFFDu);  // 0005D04D push 0xFFFFFFFD
    goto loc_0005CFF5;  // 0005D04F jmp 0x0005CFF5
loc_0005D051:
    c.eax = R32(c.esp + 0x28u);  // 0005D051 mov eax, [esp+0x28]
    W32(c.esi + 0x20u, c.eax);  // 0005D055 mov [esi+0x20], eax
    W32(c.esi + 0x1Cu, c.ebx);  // 0005D058 mov [esi+0x1C], ebx
    c.ebx = R32(c.edi);  // 0005D05B mov ebx, [edi]
    c.eax = R32(c.edi + 0x8u);  // 0005D05D mov eax, [edi+0x08]
    c.ecx = c.ebp;  // 0005D060 mov ecx, ebp
    c.ecx = c.ecx - c.ebx;  // 0005D062 sub ecx, ebx
    c.eax = c.eax + c.ecx;  // 0005D064 add eax, ecx
    W32(c.edi + 0x4u, 0x0u);  // 0005D066 mov dword ptr [edi+0x04], 0x00
    W32(c.edi + 0x8u, c.eax);  // 0005D06D mov [edi+0x08], eax
    W32(c.edi, c.ebp);  // 0005D070 mov [edi], ebp
    W32(c.esi + 0x34u, c.edx);  // 0005D072 mov [esi+0x34], edx
    c.edx = R32(c.esp + 0x30u);  // 0005D075 mov edx, [esp+0x30]
    Push(c, c.edx);  // 0005D079 push edx
    Push(c, c.edi);  // 0005D07A push edi
    Push(c, c.esi);  // 0005D07B push esi
    CallAt(c, 0x0005D8F0, 0x0005D081);  // 0005D07C call 0x0005D8F0
    c.esp = c.esp + 0xCu;  // 0005D081 add esp, 0x0C
    c.edi = Pop(c);  // 0005D084 pop edi
    c.esi = Pop(c);  // 0005D085 pop esi
    c.ebp = Pop(c);  // 0005D086 pop ebp
    c.ebx = Pop(c);  // 0005D087 pop ebx
    c.esp = c.esp + 0x14u;  // 0005D088 add esp, 0x14
    return Ret(c);  // 0005D08B ret
loc_0005D08C:
    c.eax = R32(c.esp + 0x28u);  // 0005D08C mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 0005D090 mov ecx, [esp+0x2C]
    W32(c.esi + 0x20u, c.eax);  // 0005D094 mov [esi+0x20], eax
    W32(c.esi + 0x1Cu, c.ebx);  // 0005D097 mov [esi+0x1C], ebx
    c.ebx = R32(c.edi);  // 0005D09A mov ebx, [edi]
    W32(c.edi + 0x4u, c.ecx);  // 0005D09C mov [edi+0x04], ecx
    c.ecx = R32(c.edi + 0x8u);  // 0005D09F mov ecx, [edi+0x08]
    c.eax = c.ebp;  // 0005D0A2 mov eax, ebp
    c.eax = c.eax - c.ebx;  // 0005D0A4 sub eax, ebx
    c.ecx = c.ecx + c.eax;  // 0005D0A6 add ecx, eax
    W32(c.edi + 0x8u, c.ecx);  // 0005D0A8 mov [edi+0x08], ecx
    c.ecx = R32(c.esp + 0x30u);  // 0005D0AB mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 0005D0AF push ecx
    goto loc_0005D014;  // 0005D0B0 jmp 0x0005D014
loc_0005D0B5:
    if (c.ebx > 0x7u) {  // 0005D0B8 jbe 0x0005D0C7
        c.ecx = R32(c.esp + 0x2Cu);  // 0005D0BA mov ecx, [esp+0x2C]
        c.ebx = c.ebx - 0x8u;  // 0005D0BE sub ebx, 0x08
        c.ecx = c.ecx + 1u;  // 0005D0C1 inc ecx
        W32(c.esp + 0x2Cu, c.ecx);  // 0005D0C2 mov [esp+0x2C], ecx
        c.ebp = c.ebp - 1u;  // 0005D0C6 dec ebp
    }
    W32(c.esi + 0x34u, c.edx);  // 0005D0C7 mov [esi+0x34], edx
    c.edx = R32(c.esp + 0x30u);  // 0005D0CA mov edx, [esp+0x30]
    Push(c, c.edx);  // 0005D0CE push edx
    Push(c, c.edi);  // 0005D0CF push edi
    Push(c, c.esi);  // 0005D0D0 push esi
    CallAt(c, 0x0005D8F0, 0x0005D0D6);  // 0005D0D1 call 0x0005D8F0
    c.edx = R32(c.esi + 0x34u);  // 0005D0D6 mov edx, [esi+0x34]
    c.ecx = R32(c.esi + 0x30u);  // 0005D0D9 mov ecx, [esi+0x30]
    c.esp = c.esp + 0xCu;  // 0005D0DC add esp, 0x0C
    if (c.ecx != c.edx) {  // 0005D0E1 jz 0x0005D103
        c.ecx = R32(c.esp + 0x28u);  // 0005D0E3 mov ecx, [esp+0x28]
        W32(c.esi + 0x20u, c.ecx);  // 0005D0E7 mov [esi+0x20], ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0005D0EA mov ecx, [esp+0x2C]
        W32(c.esi + 0x1Cu, c.ebx);  // 0005D0EE mov [esi+0x1C], ebx
        c.ebx = R32(c.edi);  // 0005D0F1 mov ebx, [edi]
        W32(c.edi + 0x4u, c.ecx);  // 0005D0F3 mov [edi+0x04], ecx
        c.ecx = c.ebp;  // 0005D0F6 mov ecx, ebp
        c.ecx = c.ecx - c.ebx;  // 0005D0F8 sub ecx, ebx
        W32(c.edi + 0x8u, R32(c.edi + 0x8u) + c.ecx);  // 0005D0FA add [edi+0x08], ecx
        Push(c, c.eax);  // 0005D0FD push eax
        goto loc_0005D014;  // 0005D0FE jmp 0x0005D014
    }
    c.eax = R32(c.esp + 0x10u);  // 0005D103 mov eax, [esp+0x10]
    W32(c.eax, 0x8u);  // 0005D107 mov dword ptr [eax], 0x08
loc_0005D10D:
    Push(c, 0x1u);  // 0005D10D push 0x01
    goto loc_0005CFF5;  // 0005D10F jmp 0x0005CFF5
loc_0005D114:
    c.eax = R32(c.esp + 0x28u);  // 0005D114 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 0005D118 mov ecx, [esp+0x2C]
    W32(c.esi + 0x20u, c.eax);  // 0005D11C mov [esi+0x20], eax
    W32(c.esi + 0x1Cu, c.ebx);  // 0005D11F mov [esi+0x1C], ebx
    c.ebx = R32(c.edi);  // 0005D122 mov ebx, [edi]
    W32(c.edi + 0x4u, c.ecx);  // 0005D124 mov [edi+0x04], ecx
    c.ecx = R32(c.edi + 0x8u);  // 0005D127 mov ecx, [edi+0x08]
    c.eax = c.ebp;  // 0005D12A mov eax, ebp
    c.eax = c.eax - c.ebx;  // 0005D12C sub eax, ebx
    c.ecx = c.ecx + c.eax;  // 0005D12E add ecx, eax
    W32(c.edi + 0x8u, c.ecx);  // 0005D130 mov [edi+0x08], ecx
    Push(c, 0xFFFFFFFDu);  // 0005D133 push 0xFFFFFFFD
    goto loc_0005D014;  // 0005D135 jmp 0x0005D014
}

// huft_build (0005D190): zlib's Huffman table build (eax the table's bits, ecx the code lengths; stack their count, the simple codes, the base and extra tables, the table pointer, the space, the used count and the work area): the lengths counted, the values sorted, and tables of up to 9 bits a level made; -5 for an incomplete set, -3 for an oversubscribed one
void huft_build(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xFCu;  // 0005D190 sub esp, 0xFC
    Push(c, c.ebx);  // 0005D196 push ebx
    Push(c, c.ebp);  // 0005D197 push ebp
    c.ebp = 0u;  // 0005D198 xor ebp, ebp
    Push(c, c.esi);  // 0005D19A push esi
    c.esi = R32(c.esp + 0x10Cu);  // 0005D19B mov esi, [esp+0x10C]
    Push(c, c.edi);  // 0005D1A2 push edi
    c.ebx = c.ecx;  // 0005D1A3 mov ebx, ecx
    c.edi = c.eax;  // 0005D1A5 mov edi, eax
    W32(c.esp + 0x50u, c.ebp);  // 0005D1A7 mov [esp+0x50], ebp
    W32(c.esp + 0x54u, c.ebp);  // 0005D1AB mov [esp+0x54], ebp
    W32(c.esp + 0x58u, c.ebp);  // 0005D1AF mov [esp+0x58], ebp
    W32(c.esp + 0x5Cu, c.ebp);  // 0005D1B3 mov [esp+0x5C], ebp
    W32(c.esp + 0x60u, c.ebp);  // 0005D1B7 mov [esp+0x60], ebp
    W32(c.esp + 0x64u, c.ebp);  // 0005D1BB mov [esp+0x64], ebp
    W32(c.esp + 0x68u, c.ebp);  // 0005D1BF mov [esp+0x68], ebp
    W32(c.esp + 0x6Cu, c.ebp);  // 0005D1C3 mov [esp+0x6C], ebp
    W32(c.esp + 0x70u, c.ebp);  // 0005D1C7 mov [esp+0x70], ebp
    W32(c.esp + 0x74u, c.ebp);  // 0005D1CB mov [esp+0x74], ebp
    W32(c.esp + 0x78u, c.ebp);  // 0005D1CF mov [esp+0x78], ebp
    W32(c.esp + 0x7Cu, c.ebp);  // 0005D1D3 mov [esp+0x7C], ebp
    W32(c.esp + 0x80u, c.ebp);  // 0005D1D7 mov [esp+0x80], ebp
    W32(c.esp + 0x84u, c.ebp);  // 0005D1DE mov [esp+0x84], ebp
    W32(c.esp + 0x88u, c.ebp);  // 0005D1E5 mov [esp+0x88], ebp
    W32(c.esp + 0x8Cu, c.ebp);  // 0005D1EC mov [esp+0x8C], ebp
    c.eax = c.ebx;  // 0005D1F3 mov eax, ebx
    c.edx = c.esi;  // 0005D1F5 mov edx, esi
    goto loc_0005D200;  // 0005D1F7 jmp 0x0005D200
loc_0005D200:
    c.ecx = R32(c.eax);  // 0005D200 mov ecx, [eax]
    W32(c.esp + c.ecx * 4 + 0x50u, R32(c.esp + c.ecx * 4 + 0x50u) + 1u);  // 0005D202 inc [esp+ecx*4+0x50]
    c.ecx = c.esp + c.ecx * 4 + 0x50u;  // 0005D206 lea ecx, [esp+ecx*4+0x50]
    c.eax = c.eax + 0x4u;  // 0005D20A add eax, 0x04
    c.edx = c.edx - 1u;  // 0005D20D dec edx
    if (c.edx != 0) goto loc_0005D200;  // 0005D20E jnz 0x0005D200
    if (R32(c.esp + 0x50u) != c.esi) goto loc_0005D22E;  // 0005D214 jnz 0x0005D22E
    c.eax = R32(c.esp + 0x120u);  // 0005D216 mov eax, [esp+0x120]
    W32(c.eax, c.ebp);  // 0005D21D mov [eax], ebp
    W32(c.edi, c.ebp);  // 0005D21F mov [edi], ebp
loc_0005D221:
    c.edi = Pop(c);  // 0005D221 pop edi
    c.esi = Pop(c);  // 0005D222 pop esi
    c.ebp = Pop(c);  // 0005D223 pop ebp
    c.eax = 0u;  // 0005D224 xor eax, eax
    c.ebx = Pop(c);  // 0005D226 pop ebx
    c.esp = c.esp + 0xFCu;  // 0005D227 add esp, 0xFC
    return Ret(c);  // 0005D22D ret
loc_0005D22E:
    c.eax = R32(c.edi);  // 0005D22E mov eax, [edi]
    W32(c.esp + 0x10u, c.eax);  // 0005D230 mov [esp+0x10], eax
    c.ecx = 0x1u;  // 0005D234 mov ecx, 0x01
    // 0005D239 lea esp, [esp] (filler)
loc_0005D240:
    if (R32(c.esp + c.ecx * 4 + 0x50u) != c.ebp) goto loc_0005D278;  // 0005D244 jnz 0x0005D278
    if (R32(c.esp + c.ecx * 4 + 0x54u) == c.ebp) {  // 0005D24A jnz 0x0005D268
        if (R32(c.esp + c.ecx * 4 + 0x58u) != c.ebp) goto loc_0005D26B;  // 0005D250 jnz 0x0005D26B
        if (R32(c.esp + c.ecx * 4 + 0x5Cu) != c.ebp) goto loc_0005D270;  // 0005D256 jnz 0x0005D270
        if (R32(c.esp + c.ecx * 4 + 0x60u) != c.ebp) goto loc_0005D275;  // 0005D25C jnz 0x0005D275
        c.ecx = c.ecx + 0x5u;  // 0005D25E add ecx, 0x05
        if (c.ecx <= 0xFu) goto loc_0005D240;  // 0005D264 jbe 0x0005D240
        goto loc_0005D278;  // 0005D266 jmp 0x0005D278
    }
    c.ecx = c.ecx + 1u;  // 0005D268 inc ecx
    goto loc_0005D278;  // 0005D269 jmp 0x0005D278
loc_0005D26B:
    c.ecx = c.ecx + 0x2u;  // 0005D26B add ecx, 0x02
    goto loc_0005D278;  // 0005D26E jmp 0x0005D278
loc_0005D270:
    c.ecx = c.ecx + 0x3u;  // 0005D270 add ecx, 0x03
    goto loc_0005D278;  // 0005D273 jmp 0x0005D278
loc_0005D275:
    c.ecx = c.ecx + 0x4u;  // 0005D275 add ecx, 0x04
loc_0005D278:
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.ecx);  // 0005D27A mov [esp+0x14], ecx
    if (ua < ub) {  // 0005D27E jnb 0x0005D286
        W32(c.esp + 0x10u, c.ecx);  // 0005D280 mov [esp+0x10], ecx
        c.eax = c.ecx;  // 0005D284 mov eax, ecx
    }
    c.esi = 0xFu;  // 0005D286 mov esi, 0x0F
    goto loc_0005D290;  // 0005D28B jmp 0x0005D290
loc_0005D290:
    if (R32(c.esp + c.esi * 4 + 0x50u) == c.ebp) {  // 0005D294 jnz 0x0005D299
        c.esi = c.esi - 1u;  // 0005D296 dec esi
        if (c.esi != 0) goto loc_0005D290;  // 0005D297 jnz 0x0005D290
    }
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x28u, c.esi);  // 0005D29B mov [esp+0x28], esi
    if (ua > ub) {  // 0005D29F jbe 0x0005D2A7
        W32(c.esp + 0x10u, c.esi);  // 0005D2A1 mov [esp+0x10], esi
        c.eax = c.esi;  // 0005D2A5 mov eax, esi
    }
    c.edx = 0x1u;  // 0005D2A7 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0005D2AC shl edx, cl
    ua = c.ecx; ub = c.esi;
    W32(c.edi, c.eax);  // 0005D2B0 mov [edi], eax
    if (ua >= ub) goto loc_0005D2C5;  // 0005D2B2 jnb 0x0005D2C5
loc_0005D2B4:
    ua = c.edx; ub = R32(c.esp + c.ecx * 4 + 0x50u);
    c.edx = c.edx - R32(c.esp + c.ecx * 4 + 0x50u);  // 0005D2B4 sub edx, [esp+ecx*4+0x50]
    if (int32_t(ua - ub) < 0) goto loc_0005D668;  // 0005D2B8 js 0x0005D668
    c.ecx = c.ecx + 1u;  // 0005D2BE inc ecx
    c.edx = c.edx << 1u;  // 0005D2BF shl edx, 0x01
    if (c.ecx < c.esi) goto loc_0005D2B4;  // 0005D2C3 jb 0x0005D2B4
loc_0005D2C5:
    c.ecx = c.esi * 4;  // 0005D2C5 lea ecx, [esi*4]
    c.edi = c.esp + c.ecx * 1 + 0x50u;  // 0005D2CC lea edi, [esp+ecx*1+0x50]
    W32(c.esp + 0x30u, c.ecx);  // 0005D2D0 mov [esp+0x30], ecx
    c.ecx = R32(c.edi);  // 0005D2D4 mov ecx, [edi]
    ua = c.edx; ub = c.ecx;
    c.edx = c.edx - c.ecx;  // 0005D2D6 sub edx, ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0005D2D8 mov [esp+0x4C], edx
    if (int32_t(ua - ub) < 0) goto loc_0005D668;  // 0005D2DC js 0x0005D668
    c.ecx = c.ecx + c.edx;  // 0005D2E2 add ecx, edx
    W32(c.edi, c.ecx);  // 0005D2E4 mov [edi], ecx
    c.ecx = 0u;  // 0005D2E6 xor ecx, ecx
    c.esi = c.esi - 1u;  // 0005D2E8 dec esi
    ua = c.esi;
    W32(c.esp + 0x94u, c.ebp);  // 0005D2E9 mov [esp+0x94], ebp
    if (ua == 0) goto loc_0005D305;  // 0005D2F0 jz 0x0005D305
    c.edi = 0u;  // 0005D2F2 xor edi, edi
loc_0005D2F4:
    c.ecx = c.ecx + R32(c.esp + c.edi * 1 + 0x54u);  // 0005D2F4 add ecx, [esp+edi*1+0x54]
    c.edi = c.edi + 0x4u;  // 0005D2F8 add edi, 0x04
    c.esi = c.esi - 1u;  // 0005D2FB dec esi
    ua = c.esi;
    W32(c.esp + c.edi * 1 + 0x94u, c.ecx);  // 0005D2FC mov [esp+edi*1+0x94], ecx
    if (ua != 0) goto loc_0005D2F4;  // 0005D303 jnz 0x0005D2F4
loc_0005D305:
    c.esi = c.ebx;  // 0005D305 mov esi, ebx
    c.edi = 0u;  // 0005D307 xor edi, edi
    // 0005D309 lea esp, [esp] (filler)
loc_0005D310:
    c.ecx = R32(c.esi);  // 0005D310 mov ecx, [esi]
    c.esi = c.esi + 0x4u;  // 0005D312 add esi, 0x04
    ua = c.ecx; ub = c.ebp;
    W32(c.esp + 0x20u, c.esi);  // 0005D317 mov [esp+0x20], esi
    if (ua != ub) {  // 0005D31B jz 0x0005D33C
        c.esi = R32(c.esp + c.ecx * 4 + 0x90u);  // 0005D31D mov esi, [esp+ecx*4+0x90]
        c.ebx = R32(c.esp + 0x12Cu);  // 0005D324 mov ebx, [esp+0x12C]
        c.ecx = c.esp + c.ecx * 4 + 0x90u;  // 0005D32B lea ecx, [esp+ecx*4+0x90]
        W32(c.ebx + c.esi * 4, c.edi);  // 0005D332 mov [ebx+esi*4], edi
        c.esi = c.esi + 1u;  // 0005D335 inc esi
        W32(c.ecx, c.esi);  // 0005D336 mov [ecx], esi
        c.esi = R32(c.esp + 0x20u);  // 0005D338 mov esi, [esp+0x20]
    }
    c.ecx = R32(c.esp + 0x110u);  // 0005D33C mov ecx, [esp+0x110]
    c.edi = c.edi + 1u;  // 0005D343 inc edi
    if (c.edi < c.ecx) goto loc_0005D310;  // 0005D346 jb 0x0005D310
    c.ecx = R32(c.esp + 0x30u);  // 0005D348 mov ecx, [esp+0x30]
    c.ecx = R32(c.esp + c.ecx * 1 + 0x90u);  // 0005D34C mov ecx, [esp+ecx*1+0x90]
    c.esi = R32(c.esp + 0x28u);  // 0005D353 mov esi, [esp+0x28]
    W32(c.esp + 0x110u, c.ecx);  // 0005D357 mov [esp+0x110], ecx
    c.ecx = R32(c.esp + 0x12Cu);  // 0005D35E mov ecx, [esp+0x12C]
    W32(c.esp + 0x20u, c.ecx);  // 0005D365 mov [esp+0x20], ecx
    c.ecx = R32(c.esp + 0x14u);  // 0005D369 mov ecx, [esp+0x14]
    c.ebx = c.eax;  // 0005D36D mov ebx, eax
    c.edi = 0u;  // 0005D36F xor edi, edi
    c.ebx = 0u - c.ebx;  // 0005D371 neg ebx
    ua = c.ecx; ub = c.esi;
    W32(c.esp + 0x2Cu, c.ebp);  // 0005D375 mov [esp+0x2C], ebp
    W32(c.esp + 0x90u, c.ebp);  // 0005D379 mov [esp+0x90], ebp
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0005D380 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(c.esp + 0xD0u, c.edi);  // 0005D388 mov [esp+0xD0], edi
    W32(c.esp + 0x30u, c.edi);  // 0005D38F mov [esp+0x30], edi
    if (int32_t(ua) > int32_t(ub)) goto loc_0005D645;  // 0005D393 jnle 0x0005D645
    c.esi = R32(c.esp + 0x38u);  // 0005D399 mov esi, [esp+0x38]
    c.edx = c.ecx - 0x1u;  // 0005D39D lea edx, [ecx-0x01]
    W32(c.esp + 0x40u, c.edx);  // 0005D3A0 mov [esp+0x40], edx
    c.edx = c.esp + c.ecx * 4 + 0x50u;  // 0005D3A4 lea edx, [esp+ecx*4+0x50]
    W32(c.esp + 0x24u, c.edx);  // 0005D3A8 mov [esp+0x24], edx
    // 0005D3AC lea esp, [esp] (filler)
loc_0005D3B0:
    c.edx = R32(c.esp + 0x24u);  // 0005D3B0 mov edx, [esp+0x24]
    c.edx = R32(c.edx);  // 0005D3B4 mov edx, [edx]
    ua = c.edx;
    W32(c.esp + 0x1Cu, c.edx);  // 0005D3B8 mov [esp+0x1C], edx
    if (ua == 0) goto loc_0005D624;  // 0005D3BC jz 0x0005D624
loc_0005D3C2:
    c.ecx = R32(c.esp + 0x1Cu);  // 0005D3C2 mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x14u);  // 0005D3C6 mov edx, [esp+0x14]
    c.ecx = c.ecx - 1u;  // 0005D3CA dec ecx
    W32(c.esp + 0x1Cu, c.ecx);  // 0005D3CB mov [esp+0x1C], ecx
    c.ecx = c.ebx + c.eax * 1;  // 0005D3CF lea ecx, [ebx+eax*1]
    if (int32_t(c.edx) <= int32_t(c.ecx)) goto loc_0005D4FC;  // 0005D3D4 jle 0x0005D4FC
    W32(c.esp + 0x3Cu, c.ecx);  // 0005D3DA mov [esp+0x3C], ecx
    c.ecx = c.ebx;  // 0005D3DE mov ecx, ebx
    c.ecx = c.ecx - c.eax;  // 0005D3E0 sub ecx, eax
    goto loc_0005D3F0;  // 0005D3E2 jmp 0x0005D3F0
loc_0005D3E4:
    c.eax = R32(c.esp + 0x10u);  // 0005D3E4 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x44u);  // 0005D3E8 mov ecx, [esp+0x44]
    // 0005D3EC lea esp, [esp] (filler)
loc_0005D3F0:
    c.ebp = R32(c.esp + 0x18u);  // 0005D3F0 mov ebp, [esp+0x18]
    c.edx = R32(c.esp + 0x28u);  // 0005D3F4 mov edx, [esp+0x28]
    c.ebp = c.ebp + 1u;  // 0005D3F8 inc ebp
    c.ebx = c.ebx + c.eax;  // 0005D3F9 add ebx, eax
    c.ecx = c.ecx + c.eax;  // 0005D3FB add ecx, eax
    W32(c.esp + 0x18u, c.ebp);  // 0005D3FD mov [esp+0x18], ebp
    c.ebp = R32(c.esp + 0x3Cu);  // 0005D401 mov ebp, [esp+0x3C]
    c.ebp = c.ebp + c.eax;  // 0005D405 add ebp, eax
    c.edx = c.edx - c.ebx;  // 0005D407 sub edx, ebx
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x44u, c.ecx);  // 0005D40B mov [esp+0x44], ecx
    c.ecx = R32(c.esp + 0x14u);  // 0005D40F mov ecx, [esp+0x14]
    if (ua > ub) c.edx = c.eax;  // 0005D413 cmovnbe edx, eax
    c.ecx = c.ecx - c.ebx;  // 0005D416 sub ecx, ebx
    c.eax = 0x1u;  // 0005D418 mov eax, 0x01
    W32(c.esp + 0x3Cu, c.ebp);  // 0005D41D mov [esp+0x3C], ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 0005D421 mov ebp, [esp+0x1C]
    c.eax = c.eax << (c.ecx & 31);  // 0005D425 shl eax, cl
    c.edi = c.ebp + 0x1u;  // 0005D427 lea edi, [ebp+0x01]
    if (c.eax <= c.edi) goto loc_0005D455;  // 0005D42C jbe 0x0005D455
    c.edi = c.edi | 0xFFFFFFFFu;  // 0005D42E or edi, 0xFFFFFFFF
    c.edi = c.edi - c.ebp;  // 0005D431 sub edi, ebp
    c.ebp = R32(c.esp + 0x24u);  // 0005D433 mov ebp, [esp+0x24]
    c.eax = c.eax + c.edi;  // 0005D437 add eax, edi
    if (c.ecx >= c.edx) goto loc_0005D455;  // 0005D43B jnb 0x0005D455
    c.ecx = c.ecx + 1u;  // 0005D43D inc ecx
    if (c.ecx >= c.edx) goto loc_0005D455;  // 0005D440 jnb 0x0005D455
loc_0005D442:
    c.edi = R32(c.ebp + 0x4u);  // 0005D442 mov edi, [ebp+0x04]
    c.ebp = c.ebp + 0x4u;  // 0005D445 add ebp, 0x04
    c.eax = c.eax << 1u;  // 0005D448 shl eax, 0x01
    if (c.eax <= c.edi) goto loc_0005D455;  // 0005D44C jbe 0x0005D455
    c.eax = c.eax - c.edi;  // 0005D44E sub eax, edi
    c.ecx = c.ecx + 1u;  // 0005D450 inc ecx
    if (c.ecx < c.edx) goto loc_0005D442;  // 0005D453 jb 0x0005D442
loc_0005D455:
    c.eax = R32(c.esp + 0x128u);  // 0005D455 mov eax, [esp+0x128]
    c.eax = R32(c.eax);  // 0005D45C mov eax, [eax]
    c.edi = 0x1u;  // 0005D45E mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 0005D463 shl edi, cl
    c.edx = c.eax + c.edi * 1;  // 0005D465 lea edx, [eax+edi*1]
    if (c.edx > 0x5A0u) goto loc_0005D668;  // 0005D46E jnbe 0x0005D668
    c.ebp = R32(c.esp + 0x124u);  // 0005D474 mov ebp, [esp+0x124]
    c.ebp = c.ebp + c.eax * 8;  // 0005D47B lea ebp, [ebp+eax*8]
    c.eax = R32(c.esp + 0x18u);  // 0005D47F mov eax, [esp+0x18]
    c.eax = c.esp + c.eax * 4 + 0xD0u;  // 0005D483 lea eax, [esp+eax*4+0xD0]
    W32(c.esp + 0x48u, c.eax);  // 0005D48A mov [esp+0x48], eax
    W32(c.eax, c.ebp);  // 0005D48E mov [eax], ebp
    c.eax = R32(c.esp + 0x128u);  // 0005D490 mov eax, [esp+0x128]
    W32(c.eax, c.edx);  // 0005D497 mov [eax], edx
    c.eax = R32(c.esp + 0x18u);  // 0005D499 mov eax, [esp+0x18]
    ua = c.eax;
    W32(c.esp + 0x30u, c.ebp);  // 0005D49F mov [esp+0x30], ebp
    if (ua != 0) {  // 0005D4A3 jz 0x0005D4E1
        c.esi = R32(c.esp + 0x2Cu);  // 0005D4A5 mov esi, [esp+0x2C]
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x10u)));  // 0005D4A9 mov dl, byte ptr [esp+0x10]
        W32(c.esp + c.eax * 4 + 0x90u, c.esi);  // 0005D4AD mov [esp+eax*4+0x90], esi
        W8(c.esp + 0x34u, uint8_t((c.ecx & 0xFF)));  // 0005D4B4 mov byte ptr [esp+0x34], cl
        c.ecx = R32(c.esp + 0x44u);  // 0005D4B8 mov ecx, [esp+0x44]
        c.eax = c.esi;  // 0005D4BC mov eax, esi
        c.eax = c.eax >> (c.ecx & 31);  // 0005D4BE shr eax, cl
        c.ecx = R32(c.esp + 0x48u);  // 0005D4C0 mov ecx, [esp+0x48]
        c.ecx = R32(c.ecx - 0x4u);  // 0005D4C4 mov ecx, [ecx-0x04]
        c.esi = c.ebp;  // 0005D4C7 mov esi, ebp
        c.esi = c.esi - c.ecx;  // 0005D4C9 sub esi, ecx
        W8(c.esp + 0x35u, uint8_t((c.edx & 0xFF)));  // 0005D4CB mov byte ptr [esp+0x35], dl
        c.edx = R32(c.esp + 0x34u);  // 0005D4CF mov edx, [esp+0x34]
        c.esi = uint32_t(int32_t(c.esi) >> 3u);  // 0005D4D3 sar esi, 0x03
        c.esi = c.esi - c.eax;  // 0005D4D6 sub esi, eax
        W32(c.ecx + c.eax * 8, c.edx);  // 0005D4D8 mov [ecx+eax*8], edx
        W32(c.ecx + c.eax * 8 + 0x4u, c.esi);  // 0005D4DB mov [ecx+eax*8+0x04], esi
        goto loc_0005D4EA;  // 0005D4DF jmp 0x0005D4EA
    }
    c.eax = R32(c.esp + 0x120u);  // 0005D4E1 mov eax, [esp+0x120]
    W32(c.eax, c.ebp);  // 0005D4E8 mov [eax], ebp
loc_0005D4EA:
    c.ecx = R32(c.esp + 0x3Cu);  // 0005D4EA mov ecx, [esp+0x3C]
    if (int32_t(R32(c.esp + 0x14u)) > int32_t(c.ecx)) goto loc_0005D3E4;  // 0005D4F2 jnle 0x0005D3E4
    c.ebp = R32(c.esp + 0x2Cu);  // 0005D4F8 mov ebp, [esp+0x2C]
loc_0005D4FC:
    c.edx = R32(c.esp + 0x14u);  // 0005D4FC mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x12Cu);  // 0005D500 mov ecx, [esp+0x12C]
    SetLow8(c.eax, (c.edx & 0xFF));  // 0005D507 mov al, dl
    SetLow8(c.eax, (c.eax & 0xFF) - (c.ebx & 0xFF));  // 0005D509 sub al, bl
    W8(c.esp + 0x35u, uint8_t((c.eax & 0xFF)));  // 0005D50B mov byte ptr [esp+0x35], al
    c.eax = R32(c.esp + 0x110u);  // 0005D50F mov eax, [esp+0x110]
    c.ecx = c.ecx + c.eax * 4;  // 0005D516 lea ecx, [ecx+eax*4]
    c.eax = R32(c.esp + 0x20u);  // 0005D519 mov eax, [esp+0x20]
    if (c.eax >= c.ecx) {  // 0005D51F jb 0x0005D528
        W8(c.esp + 0x34u, uint8_t(0xC0u));  // 0005D521 mov byte ptr [esp+0x34], 0xC0
        goto loc_0005D570;  // 0005D526 jmp 0x0005D570
    }
    c.esi = R32(c.eax);  // 0005D528 mov esi, [eax]
    c.ecx = R32(c.esp + 0x114u);  // 0005D52A mov ecx, [esp+0x114]
    if (c.esi < c.ecx) {  // 0005D533 jnb 0x0005D549
        SetLow8(c.ecx, (c.esi < 0x100u) ? 1u : 0u);  // 0005D53B setb cl
        SetLow8(c.ecx, (c.ecx & 0xFF) - 1u);  // 0005D53E dec cl
        c.ecx = c.ecx & 0x60u;  // 0005D540 and ecx, 0x60
        W8(c.esp + 0x34u, uint8_t((c.ecx & 0xFF)));  // 0005D543 mov byte ptr [esp+0x34], cl
        goto loc_0005D569;  // 0005D547 jmp 0x0005D569
    }
    c.esi = c.esi - c.ecx;  // 0005D549 sub esi, ecx
    c.ecx = R32(c.esp + 0x11Cu);  // 0005D54B mov ecx, [esp+0x11C]
    c.esi = c.esi << 2u;  // 0005D552 shl esi, 0x02
    SetLow8(c.ecx, uint32_t(R8(c.esi + c.ecx * 1)));  // 0005D555 mov cl, byte ptr [esi+ecx*1]
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x50u);  // 0005D558 add cl, 0x50
    W8(c.esp + 0x34u, uint8_t((c.ecx & 0xFF)));  // 0005D55B mov byte ptr [esp+0x34], cl
    c.ecx = R32(c.esp + 0x118u);  // 0005D55F mov ecx, [esp+0x118]
    c.esi = R32(c.esi + c.ecx * 1);  // 0005D566 mov esi, [esi+ecx*1]
loc_0005D569:
    c.eax = c.eax + 0x4u;  // 0005D569 add eax, 0x04
    W32(c.esp + 0x20u, c.eax);  // 0005D56C mov [esp+0x20], eax
loc_0005D570:
    c.ecx = c.edx;  // 0005D570 mov ecx, edx
    c.ecx = c.ecx - c.ebx;  // 0005D572 sub ecx, ebx
    c.edx = 0x1u;  // 0005D574 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0005D579 shl edx, cl
    c.eax = c.ebp;  // 0005D57B mov eax, ebp
    c.ecx = c.ebx;  // 0005D57D mov ecx, ebx
    c.eax = c.eax >> (c.ecx & 31);  // 0005D57F shr eax, cl
    if (c.eax >= c.edi) goto loc_0005D5AC;  // 0005D583 jnb 0x0005D5AC
    c.ecx = R32(c.esp + 0x30u);  // 0005D585 mov ecx, [esp+0x30]
    c.ecx = c.ecx + c.eax * 8;  // 0005D589 lea ecx, [ecx+eax*8]
    // 0005D58C lea esp, [esp] (filler)
loc_0005D590:
    c.ebp = R32(c.esp + 0x34u);  // 0005D590 mov ebp, [esp+0x34]
    W32(c.ecx, c.ebp);  // 0005D594 mov [ecx], ebp
    c.ebp = c.edx * 8;  // 0005D596 lea ebp, [edx*8]
    W32(c.ecx + 0x4u, c.esi);  // 0005D59D mov [ecx+0x04], esi
    c.eax = c.eax + c.edx;  // 0005D5A0 add eax, edx
    c.ecx = c.ecx + c.ebp;  // 0005D5A2 add ecx, ebp
    if (c.eax < c.edi) goto loc_0005D590;  // 0005D5A6 jb 0x0005D590
    c.ebp = R32(c.esp + 0x2Cu);  // 0005D5A8 mov ebp, [esp+0x2C]
loc_0005D5AC:
    c.ecx = R32(c.esp + 0x40u);  // 0005D5AC mov ecx, [esp+0x40]
    c.eax = 0x1u;  // 0005D5B0 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 0005D5B5 shl eax, cl
    if ((c.ebp & c.eax) == 0) goto loc_0005D5C8;  // 0005D5B9 jz 0x0005D5C8
    goto loc_0005D5C0;  // 0005D5BB jmp 0x0005D5C0
loc_0005D5C0:
    c.ebp = c.ebp ^ c.eax;  // 0005D5C0 xor ebp, eax
    c.eax = c.eax >> 1u;  // 0005D5C2 shr eax, 0x01
    if ((c.ebp & c.eax) != 0) goto loc_0005D5C0;  // 0005D5C6 jnz 0x0005D5C0
loc_0005D5C8:
    c.ecx = c.ebx;  // 0005D5C8 mov ecx, ebx
    c.edx = 0x1u;  // 0005D5CA mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0005D5CF shl edx, cl
    c.ebp = c.ebp ^ c.eax;  // 0005D5D1 xor ebp, eax
    c.eax = R32(c.esp + 0x18u);  // 0005D5D3 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + c.eax * 4 + 0x90u);  // 0005D5D7 mov ecx, [esp+eax*4+0x90]
    c.edx = c.edx - 1u;  // 0005D5DE dec edx
    c.edx = c.edx & c.ebp;  // 0005D5DF and edx, ebp
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x2Cu, c.ebp);  // 0005D5E3 mov [esp+0x2C], ebp
    if (ua == ub) goto loc_0005D610;  // 0005D5E7 jz 0x0005D610
    // 0005D5E9 lea esp, [esp] (filler)
loc_0005D5F0:
    c.ebx = c.ebx - R32(c.esp + 0x10u);  // 0005D5F0 sub ebx, [esp+0x10]
    c.ecx = c.ebx;  // 0005D5F4 mov ecx, ebx
    c.edx = 0x1u;  // 0005D5F6 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0005D5FB shl edx, cl
    c.ecx = R32(c.esp + c.eax * 4 + 0x8Cu);  // 0005D5FD mov ecx, [esp+eax*4+0x8C]
    c.eax = c.eax - 1u;  // 0005D604 dec eax
    c.edx = c.edx - 1u;  // 0005D605 dec edx
    c.edx = c.edx & c.ebp;  // 0005D606 and edx, ebp
    if (c.edx != c.ecx) goto loc_0005D5F0;  // 0005D60A jnz 0x0005D5F0
    W32(c.esp + 0x18u, c.eax);  // 0005D60C mov [esp+0x18], eax
loc_0005D610:
    c.eax = R32(c.esp + 0x1Cu);  // 0005D610 mov eax, [esp+0x1C]
    ua = c.eax;
    c.eax = R32(c.esp + 0x10u);  // 0005D616 mov eax, [esp+0x10]
    if (ua != 0) goto loc_0005D3C2;  // 0005D61A jnz 0x0005D3C2
    c.ecx = R32(c.esp + 0x14u);  // 0005D620 mov ecx, [esp+0x14]
loc_0005D624:
    W32(c.esp + 0x24u, R32(c.esp + 0x24u) + 0x4u);  // 0005D624 add dword ptr [esp+0x24], 0x04
    c.edx = R32(c.esp + 0x40u);  // 0005D629 mov edx, [esp+0x40]
    c.ecx = c.ecx + 1u;  // 0005D62D inc ecx
    c.edx = c.edx + 1u;  // 0005D62E inc edx
    W32(c.esp + 0x40u, c.edx);  // 0005D62F mov [esp+0x40], edx
    ua = c.ecx; ub = R32(c.esp + 0x28u);
    W32(c.esp + 0x14u, c.ecx);  // 0005D637 mov [esp+0x14], ecx
    if (int32_t(ua) <= int32_t(ub)) goto loc_0005D3B0;  // 0005D63B jle 0x0005D3B0
    c.edx = R32(c.esp + 0x4Cu);  // 0005D641 mov edx, [esp+0x4C]
loc_0005D645:
    if (c.edx == 0) goto loc_0005D221;  // 0005D647 jz 0x0005D221
    if (R32(c.esp + 0x28u) == 0x1u) goto loc_0005D221;  // 0005D652 jz 0x0005D221
    c.edi = Pop(c);  // 0005D658 pop edi
    c.esi = Pop(c);  // 0005D659 pop esi
    c.ebp = Pop(c);  // 0005D65A pop ebp
    c.eax = 0xFFFFFFFBu;  // 0005D65B mov eax, 0xFFFFFFFB
    c.ebx = Pop(c);  // 0005D660 pop ebx
    c.esp = c.esp + 0xFCu;  // 0005D661 add esp, 0xFC
    return Ret(c);  // 0005D667 ret
loc_0005D668:
    c.edi = Pop(c);  // 0005D668 pop edi
    c.esi = Pop(c);  // 0005D669 pop esi
    c.ebp = Pop(c);  // 0005D66A pop ebp
    c.eax = 0xFFFFFFFDu;  // 0005D66B mov eax, 0xFFFFFFFD
    c.ebx = Pop(c);  // 0005D670 pop ebx
    c.esp = c.esp + 0xFCu;  // 0005D671 add esp, 0xFC
    return Ret(c);  // 0005D677 ret
}

// inflate_fast (0005DA20): zlib's fast decode loop (stack the literal and distance bits, their tables, the block state, the stream): literals and matches decoded while 258 bytes of window and 10 of input are left, whole bytes of the bit buffer given back at the end; -3 and a message for a bad code
void inflate_fast(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;  // 0005DA20 sub esp, 0x14
    c.ecx = R32(c.esp + 0x28u);  // 0005DA23 mov ecx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 0005DA27 mov eax, [esp+0x2C]
    c.edx = R32(c.ecx + 0x20u);  // 0005DA2B mov edx, [ecx+0x20]
    Push(c, c.ebx);  // 0005DA2E push ebx
    Push(c, c.ebp);  // 0005DA2F push ebp
    c.ebp = R32(c.eax);  // 0005DA30 mov ebp, [eax]
    c.eax = R32(c.eax + 0x4u);  // 0005DA32 mov eax, [eax+0x04]
    Push(c, c.esi);  // 0005DA35 push esi
    c.esi = R32(c.ecx + 0x30u);  // 0005DA36 mov esi, [ecx+0x30]
    Push(c, c.edi);  // 0005DA39 push edi
    c.edi = R32(c.ecx + 0x34u);  // 0005DA3A mov edi, [ecx+0x34]
    ua = c.edi; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 0005DA3F mov [esp+0x10], eax
    c.eax = R32(c.ecx + 0x1Cu);  // 0005DA43 mov eax, [ecx+0x1C]
    W32(c.esp + 0x18u, c.ebp);  // 0005DA46 mov [esp+0x18], ebp
    if (ua < ub) {  // 0005DA4A jnb 0x0005DA55
        c.esi = c.esi - c.edi;  // 0005DA4C sub esi, edi
        c.esi = c.esi - 1u;  // 0005DA4E dec esi
        W32(c.esp + 0x14u, c.esi);  // 0005DA4F mov [esp+0x14], esi
        goto loc_0005DA5E;  // 0005DA53 jmp 0x0005DA5E
    }
    c.ecx = R32(c.ecx + 0x2Cu);  // 0005DA55 mov ecx, [ecx+0x2C]
    c.ecx = c.ecx - c.edi;  // 0005DA58 sub ecx, edi
    W32(c.esp + 0x14u, c.ecx);  // 0005DA5A mov [esp+0x14], ecx
loc_0005DA5E:
    c.ecx = R32(c.esp + 0x28u);  // 0005DA5E mov ecx, [esp+0x28]
    c.ecx = R32(c.ecx * 4 + 0x8A1D80u);  // 0005DA62 mov ecx, [ecx*4+0x8A1D80]
    W32(c.esp + 0x1Cu, c.ecx);  // 0005DA69 mov [esp+0x1C], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0005DA6D mov ecx, [esp+0x2C]
    c.ecx = R32(c.ecx * 4 + 0x8A1D80u);  // 0005DA71 mov ecx, [ecx*4+0x8A1D80]
    W32(c.esp + 0x2Cu, c.ecx);  // 0005DA78 mov [esp+0x2C], ecx
    // 0005DA7C lea esp, [esp] (filler)
loc_0005DA80:
    if (c.eax >= 0x14u) goto loc_0005DAA5;  // 0005DA83 jnb 0x0005DAA5
loc_0005DA85:
    c.ecx = R32(c.esp + 0x10u);  // 0005DA85 mov ecx, [esp+0x10]
    c.esi = uint32_t(R8(c.ebp));  // 0005DA89 movzx esi, byte ptr [ebp]
    c.ecx = c.ecx - 1u;  // 0005DA8D dec ecx
    W32(c.esp + 0x10u, c.ecx);  // 0005DA8E mov [esp+0x10], ecx
    c.ecx = c.eax;  // 0005DA92 mov ecx, eax
    c.esi = c.esi << (c.ecx & 31);  // 0005DA94 shl esi, cl
    c.eax = c.eax + 0x8u;  // 0005DA96 add eax, 0x08
    c.edx = c.edx | c.esi;  // 0005DA99 or edx, esi
    c.ebp = c.ebp + 1u;  // 0005DA9B inc ebp
    if (c.eax < 0x14u) goto loc_0005DA85;  // 0005DA9F jb 0x0005DA85
    W32(c.esp + 0x18u, c.ebp);  // 0005DAA1 mov [esp+0x18], ebp
loc_0005DAA5:
    c.ecx = R32(c.esp + 0x1Cu);  // 0005DAA5 mov ecx, [esp+0x1C]
    c.esi = R32(c.esp + 0x30u);  // 0005DAA9 mov esi, [esp+0x30]
    c.ecx = c.ecx & c.edx;  // 0005DAAD and ecx, edx
    c.ebx = uint32_t(R8(c.esi + c.ecx * 8));  // 0005DAAF movzx ebx, byte ptr [esi+ecx*8]
    c.esi = c.esi + c.ecx * 8;  // 0005DAB3 lea esi, [esi+ecx*8]
    c.ecx = uint32_t(R8(c.esi + 0x1u));  // 0005DAB6 movzx ecx, byte ptr [esi+0x01]
    c.edx = c.edx >> (c.ecx & 31);  // 0005DABA shr edx, cl
    if (c.ebx == 0) goto loc_0005DC6F;  // 0005DABE jz 0x0005DC6F
    c.ecx = uint32_t(R8(c.esi + 0x1u));  // 0005DAC4 movzx ecx, byte ptr [esi+0x01]
    c.eax = c.eax - c.ecx;  // 0005DAC8 sub eax, ecx
    if (((c.ebx & 0xFF) & 0x10u) != 0) goto loc_0005DB07;  // 0005DACD jnz 0x0005DB07
loc_0005DAD0:
    if (((c.ebx & 0xFF) & 0x40u) != 0) goto loc_0005DCF2;  // 0005DAD3 jnz 0x0005DCF2
    c.ecx = R32(c.ebx * 4 + 0x8A1D80u);  // 0005DAD9 mov ecx, [ebx*4+0x8A1D80]
    c.ebx = R32(c.esi + 0x4u);  // 0005DAE0 mov ebx, [esi+0x04]
    c.ecx = c.ecx & c.edx;  // 0005DAE3 and ecx, edx
    c.ecx = c.ecx + c.ebx;  // 0005DAE5 add ecx, ebx
    c.ebx = uint32_t(R8(c.esi + c.ecx * 8));  // 0005DAE7 movzx ebx, byte ptr [esi+ecx*8]
    c.esi = c.esi + c.ecx * 8;  // 0005DAEB lea esi, [esi+ecx*8]
    c.ecx = uint32_t(R8(c.esi + 0x1u));  // 0005DAEE movzx ecx, byte ptr [esi+0x01]
    c.edx = c.edx >> (c.ecx & 31);  // 0005DAF2 shr edx, cl
    if (c.ebx == 0) goto loc_0005DC6F;  // 0005DAF6 jz 0x0005DC6F
    c.ecx = uint32_t(R8(c.esi + 0x1u));  // 0005DAFC movzx ecx, byte ptr [esi+0x01]
    c.eax = c.eax - c.ecx;  // 0005DB00 sub eax, ecx
    if (((c.ebx & 0xFF) & 0x10u) == 0) goto loc_0005DAD0;  // 0005DB05 jz 0x0005DAD0
loc_0005DB07:
    c.ebx = c.ebx & 0xFu;  // 0005DB07 and ebx, 0x0F
    c.ecx = R32(c.ebx * 4 + 0x8A1D80u);  // 0005DB0A mov ecx, [ebx*4+0x8A1D80]
    c.ecx = c.ecx & c.edx;  // 0005DB11 and ecx, edx
    c.ecx = c.ecx + R32(c.esi + 0x4u);  // 0005DB13 add ecx, [esi+0x04]
    c.eax = c.eax - c.ebx;  // 0005DB16 sub eax, ebx
    W32(c.esp + 0x28u, c.ecx);  // 0005DB18 mov [esp+0x28], ecx
    c.ecx = c.ebx;  // 0005DB1C mov ecx, ebx
    c.edx = c.edx >> (c.ecx & 31);  // 0005DB1E shr edx, cl
    if (c.eax >= 0xFu) goto loc_0005DB45;  // 0005DB23 jnb 0x0005DB45
loc_0005DB25:
    c.ecx = R32(c.esp + 0x10u);  // 0005DB25 mov ecx, [esp+0x10]
    c.esi = uint32_t(R8(c.ebp));  // 0005DB29 movzx esi, byte ptr [ebp]
    c.ecx = c.ecx - 1u;  // 0005DB2D dec ecx
    W32(c.esp + 0x10u, c.ecx);  // 0005DB2E mov [esp+0x10], ecx
    c.ecx = c.eax;  // 0005DB32 mov ecx, eax
    c.esi = c.esi << (c.ecx & 31);  // 0005DB34 shl esi, cl
    c.eax = c.eax + 0x8u;  // 0005DB36 add eax, 0x08
    c.edx = c.edx | c.esi;  // 0005DB39 or edx, esi
    c.ebp = c.ebp + 1u;  // 0005DB3B inc ebp
    if (c.eax < 0xFu) goto loc_0005DB25;  // 0005DB3F jb 0x0005DB25
    W32(c.esp + 0x18u, c.ebp);  // 0005DB41 mov [esp+0x18], ebp
loc_0005DB45:
    c.ecx = R32(c.esp + 0x2Cu);  // 0005DB45 mov ecx, [esp+0x2C]
    c.esi = R32(c.esp + 0x34u);  // 0005DB49 mov esi, [esp+0x34]
    c.ecx = c.ecx & c.edx;  // 0005DB4D and ecx, edx
    c.ebx = uint32_t(R8(c.esi + c.ecx * 8));  // 0005DB4F movzx ebx, byte ptr [esi+ecx*8]
    c.esi = c.esi + c.ecx * 8;  // 0005DB53 lea esi, [esi+ecx*8]
    c.ecx = uint32_t(R8(c.esi + 0x1u));  // 0005DB56 movzx ecx, byte ptr [esi+0x01]
    c.edx = c.edx >> (c.ecx & 31);  // 0005DB5A shr edx, cl
    c.ecx = uint32_t(R8(c.esi + 0x1u));  // 0005DB5C movzx ecx, byte ptr [esi+0x01]
    c.eax = c.eax - c.ecx;  // 0005DB60 sub eax, ecx
    if (((c.ebx & 0xFF) & 0x10u) != 0) goto loc_0005DB96;  // 0005DB65 jnz 0x0005DB96
loc_0005DB67:
    if (((c.ebx & 0xFF) & 0x40u) != 0) goto loc_0005DCE5;  // 0005DB6A jnz 0x0005DCE5
    c.ecx = R32(c.ebx * 4 + 0x8A1D80u);  // 0005DB70 mov ecx, [ebx*4+0x8A1D80]
    c.ebx = R32(c.esi + 0x4u);  // 0005DB77 mov ebx, [esi+0x04]
    c.ecx = c.ecx & c.edx;  // 0005DB7A and ecx, edx
    c.ecx = c.ecx + c.ebx;  // 0005DB7C add ecx, ebx
    c.ebx = uint32_t(R8(c.esi + c.ecx * 8));  // 0005DB7E movzx ebx, byte ptr [esi+ecx*8]
    c.esi = c.esi + c.ecx * 8;  // 0005DB82 lea esi, [esi+ecx*8]
    c.ecx = uint32_t(R8(c.esi + 0x1u));  // 0005DB85 movzx ecx, byte ptr [esi+0x01]
    c.edx = c.edx >> (c.ecx & 31);  // 0005DB89 shr edx, cl
    c.eax = c.eax - c.ecx;  // 0005DB8B sub eax, ecx
    ua = (c.ebx & 0xFF); ub = 0x10u;
    W32(c.esp + 0x20u, c.ecx);  // 0005DB90 mov [esp+0x20], ecx
    if ((ua & ub) == 0) goto loc_0005DB67;  // 0005DB94 jz 0x0005DB67
loc_0005DB96:
    c.ebx = c.ebx & 0xFu;  // 0005DB96 and ebx, 0x0F
    if (c.eax >= c.ebx) goto loc_0005DBC3;  // 0005DB9B jnb 0x0005DBC3
    // 0005DB9D lea ecx, [ecx] (filler)
loc_0005DBA0:
    c.ecx = R32(c.esp + 0x10u);  // 0005DBA0 mov ecx, [esp+0x10]
    c.ebp = uint32_t(R8(c.ebp));  // 0005DBA4 movzx ebp, byte ptr [ebp]
    c.ecx = c.ecx - 1u;  // 0005DBA8 dec ecx
    W32(c.esp + 0x10u, c.ecx);  // 0005DBA9 mov [esp+0x10], ecx
    c.ecx = c.eax;  // 0005DBAD mov ecx, eax
    c.ebp = c.ebp << (c.ecx & 31);  // 0005DBAF shl ebp, cl
    c.eax = c.eax + 0x8u;  // 0005DBB1 add eax, 0x08
    c.edx = c.edx | c.ebp;  // 0005DBB4 or edx, ebp
    c.ebp = R32(c.esp + 0x18u);  // 0005DBB6 mov ebp, [esp+0x18]
    c.ebp = c.ebp + 1u;  // 0005DBBA inc ebp
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x18u, c.ebp);  // 0005DBBD mov [esp+0x18], ebp
    if (ua < ub) goto loc_0005DBA0;  // 0005DBC1 jb 0x0005DBA0
loc_0005DBC3:
    c.ecx = R32(c.esi + 0x4u);  // 0005DBC3 mov ecx, [esi+0x04]
    c.ebp = R32(c.ebx * 4 + 0x8A1D80u);  // 0005DBC6 mov ebp, [ebx*4+0x8A1D80]
    c.esi = R32(c.esp + 0x14u);  // 0005DBCD mov esi, [esp+0x14]
    c.ebp = c.ebp & c.edx;  // 0005DBD1 and ebp, edx
    c.ebp = c.ebp + c.ecx;  // 0005DBD3 add ebp, ecx
    c.ecx = c.ebx;  // 0005DBD5 mov ecx, ebx
    c.edx = c.edx >> (c.ecx & 31);  // 0005DBD7 shr edx, cl
    c.ecx = R32(c.esp + 0x28u);  // 0005DBD9 mov ecx, [esp+0x28]
    c.esi = c.esi - c.ecx;  // 0005DBDD sub esi, ecx
    W32(c.esp + 0x14u, c.esi);  // 0005DBDF mov [esp+0x14], esi
    c.esi = c.edi;  // 0005DBE3 mov esi, edi
    c.esi = c.esi - c.ebp;  // 0005DBE5 sub esi, ebp
    c.ebp = R32(c.esp + 0x38u);  // 0005DBE7 mov ebp, [esp+0x38]
    c.eax = c.eax - c.ebx;  // 0005DBEB sub eax, ebx
    c.ebx = R32(c.ebp + 0x28u);  // 0005DBED mov ebx, [ebp+0x28]
    if (c.esi >= c.ebx) goto loc_0005DC50;  // 0005DBF2 jnb 0x0005DC50
    c.ebp = R32(c.ebp + 0x2Cu);  // 0005DBF4 mov ebp, [ebp+0x2C]
    W32(c.esp + 0x28u, c.ebp);  // 0005DBF7 mov [esp+0x28], ebp
    c.ebp = c.ebp - c.ebx;  // 0005DBFB sub ebp, ebx
    // 0005DBFD lea ecx, [ecx] (filler)
loc_0005DC00:
    c.esi = c.esi + c.ebp;  // 0005DC00 add esi, ebp
    if (c.esi < c.ebx) goto loc_0005DC00;  // 0005DC04 jb 0x0005DC00
    c.ebp = R32(c.esp + 0x28u);  // 0005DC06 mov ebp, [esp+0x28]
    c.ebp = c.ebp - c.esi;  // 0005DC0A sub ebp, esi
    if (c.ecx <= c.ebp) goto loc_0005DC31;  // 0005DC0E jbe 0x0005DC31
    c.ecx = c.ecx - c.ebp;  // 0005DC10 sub ecx, ebp
loc_0005DC12:
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 0005DC12 mov bl, byte ptr [esi]
    W8(c.edi, uint8_t((c.ebx & 0xFF)));  // 0005DC14 mov byte ptr [edi], bl
    c.edi = c.edi + 1u;  // 0005DC16 inc edi
    c.esi = c.esi + 1u;  // 0005DC17 inc esi
    c.ebp = c.ebp - 1u;  // 0005DC18 dec ebp
    if (c.ebp != 0) goto loc_0005DC12;  // 0005DC19 jnz 0x0005DC12
    c.esi = R32(c.esp + 0x38u);  // 0005DC1B mov esi, [esp+0x38]
    c.esi = R32(c.esi + 0x28u);  // 0005DC1F mov esi, [esi+0x28]
loc_0005DC22:
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 0005DC22 mov bl, byte ptr [esi]
    W8(c.edi, uint8_t((c.ebx & 0xFF)));  // 0005DC24 mov byte ptr [edi], bl
    c.edi = c.edi + 1u;  // 0005DC26 inc edi
    c.esi = c.esi + 1u;  // 0005DC27 inc esi
    c.ecx = c.ecx - 1u;  // 0005DC28 dec ecx
    if (c.ecx != 0) goto loc_0005DC22;  // 0005DC29 jnz 0x0005DC22
    c.ebp = R32(c.esp + 0x18u);  // 0005DC2B mov ebp, [esp+0x18]
    goto loc_0005DC80;  // 0005DC2F jmp 0x0005DC80
loc_0005DC31:
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 0005DC31 mov bl, byte ptr [esi]
    W8(c.edi, uint8_t((c.ebx & 0xFF)));  // 0005DC33 mov byte ptr [edi], bl
    SetLow8(c.ebx, uint32_t(R8(c.esi + 0x1u)));  // 0005DC35 mov bl, byte ptr [esi+0x01]
    c.edi = c.edi + 1u;  // 0005DC38 inc edi
    c.esi = c.esi + 1u;  // 0005DC39 inc esi
    W8(c.edi, uint8_t((c.ebx & 0xFF)));  // 0005DC3A mov byte ptr [edi], bl
    c.edi = c.edi + 1u;  // 0005DC3C inc edi
    c.esi = c.esi + 1u;  // 0005DC3D inc esi
    c.ecx = c.ecx - 0x2u;  // 0005DC3E sub ecx, 0x02
loc_0005DC41:
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 0005DC41 mov bl, byte ptr [esi]
    W8(c.edi, uint8_t((c.ebx & 0xFF)));  // 0005DC43 mov byte ptr [edi], bl
    c.edi = c.edi + 1u;  // 0005DC45 inc edi
    c.esi = c.esi + 1u;  // 0005DC46 inc esi
    c.ecx = c.ecx - 1u;  // 0005DC47 dec ecx
    if (c.ecx != 0) goto loc_0005DC41;  // 0005DC48 jnz 0x0005DC41
    c.ebp = R32(c.esp + 0x18u);  // 0005DC4A mov ebp, [esp+0x18]
    goto loc_0005DC80;  // 0005DC4E jmp 0x0005DC80
loc_0005DC50:
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 0005DC50 mov bl, byte ptr [esi]
    W8(c.edi, uint8_t((c.ebx & 0xFF)));  // 0005DC52 mov byte ptr [edi], bl
    SetLow8(c.ebx, uint32_t(R8(c.esi + 0x1u)));  // 0005DC54 mov bl, byte ptr [esi+0x01]
    c.edi = c.edi + 1u;  // 0005DC57 inc edi
    c.esi = c.esi + 1u;  // 0005DC58 inc esi
    W8(c.edi, uint8_t((c.ebx & 0xFF)));  // 0005DC59 mov byte ptr [edi], bl
    c.edi = c.edi + 1u;  // 0005DC5B inc edi
    c.esi = c.esi + 1u;  // 0005DC5C inc esi
    c.ecx = c.ecx - 0x2u;  // 0005DC5D sub ecx, 0x02
loc_0005DC60:
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 0005DC60 mov bl, byte ptr [esi]
    W8(c.edi, uint8_t((c.ebx & 0xFF)));  // 0005DC62 mov byte ptr [edi], bl
    c.edi = c.edi + 1u;  // 0005DC64 inc edi
    c.esi = c.esi + 1u;  // 0005DC65 inc esi
    c.ecx = c.ecx - 1u;  // 0005DC66 dec ecx
    if (c.ecx != 0) goto loc_0005DC60;  // 0005DC67 jnz 0x0005DC60
    c.ebp = R32(c.esp + 0x18u);  // 0005DC69 mov ebp, [esp+0x18]
    goto loc_0005DC80;  // 0005DC6D jmp 0x0005DC80
loc_0005DC6F:
    c.eax = c.eax - c.ecx;  // 0005DC6F sub eax, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x4u)));  // 0005DC71 mov cl, byte ptr [esi+0x04]
    W8(c.edi, uint8_t((c.ecx & 0xFF)));  // 0005DC74 mov byte ptr [edi], cl
    c.ecx = R32(c.esp + 0x14u);  // 0005DC76 mov ecx, [esp+0x14]
    c.edi = c.edi + 1u;  // 0005DC7A inc edi
    c.ecx = c.ecx - 1u;  // 0005DC7B dec ecx
    W32(c.esp + 0x14u, c.ecx);  // 0005DC7C mov [esp+0x14], ecx
loc_0005DC80:
    if (R32(c.esp + 0x14u) >= 0x102u) {  // 0005DC88 jb 0x0005DC95
        if (R32(c.esp + 0x10u) >= 0xAu) goto loc_0005DA80;  // 0005DC8F jnb 0x0005DA80
    }
    c.esi = R32(c.esp + 0x3Cu);  // 0005DC95 mov esi, [esp+0x3C]
    c.ecx = R32(c.esi + 0x4u);  // 0005DC99 mov ecx, [esi+0x04]
    c.ecx = c.ecx - R32(c.esp + 0x10u);  // 0005DC9C sub ecx, [esp+0x10]
    c.ebx = c.eax;  // 0005DCA0 mov ebx, eax
    c.ebx = c.ebx >> 3u;  // 0005DCA2 shr ebx, 0x03
    if (c.ebx < c.ecx) c.ecx = c.ebx;  // 0005DCA7 cmovb ecx, ebx
    c.ebx = R32(c.esp + 0x38u);  // 0005DCAA mov ebx, [esp+0x38]
    W32(c.ebx + 0x20u, c.edx);  // 0005DCAE mov [ebx+0x20], edx
    c.edx = c.ecx * 8;  // 0005DCB1 lea edx, [ecx*8]
    c.eax = c.eax - c.edx;  // 0005DCB8 sub eax, edx
    W32(c.ebx + 0x1Cu, c.eax);  // 0005DCBA mov [ebx+0x1C], eax
    c.eax = R32(c.esp + 0x10u);  // 0005DCBD mov eax, [esp+0x10]
    c.edx = R32(c.esi);  // 0005DCC1 mov edx, [esi]
    c.ebp = c.ebp - c.ecx;  // 0005DCC3 sub ebp, ecx
    c.ecx = c.ecx + c.eax;  // 0005DCC5 add ecx, eax
    c.eax = R32(c.esi + 0x8u);  // 0005DCC7 mov eax, [esi+0x08]
    W32(c.esi + 0x4u, c.ecx);  // 0005DCCA mov [esi+0x04], ecx
    c.ecx = c.ebp;  // 0005DCCD mov ecx, ebp
    c.ecx = c.ecx - c.edx;  // 0005DCCF sub ecx, edx
    c.eax = c.eax + c.ecx;  // 0005DCD1 add eax, ecx
    W32(c.esi + 0x8u, c.eax);  // 0005DCD3 mov [esi+0x08], eax
    W32(c.esi, c.ebp);  // 0005DCD6 mov [esi], ebp
    W32(c.ebx + 0x34u, c.edi);  // 0005DCD8 mov [ebx+0x34], edi
    c.edi = Pop(c);  // 0005DCDB pop edi
    c.esi = Pop(c);  // 0005DCDC pop esi
    c.ebp = Pop(c);  // 0005DCDD pop ebp
    c.eax = 0u;  // 0005DCDE xor eax, eax
    c.ebx = Pop(c);  // 0005DCE0 pop ebx
    c.esp = c.esp + 0x14u;  // 0005DCE1 add esp, 0x14
    return Ret(c);  // 0005DCE4 ret
loc_0005DCE5:
    c.ecx = R32(c.esp + 0x3Cu);  // 0005DCE5 mov ecx, [esp+0x3C]
    W32(c.ecx + 0x18u, 0x7BBE70u);  // 0005DCE9 mov dword ptr [ecx+0x18], 0x7BBE70
    goto loc_0005DD55;  // 0005DCF0 jmp 0x0005DD55
loc_0005DCF2:
    if (((c.ebx & 0xFF) & 0x20u) != 0) {  // 0005DCF5 jz 0x0005DD4A
        c.esi = R32(c.esp + 0x3Cu);  // 0005DCF7 mov esi, [esp+0x3C]
        c.ecx = R32(c.esi + 0x4u);  // 0005DCFB mov ecx, [esi+0x04]
        c.ecx = c.ecx - R32(c.esp + 0x10u);  // 0005DCFE sub ecx, [esp+0x10]
        c.ebx = c.eax;  // 0005DD02 mov ebx, eax
        c.ebx = c.ebx >> 3u;  // 0005DD04 shr ebx, 0x03
        if (c.ebx < c.ecx) c.ecx = c.ebx;  // 0005DD09 cmovb ecx, ebx
        c.ebx = R32(c.esp + 0x38u);  // 0005DD0C mov ebx, [esp+0x38]
        W32(c.ebx + 0x20u, c.edx);  // 0005DD10 mov [ebx+0x20], edx
        c.edx = c.ecx * 8;  // 0005DD13 lea edx, [ecx*8]
        c.eax = c.eax - c.edx;  // 0005DD1A sub eax, edx
        W32(c.ebx + 0x1Cu, c.eax);  // 0005DD1C mov [ebx+0x1C], eax
        c.eax = R32(c.esp + 0x10u);  // 0005DD1F mov eax, [esp+0x10]
        c.edx = R32(c.esi);  // 0005DD23 mov edx, [esi]
        c.ebp = c.ebp - c.ecx;  // 0005DD25 sub ebp, ecx
        c.ecx = c.ecx + c.eax;  // 0005DD27 add ecx, eax
        c.eax = R32(c.esi + 0x8u);  // 0005DD29 mov eax, [esi+0x08]
        W32(c.esi + 0x4u, c.ecx);  // 0005DD2C mov [esi+0x04], ecx
        c.ecx = c.ebp;  // 0005DD2F mov ecx, ebp
        c.ecx = c.ecx - c.edx;  // 0005DD31 sub ecx, edx
        c.eax = c.eax + c.ecx;  // 0005DD33 add eax, ecx
        W32(c.esi + 0x8u, c.eax);  // 0005DD35 mov [esi+0x08], eax
        W32(c.esi, c.ebp);  // 0005DD38 mov [esi], ebp
        W32(c.ebx + 0x34u, c.edi);  // 0005DD3A mov [ebx+0x34], edi
        c.edi = Pop(c);  // 0005DD3D pop edi
        c.esi = Pop(c);  // 0005DD3E pop esi
        c.ebp = Pop(c);  // 0005DD3F pop ebp
        c.eax = 0x1u;  // 0005DD40 mov eax, 0x01
        c.ebx = Pop(c);  // 0005DD45 pop ebx
        c.esp = c.esp + 0x14u;  // 0005DD46 add esp, 0x14
        return Ret(c);  // 0005DD49 ret
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 0005DD4A mov ecx, [esp+0x3C]
    W32(c.ecx + 0x18u, 0x7BBE88u);  // 0005DD4E mov dword ptr [ecx+0x18], 0x7BBE88
loc_0005DD55:
    c.esi = R32(c.ecx + 0x4u);  // 0005DD55 mov esi, [ecx+0x04]
    c.esi = c.esi - R32(c.esp + 0x10u);  // 0005DD58 sub esi, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0005DD5C mov [esp+0x28], esi
    c.ebx = R32(c.esp + 0x28u);  // 0005DD60 mov ebx, [esp+0x28]
    c.esi = c.eax;  // 0005DD64 mov esi, eax
    c.esi = c.esi >> 3u;  // 0005DD66 shr esi, 0x03
    if (c.esi >= c.ebx) c.esi = c.ebx;  // 0005DD6B cmovnb esi, ebx
    c.ebx = R32(c.esp + 0x38u);  // 0005DD6E mov ebx, [esp+0x38]
    W32(c.ebx + 0x20u, c.edx);  // 0005DD72 mov [ebx+0x20], edx
    c.edx = c.esi * 8;  // 0005DD75 lea edx, [esi*8]
    c.eax = c.eax - c.edx;  // 0005DD7C sub eax, edx
    W32(c.ebx + 0x1Cu, c.eax);  // 0005DD7E mov [ebx+0x1C], eax
    c.eax = R32(c.esp + 0x10u);  // 0005DD81 mov eax, [esp+0x10]
    c.ebp = c.ebp - c.esi;  // 0005DD85 sub ebp, esi
    c.esi = c.esi + c.eax;  // 0005DD87 add esi, eax
    c.eax = R32(c.ecx + 0x8u);  // 0005DD89 mov eax, [ecx+0x08]
    W32(c.ecx + 0x4u, c.esi);  // 0005DD8C mov [ecx+0x04], esi
    c.esi = R32(c.ecx);  // 0005DD8F mov esi, [ecx]
    c.edx = c.ebp;  // 0005DD91 mov edx, ebp
    c.edx = c.edx - c.esi;  // 0005DD93 sub edx, esi
    c.eax = c.eax + c.edx;  // 0005DD95 add eax, edx
    W32(c.ecx, c.ebp);  // 0005DD97 mov [ecx], ebp
    W32(c.ecx + 0x8u, c.eax);  // 0005DD99 mov [ecx+0x08], eax
    W32(c.ebx + 0x34u, c.edi);  // 0005DD9C mov [ebx+0x34], edi
    c.edi = Pop(c);  // 0005DD9F pop edi
    c.esi = Pop(c);  // 0005DDA0 pop esi
    c.ebp = Pop(c);  // 0005DDA1 pop ebp
    c.eax = 0xFFFFFFFDu;  // 0005DDA2 mov eax, 0xFFFFFFFD
    c.ebx = Pop(c);  // 0005DDA7 pop ebx
    c.esp = c.esp + 0x14u;  // 0005DDA8 add esp, 0x14
    return Ret(c);  // 0005DDAB ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00058020) { decomp::inflate(ctx); }
DECOMP_FUNC(00059700) { decomp::deflate_slow(ctx); }
DECOMP_FUNC(0005A130) { decomp::inflate_blocks(ctx); }
DECOMP_FUNC(0005B3A0) { decomp::send_tree(ctx); }
DECOMP_FUNC(0005CA50) { decomp::inflate_codes(ctx); }
DECOMP_FUNC(0005D190) { decomp::huft_build(ctx); }
DECOMP_FUNC(0005DA20) { decomp::inflate_fast(ctx); }
