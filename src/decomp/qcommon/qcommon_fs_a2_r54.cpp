// qcommon / qcommon_fs, agent 2 round 54: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;


// Scn_AddModelInstances (002D90F0): (a model's name, its places) the bones of the model set, and for every surface a list of simple instances made, one for each place, with the place's cell light
void Scn_AddModelInstances(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002D90F0 push ebp
    c.ebp = c.esp;  // 002D90F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D90F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2D4u;  // 002D90F6 sub esp, 0x2D4
    Push(c, c.ebx);  // 002D90FC push ebx
    Push(c, c.esi);  // 002D90FD push esi
    Push(c, c.edi);  // 002D90FE push edi
    c.edi = R32(c.ebp + 0x8u);  // 002D90FF mov edi, [ebp+0x08]
    ua = c.edi; ub = 0xFFFFFFFFu;
    c.ebx = 0x1u;  // 002D9105 mov ebx, 0x01
    if (ua != ub) {  // 002D910A jz 0x002D912D
        SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));  // 002D910C mov al, byte ptr [0x0095F5D0]
        c.esi = R32(0x95F638u);  // 002D9111 mov esi, [0x0095F638]
        W8(0x95F5D1u, uint8_t(0x0u));  // 002D9117 mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t((c.ebx & 0xFF)));  // 002D911E mov byte ptr [0x0095F5D0], bl
        W8(c.esp + 0x2Cu, uint8_t((c.eax & 0xFF)));  // 002D9124 mov byte ptr [esp+0x2C], al
        CallAt(c, 0x0028F6C0, 0x002D912D);  // 002D9128 call 0x0028F6C0
    }
    c.edx = R32(0x95F6ACu);  // 002D912D mov edx, [0x0095F6AC]
    c.eax = R32(c.ebp + 0xCu);  // 002D9133 mov eax, [ebp+0x0C]
    c.eax = R32(c.eax);  // 002D9136 mov eax, [eax]
    Push(c, c.edi);  // 002D9138 push edi
    c.ecx = c.esp + 0x1D0u;  // 002D9139 lea ecx, [esp+0x1D0]
    Push(c, c.ecx);  // 002D9140 push ecx
    Push(c, c.edx);  // 002D9141 push edx
    CallAt(c, 0x00241F40, 0x002D9147);  // 002D9142 call 0x00241F40
    c.esi = R32(c.eax);  // 002D9147 mov esi, [eax]
    ua = uint32_t(R8(0x98CBC0u)); ub = (c.ebx & 0xFF);
    W32(c.esp + 0x20u, c.esi);  // 002D914F mov [esp+0x20], esi
    if ((ua & ub) != 0) goto loc_002D917D;  // 002D9153 jnz 0x002D917D
    W32(0x98CBC0u, R32(0x98CBC0u) | c.ebx);  // 002D9155 or [0x0098CBC0], ebx
    c.ebx = 0x98C3C0u;  // 002D915B mov ebx, 0x98C3C0
    c.edi = 0x20u;  // 002D9160 mov edi, 0x20
loc_002D9165:
    Push(c, 0x1B920u);  // 002D9165 push 0x1B920
    Push(c, 0x3u);  // 002D916A push 0x03
    Push(c, 0x10u);  // 002D916C push 0x10
    Push(c, c.ebx);  // 002D916E push ebx
    CallAt(c, 0x00011240, 0x002D9174);  // 002D916F call 0x00011240
    c.ebx = c.ebx + 0x40u;  // 002D9174 add ebx, 0x40
    c.edi = c.edi - 1u;  // 002D9177 dec edi
    if (c.edi != 0) goto loc_002D9165;  // 002D9178 jnz 0x002D9165
    c.edi = R32(c.ebp + 0x8u);  // 002D917A mov edi, [ebp+0x08]
loc_002D917D:
    c.edx = R32(c.esi + 0x24u);  // 002D917D mov edx, [esi+0x24]
    c.eax = c.esi + 0x24u;  // 002D9180 lea eax, [esi+0x24]
    c.ecx = 0u;  // 002D9183 xor ecx, ecx
    if (c.edx != 0) goto loc_002D919B;  // 002D9187 jnz 0x002D919B
    c.esp = c.esp;  // 002D9189 lea esp, [esp]
loc_002D9190:
    c.ebx = R32(c.eax + 0x4u);  // 002D9190 mov ebx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 002D9193 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 002D9196 inc ecx
    if (c.ebx == 0) goto loc_002D9190;  // 002D9199 jz 0x002D9190
loc_002D919B:
    c.eax = R32(c.esi + c.ecx * 4 + 0x24u);  // 002D919B mov eax, [esi+ecx*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 002D919F mov ecx, [eax+0x08]
    if (c.ecx == 0) goto loc_002D91D0;  // 002D91A4 jz 0x002D91D0
    c.ecx = 0u;  // 002D91A6 xor ecx, ecx
    if (c.edx != 0) goto loc_002D91BB;  // 002D91AA jnz 0x002D91BB
    c.eax = c.esi + 0x24u;  // 002D91AC lea eax, [esi+0x24]
loc_002D91B0:
    c.edx = R32(c.eax + 0x4u);  // 002D91B0 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 002D91B3 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 002D91B6 inc ecx
    if (c.edx == 0) goto loc_002D91B0;  // 002D91B9 jz 0x002D91B0
loc_002D91BB:
    c.ecx = R32(c.esi + c.ecx * 4 + 0x24u);  // 002D91BB mov ecx, [esi+ecx*4+0x24]
    c.edx = R32(c.ecx + 0x8u);  // 002D91BF mov edx, [ecx+0x08]
    if (int32_t(R32(c.edx + 0x10u)) <= int32_t(0x20u)) goto loc_002D91D0;  // 002D91C6 jle 0x002D91D0
    ua = c.edi; ub = 0xFFFFFFFFu;
    goto loc_002D9948;  // 002D91CB jmp 0x002D9948
loc_002D91D0:
    Push(c, 0x98C3C0u);  // 002D91D0 push 0x98C3C0
    Push(c, c.esi);  // 002D91D5 push esi
    CallAt(c, 0x00241FF0, 0x002D91DB);  // 002D91D6 call 0x00241FF0
    c.esp = c.esp + 0x8u;  // 002D91DB add esp, 0x08
    c.edx = 0u;  // 002D91DE xor edx, edx
    W32(c.esp + 0x18u, c.edx);  // 002D91E0 mov [esp+0x18], edx
    c.ebx = 0x98C3C0u;  // 002D91E4 mov ebx, 0x98C3C0
    c.esp = c.esp;  // 002D91E9 lea esp, [esp]
loc_002D91F0:
    c.edi = R32(c.esi + 0x24u);  // 002D91F0 mov edi, [esi+0x24]
    c.eax = c.esi + 0x24u;  // 002D91F3 lea eax, [esi+0x24]
    c.ecx = 0u;  // 002D91F6 xor ecx, ecx
    if (c.edi != 0) goto loc_002D9209;  // 002D91FA jnz 0x002D9209
    c.esp = c.esp;  // 002D91FC lea esp, [esp]
loc_002D9200:
    c.eax = c.eax + 0x4u;  // 002D9200 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 002D9203 inc ecx
    if (R32(c.eax) == 0x0u) goto loc_002D9200;  // 002D9207 jz 0x002D9200
loc_002D9209:
    c.ecx = R32(c.esi + c.ecx * 4 + 0x24u);  // 002D9209 mov ecx, [esi+ecx*4+0x24]
    c.eax = R32(c.ecx + 0x8u);  // 002D920D mov eax, [ecx+0x08]
    if (c.eax == 0) goto loc_002D9235;  // 002D9212 jz 0x002D9235
    c.ecx = 0u;  // 002D9214 xor ecx, ecx
    if (c.edi != 0) goto loc_002D9229;  // 002D9218 jnz 0x002D9229
    c.eax = c.esi + 0x24u;  // 002D921A lea eax, [esi+0x24]
    c.ecx = c.ecx;  // 002D921D lea ecx, [ecx]
loc_002D9220:
    c.eax = c.eax + 0x4u;  // 002D9220 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 002D9223 inc ecx
    if (R32(c.eax) == 0x0u) goto loc_002D9220;  // 002D9227 jz 0x002D9220
loc_002D9229:
    c.eax = R32(c.esi + c.ecx * 4 + 0x24u);  // 002D9229 mov eax, [esi+ecx*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 002D922D mov ecx, [eax+0x08]
    c.eax = R32(c.ecx + 0x10u);  // 002D9230 mov eax, [ecx+0x10]
    goto loc_002D9237;  // 002D9233 jmp 0x002D9237
loc_002D9235:
    c.eax = 0u;  // 002D9235 xor eax, eax
loc_002D9237:
    if (int32_t(c.edx) >= int32_t(c.eax)) goto loc_002D9944;  // 002D9239 jnl 0x002D9944
    c.ecx = 0u;  // 002D923F xor ecx, ecx
    if (c.edi != 0) goto loc_002D9253;  // 002D9243 jnz 0x002D9253
    c.eax = c.esi + 0x24u;  // 002D9245 lea eax, [esi+0x24]
loc_002D9248:
    c.edi = R32(c.eax + 0x4u);  // 002D9248 mov edi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 002D924B add eax, 0x04
    c.ecx = c.ecx + 1u;  // 002D924E inc ecx
    if (c.edi == 0) goto loc_002D9248;  // 002D9251 jz 0x002D9248
loc_002D9253:
    c.eax = R32(c.esi + c.ecx * 4 + 0x24u);  // 002D9253 mov eax, [esi+ecx*4+0x24]
    c.eax = R32(c.eax + 0x8u);  // 002D9257 mov eax, [eax+0x08]
    c.ecx = R32(c.eax + 0x28u);  // 002D925A mov ecx, [eax+0x28]
    c.eax = c.eax + 0x28u;  // 002D925D add eax, 0x28
    if (c.edx >= c.ecx) {  // 002D9262 jb 0x002D9266
        c.edx = 0u;  // 002D9264 xor edx, edx
    }
    c.ecx = R32(c.eax + 0x4u);  // 002D9266 mov ecx, [eax+0x04]
    c.edi = R32(c.ecx + c.edx * 4);  // 002D9269 mov edi, [ecx+edx*4]
    if (c.edi == 0) goto loc_002D9931;  // 002D926E jz 0x002D9931
    c.edx = R32(c.edi + 0xCu);  // 002D9274 mov edx, [edi+0x0C]
    c.eax = R32(c.edx + 0x4u);  // 002D9277 mov eax, [edx+0x04]
    Push(c, 0x0u);  // 002D927A push 0x00
    Push(c, 0x10u);  // 002D927C push 0x10
    Push(c, 0x18u);  // 002D927E push 0x18
    W32(c.esp + 0x20u, c.eax);  // 002D9280 mov [esp+0x20], eax
    CallAt(c, 0x00093950, 0x002D9289);  // 002D9284 call 0x00093950
    c.ecx = R32(c.esp + 0x20u);  // 002D9289 mov ecx, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 002D928D add esp, 0x0C
    c.esi = c.eax;  // 002D9290 mov esi, eax
    Push(c, c.ecx);  // 002D9292 push ecx
    Push(c, c.edi);  // 002D9293 push edi
    c.ecx = c.esi;  // 002D9294 mov ecx, esi
    W32(c.esp + 0x24u, c.esi);  // 002D9296 mov [esp+0x24], esi
    CallAt(c, 0x00046320, 0x002D929F);  // 002D929A call 0x00046320
    c.ecx = R32(c.ebp + 0xCu);  // 002D929F mov ecx, [ebp+0x0C]
    c.edx = R32(c.ecx + 0x4u);  // 002D92A2 mov edx, [ecx+0x04]
    W32(c.esi + 0x14u, c.edx);  // 002D92A5 mov [esi+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 002D92A8 mov edx, [ecx+0x08]
    c.eax = 0u;  // 002D92AB xor eax, eax
    ua = c.edx;
    W32(c.ecx + 0x4u, c.esi);  // 002D92AF mov [ecx+0x04], esi
    W32(c.esp + 0x14u, c.eax);  // 002D92B2 mov [esp+0x14], eax
    if (int32_t(ua) == 0) goto loc_002D9926;  // 002D92B6 jbe 0x002D9926
    goto loc_002D92C5;  // 002D92BC jmp 0x002D92C5
loc_002D92BE:
    c.eax = R32(c.esp + 0x14u);  // 002D92BE mov eax, [esp+0x14]
    c.ecx = R32(c.ebp + 0xCu);  // 002D92C2 mov ecx, [ebp+0x0C]
loc_002D92C5:
    if (c.eax >= R32(c.ecx + 0x8u)) {  // 002D92C8 jb 0x002D92CC
        c.eax = 0u;  // 002D92CA xor eax, eax
    }
    c.ecx = R32(c.ecx + 0xCu);  // 002D92CC mov ecx, [ecx+0x0C]
    c.eax = c.eax + c.eax * 4;  // 002D92CF lea eax, [eax+eax*4]
    LoadSS(c, 0, R32(c.ecx + c.eax * 8 + 0x18u));  // 002D92D2 movss xmm0, dword ptr [ecx+eax*8+0x18]
    LoadSS(c, 1, R32(c.ecx + c.eax * 8 + 0x20u));  // 002D92D8 movss xmm1, dword ptr [ecx+eax*8+0x20]
    LoadSS(c, 2, R32(c.ecx + c.eax * 8 + 0x1Cu));  // 002D92DE movss xmm2, dword ptr [ecx+eax*8+0x1C]
    c.esi = c.ecx + c.eax * 8;  // 002D92E4 lea esi, [ecx+eax*8]
    W32(c.esp + 0x1ACu, c.xmm[0].u[0]);  // 002D92E7 movss [esp+0x1AC], xmm0
    W32(c.esp + 0x1A8u, c.xmm[1].u[0]);  // 002D92F0 movss [esp+0x1A8], xmm1
    W32(c.esp + 0x1A4u, c.xmm[2].u[0]);  // 002D92F9 movss [esp+0x1A4], xmm2
    W32(c.esp + 0x1A0u, c.xmm[0].u[0]);  // 002D9302 movss [esp+0x1A0], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x1A0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D930B movaps xmm0, [esp+0x1A0]
    c.ecx = c.esp + 0x24u;  // 002D9313 lea ecx, [esp+0x24]
    c.eax = c.esp + 0x250u;  // 002D9317 lea eax, [esp+0x250]
    { uint32_t ea = (uint32_t)(c.esp + 0x250u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D931E movaps [esp+0x250], xmm0
    CallAt(c, 0x0023E510, 0x002D932B);  // 002D9326 call 0x0023E510
    if (c.eax == 0) goto loc_002D9359;  // 002D932D jz 0x002D9359
    c.ecx = R32(c.esp + 0x24u);  // 002D932F mov ecx, [esp+0x24]
    if (int32_t(c.ecx) < 0) goto loc_002D9359;  // 002D9335 jl 0x002D9359
    c.edx = c.esp + 0x260u;  // 002D9337 lea edx, [esp+0x260]
    Push(c, c.edx);  // 002D933E push edx
    c.edx = c.esp + 0x2A4u;  // 002D933F lea edx, [esp+0x2A4]
    Push(c, c.edx);  // 002D9346 push edx
    c.edx = c.esp + 0x258u;  // 002D9347 lea edx, [esp+0x258]
    Push(c, c.edx);  // 002D934E push edx
    Push(c, c.eax);  // 002D934F push eax
    c.eax = c.ecx;  // 002D9350 mov eax, ecx
    CallAt(c, 0x00242730, 0x002D9357);  // 002D9352 call 0x00242730
    goto loc_002D9377;  // 002D9357 jmp 0x002D9377
loc_002D9359:
    c.eax = 0u;  // 002D9359 xor eax, eax
    c.ecx = 0x10u;  // 002D935B mov ecx, 0x10
    c.edi = c.esp + 0x2A0u;  // 002D9360 lea edi, [esp+0x2A0]
    x86_rep_stos(c, kernel::g_base, 4);  // 002D9367 rep stosd
    c.ecx = 0x10u;  // 002D9369 mov ecx, 0x10
    c.edi = c.esp + 0x260u;  // 002D936E lea edi, [esp+0x260]
    x86_rep_stos(c, kernel::g_base, 4);  // 002D9375 rep stosd
loc_002D9377:
    LoadSS(c, 3, R32(c.esi + 0x14u));  // 002D9377 movss xmm3, dword ptr [esi+0x14]
    LoadSS(c, 4, R32(c.esi + 0x10u));  // 002D937C movss xmm4, dword ptr [esi+0x10]
    LoadSS(c, 2, R32(c.esi + 0x1Cu));  // 002D9381 movss xmm2, dword ptr [esi+0x1C]
    LoadSS(c, 5, R32(c.esi + 0x4u));  // 002D9386 movss xmm5, dword ptr [esi+0x04]
    LoadSS(c, 1, R32(c.esi + 0x20u));  // 002D938B movss xmm1, dword ptr [esi+0x20]
    LoadSS(c, 0, R32(c.esi + 0x18u));  // 002D9390 movss xmm0, dword ptr [esi+0x18]
    W32(c.esp + 0x88u, c.xmm[3].u[0]);  // 002D9395 movss [esp+0x88], xmm3
    LoadSS(c, 3, R32(c.esi));  // 002D939E movss xmm3, dword ptr [esi]
    W32(c.esp + 0x84u, c.xmm[4].u[0]);  // 002D93A2 movss [esp+0x84], xmm4
    LoadSS(c, 4, R32(c.esi + 0x8u));  // 002D93AB movss xmm4, dword ptr [esi+0x08]
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 002D93B0 movss [esp+0x64], xmm2
    LoadSS(c, 2, R32(c.esi + 0xCu));  // 002D93B6 movss xmm2, dword ptr [esi+0x0C]
    W32(c.esp + 0x18Cu, c.xmm[3].u[0]);  // 002D93BB movss [esp+0x18C], xmm3
    W32(c.esp + 0x188u, c.xmm[4].u[0]);  // 002D93C4 movss [esp+0x188], xmm4
    W32(c.esp + 0x184u, c.xmm[5].u[0]);  // 002D93CD movss [esp+0x184], xmm5
    W32(c.esp + 0x180u, c.xmm[3].u[0]);  // 002D93D6 movss [esp+0x180], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x180u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002D93DF movaps xmm3, [esp+0x180]
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 002D93E7 movaps [esp+0xA0], xmm3
    c.eax = R32(c.esp + 0xA0u);  // 002D93EF mov eax, [esp+0xA0]
    c.ecx = R32(c.esp + 0xA4u);  // 002D93F6 mov ecx, [esp+0xA4]
    c.edx = R32(c.esp + 0xA8u);  // 002D93FD mov edx, [esp+0xA8]
    W32(c.esp + 0x1D0u, c.eax);  // 002D9404 mov [esp+0x1D0], eax
    c.eax = R32(c.esp + 0xACu);  // 002D940B mov eax, [esp+0xAC]
    W32(c.esp + 0x1D4u, c.ecx);  // 002D9412 mov [esp+0x1D4], ecx
    W32(c.esp + 0x1DCu, c.eax);  // 002D9419 mov [esp+0x1DC], eax
    W32(c.esp + 0x1D8u, c.edx);  // 002D9420 mov [esp+0x1D8], edx
    W32(c.esp + 0x8Cu, c.xmm[2].u[0]);  // 002D9427 movss [esp+0x8C], xmm2
    W32(c.esp + 0x80u, c.xmm[2].u[0]);  // 002D9430 movss [esp+0x80], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D9439 movaps xmm2, [esp+0x80]
    { uint32_t ea = (uint32_t)(c.esp + 0x100u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002D9441 movaps [esp+0x100], xmm2
    c.ecx = R32(c.esp + 0x100u);  // 002D9449 mov ecx, [esp+0x100]
    c.edx = R32(c.esp + 0x104u);  // 002D9450 mov edx, [esp+0x104]
    c.eax = R32(c.esp + 0x108u);  // 002D9457 mov eax, [esp+0x108]
    W32(c.esp + 0x1E0u, c.ecx);  // 002D945E mov [esp+0x1E0], ecx
    c.ecx = R32(c.esp + 0x10Cu);  // 002D9465 mov ecx, [esp+0x10C]
    W32(c.esp + 0x1E8u, c.eax);  // 002D946C mov [esp+0x1E8], eax
    W32(c.esp + 0x1E4u, c.edx);  // 002D9473 mov [esp+0x1E4], edx
    W32(c.esp + 0x1ECu, c.ecx);  // 002D947A mov [esp+0x1EC], ecx
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 002D9481 movss [esp+0x68], xmm1
    c.xmm[1] = X86Xmm{};  // 002D9487 xorps xmm1, xmm1
    W32(c.esp + 0x14Cu, c.xmm[1].u[0]);  // 002D948A movss [esp+0x14C], xmm1
    W32(c.esp + 0x148u, c.xmm[1].u[0]);  // 002D9493 movss [esp+0x148], xmm1
    W32(c.esp + 0x144u, c.xmm[1].u[0]);  // 002D949C movss [esp+0x144], xmm1
    W32(c.esp + 0x140u, c.xmm[1].u[0]);  // 002D94A5 movss [esp+0x140], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x140u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D94AE movaps xmm1, [esp+0x140]
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002D94B6 movaps [esp+0xC0], xmm1
    c.edx = R32(c.esp + 0xC0u);  // 002D94BE mov edx, [esp+0xC0]
    c.eax = R32(c.esp + 0xC4u);  // 002D94C5 mov eax, [esp+0xC4]
    c.ecx = R32(c.esp + 0xC8u);  // 002D94CC mov ecx, [esp+0xC8]
    W32(c.esp + 0x1F4u, c.eax);  // 002D94D3 mov [esp+0x1F4], eax
    W32(c.esp + 0x1F0u, c.edx);  // 002D94DA mov [esp+0x1F0], edx
    c.edx = R32(c.esp + 0xCCu);  // 002D94E1 mov edx, [esp+0xCC]
    W32(c.esp + 0x1F8u, c.ecx);  // 002D94E8 mov [esp+0x1F8], ecx
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 002D94EF movss [esp+0x6C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 002D94F5 movss [esp+0x60], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D94FB movaps xmm0, [esp+0x60]
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D9500 movaps [esp+0x110], xmm0
    c.eax = R32(c.esp + 0x110u);  // 002D9508 mov eax, [esp+0x110]
    c.ecx = R32(c.esp + 0x114u);  // 002D950F mov ecx, [esp+0x114]
    W32(c.esp + 0x200u, c.eax);  // 002D9516 mov [esp+0x200], eax
    c.eax = R32(c.esp + 0x11Cu);  // 002D951D mov eax, [esp+0x11C]
    W32(c.esp + 0x1FCu, c.edx);  // 002D9524 mov [esp+0x1FC], edx
    c.edx = R32(c.esp + 0x118u);  // 002D952B mov edx, [esp+0x118]
    W32(c.esp + 0x204u, c.ecx);  // 002D9532 mov [esp+0x204], ecx
    W32(c.esp + 0x20Cu, c.eax);  // 002D9539 mov [esp+0x20C], eax
    W32(c.esp + 0x208u, c.edx);  // 002D9540 mov [esp+0x208], edx
    c.ecx = c.ebx;  // 002D9547 mov ecx, ebx
    c.edx = R32(c.ecx);  // 002D9549 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 002D954B mov eax, [ecx+0x04]
    W32(c.esp + 0x30u, c.edx);  // 002D954E mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x8u);  // 002D9552 mov edx, [ecx+0x08]
    W32(c.esp + 0x34u, c.eax);  // 002D9555 mov [esp+0x34], eax
    c.eax = R32(c.ecx + 0xCu);  // 002D9559 mov eax, [ecx+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 002D955C mov [esp+0x3C], eax
    c.eax = c.ebx + 0x10u;  // 002D9560 lea eax, [ebx+0x10]
    W32(c.esp + 0x38u, c.edx);  // 002D9563 mov [esp+0x38], edx
    c.ecx = c.eax;  // 002D9567 mov ecx, eax
    c.edx = R32(c.ecx);  // 002D9569 mov edx, [ecx]
    W32(c.esp + 0x130u, c.edx);  // 002D956B mov [esp+0x130], edx
    c.edx = R32(c.ecx + 0x4u);  // 002D9572 mov edx, [ecx+0x04]
    W32(c.esp + 0x134u, c.edx);  // 002D9575 mov [esp+0x134], edx
    c.edx = R32(c.ecx + 0x8u);  // 002D957C mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002D957F mov ecx, [ecx+0x0C]
    W32(c.esp + 0x138u, c.edx);  // 002D9582 mov [esp+0x138], edx
    W32(c.esp + 0x13Cu, c.ecx);  // 002D9589 mov [esp+0x13C], ecx
    c.ecx = c.ebx + 0x20u;  // 002D9590 lea ecx, [ebx+0x20]
    c.edx = c.ecx;  // 002D9593 mov edx, ecx
    c.edi = R32(c.edx);  // 002D9595 mov edi, [edx]
    W32(c.esp + 0xE0u, c.edi);  // 002D9597 mov [esp+0xE0], edi
    c.edi = R32(c.edx + 0x4u);  // 002D959E mov edi, [edx+0x04]
    W32(c.esp + 0xE4u, c.edi);  // 002D95A1 mov [esp+0xE4], edi
    c.edi = R32(c.edx + 0x8u);  // 002D95A8 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D95AB mov edx, [edx+0x0C]
    W32(c.esp + 0xECu, c.edx);  // 002D95AE mov [esp+0xEC], edx
    W32(c.esp + 0xE8u, c.edi);  // 002D95B5 mov [esp+0xE8], edi
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 002D95BC movaps xmm5, [esp+0xE0]
    { uint32_t ea = (uint32_t)(c.esp + 0x130u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 002D95C4 movaps xmm6, [esp+0x130]
    c.edx = c.ebx;  // 002D95CC mov edx, ebx
    c.edi = R32(c.edx);  // 002D95CE mov edi, [edx]
    W32(c.esp + 0x40u, c.edi);  // 002D95D0 mov [esp+0x40], edi
    c.edi = R32(c.edx + 0x4u);  // 002D95D4 mov edi, [edx+0x04]
    W32(c.esp + 0x44u, c.edi);  // 002D95D7 mov [esp+0x44], edi
    c.edi = R32(c.edx + 0x8u);  // 002D95DB mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D95DE mov edx, [edx+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 002D95E1 mov [esp+0x4C], edx
    W32(c.esp + 0x48u, c.edi);  // 002D95E5 mov [esp+0x48], edi
    c.edx = c.eax;  // 002D95E9 mov edx, eax
    c.edi = R32(c.edx);  // 002D95EB mov edi, [edx]
    W32(c.esp + 0x120u, c.edi);  // 002D95ED mov [esp+0x120], edi
    c.edi = R32(c.edx + 0x4u);  // 002D95F4 mov edi, [edx+0x04]
    W32(c.esp + 0x124u, c.edi);  // 002D95F7 mov [esp+0x124], edi
    c.edi = R32(c.edx + 0x8u);  // 002D95FE mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D9601 mov edx, [edx+0x0C]
    W32(c.esp + 0x12Cu, c.edx);  // 002D9604 mov [esp+0x12C], edx
    c.xmm[4] = c.xmm[3];  // 002D960B movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 002D960E shufps xmm4, xmm3, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 002D9612 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[3];  // 002D9615 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002D9618 shufps xmm4, xmm3, 0x55
    W32(c.esp + 0x128u, c.edi);  // 002D961C mov [esp+0x128], edi
    c.edx = c.ecx;  // 002D9623 mov edx, ecx
    c.edi = R32(c.edx);  // 002D9625 mov edi, [edx]
    W32(c.esp + 0x150u, c.edi);  // 002D9627 mov [esp+0x150], edi
    c.edi = R32(c.edx + 0x4u);  // 002D962E mov edi, [edx+0x04]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 002D9631 mulps xmm6, xmm4
    c.xmm[4] = c.xmm[3];  // 002D9634 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 002D9637 shufps xmm4, xmm3, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002D963B movaps xmm3, [esp+0x30]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002D9640 mulps xmm3, xmm4
    W32(c.esp + 0x154u, c.edi);  // 002D9643 mov [esp+0x154], edi
    c.edi = R32(c.edx + 0x8u);  // 002D964A mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D964D mov edx, [edx+0x0C]
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 002D9650 addps xmm3, xmm6
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 002D9653 addps xmm3, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x120u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 002D9656 movaps xmm5, [esp+0x120]
    W32(c.esp + 0x15Cu, c.edx);  // 002D965E mov [esp+0x15C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 002D9665 movaps [esp+0xB0], xmm3
    c.xmm[3] = c.xmm[2];  // 002D966D movaps xmm3, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 002D9670 shufps xmm3, xmm2, 0xAA
    W32(c.esp + 0x158u, c.edi);  // 002D9674 mov [esp+0x158], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x150u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002D967B movaps xmm4, [esp+0x150]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 002D9683 mulps xmm4, xmm3
    c.xmm[3] = c.xmm[2];  // 002D9686 movaps xmm3, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 002D9689 shufps xmm3, xmm2, 0x55
    c.edx = c.ebx;  // 002D968D mov edx, ebx
    c.edi = R32(c.edx);  // 002D968F mov edi, [edx]
    W32(c.esp + 0x90u, c.edi);  // 002D9691 mov [esp+0x90], edi
    c.edi = R32(c.edx + 0x4u);  // 002D9698 mov edi, [edx+0x04]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 002D969B mulps xmm5, xmm3
    c.xmm[3] = c.xmm[2];  // 002D969E movaps xmm3, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 002D96A1 shufps xmm3, xmm2, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D96A5 movaps xmm2, [esp+0x40]
    W32(c.esp + 0x94u, c.edi);  // 002D96AA mov [esp+0x94], edi
    c.edi = R32(c.edx + 0x8u);  // 002D96B1 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D96B4 mov edx, [edx+0x0C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002D96B7 mulps xmm2, xmm3
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002D96BA addps xmm2, xmm5
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002D96BD addps xmm2, xmm4
    W32(c.esp + 0x9Cu, c.edx);  // 002D96C0 mov [esp+0x9C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002D96C7 movaps [esp+0xD0], xmm2
    W32(c.esp + 0x98u, c.edi);  // 002D96CF mov [esp+0x98], edi
    c.edx = c.eax;  // 002D96D6 mov edx, eax
    c.edi = R32(c.edx);  // 002D96D8 mov edi, [edx]
    W32(c.esp + 0x70u, c.edi);  // 002D96DA mov [esp+0x70], edi
    c.edi = R32(c.edx + 0x4u);  // 002D96DE mov edi, [edx+0x04]
    W32(c.esp + 0x74u, c.edi);  // 002D96E1 mov [esp+0x74], edi
    c.edi = R32(c.edx + 0x8u);  // 002D96E5 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D96E8 mov edx, [edx+0x0C]
    W32(c.esp + 0x7Cu, c.edx);  // 002D96EB mov [esp+0x7C], edx
    W32(c.esp + 0x78u, c.edi);  // 002D96EF mov [esp+0x78], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002D96F3 movaps xmm4, [esp+0x70]
    c.edx = c.ecx;  // 002D96F8 mov edx, ecx
    c.edi = R32(c.edx);  // 002D96FA mov edi, [edx]
    W32(c.esp + 0x50u, c.edi);  // 002D96FC mov [esp+0x50], edi
    c.edi = R32(c.edx + 0x4u);  // 002D9700 mov edi, [edx+0x04]
    W32(c.esp + 0x54u, c.edi);  // 002D9703 mov [esp+0x54], edi
    c.edi = R32(c.edx + 0x8u);  // 002D9707 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D970A mov edx, [edx+0x0C]
    W32(c.esp + 0x5Cu, c.edx);  // 002D970D mov [esp+0x5C], edx
    c.edx = R32(c.esp + 0xB0u);  // 002D9711 mov edx, [esp+0xB0]
    W32(c.esp + 0x210u, c.edx);  // 002D9718 mov [esp+0x210], edx
    c.edx = R32(c.esp + 0xB4u);  // 002D971F mov edx, [esp+0xB4]
    W32(c.esp + 0x214u, c.edx);  // 002D9726 mov [esp+0x214], edx
    c.edx = R32(c.esp + 0xB8u);  // 002D972D mov edx, [esp+0xB8]
    W32(c.esp + 0x218u, c.edx);  // 002D9734 mov [esp+0x218], edx
    c.edx = R32(c.esp + 0xBCu);  // 002D973B mov edx, [esp+0xBC]
    W32(c.esp + 0x21Cu, c.edx);  // 002D9742 mov [esp+0x21C], edx
    c.edx = R32(c.esp + 0xD0u);  // 002D9749 mov edx, [esp+0xD0]
    W32(c.esp + 0x220u, c.edx);  // 002D9750 mov [esp+0x220], edx
    c.edx = R32(c.esp + 0xD4u);  // 002D9757 mov edx, [esp+0xD4]
    W32(c.esp + 0x224u, c.edx);  // 002D975E mov [esp+0x224], edx
    c.edx = R32(c.esp + 0xD8u);  // 002D9765 mov edx, [esp+0xD8]
    W32(c.esp + 0x228u, c.edx);  // 002D976C mov [esp+0x228], edx
    c.edx = R32(c.esp + 0xDCu);  // 002D9773 mov edx, [esp+0xDC]
    c.xmm[2] = c.xmm[1];  // 002D977A movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002D977D shufps xmm2, xmm1, 0xAA
    W32(c.esp + 0x22Cu, c.edx);  // 002D9781 mov [esp+0x22C], edx
    W32(c.esp + 0x58u, c.edi);  // 002D9788 mov [esp+0x58], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002D978C movaps xmm3, [esp+0x50]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002D9791 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002D9794 movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002D9797 shufps xmm2, xmm1, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 002D979B mulps xmm4, xmm2
    c.xmm[2] = c.xmm[1];  // 002D979E movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002D97A1 shufps xmm2, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D97A5 movaps xmm1, [esp+0x90]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002D97AD mulps xmm1, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002D97B0 addps xmm1, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002D97B3 addps xmm1, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002D97B6 movaps [esp+0xF0], xmm1
    c.edx = R32(c.esp + 0xF0u);  // 002D97BE mov edx, [esp+0xF0]
    W32(c.esp + 0x230u, c.edx);  // 002D97C5 mov [esp+0x230], edx
    c.edx = R32(c.esp + 0xF4u);  // 002D97CC mov edx, [esp+0xF4]
    W32(c.esp + 0x234u, c.edx);  // 002D97D3 mov [esp+0x234], edx
    c.edx = R32(c.esp + 0xF8u);  // 002D97DA mov edx, [esp+0xF8]
    W32(c.esp + 0x238u, c.edx);  // 002D97E1 mov [esp+0x238], edx
    c.edx = R32(c.esp + 0xFCu);  // 002D97E8 mov edx, [esp+0xFC]
    W32(c.esp + 0x23Cu, c.edx);  // 002D97EF mov [esp+0x23C], edx
    c.edx = c.ebx;  // 002D97F6 mov edx, ebx
    c.edi = R32(c.edx);  // 002D97F8 mov edi, [edx]
    W32(c.esp + 0x1B0u, c.edi);  // 002D97FA mov [esp+0x1B0], edi
    c.edi = R32(c.edx + 0x4u);  // 002D9801 mov edi, [edx+0x04]
    W32(c.esp + 0x1B4u, c.edi);  // 002D9804 mov [esp+0x1B4], edi
    c.edi = R32(c.edx + 0x8u);  // 002D980B mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D980E mov edx, [edx+0x0C]
    W32(c.esp + 0x1BCu, c.edx);  // 002D9811 mov [esp+0x1BC], edx
    c.edx = R32(c.eax);  // 002D9818 mov edx, [eax]
    W32(c.esp + 0x190u, c.edx);  // 002D981A mov [esp+0x190], edx
    c.edx = R32(c.eax + 0x4u);  // 002D9821 mov edx, [eax+0x04]
    W32(c.esp + 0x194u, c.edx);  // 002D9824 mov [esp+0x194], edx
    c.edx = R32(c.eax + 0x8u);  // 002D982B mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002D982E mov eax, [eax+0x0C]
    W32(c.esp + 0x198u, c.edx);  // 002D9831 mov [esp+0x198], edx
    c.edx = R32(c.ecx);  // 002D9838 mov edx, [ecx]
    W32(c.esp + 0x19Cu, c.eax);  // 002D983A mov [esp+0x19C], eax
    c.eax = R32(c.ecx + 0x4u);  // 002D9841 mov eax, [ecx+0x04]
    W32(c.esp + 0x170u, c.edx);  // 002D9844 mov [esp+0x170], edx
    c.edx = R32(c.ecx + 0x8u);  // 002D984B mov edx, [ecx+0x08]
    W32(c.esp + 0x174u, c.eax);  // 002D984E mov [esp+0x174], eax
    c.eax = R32(c.ecx + 0xCu);  // 002D9855 mov eax, [ecx+0x0C]
    W32(c.esp + 0x1B8u, c.edi);  // 002D9858 mov [esp+0x1B8], edi
    W32(c.esp + 0x178u, c.edx);  // 002D985F mov [esp+0x178], edx
    W32(c.esp + 0x17Cu, c.eax);  // 002D9866 mov [esp+0x17C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x170u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D986D movaps xmm2, [esp+0x170]
    { uint32_t ea = (uint32_t)(c.esp + 0x190u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002D9875 movaps xmm3, [esp+0x190]
    c.ecx = c.ebx + 0x30u;  // 002D987D lea ecx, [ebx+0x30]
    c.edx = R32(c.ecx);  // 002D9880 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 002D9882 mov eax, [ecx+0x04]
    W32(c.esp + 0x160u, c.edx);  // 002D9885 mov [esp+0x160], edx
    c.edx = R32(c.ecx + 0x8u);  // 002D988C mov edx, [ecx+0x08]
    c.xmm[1] = c.xmm[0];  // 002D988F movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002D9892 shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002D9896 mulps xmm2, xmm1
    W32(c.esp + 0x164u, c.eax);  // 002D9899 mov [esp+0x164], eax
    c.eax = R32(c.ecx + 0xCu);  // 002D98A0 mov eax, [ecx+0x0C]
    c.xmm[1] = c.xmm[0];  // 002D98A3 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 002D98A6 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002D98AA mulps xmm3, xmm1
    W32(c.esp + 0x168u, c.edx);  // 002D98AD mov [esp+0x168], edx
    c.xmm[1] = c.xmm[0];  // 002D98B4 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002D98B7 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x1B0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D98BB movaps xmm0, [esp+0x1B0]
    c.ecx = c.esp + 0x260u;  // 002D98C3 lea ecx, [esp+0x260]
    Push(c, c.ecx);  // 002D98CA push ecx
    W32(c.esp + 0x170u, c.eax);  // 002D98CB mov [esp+0x170], eax
    c.eax = R32(c.esi + 0x24u);  // 002D98D2 mov eax, [esi+0x24]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D98D5 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x164u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D98D8 movaps xmm1, [esp+0x164]
    c.edx = c.esp + 0x2A4u;  // 002D98E0 lea edx, [esp+0x2A4]
    Push(c, c.edx);  // 002D98E7 push edx
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002D98E8 addps xmm1, xmm0
    Push(c, c.eax);  // 002D98EB push eax
    c.ecx = c.esp + 0x21Cu;  // 002D98EC lea ecx, [esp+0x21C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002D98F3 addps xmm1, xmm3
    Push(c, c.ecx);  // 002D98F6 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 002D98F7 mov ecx, [esp+0x2C]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002D98FB addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x250u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002D98FE movaps [esp+0x250], xmm1
    CallAt(c, 0x000463C0, 0x002D990B);  // 002D9906 call 0x000463C0
    c.eax = R32(c.esp + 0x14u);  // 002D990B mov eax, [esp+0x14]
    c.edx = R32(c.ebp + 0xCu);  // 002D990F mov edx, [ebp+0x0C]
    c.ecx = R32(c.edx + 0x8u);  // 002D9912 mov ecx, [edx+0x08]
    c.eax = c.eax + 1u;  // 002D9915 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);  // 002D9918 mov [esp+0x14], eax
    if (ua < ub) goto loc_002D92BE;  // 002D991C jb 0x002D92BE
    c.esi = R32(c.esp + 0x1Cu);  // 002D9922 mov esi, [esp+0x1C]
loc_002D9926:
    c.ecx = c.esi;  // 002D9926 mov ecx, esi
    CallAt(c, 0x00046370, 0x002D992D);  // 002D9928 call 0x00046370
    c.esi = R32(c.esp + 0x20u);  // 002D992D mov esi, [esp+0x20]
loc_002D9931:
    c.ecx = R32(c.esp + 0x18u);  // 002D9931 mov ecx, [esp+0x18]
    c.ecx = c.ecx + 1u;  // 002D9935 inc ecx
    W32(c.esp + 0x18u, c.ecx);  // 002D9936 mov [esp+0x18], ecx
    c.ebx = c.ebx + 0x40u;  // 002D993A add ebx, 0x40
    c.edx = c.ecx;  // 002D993D mov edx, ecx
    goto loc_002D91F0;  // 002D993F jmp 0x002D91F0
loc_002D9944:
    ua = R32(c.ebp + 0x8u); ub = 0xFFFFFFFFu;
loc_002D9948:
    if (ua != ub) {  // 002D9948 jz 0x002D9965
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x2Cu)));  // 002D994A mov al, byte ptr [esp+0x2C]
        c.edx = R32(0x95F638u);  // 002D994E mov edx, [0x0095F638]
        W8(0x95F5D0u, uint8_t((c.eax & 0xFF)));  // 002D9954 mov byte ptr [0x0095F5D0], al
        W8(0x95F5D1u, uint8_t(0x0u));  // 002D9959 mov byte ptr [0x0095F5D1], 0x00
        CallAt(c, 0x0028C690, 0x002D9965);  // 002D9960 call 0x0028C690
    }
    c.edi = Pop(c);  // 002D9965 pop edi
    c.esi = Pop(c);  // 002D9966 pop esi
    c.ebx = Pop(c);  // 002D9967 pop ebx
    c.esp = c.ebp;  // 002D9968 mov esp, ebp
    c.ebp = Pop(c);  // 002D996A pop ebp
    return Ret(c, 0x8);  // 002D996B ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002D90F0) { decomp::Scn_AddModelInstances(ctx); }
