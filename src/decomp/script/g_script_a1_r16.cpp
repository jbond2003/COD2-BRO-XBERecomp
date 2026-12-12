// script / g_script, agent 1 round 16: the script VM's hash map insert, drafted by tools/decomp/draft.py and reviewed
// line by line against the game's listing (each line keeps the instruction it comes from): the same registers, pushes
// and return addresses as the game. Named by Ghidra.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// HashMap_Insert (000148B0): insert into a linear-hashing map of signed keys (esi the map; out, key pointer): as HashMap_Insert_10 (0x28780) with signed key compares, its bucket split through 0x28A50 and its new node made by 0x155D0 and counted by 0x151F0
void HashMap_Insert(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 000148B0 push ecx
    c.eax = R32(c.esi + 0xCu);  // 000148B1 mov eax, [esi+0x0C]
    c.ecx = R32(c.esi + 0x24u);  // 000148B4 mov ecx, [esi+0x24]
    Push(c, c.ebx);  // 000148B7 push ebx
    c.eax = c.eax >> 2u;  // 000148B8 shr eax, 0x02
    ua = c.ecx; ub = c.eax;
    Push(c, c.ebp);  // 000148BD push ebp
    Push(c, c.edi);  // 000148BE push edi
    if (ua > ub) goto loc_00014A19;  // 000148BF jnbe 0x00014A19
    c.edi = R32(c.esi + 0x14u);  // 000148C5 mov edi, [esi+0x14]
    ua = c.edi;
    c.edx = c.esi + 0x10u;  // 000148CA lea edx, [esi+0x10]
    if (ua == 0) {  // 000148CD jnz 0x000148D3
        c.eax = 0u;  // 000148CF xor eax, eax
        goto loc_000148DB;  // 000148D1 jmp 0x000148DB
    }
    c.eax = R32(c.edx + 0x8u);  // 000148D3 mov eax, [edx+0x08]
    c.eax = c.eax - c.edi;  // 000148D6 sub eax, edi
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 000148D8 sar eax, 0x02
loc_000148DB:
    c.eax = c.eax - 1u;  // 000148DB dec eax
    if (c.eax > c.ecx) goto loc_00014908;  // 000148DE jnbe 0x00014908
    c.ecx = R32(c.edx + 0x4u);  // 000148E0 mov ecx, [edx+0x04]
    if (c.ecx == 0) {  // 000148E5 jnz 0x000148EB
        c.eax = 0u;  // 000148E7 xor eax, eax
        goto loc_000148F3;  // 000148E9 jmp 0x000148F3
    }
    c.eax = R32(c.edx + 0x8u);  // 000148EB mov eax, [edx+0x08]
    c.eax = c.eax - c.ecx;  // 000148EE sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 000148F0 sar eax, 0x02
loc_000148F3:
    c.ecx = R32(c.esi + 0x8u);  // 000148F3 mov ecx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 000148F6 lea eax, [eax+eax*1-0x03]
    Push(c, c.ecx);  // 000148FA push ecx
    c.ecx = c.eax + 0x2u;  // 000148FB lea ecx, [eax+0x02]
    W32(c.esi + 0x20u, c.eax);  // 000148FE mov [esi+0x20], eax
    CallAt(c, 0x00028A50, 0x00014906);  // 00014901 call 0x00028A50
    goto loc_00014916;  // 00014906 jmp 0x00014916
loc_00014908:
    c.eax = R32(c.esi + 0x20u);  // 00014908 mov eax, [esi+0x20]
    if (c.eax >= c.ecx) goto loc_00014916;  // 0001490D jnb 0x00014916
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 0001490F lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 00014913 mov [esi+0x20], ecx
loc_00014916:
    c.eax = R32(c.esi + 0x20u);  // 00014916 mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 00014919 mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 0001491C mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 0001491F shr eax, 0x01
    c.edx = c.edx - c.eax;  // 00014921 sub edx, eax
    c.edx = c.edx - 1u;  // 00014923 dec edx
    c.ebx = c.edx * 4;  // 00014924 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0001492B mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 0001492E lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0xCu, c.edx);  // 00014934 mov [esp+0x0C], edx
    if (ua == ub) goto loc_00014A16;  // 00014938 jz 0x00014A16
    c.edi = c.edi;  // 0001493E mov edi, edi
loc_00014940:
    c.eax = R32(c.edi + 0x8u);  // 00014940 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00014943 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00014946 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0001494B and eax, ebp
    if (c.eax == c.edx) {  // 0001494F jnz 0x00014958
        c.edi = R32(c.edi);  // 00014951 mov edi, [edi]
        goto loc_000149FC;  // 00014953 jmp 0x000149FC
    }
    c.ebp = R32(c.edi);  // 00014958 mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_000149D4;  // 0001495D jz 0x000149D4
    c.ecx = R32(c.esi + 0x14u);  // 0001495F mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00014962 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00014966 mov eax, edx
    if (ua != ub) goto loc_0001498A;  // 00014968 jnz 0x0001498A
    c.ebx = c.ebx;  // 0001496A lea ebx, [ebx]
loc_00014970:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00014972 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00014975 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00014978 mov [ecx], ebp
    if (ua == 0) goto loc_0001498A;  // 0001497A jz 0x0001498A
    c.ecx = R32(c.esi + 0x14u);  // 0001497C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0001497F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 00014980 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 00014985 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00014970;  // 00014988 jz 0x00014970
loc_0001498A:
    c.ebx = R32(c.esi + 0x8u);  // 0001498A mov ebx, [esi+0x08]
    c.eax = c.esi + 0x4u;  // 0001498D lea eax, [esi+0x04]
    if (c.eax != c.eax) {  // 00014992 jz 0x000149A1
        c.ecx = 0u;  // 00014994 xor ecx, ecx
        c.edx = c.eax;  // 00014996 mov edx, eax
        CallAt(c, 0x000151F0, 0x0001499D);  // 00014998 call 0x000151F0
        c.edx = R32(c.esp + 0xCu);  // 0001499D mov edx, [esp+0x0C]
    }
    c.eax = R32(c.edi + 0x4u);  // 000149A1 mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 000149A4 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 000149A6 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 000149A9 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 000149AB mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 000149AE mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 000149B0 mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 000149B3 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 000149B6 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 000149B9 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 000149BC mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 000149BF mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 000149C2 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 000149C5 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 000149C8 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 000149CB mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 000149CE lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 000149D2 mov [ecx], eax
loc_000149D4:
    c.eax = R32(c.esi + 0x24u);  // 000149D4 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_000149F5;  // 000149D9 jnb 0x000149F5
    goto loc_000149E0;  // 000149DB jmp 0x000149E0
loc_000149E0:
    c.ecx = R32(c.esi + 0x14u);  // 000149E0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 000149E3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 000149E9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_000149F5;  // 000149EC jnz 0x000149F5
    c.eax = c.eax - 1u;  // 000149EE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 000149F1 mov [ecx], edi
    if (ua < ub) goto loc_000149E0;  // 000149F3 jb 0x000149E0
loc_000149F5:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00014A16;  // 000149F8 jz 0x00014A16
    c.edi = c.ebp;  // 000149FA mov edi, ebp
loc_000149FC:
    c.eax = R32(c.esi + 0x14u);  // 000149FC mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 000149FF lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 00014A06 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 00014A0C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00014940;  // 00014A10 jnz 0x00014940
loc_00014A16:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 00014A16 inc [esi+0x24]
loc_00014A19:
    c.ebp = R32(c.esp + 0x18u);  // 00014A19 mov ebp, [esp+0x18]
    c.edx = R32(c.ebp);  // 00014A1D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 00014A20 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 00014A23 mov edi, [esi+0x24]
    c.eax = c.edx;  // 00014A26 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00014A28 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 00014A2D and eax, ecx
    if (c.edi <= c.eax) {  // 00014A31 jnbe 0x00014A3C
        c.ecx = c.ecx >> 1u;  // 00014A33 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 00014A35 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 00014A38 sub edi, ecx
        c.eax = c.eax + c.edi;  // 00014A3A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 00014A3C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 00014A3F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 00014A46 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x18u, c.eax);  // 00014A4A mov [esp+0x18], eax
    c.eax = c.ecx + c.ebx * 1;  // 00014A4E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00014A69;  // 00014A53 jz 0x00014A69
loc_00014A55:
    c.edi = R32(c.edi + 0x4u);  // 00014A55 mov edi, [edi+0x04]
    if (int32_t(R32(c.edi + 0x8u)) <= int32_t(c.edx)) goto loc_00014AD8;  // 00014A5B jle 0x00014AD8
    c.eax = R32(c.esi + 0x14u);  // 00014A5D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00014A60 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00014A63 add eax, ebx
    if (c.edi != c.ecx) goto loc_00014A55;  // 00014A67 jnz 0x00014A55
loc_00014A69:
    c.edx = R32(c.edi + 0x4u);  // 00014A69 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 00014A6C push ebp
    Push(c, c.edx);  // 00014A6D push edx
    Push(c, c.edi);  // 00014A6E push edi
    CallAt(c, 0x000155D0, 0x00014A74);  // 00014A6F call 0x000155D0
    c.ecx = 0x1u;  // 00014A74 mov ecx, 0x01
    c.edx = c.esi + 0x4u;  // 00014A79 lea edx, [esi+0x04]
    c.ebp = c.eax;  // 00014A7C mov ebp, eax
    CallAt(c, 0x000151F0, 0x00014A83);  // 00014A7E call 0x000151F0
    W32(c.edi + 0x4u, c.ebp);  // 00014A83 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 00014A86 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 00014A89 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 00014A8B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 00014A8E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 00014A91 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 00014A94 add eax, ebx
    if (c.edi != c.edx) goto loc_00014AC7;  // 00014A98 jnz 0x00014AC7
    c.ebx = c.ebx;  // 00014A9A lea ebx, [ebx]
loc_00014AA0:
    c.eax = R32(c.esi + 0x14u);  // 00014AA0 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 00014AA3 add eax, ebx
    W32(c.eax, c.ecx);  // 00014AA5 mov [eax], ecx
    c.eax = R32(c.esp + 0x18u);  // 00014AA7 mov eax, [esp+0x18]
    if (c.eax == 0) goto loc_00014AC7;  // 00014AAD jz 0x00014AC7
    c.eax = c.eax - 1u;  // 00014AAF dec eax
    W32(c.esp + 0x18u, c.eax);  // 00014AB0 mov [esp+0x18], eax
    c.ebx = c.eax * 4;  // 00014AB4 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 00014ABB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 00014ABE mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00014AC1 add eax, ebx
    if (c.edi == c.edx) goto loc_00014AA0;  // 00014AC5 jz 0x00014AA0
loc_00014AC7:
    c.eax = R32(c.esp + 0x14u);  // 00014AC7 mov eax, [esp+0x14]
    c.edi = Pop(c);  // 00014ACB pop edi
    c.ebp = Pop(c);  // 00014ACC pop ebp
    W32(c.eax, c.ecx);  // 00014ACD mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00014ACF mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 00014AD3 pop ebx
    c.ecx = Pop(c);  // 00014AD4 pop ecx
    return Ret(c, 0x8);  // 00014AD5 ret 0x08
loc_00014AD8:
    if (R32(c.edi + 0x8u) == c.edx) goto loc_00014ADE;  // 00014AD8 jnl 0x00014ADE (reached only from the jle at 00014A5B: equal)
    c.edi = R32(c.edi);  // 00014ADA mov edi, [edi]
    goto loc_00014A69;  // 00014ADC jmp 0x00014A69
loc_00014ADE:
    c.eax = R32(c.esp + 0x14u);  // 00014ADE mov eax, [esp+0x14]
    W32(c.eax, c.edi);  // 00014AE2 mov [eax], edi
    c.edi = Pop(c);  // 00014AE4 pop edi
    c.ebp = Pop(c);  // 00014AE5 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 00014AE6 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 00014AEA pop ebx
    c.ecx = Pop(c);  // 00014AEB pop ecx
    return Ret(c, 0x8);  // 00014AEC ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000148B0) { decomp::HashMap_Insert(ctx); }
