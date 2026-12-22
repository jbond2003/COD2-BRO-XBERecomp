// script / LIBEATOR mission section, agent 2 round 49: libeator level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// HashMap_InsertSigned_LIBEATOR_5B60C0 (005B60C0): (ecx map, out, value; ret 8) as HashMap_Insert_PROLOGUE with signed key compares: the node found or inserted, out = {node, inserted} (the same code as HashMap_InsertSigned_PROLOGUE, 0x00460650, of PROLOGUE)
void HashMap_InsertSigned_LIBEATOR_5B60C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 005B60C0 push ecx
    Push(c, c.ebx);  // 005B60C1 push ebx
    Push(c, c.ebp);  // 005B60C2 push ebp
    Push(c, c.esi);  // 005B60C3 push esi
    c.esi = c.ecx;  // 005B60C4 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 005B60C6 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 005B60C9 push edi
    c.edi = R32(c.esi + 0x24u);  // 005B60CA mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 005B60CD shr eax, 0x02
    if (c.edi > c.eax) goto loc_005B6229;  // 005B60D2 jnbe 0x005B6229
    c.edx = R32(c.esi + 0x14u);  // 005B60D8 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 005B60DD lea ecx, [esi+0x10]
    if (ua == 0) {  // 005B60E0 jnz 0x005B60E6
        c.eax = 0u;  // 005B60E2 xor eax, eax
        goto loc_005B60EE;  // 005B60E4 jmp 0x005B60EE
    }
    c.eax = R32(c.ecx + 0x8u);  // 005B60E6 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 005B60E9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 005B60EB sar eax, 0x02
loc_005B60EE:
    c.eax = c.eax - 1u;  // 005B60EE dec eax
    if (c.eax > c.edi) goto loc_005B611C;  // 005B60F1 jnbe 0x005B611C
    c.edx = R32(c.ecx + 0x4u);  // 005B60F3 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 005B60F8 jnz 0x005B60FE
        c.eax = 0u;  // 005B60FA xor eax, eax
        goto loc_005B6106;  // 005B60FC jmp 0x005B6106
    }
    c.eax = R32(c.ecx + 0x8u);  // 005B60FE mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 005B6101 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 005B6103 sar eax, 0x02
loc_005B6106:
    c.edx = R32(c.esi + 0x8u);  // 005B6106 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 005B6109 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 005B610D mov [esi+0x20], eax
    Push(c, c.edx);  // 005B6110 push edx
    c.eax = c.eax + 0x2u;  // 005B6111 add eax, 0x02
    Push(c, c.eax);  // 005B6114 push eax
    CallAt(c, 0x005B54A0, 0x005B611A);  // 005B6115 call 0x005B54A0
    goto loc_005B612A;  // 005B611A jmp 0x005B612A
loc_005B611C:
    c.eax = R32(c.esi + 0x20u);  // 005B611C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_005B612A;  // 005B6121 jnb 0x005B612A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 005B6123 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 005B6127 mov [esi+0x20], ecx
loc_005B612A:
    c.eax = R32(c.esi + 0x20u);  // 005B612A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 005B612D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 005B6130 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 005B6133 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 005B6135 sub edx, eax
    c.edx = c.edx - 1u;  // 005B6137 dec edx
    c.ebx = c.edx * 4;  // 005B6138 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 005B613F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 005B6142 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 005B6148 mov [esp+0x10], edx
    if (ua == ub) goto loc_005B6226;  // 005B614C jz 0x005B6226
loc_005B6152:
    c.eax = R32(c.edi + 0x8u);  // 005B6152 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 005B6155 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 005B6158 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 005B615D and eax, ebp
    if (c.eax == c.edx) {  // 005B6161 jnz 0x005B616A
        c.edi = R32(c.edi);  // 005B6163 mov edi, [edi]
        goto loc_005B620C;  // 005B6165 jmp 0x005B620C
    }
    c.ebp = R32(c.edi);  // 005B616A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_005B61E2;  // 005B616F jz 0x005B61E2
    c.ecx = R32(c.esi + 0x14u);  // 005B6171 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 005B6174 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 005B6178 mov eax, edx
    if (ua != ub) goto loc_005B619A;  // 005B617A jnz 0x005B619A
    c.esp = c.esp;  // 005B617C lea esp, [esp]
loc_005B6180:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 005B6182 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 005B6185 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 005B6188 mov [ecx], ebp
    if (ua == 0) goto loc_005B619A;  // 005B618A jz 0x005B619A
    c.ecx = R32(c.esi + 0x14u);  // 005B618C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 005B618F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 005B6190 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 005B6195 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_005B6180;  // 005B6198 jz 0x005B6180
loc_005B619A:
    c.ebx = R32(c.esi + 0x8u);  // 005B619A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 005B619D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 005B61A2 jz 0x005B61AF
        Push(c, 0x0u);  // 005B61A4 push 0x00
        CallAt(c, 0x005B5090, 0x005B61AB);  // 005B61A6 call 0x005B5090
        c.edx = R32(c.esp + 0x10u);  // 005B61AB mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 005B61AF mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 005B61B2 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 005B61B4 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 005B61B7 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 005B61B9 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 005B61BC mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 005B61BE mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 005B61C1 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 005B61C4 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 005B61C7 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 005B61CA mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 005B61CD mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 005B61D0 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 005B61D3 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 005B61D6 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 005B61D9 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 005B61DC lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 005B61E0 mov [ecx], eax
loc_005B61E2:
    c.eax = R32(c.esi + 0x24u);  // 005B61E2 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_005B6205;  // 005B61E7 jnb 0x005B6205
    c.esp = c.esp;  // 005B61E9 lea esp, [esp]
loc_005B61F0:
    c.ecx = R32(c.esi + 0x14u);  // 005B61F0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 005B61F3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 005B61F9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_005B6205;  // 005B61FC jnz 0x005B6205
    c.eax = c.eax - 1u;  // 005B61FE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 005B6201 mov [ecx], edi
    if (ua < ub) goto loc_005B61F0;  // 005B6203 jb 0x005B61F0
loc_005B6205:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_005B6226;  // 005B6208 jz 0x005B6226
    c.edi = c.ebp;  // 005B620A mov edi, ebp
loc_005B620C:
    c.eax = R32(c.esi + 0x14u);  // 005B620C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 005B620F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 005B6216 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 005B621C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_005B6152;  // 005B6220 jnz 0x005B6152
loc_005B6226:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 005B6226 inc [esi+0x24]
loc_005B6229:
    c.ebp = R32(c.esp + 0x1Cu);  // 005B6229 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 005B622D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 005B6230 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 005B6233 mov edi, [esi+0x24]
    c.eax = c.edx;  // 005B6236 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 005B6238 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 005B623D and eax, ecx
    if (c.edi <= c.eax) {  // 005B6241 jnbe 0x005B624C
        c.ecx = c.ecx >> 1u;  // 005B6243 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 005B6245 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 005B6248 sub edi, ecx
        c.eax = c.eax + c.edi;  // 005B624A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 005B624C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 005B624F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 005B6256 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 005B625A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 005B625E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_005B6279;  // 005B6263 jz 0x005B6279
loc_005B6265:
    c.edi = R32(c.edi + 0x4u);  // 005B6265 mov edi, [edi+0x04]
    if (int32_t(R32(c.edi + 0x8u)) <= int32_t(c.edx)) goto loc_005B62E9;  // 005B626B jle 0x005B62E9
    c.eax = R32(c.esi + 0x14u);  // 005B626D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 005B6270 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005B6273 add eax, ebx
    if (c.edi != c.ecx) goto loc_005B6265;  // 005B6277 jnz 0x005B6265
loc_005B6279:
    c.edx = R32(c.edi + 0x4u);  // 005B6279 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 005B627C push ebp
    Push(c, c.edx);  // 005B627D push edx
    c.ecx = c.esi + 0x4u;  // 005B627E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 005B6281 push edi
    CallAt(c, 0x005B5C00, 0x005B6287);  // 005B6282 call 0x005B5C00
    Push(c, 0x1u);  // 005B6287 push 0x01
    c.ecx = c.esi + 0x4u;  // 005B6289 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 005B628C mov ebp, eax
    CallAt(c, 0x005B5090, 0x005B6293);  // 005B628E call 0x005B5090
    W32(c.edi + 0x4u, c.ebp);  // 005B6293 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 005B6296 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 005B6299 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 005B629B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 005B629E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 005B62A1 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 005B62A4 add eax, ebx
    if (c.edi != c.edx) goto loc_005B62D7;  // 005B62A8 jnz 0x005B62D7
    c.ebx = c.ebx;  // 005B62AA lea ebx, [ebx]
loc_005B62B0:
    c.eax = R32(c.esi + 0x14u);  // 005B62B0 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 005B62B3 add eax, ebx
    W32(c.eax, c.ecx);  // 005B62B5 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 005B62B7 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_005B62D7;  // 005B62BD jz 0x005B62D7
    c.eax = c.eax - 1u;  // 005B62BF dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 005B62C0 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 005B62C4 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 005B62CB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 005B62CE mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005B62D1 add eax, ebx
    if (c.edi == c.edx) goto loc_005B62B0;  // 005B62D5 jz 0x005B62B0
loc_005B62D7:
    c.eax = R32(c.esp + 0x18u);  // 005B62D7 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 005B62DB pop edi
    c.esi = Pop(c);  // 005B62DC pop esi
    c.ebp = Pop(c);  // 005B62DD pop ebp
    W32(c.eax, c.ecx);  // 005B62DE mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 005B62E0 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 005B62E4 pop ebx
    c.ecx = Pop(c);  // 005B62E5 pop ecx
    return Ret(c, 0x8);  // 005B62E6 ret 0x08
loc_005B62E9:
    if (int32_t(R32(c.edi+0x08u)) >= int32_t(c.edx)) goto loc_005B62EF;  // 005B62E9 jnl 0x005B62EF (reached only from 005B626B jle 0x005B62E9 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 005B62EB mov edi, [edi]
    goto loc_005B6279;  // 005B62ED jmp 0x005B6279
loc_005B62EF:
    c.eax = R32(c.esp + 0x18u);  // 005B62EF mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 005B62F3 mov [eax], edi
    c.edi = Pop(c);  // 005B62F5 pop edi
    c.esi = Pop(c);  // 005B62F6 pop esi
    c.ebp = Pop(c);  // 005B62F7 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 005B62F8 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 005B62FC pop ebx
    c.ecx = Pop(c);  // 005B62FD pop ecx
    return Ret(c, 0x8);  // 005B62FE ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005B60C0) { decomp::HashMap_InsertSigned_LIBEATOR_5B60C0(ctx); }
