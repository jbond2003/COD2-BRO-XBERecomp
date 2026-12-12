// renderer / shaders, agent 1 round 15: the mesh shaders' draws and the instance list's scene add, drafted by
// tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes and return addresses as the game. Named by Ghidra.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// cdSimpleInstance_AddListToScene (00046560): (ecx the instance list) unless instances are off (bit 1 of 0x901E8E), each of its instances (+0x10, 0x80 bytes each, count +0x0C) put in the frame: a draw-list entry taken from the frame arena (0x9025A8, 8-aligned) with the current pass bit, its scale splatted into a vector, its bounds (0x6F960) and colour (0x6F8D0) set and its mesh added to the scene (0x68850)
void cdSimpleInstance_AddListToScene(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00046560 push ebp
    c.ebp = c.esp;  // 00046561 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00046563 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 00046566 sub esp, 0x54
    ua = uint32_t(R8(0x901E8Eu)); ub = 0x2u;
    Push(c, c.ebx);  // 00046570 push ebx
    Push(c, c.esi);  // 00046571 push esi
    Push(c, c.edi);  // 00046572 push edi
    c.esi = c.ecx;  // 00046573 mov esi, ecx
    if ((ua & ub) != 0) goto loc_00046679;  // 00046575 jnz 0x00046679
    c.eax = R32(c.esi + 0xCu);  // 0004657B mov eax, [esi+0x0C]
    c.ebx = 0u;  // 0004657E xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, c.ebx);  // 00046582 mov [esp+0x1C], ebx
    if (int32_t(ua) <= int32_t(ub)) goto loc_00046679;  // 00046586 jle 0x00046679
    c.edi = 0u;  // 0004658C xor edi, edi
    c.edi = c.edi;  // 0004658E mov edi, edi
loc_00046590:
    c.eax = R32(c.esi + 0x10u);  // 00046590 mov eax, [esi+0x10]
    c.ecx = R32(0x902904u);  // 00046593 mov ecx, [0x00902904]
    c.eax = c.eax + c.edi * 1 + 0x40u;  // 00046599 lea eax, [eax+edi*1+0x40]
    W32(c.esp + 0x30u, 0x2u);  // 0004659D mov dword ptr [esp+0x30], 0x02
    LoadSS(c, 0, R32(c.eax));  // 000465A5 movss xmm0, dword ptr [eax]
    c.eax = R32(0x9025A8u);  // 000465A9 mov eax, [0x009025A8]
    c.xmm[1] = c.xmm[0];  // 000465AE movaps xmm1, xmm0
    c.eax = c.eax + 0x7u;  // 000465B1 add eax, 0x07
    c.eax = c.eax & 0xFFFFFFF8u;  // 000465B4 and eax, 0xFFFFFFF8
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 000465B7 movss [esp+0x2C], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 000465BD movss [esp+0x28], xmm1
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 000465C3 movss [esp+0x24], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 000465C9 movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000465CF movaps xmm0, [esp+0x20]
    c.edx = c.eax + c.ecx * 4 + 0x8u;  // 000465D4 lea edx, [eax+ecx*4+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000465D8 movaps [esp+0x40], xmm0
    W32(0x9025A8u, c.edx);  // 000465DD mov [0x009025A8], edx
    W32(c.esp + 0x18u, c.eax);  // 000465E3 mov [esp+0x18], eax
    W32(c.eax, c.ebx);  // 000465E7 mov [eax], ebx
    W32(c.eax + 0x4u, c.ebx);  // 000465E9 mov [eax+0x04], ebx
    CallAt(c, 0x0006F7C0, 0x000465F1);  // 000465EC call 0x0006F7C0
    c.ecx = R32(0x902914u);  // 000465F1 mov ecx, [0x00902914]
    c.edx = c.ecx;  // 000465F7 mov edx, ecx
    c.ebx = 0x1u;  // 000465F9 mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 000465FE shl ebx, cl
    c.ecx = R32(c.esp + 0x18u);  // 00046600 mov ecx, [esp+0x18]
    W32(c.ecx, R32(c.ecx) | c.ebx);  // 00046604 or [ecx], ebx
    c.ecx = R32(c.esp + 0x18u);  // 00046606 mov ecx, [esp+0x18]
    c.ebx = 0u;  // 0004660A xor ebx, ebx
    W32(c.ecx + 0x4u, R32(c.ecx + 0x4u) | c.ebx);  // 0004660C or [ecx+0x04], ebx
    c.ecx = R32(c.esp + 0x18u);  // 0004660F mov ecx, [esp+0x18]
    W32(c.ecx + c.edx * 4 + 0x8u, c.eax);  // 00046613 mov [ecx+edx*4+0x08], eax
    c.edx = R32(c.esi + 0x10u);  // 00046617 mov edx, [esi+0x10]
    c.eax = c.edx + c.edi * 1;  // 0004661A lea eax, [edx+edi*1]
    c.ecx = c.eax + 0x60u;  // 0004661D lea ecx, [eax+0x60]
    Push(c, c.ecx);  // 00046620 push ecx
    c.eax = c.eax + 0x50u;  // 00046621 add eax, 0x50
    Push(c, c.eax);  // 00046624 push eax
    Push(c, 0xFFFFFFFFu);  // 00046625 push 0xFFFFFFFF
    CallAt(c, 0x0006F960, 0x0004662C);  // 00046627 call 0x0006F960
    c.edx = R32(c.esi + 0x10u);  // 0004662C mov edx, [esi+0x10]
    c.ecx = R32(c.edx + c.edi * 1 + 0x78u);  // 0004662F mov ecx, [edx+edi*1+0x78]
    c.eax = c.edx + c.edi * 1;  // 00046633 lea eax, [edx+edi*1]
    c.edx = R32(c.eax + 0x74u);  // 00046636 mov edx, [eax+0x74]
    c.eax = R32(c.eax + 0x70u);  // 00046639 mov eax, [eax+0x70]
    Push(c, c.ecx);  // 0004663C push ecx
    Push(c, c.edx);  // 0004663D push edx
    Push(c, c.eax);  // 0004663E push eax
    CallAt(c, 0x0006F8D0, 0x00046644);  // 0004663F call 0x0006F8D0
    c.eax = R32(c.esi + 0x10u);  // 00046644 mov eax, [esi+0x10]
    c.ecx = c.esp + 0x30u;  // 00046647 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0004664B push ecx
    c.ecx = R32(c.esi);  // 0004664C mov ecx, [esi]
    c.edx = c.esp + 0x4Cu;  // 0004664E lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00046652 push edx
    c.eax = c.eax + c.edi;  // 00046653 add eax, edi
    Push(c, c.eax);  // 00046655 push eax
    Push(c, c.ecx);  // 00046656 push ecx
    CallAt(c, 0x00068850, 0x0004665C);  // 00046657 call 0x00068850
    c.eax = R32(c.esp + 0x44u);  // 0004665C mov eax, [esp+0x44]
    c.ecx = R32(c.esi + 0xCu);  // 00046660 mov ecx, [esi+0x0C]
    c.esp = c.esp + 0x28u;  // 00046663 add esp, 0x28
    c.eax = c.eax + 1u;  // 00046666 inc eax
    c.edi = c.edi + 0x80u;  // 00046667 add edi, 0x80
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.eax);  // 0004666F mov [esp+0x1C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00046590;  // 00046673 jl 0x00046590
loc_00046679:
    c.edi = Pop(c);  // 00046679 pop edi
    c.esi = Pop(c);  // 0004667A pop esi
    c.ebx = Pop(c);  // 0004667B pop ebx
    c.esp = c.ebp;  // 0004667C mov esp, ebp
    c.ebp = Pop(c);  // 0004667E pop ebp
    return Ret(c);  // 0004667F ret
}

// ShaderPCUV_Draw (000472E0): (ecx mesh section) the position-colour-UV shader's draw: render states, textures and vertex shader constants set for its pass and the mesh section drawn
void ShaderPCUV_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000472E0 push ebp
    c.ebp = c.esp;  // 000472E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000472E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 000472E6 sub esp, 0x14
    Push(c, c.ebx);  // 000472E9 push ebx
    Push(c, c.esi);  // 000472EA push esi
    Push(c, c.edi);  // 000472EB push edi
    c.esi = c.ecx;  // 000472EC mov esi, ecx
    CallAt(c, 0x000476B0, 0x000472F3);  // 000472EE call 0x000476B0
    c.eax = R32(c.esi + 0xCu);  // 000472F3 mov eax, [esi+0x0C]
    c.ebx = R32(c.eax + 0x8Cu);  // 000472F6 mov ebx, [eax+0x8C]
    c.ecx = R32(0x90291Cu);  // 000472FC mov ecx, [0x0090291C]
    c.eax = 0x1u;  // 00047302 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 00047307 shl eax, cl
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00047309 cdq
    c.ecx = c.eax;  // 0004730A mov ecx, eax
    c.eax = R32(c.ebx);  // 0004730C mov eax, [ebx]
    c.edi = c.ecx;  // 0004730E mov edi, ecx
    c.edi = c.edi & c.eax;  // 00047310 and edi, eax
    c.eax = c.edx;  // 00047312 mov eax, edx
    c.eax = c.eax & R32(c.ebx + 0x4u);  // 00047314 and eax, [ebx+0x04]
    if (c.edi != c.ecx) goto loc_00047339;  // 00047319 jnz 0x00047339
    if (c.eax != c.edx) goto loc_00047339;  // 0004731D jnz 0x00047339
    c.ecx = R32(0x90291Cu);  // 0004731F mov ecx, [0x0090291C]
    x87_push(c, double(F(c.ebx + c.ecx * 4u + 0x8u)));  // 00047325 fld [ebx+ecx*4+0x08]
    CallAt(c, 0x001F0BF4, 0x0004732E);  // 00047329 call 0x001F0BF4
    Push(c, c.eax);  // 0004732E push eax
    c.ecx = 0x902F08u;  // 0004732F mov ecx, 0x902F08
    CallAt(c, 0x00047590, 0x00047339);  // 00047334 call 0x00047590
loc_00047339:
    c.eax = R32(0x902FACu);  // 00047339 mov eax, [0x00902FAC]
    if (c.eax != 0) {  // 00047340 jz 0x00047353
        Push(c, 0x0u);  // 00047342 push 0x00
        CallAt(c, 0x003E80F0, 0x00047349);  // 00047344 call 0x003E80F0
        W32(0x902FACu, 0x0u);  // 00047349 mov dword ptr [0x00902FAC], 0x00
    }
    c.edx = R32(c.esi + 0x14u);  // 00047353 mov edx, [esi+0x14]
    c.eax = R32(c.edx + 0x20u);  // 00047356 mov eax, [edx+0x20]
    Push(c, 0x0u);  // 00047359 push 0x00
    Push(c, 0x0u);  // 0004735B push 0x00
    Push(c, c.eax);  // 0004735D push eax
    c.ecx = 0x902F08u;  // 0004735E mov ecx, 0x902F08
    CallAt(c, 0x00075AC0, 0x00047368);  // 00047363 call 0x00075AC0
    c.edx = R32(c.esi + 0xCu);  // 00047368 mov edx, [esi+0x0C]
    c.edx = c.edx + 0x40u;  // 0004736B add edx, 0x40
    Push(c, 0x10u);  // 0004736E push 0x10
    c.ecx = 0x6u;  // 00047370 mov ecx, 0x06
    CallAt(c, 0x003E7490, 0x0004737A);  // 00047375 call 0x003E7490
    Push(c, 0x901F98u);  // 0004737A push 0x901F98
    CallAt(c, 0x000760C0, 0x00047384);  // 0004737F call 0x000760C0
    c.eax = R32(c.esi + 0x14u);  // 00047384 mov eax, [esi+0x14]
    c.ecx = R32(c.eax + 0x24u);  // 00047387 mov ecx, [eax+0x24]
    c.edx = R32(c.eax + 0x1Cu);  // 0004738A mov edx, [eax+0x1C]
    c.edi = 0x3u;  // 0004738D mov edi, 0x03
    Push(c, c.edi);  // 00047392 push edi
    Push(c, c.ecx);  // 00047393 push ecx
    Push(c, c.edx);  // 00047394 push edx
    Push(c, 0x0u);  // 00047395 push 0x00
    CallAt(c, 0x0006A760, 0x0004739C);  // 00047397 call 0x0006A760
    c.eax = R32(c.esi + 0x14u);  // 0004739C mov eax, [esi+0x14]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x24u)));  // 0004739F mov cl, byte ptr [eax+0x24]
    c.esp = c.esp + 0x14u;  // 000473A2 add esp, 0x14
    ua = (c.ecx & 0xFF); ub = 0x40u;
    c.ebx = 0x1u;  // 000473A8 mov ebx, 0x01
    if ((ua & ub) != 0) {  // 000473AD jz 0x000473BD
        W32(0x3F8320u, R32(0x3F8320u) | c.ebx);  // 000473AF or [0x003F8320], ebx
        W32(0x3F5C68u, c.edi);  // 000473B5 mov [0x003F5C68], edi
        goto loc_000473D5;  // 000473BB jmp 0x000473D5
    }
    c.ecx = R32(0x3F8320u);  // 000473BD mov ecx, [0x003F8320]
    c.eax = 0x1u;  // 000473C3 mov eax, 0x01
    c.ecx = c.ecx | c.eax;  // 000473C8 or ecx, eax
    W32(0x3F8320u, c.ecx);  // 000473CA mov [0x003F8320], ecx
    W32(0x3F5C68u, c.eax);  // 000473D0 mov [0x003F5C68], eax
loc_000473D5:
    c.ecx = R32(c.esi + 0x14u);  // 000473D5 mov ecx, [esi+0x14]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x24u)));  // 000473D8 mov al, byte ptr [ecx+0x24]
    ua = (c.eax & 0xFF);
    c.eax = R32(0x3F8320u);  // 000473DD mov eax, [0x003F8320]
    W32(0x3F5C6Cu, c.edi);  // 000473E2 mov [0x003F5C6C], edi
    if (int8_t(ua) >= 0) {  // 000473E8 js 0x000473F0
        W32(0x3F5C6Cu, c.ebx);  // 000473EA mov [0x003F5C6C], ebx
    }
    c.eax = c.eax | c.ebx;  // 000473F0 or eax, ebx
    Push(c, 0x901FA0u);  // 000473F2 push 0x901FA0
    W32(0x3F8320u, c.eax);  // 000473F7 mov [0x003F8320], eax
    CallAt(c, 0x000760A0, 0x00047401);  // 000473FC call 0x000760A0
    c.eax = R32(0x90259Cu);  // 00047401 mov eax, [0x0090259C]
    c.edx = R32(c.eax + 0x394u);  // 00047406 mov edx, [eax+0x394]
    c.ecx = R32(c.eax + 0x390u);  // 0004740C mov ecx, [eax+0x390]
    Push(c, c.edx);  // 00047412 push edx
    c.edx = R32(c.eax + 0x38Cu);  // 00047413 mov edx, [eax+0x38C]
    c.eax = R32(c.eax + 0x388u);  // 00047419 mov eax, [eax+0x388]
    Push(c, c.ecx);  // 0004741F push ecx
    c.ecx = R32(c.esi + 0xCu);  // 00047420 mov ecx, [esi+0x0C]
    Push(c, c.edx);  // 00047423 push edx
    Push(c, c.eax);  // 00047424 push eax
    Push(c, c.ecx);  // 00047425 push ecx
    Push(c, 0xFFFFFFAAu);  // 00047426 push 0xFFFFFFAA
    CallAt(c, 0x000776F0, 0x0004742D);  // 00047428 call 0x000776F0
    c.edx = R32(0x90259Cu);  // 0004742D mov edx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 00047433 movss xmm0, dword ptr [0x0083EB8C]
    { uint32_t ea = (uint32_t)(c.edx + 0x3A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0004743B movaps xmm1, [edx+0x3A0]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00047442 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00047446 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00047449 movaps [esp+0x2C], xmm1
    x87_push(c, double(F(c.esp + 0x38u)));  // 0004744E fld [esp+0x38]
    c.esp = c.esp + 0x1Cu;  // 00047452 add esp, 0x1C
    CallAt(c, 0x001F0BF4, 0x0004745A);  // 00047455 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 0004745A fld [esp+0x10]
    c.edi = c.eax;  // 0004745E mov edi, eax
    c.edi = c.edi << 8u;  // 00047460 shl edi, 0x08
    CallAt(c, 0x001F0BF4, 0x00047468);  // 00047463 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 00047468 fld [esp+0x14]
    c.edi = c.edi | c.eax;  // 0004746C or edi, eax
    c.edi = c.edi << 8u;  // 0004746E shl edi, 0x08
    CallAt(c, 0x001F0BF4, 0x00047476);  // 00047471 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 00047476 fld [esp+0x18]
    c.edi = c.edi | c.eax;  // 0004747A or edi, eax
    c.edi = c.edi << 8u;  // 0004747C shl edi, 0x08
    CallAt(c, 0x001F0BF4, 0x00047484);  // 0004747F call 0x001F0BF4
    c.edi = c.edi | c.eax;  // 00047484 or edi, eax
    if (R32(0x902F94u) != c.edi) {  // 0004748C jz 0x0004749A
        Push(c, c.edi);  // 0004748E push edi
        CallAt(c, 0x003E8090, 0x00047494);  // 0004748F call 0x003E8090
        W32(0x902F94u, c.edi);  // 00047494 mov [0x00902F94], edi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 000474A1 jz 0x000474BA
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 000474A3 or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, c.ebx);  // 000474AD mov [0x003F8498], ebx
        W8(0x902F93u, uint8_t(0x1u));  // 000474B3 mov byte ptr [0x00902F93], 0x01
    }
    c.eax = R32(c.esi + 0x10u);  // 000474BA mov eax, [esi+0x10]
    Push(c, c.eax);  // 000474BD push eax
    CallAt(c, 0x00078890, 0x000474C3);  // 000474BE call 0x00078890
    c.esp = c.esp + 0x4u;  // 000474C3 add esp, 0x04
    Push(c, 0x0u);  // 000474C6 push 0x00
    c.ecx = 0x902F08u;  // 000474C8 mov ecx, 0x902F08
    CallAt(c, 0x00047590, 0x000474D2);  // 000474CD call 0x00047590
    c.edi = Pop(c);  // 000474D2 pop edi
    c.esi = Pop(c);  // 000474D3 pop esi
    c.ebx = Pop(c);  // 000474D4 pop ebx
    c.esp = c.ebp;  // 000474D5 mov esp, ebp
    c.ebp = Pop(c);  // 000474D7 pop ebp
    return Ret(c);  // 000474D8 ret
}

// cdGunSight_Draw (00047B10): (ecx mesh section) the gun sight shader's draw: render states, textures and vertex shader constants set for its pass and the mesh section drawn
void cdGunSight_Draw(X86Context& c) {
    Push(c, c.ebp);  // 00047B10 push ebp
    c.ebp = c.esp;  // 00047B11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00047B13 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xD4u;  // 00047B16 sub esp, 0xD4
    Push(c, c.ebx);  // 00047B1C push ebx
    c.ebx = c.ecx;  // 00047B1D mov ebx, ecx
    c.eax = R32(c.ebx + 0x14u);  // 00047B1F mov eax, [ebx+0x14]
    c.edx = R32(c.eax + 0x20u);  // 00047B22 mov edx, [eax+0x20]
    c.eax = R32(0x902FACu);  // 00047B25 mov eax, [0x00902FAC]
    Push(c, c.esi);  // 00047B2A push esi
    c.ecx = 0u;  // 00047B2B xor ecx, ecx
    Push(c, c.edi);  // 00047B2D push edi
    c.edi = 0x2u;  // 00047B2E mov edi, 0x02
    SetLow8(c.ecx, (c.edx == c.edi) ? 1u : 0u);  // 00047B35 setz cl
    c.ecx = c.ecx - 1u;  // 00047B38 dec ecx
    c.ecx = c.ecx & 0x900u;  // 00047B39 and ecx, 0x900
    c.esi = c.ecx;  // 00047B3F mov esi, ecx
    if (c.eax != c.esi) {  // 00047B43 jz 0x00047B51
        Push(c, c.esi);  // 00047B45 push esi
        CallAt(c, 0x003E80F0, 0x00047B4B);  // 00047B46 call 0x003E80F0
        W32(0x902FACu, c.esi);  // 00047B4B mov [0x00902FAC], esi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 00047B51 mov al, byte ptr [0x00902F64]
    if ((c.eax & 0xFF) != 0) {  // 00047B58 jz 0x00047B6D
        c.edx = 0u;  // 00047B5A xor edx, edx
        c.ecx = 0x40304u;  // 00047B5C mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x00047B66);  // 00047B61 call 0x003E89F0
        W8(0x902F64u, uint8_t(0x0u));  // 00047B66 mov byte ptr [0x00902F64], 0x00
    }
    if (uint32_t(R8(0x902F58u)) != 0x1u) {  // 00047B74 jz 0x00047B8C
        c.edx = 0x1u;  // 00047B76 mov edx, 0x01
        c.ecx = 0x40300u;  // 00047B7B mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x00047B85);  // 00047B80 call 0x003E89F0
        W8(0x902F58u, uint8_t(0x1u));  // 00047B85 mov byte ptr [0x00902F58], 0x01
    }
    c.eax = R32(0x902F5Cu);  // 00047B8C mov eax, [0x00902F5C]
    c.esi = 0x204u;  // 00047B91 mov esi, 0x204
    if (c.eax != c.esi) {  // 00047B98 jz 0x00047BAC
        c.edx = c.esi;  // 00047B9A mov edx, esi
        c.ecx = 0x4033Cu;  // 00047B9C mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x00047BA6);  // 00047BA1 call 0x003E89F0
        W32(0x902F5Cu, c.esi);  // 00047BA6 mov [0x00902F5C], esi
    }
    c.eax = R32(0x902F60u);  // 00047BAC mov eax, [0x00902F60]
    c.esi = 0x80u;  // 00047BB1 mov esi, 0x80
    if (c.eax != c.esi) {  // 00047BB8 jz 0x00047BCC
        c.edx = c.esi;  // 00047BBA mov edx, esi
        c.ecx = 0x40340u;  // 00047BBC mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x00047BC6);  // 00047BC1 call 0x003E89F0
        W32(0x902F60u, c.esi);  // 00047BC6 mov [0x00902F60], esi
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 00047BCC or eax, 0xFFFFFFFF
    W32(0x902FF0u, 0x9u);  // 00047BCF mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 00047BD9 mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 00047BDE mov [0x00902FF8], eax
    c.esi = c.esp + 0x60u;  // 00047BE3 lea esi, [esp+0x60]
loc_00047BE7:
    Push(c, 0x1B920u);  // 00047BE7 push 0x1B920
    Push(c, 0x4u);  // 00047BEC push 0x04
    Push(c, 0x10u);  // 00047BEE push 0x10
    Push(c, c.esi);  // 00047BF0 push esi
    CallAt(c, 0x00011240, 0x00047BF6);  // 00047BF1 call 0x00011240
    c.esi = c.esi + 0x40u;  // 00047BF6 add esi, 0x40
    c.edi = c.edi - 1u;  // 00047BF9 dec edi
    if (c.edi != 0) goto loc_00047BE7;  // 00047BFA jnz 0x00047BE7
    c.edx = R32(c.ebx + 0xCu);  // 00047BFC mov edx, [ebx+0x0C]
    Push(c, c.edx);  // 00047BFF push edx
    CallAt(c, 0x0006FE00, 0x00047C05);  // 00047C00 call 0x0006FE00
    c.edx = R32(c.ebx + 0xCu);  // 00047C05 mov edx, [ebx+0x0C]
    c.eax = c.esp + 0xA4u;  // 00047C08 lea eax, [esp+0xA4]
    Push(c, c.eax);  // 00047C0F push eax
    c.ecx = c.esp + 0x68u;  // 00047C10 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00047C14 push ecx
    Push(c, c.edx);  // 00047C15 push edx
    CallAt(c, 0x00070200, 0x00047C1B);  // 00047C16 call 0x00070200
    c.esi = R32(c.ebx + 0xCu);  // 00047C1B mov esi, [ebx+0x0C]
    c.esp = c.esp + 0x10u;  // 00047C1E add esp, 0x10
    c.esi = c.esi + 0x40u;  // 00047C21 add esi, 0x40
    c.ecx = 0x10u;  // 00047C24 mov ecx, 0x10
    c.edi = c.esp + 0x20u;  // 00047C29 lea edi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 00047C2D rep movsd
    Push(c, 0x30u);  // 00047C2F push 0x30
    c.edx = c.esp + 0x24u;  // 00047C31 lea edx, [esp+0x24]
    c.ecx = 0x6u;  // 00047C35 mov ecx, 0x06
    CallAt(c, 0x003E7490, 0x00047C3F);  // 00047C3A call 0x003E7490
    c.eax = R32(c.ebx + 0x14u);  // 00047C3F mov eax, [ebx+0x14]
    c.ecx = R32(c.eax + 0x1Cu);  // 00047C42 mov ecx, [eax+0x1C]
    Push(c, 0x3u);  // 00047C45 push 0x03
    Push(c, 0x2u);  // 00047C47 push 0x02
    Push(c, c.ecx);  // 00047C49 push ecx
    Push(c, 0x0u);  // 00047C4A push 0x00
    CallAt(c, 0x0006A760, 0x00047C51);  // 00047C4C call 0x0006A760
    c.eax = R32(0x3F8320u);  // 00047C51 mov eax, [0x003F8320]
    c.edi = 0x1u;  // 00047C56 mov edi, 0x01
    c.eax = c.eax | c.edi;  // 00047C5B or eax, edi
    Push(c, 0x901FACu);  // 00047C5D push 0x901FAC
    W32(0x3F5C68u, c.edi);  // 00047C62 mov [0x003F5C68], edi
    W32(0x3F8320u, c.eax);  // 00047C68 mov [0x003F8320], eax
    W32(0x3F5C6Cu, c.edi);  // 00047C6D mov [0x003F5C6C], edi
    CallAt(c, 0x000760C0, 0x00047C78);  // 00047C73 call 0x000760C0
    c.esp = c.esp + 0x14u;  // 00047C78 add esp, 0x14
    CallAt(c, 0x00045620, 0x00047C80);  // 00047C7B call 0x00045620
    if (c.eax == c.edi) {  // 00047C82 jnz 0x00047C8B
        Push(c, 0x901FA8u);  // 00047C84 push 0x901FA8
        goto loc_00047C90;  // 00047C89 jmp 0x00047C90
    }
    Push(c, 0x901FB4u);  // 00047C8B push 0x901FB4
loc_00047C90:
    CallAt(c, 0x000760A0, 0x00047C95);  // 00047C90 call 0x000760A0
    c.eax = R32(0x90259Cu);  // 00047C95 mov eax, [0x0090259C]
    c.edx = R32(c.eax + 0x394u);  // 00047C9A mov edx, [eax+0x394]
    c.ecx = R32(c.eax + 0x390u);  // 00047CA0 mov ecx, [eax+0x390]
    c.esp = c.esp + 0x4u;  // 00047CA6 add esp, 0x04
    Push(c, c.edx);  // 00047CA9 push edx
    c.edx = R32(c.eax + 0x38Cu);  // 00047CAA mov edx, [eax+0x38C]
    c.eax = R32(c.eax + 0x388u);  // 00047CB0 mov eax, [eax+0x388]
    Push(c, c.ecx);  // 00047CB6 push ecx
    c.ecx = R32(c.ebx + 0xCu);  // 00047CB7 mov ecx, [ebx+0x0C]
    Push(c, c.edx);  // 00047CBA push edx
    Push(c, c.eax);  // 00047CBB push eax
    Push(c, c.ecx);  // 00047CBC push ecx
    Push(c, 0xFFFFFFB2u);  // 00047CBD push 0xFFFFFFB2
    CallAt(c, 0x000776F0, 0x00047CC4);  // 00047CBF call 0x000776F0
    c.edx = R32(0x90259Cu);  // 00047CC4 mov edx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 00047CCA movss xmm0, dword ptr [0x0083EB8C]
    { uint32_t ea = (uint32_t)(c.edx + 0x3A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00047CD2 movaps xmm1, [edx+0x3A0]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00047CD9 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00047CDD mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00047CE0 movaps [esp+0x28], xmm1
    x87_push(c, double(F(c.esp + 0x34u)));  // 00047CE5 fld [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00047CE9 add esp, 0x18
    CallAt(c, 0x001F0BF4, 0x00047CF1);  // 00047CEC call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 00047CF1 fld [esp+0x10]
    c.esi = c.eax;  // 00047CF5 mov esi, eax
    c.esi = c.esi << 8u;  // 00047CF7 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00047CFF);  // 00047CFA call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 00047CFF fld [esp+0x14]
    c.esi = c.esi | c.eax;  // 00047D03 or esi, eax
    c.esi = c.esi << 8u;  // 00047D05 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00047D0D);  // 00047D08 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 00047D0D fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 00047D11 or esi, eax
    c.esi = c.esi << 8u;  // 00047D13 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00047D1B);  // 00047D16 call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 00047D1B or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 00047D23 jz 0x00047D31
        Push(c, c.esi);  // 00047D25 push esi
        CallAt(c, 0x003E8090, 0x00047D2B);  // 00047D26 call 0x003E8090
        W32(0x902F94u, c.esi);  // 00047D2B mov [0x00902F94], esi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 00047D38 jz 0x00047D51
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 00047D3A or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, c.edi);  // 00047D44 mov [0x003F8498], edi
        W8(0x902F93u, uint8_t(0x1u));  // 00047D4A mov byte ptr [0x00902F93], 0x01
    }
    c.eax = R32(c.ebx + 0x10u);  // 00047D51 mov eax, [ebx+0x10]
    Push(c, c.eax);  // 00047D54 push eax
    CallAt(c, 0x00078890, 0x00047D5A);  // 00047D55 call 0x00078890
    c.esp = c.esp + 0x4u;  // 00047D5A add esp, 0x04
    c.edi = Pop(c);  // 00047D5D pop edi
    c.esi = Pop(c);  // 00047D5E pop esi
    c.ebx = Pop(c);  // 00047D5F pop ebx
    c.esp = c.ebp;  // 00047D60 mov esp, ebp
    c.ebp = Pop(c);  // 00047D62 pop ebp
    return Ret(c);  // 00047D63 ret
}

// cdGun_Draw (00048320): (ecx mesh section) the first-person gun shader's draw: render states, textures and vertex shader constants set for its pass and the mesh section drawn
void cdGun_Draw(X86Context& c) {
    Push(c, c.ebp);  // 00048320 push ebp
    c.ebp = c.esp;  // 00048321 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00048323 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xD4u;  // 00048326 sub esp, 0xD4
    Push(c, c.ebx);  // 0004832C push ebx
    c.ebx = c.ecx;  // 0004832D mov ebx, ecx
    c.eax = R32(c.ebx + 0x14u);  // 0004832F mov eax, [ebx+0x14]
    c.edx = R32(c.eax + 0x20u);  // 00048332 mov edx, [eax+0x20]
    c.eax = R32(0x902FACu);  // 00048335 mov eax, [0x00902FAC]
    Push(c, c.esi);  // 0004833A push esi
    c.ecx = 0u;  // 0004833B xor ecx, ecx
    Push(c, c.edi);  // 0004833D push edi
    c.edi = 0x2u;  // 0004833E mov edi, 0x02
    SetLow8(c.ecx, (c.edx == c.edi) ? 1u : 0u);  // 00048345 setz cl
    c.ecx = c.ecx - 1u;  // 00048348 dec ecx
    c.ecx = c.ecx & 0x900u;  // 00048349 and ecx, 0x900
    c.esi = c.ecx;  // 0004834F mov esi, ecx
    if (c.eax != c.esi) {  // 00048353 jz 0x00048361
        Push(c, c.esi);  // 00048355 push esi
        CallAt(c, 0x003E80F0, 0x0004835B);  // 00048356 call 0x003E80F0
        W32(0x902FACu, c.esi);  // 0004835B mov [0x00902FAC], esi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 00048361 mov al, byte ptr [0x00902F64]
    if ((c.eax & 0xFF) != 0) {  // 00048368 jz 0x0004837D
        c.edx = 0u;  // 0004836A xor edx, edx
        c.ecx = 0x40304u;  // 0004836C mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x00048376);  // 00048371 call 0x003E89F0
        W8(0x902F64u, uint8_t(0x0u));  // 00048376 mov byte ptr [0x00902F64], 0x00
    }
    if (uint32_t(R8(0x902F58u)) != 0x1u) {  // 00048384 jz 0x0004839C
        c.edx = 0x1u;  // 00048386 mov edx, 0x01
        c.ecx = 0x40300u;  // 0004838B mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x00048395);  // 00048390 call 0x003E89F0
        W8(0x902F58u, uint8_t(0x1u));  // 00048395 mov byte ptr [0x00902F58], 0x01
    }
    c.eax = R32(0x902F5Cu);  // 0004839C mov eax, [0x00902F5C]
    c.esi = 0x204u;  // 000483A1 mov esi, 0x204
    if (c.eax != c.esi) {  // 000483A8 jz 0x000483BC
        c.edx = c.esi;  // 000483AA mov edx, esi
        c.ecx = 0x4033Cu;  // 000483AC mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x000483B6);  // 000483B1 call 0x003E89F0
        W32(0x902F5Cu, c.esi);  // 000483B6 mov [0x00902F5C], esi
    }
    c.eax = R32(0x902F60u);  // 000483BC mov eax, [0x00902F60]
    c.esi = 0x80u;  // 000483C1 mov esi, 0x80
    if (c.eax != c.esi) {  // 000483C8 jz 0x000483DC
        c.edx = c.esi;  // 000483CA mov edx, esi
        c.ecx = 0x40340u;  // 000483CC mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x000483D6);  // 000483D1 call 0x003E89F0
        W32(0x902F60u, c.esi);  // 000483D6 mov [0x00902F60], esi
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 000483DC or eax, 0xFFFFFFFF
    W32(0x902FF0u, 0x9u);  // 000483DF mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 000483E9 mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 000483EE mov [0x00902FF8], eax
    c.esi = c.esp + 0x60u;  // 000483F3 lea esi, [esp+0x60]
loc_000483F7:
    Push(c, 0x1B920u);  // 000483F7 push 0x1B920
    Push(c, 0x4u);  // 000483FC push 0x04
    Push(c, 0x10u);  // 000483FE push 0x10
    Push(c, c.esi);  // 00048400 push esi
    CallAt(c, 0x00011240, 0x00048406);  // 00048401 call 0x00011240
    c.esi = c.esi + 0x40u;  // 00048406 add esi, 0x40
    c.edi = c.edi - 1u;  // 00048409 dec edi
    if (c.edi != 0) goto loc_000483F7;  // 0004840A jnz 0x000483F7
    c.edx = R32(c.ebx + 0xCu);  // 0004840C mov edx, [ebx+0x0C]
    Push(c, c.edx);  // 0004840F push edx
    CallAt(c, 0x0006FE00, 0x00048415);  // 00048410 call 0x0006FE00
    c.edx = R32(c.ebx + 0xCu);  // 00048415 mov edx, [ebx+0x0C]
    c.eax = c.esp + 0xA4u;  // 00048418 lea eax, [esp+0xA4]
    Push(c, c.eax);  // 0004841F push eax
    c.ecx = c.esp + 0x68u;  // 00048420 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00048424 push ecx
    Push(c, c.edx);  // 00048425 push edx
    CallAt(c, 0x00070200, 0x0004842B);  // 00048426 call 0x00070200
    c.esi = R32(c.ebx + 0xCu);  // 0004842B mov esi, [ebx+0x0C]
    c.esp = c.esp + 0x10u;  // 0004842E add esp, 0x10
    c.esi = c.esi + 0x40u;  // 00048431 add esi, 0x40
    c.ecx = 0x10u;  // 00048434 mov ecx, 0x10
    c.edi = c.esp + 0x20u;  // 00048439 lea edi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 0004843D rep movsd
    Push(c, 0x30u);  // 0004843F push 0x30
    c.edx = c.esp + 0x24u;  // 00048441 lea edx, [esp+0x24]
    c.ecx = 0x6u;  // 00048445 mov ecx, 0x06
    CallAt(c, 0x003E7490, 0x0004844F);  // 0004844A call 0x003E7490
    c.eax = R32(c.ebx + 0x14u);  // 0004844F mov eax, [ebx+0x14]
    c.ecx = R32(c.eax + 0x1Cu);  // 00048452 mov ecx, [eax+0x1C]
    Push(c, 0x3u);  // 00048455 push 0x03
    Push(c, 0x2u);  // 00048457 push 0x02
    Push(c, c.ecx);  // 00048459 push ecx
    Push(c, 0x0u);  // 0004845A push 0x00
    CallAt(c, 0x0006A760, 0x00048461);  // 0004845C call 0x0006A760
    c.eax = R32(0x3F8320u);  // 00048461 mov eax, [0x003F8320]
    c.edi = 0x1u;  // 00048466 mov edi, 0x01
    c.eax = c.eax | c.edi;  // 0004846B or eax, edi
    Push(c, 0x901FC0u);  // 0004846D push 0x901FC0
    W32(0x3F5C68u, c.edi);  // 00048472 mov [0x003F5C68], edi
    W32(0x3F8320u, c.eax);  // 00048478 mov [0x003F8320], eax
    W32(0x3F5C6Cu, c.edi);  // 0004847D mov [0x003F5C6C], edi
    CallAt(c, 0x000760C0, 0x00048488);  // 00048483 call 0x000760C0
    c.esp = c.esp + 0x14u;  // 00048488 add esp, 0x14
    CallAt(c, 0x00045620, 0x00048490);  // 0004848B call 0x00045620
    if (c.eax == c.edi) {  // 00048492 jnz 0x0004849B
        Push(c, 0x901FC8u);  // 00048494 push 0x901FC8
        goto loc_000484A0;  // 00048499 jmp 0x000484A0
    }
    Push(c, 0x901FBCu);  // 0004849B push 0x901FBC
loc_000484A0:
    CallAt(c, 0x000760A0, 0x000484A5);  // 000484A0 call 0x000760A0
    c.eax = R32(0x90259Cu);  // 000484A5 mov eax, [0x0090259C]
    c.edx = R32(c.eax + 0x394u);  // 000484AA mov edx, [eax+0x394]
    c.ecx = R32(c.eax + 0x390u);  // 000484B0 mov ecx, [eax+0x390]
    c.esp = c.esp + 0x4u;  // 000484B6 add esp, 0x04
    Push(c, c.edx);  // 000484B9 push edx
    c.edx = R32(c.eax + 0x38Cu);  // 000484BA mov edx, [eax+0x38C]
    c.eax = R32(c.eax + 0x388u);  // 000484C0 mov eax, [eax+0x388]
    Push(c, c.ecx);  // 000484C6 push ecx
    c.ecx = R32(c.ebx + 0xCu);  // 000484C7 mov ecx, [ebx+0x0C]
    Push(c, c.edx);  // 000484CA push edx
    Push(c, c.eax);  // 000484CB push eax
    Push(c, c.ecx);  // 000484CC push ecx
    Push(c, 0xFFFFFFB2u);  // 000484CD push 0xFFFFFFB2
    CallAt(c, 0x000776F0, 0x000484D4);  // 000484CF call 0x000776F0
    c.edx = R32(0x90259Cu);  // 000484D4 mov edx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 000484DA movss xmm0, dword ptr [0x0083EB8C]
    { uint32_t ea = (uint32_t)(c.edx + 0x3A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000484E2 movaps xmm1, [edx+0x3A0]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000484E9 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000484ED mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000484F0 movaps [esp+0x28], xmm1
    x87_push(c, double(F(c.esp + 0x34u)));  // 000484F5 fld [esp+0x34]
    c.esp = c.esp + 0x18u;  // 000484F9 add esp, 0x18
    CallAt(c, 0x001F0BF4, 0x00048501);  // 000484FC call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 00048501 fld [esp+0x10]
    c.esi = c.eax;  // 00048505 mov esi, eax
    c.esi = c.esi << 8u;  // 00048507 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004850F);  // 0004850A call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 0004850F fld [esp+0x14]
    c.esi = c.esi | c.eax;  // 00048513 or esi, eax
    c.esi = c.esi << 8u;  // 00048515 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004851D);  // 00048518 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 0004851D fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 00048521 or esi, eax
    c.esi = c.esi << 8u;  // 00048523 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004852B);  // 00048526 call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 0004852B or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 00048533 jz 0x00048541
        Push(c, c.esi);  // 00048535 push esi
        CallAt(c, 0x003E8090, 0x0004853B);  // 00048536 call 0x003E8090
        W32(0x902F94u, c.esi);  // 0004853B mov [0x00902F94], esi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 00048548 jz 0x00048561
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 0004854A or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, c.edi);  // 00048554 mov [0x003F8498], edi
        W8(0x902F93u, uint8_t(0x1u));  // 0004855A mov byte ptr [0x00902F93], 0x01
    }
    c.eax = R32(c.ebx + 0x10u);  // 00048561 mov eax, [ebx+0x10]
    Push(c, c.eax);  // 00048564 push eax
    CallAt(c, 0x00078890, 0x0004856A);  // 00048565 call 0x00078890
    c.esp = c.esp + 0x4u;  // 0004856A add esp, 0x04
    c.edi = Pop(c);  // 0004856D pop edi
    c.esi = Pop(c);  // 0004856E pop esi
    c.ebx = Pop(c);  // 0004856F pop ebx
    c.esp = c.ebp;  // 00048570 mov esp, ebp
    c.ebp = Pop(c);  // 00048572 pop ebp
    return Ret(c);  // 00048573 ret
}

// cdPropeller_Draw (0004AD60): (ecx mesh section) the propeller shader's draw: render states, textures and vertex shader constants set for its pass and the mesh section drawn
void cdPropeller_Draw(X86Context& c) {
    Push(c, c.ebp);  // 0004AD60 push ebp
    c.ebp = c.esp;  // 0004AD61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0004AD63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xE4u;  // 0004AD66 sub esp, 0xE4
    Push(c, c.ebx);  // 0004AD6C push ebx
    c.ebx = c.ecx;  // 0004AD6D mov ebx, ecx
    c.eax = R32(c.ebx + 0x14u);  // 0004AD6F mov eax, [ebx+0x14]
    c.edx = R32(c.eax + 0x20u);  // 0004AD72 mov edx, [eax+0x20]
    c.eax = R32(0x902FACu);  // 0004AD75 mov eax, [0x00902FAC]
    Push(c, c.esi);  // 0004AD7A push esi
    c.ecx = 0u;  // 0004AD7B xor ecx, ecx
    Push(c, c.edi);  // 0004AD7D push edi
    c.edi = 0x2u;  // 0004AD7E mov edi, 0x02
    SetLow8(c.ecx, (c.edx == c.edi) ? 1u : 0u);  // 0004AD85 setz cl
    c.ecx = c.ecx - 1u;  // 0004AD88 dec ecx
    c.ecx = c.ecx & 0x900u;  // 0004AD89 and ecx, 0x900
    c.esi = c.ecx;  // 0004AD8F mov esi, ecx
    if (c.eax != c.esi) {  // 0004AD93 jz 0x0004ADA1
        Push(c, c.esi);  // 0004AD95 push esi
        CallAt(c, 0x003E80F0, 0x0004AD9B);  // 0004AD96 call 0x003E80F0
        W32(0x902FACu, c.esi);  // 0004AD9B mov [0x00902FAC], esi
    }
    if (uint32_t(R8(0x902F64u)) != 0x1u) {  // 0004ADA8 jz 0x0004ADC0
        c.edx = 0x1u;  // 0004ADAA mov edx, 0x01
        c.ecx = 0x40304u;  // 0004ADAF mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x0004ADB9);  // 0004ADB4 call 0x003E89F0
        W8(0x902F64u, uint8_t(0x1u));  // 0004ADB9 mov byte ptr [0x00902F64], 0x01
    }
    c.eax = R32(0x902F68u);  // 0004ADC0 mov eax, [0x00902F68]
    c.esi = 0x302u;  // 0004ADC5 mov esi, 0x302
    if (c.eax != c.esi) {  // 0004ADCC jz 0x0004ADE0
        c.edx = c.esi;  // 0004ADCE mov edx, esi
        c.ecx = 0x40344u;  // 0004ADD0 mov ecx, 0x40344
        CallAt(c, 0x003E89F0, 0x0004ADDA);  // 0004ADD5 call 0x003E89F0
        W32(0x902F68u, c.esi);  // 0004ADDA mov [0x00902F68], esi
    }
    c.eax = R32(0x902F6Cu);  // 0004ADE0 mov eax, [0x00902F6C]
    c.esi = 0x303u;  // 0004ADE5 mov esi, 0x303
    if (c.eax != c.esi) {  // 0004ADEC jz 0x0004AE00
        c.edx = c.esi;  // 0004ADEE mov edx, esi
        c.ecx = 0x40348u;  // 0004ADF0 mov ecx, 0x40348
        CallAt(c, 0x003E89F0, 0x0004ADFA);  // 0004ADF5 call 0x003E89F0
        W32(0x902F6Cu, c.esi);  // 0004ADFA mov [0x00902F6C], esi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F58u)));  // 0004AE00 mov al, byte ptr [0x00902F58]
    if ((c.eax & 0xFF) != 0) {  // 0004AE07 jz 0x0004AE1C
        c.edx = 0u;  // 0004AE09 xor edx, edx
        c.ecx = 0x40300u;  // 0004AE0B mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x0004AE15);  // 0004AE10 call 0x003E89F0
        W8(0x902F58u, uint8_t(0x0u));  // 0004AE15 mov byte ptr [0x00902F58], 0x00
    }
    c.eax = R32(0x902F60u);  // 0004AE1C mov eax, [0x00902F60]
    c.esi = 0x80u;  // 0004AE21 mov esi, 0x80
    if (c.eax != c.esi) {  // 0004AE28 jz 0x0004AE3C
        c.edx = c.esi;  // 0004AE2A mov edx, esi
        c.ecx = 0x40340u;  // 0004AE2C mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x0004AE36);  // 0004AE31 call 0x003E89F0
        W32(0x902F60u, c.esi);  // 0004AE36 mov [0x00902F60], esi
    }
    c.esi = c.esp + 0x60u;  // 0004AE3C lea esi, [esp+0x60]
loc_0004AE40:
    Push(c, 0x1B920u);  // 0004AE40 push 0x1B920
    Push(c, 0x4u);  // 0004AE45 push 0x04
    Push(c, 0x10u);  // 0004AE47 push 0x10
    Push(c, c.esi);  // 0004AE49 push esi
    CallAt(c, 0x00011240, 0x0004AE4F);  // 0004AE4A call 0x00011240
    c.esi = c.esi + 0x40u;  // 0004AE4F add esi, 0x40
    c.edi = c.edi - 1u;  // 0004AE52 dec edi
    if (c.edi != 0) goto loc_0004AE40;  // 0004AE53 jnz 0x0004AE40
    c.edx = R32(c.ebx + 0xCu);  // 0004AE55 mov edx, [ebx+0x0C]
    Push(c, c.edx);  // 0004AE58 push edx
    CallAt(c, 0x0006FE00, 0x0004AE5E);  // 0004AE59 call 0x0006FE00
    c.edx = R32(c.ebx + 0xCu);  // 0004AE5E mov edx, [ebx+0x0C]
    c.eax = c.esp + 0xA4u;  // 0004AE61 lea eax, [esp+0xA4]
    Push(c, c.eax);  // 0004AE68 push eax
    c.ecx = c.esp + 0x68u;  // 0004AE69 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0004AE6D push ecx
    Push(c, c.edx);  // 0004AE6E push edx
    CallAt(c, 0x00070200, 0x0004AE74);  // 0004AE6F call 0x00070200
    c.esi = R32(c.ebx + 0xCu);  // 0004AE74 mov esi, [ebx+0x0C]
    c.eax = R32(c.ebx + 0x14u);  // 0004AE77 mov eax, [ebx+0x14]
    c.esi = c.esi + 0x40u;  // 0004AE7A add esi, 0x40
    c.ecx = 0x10u;  // 0004AE7D mov ecx, 0x10
    c.edi = c.esp + 0x30u;  // 0004AE82 lea edi, [esp+0x30]
    x86_rep_movs(c, kernel::g_base, 4);  // 0004AE86 rep movsd
    LoadSS(c, 0, R32(c.eax + 0x24u));  // 0004AE88 movss xmm0, dword ptr [eax+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x901E90u);  // 0004AE8D mulss xmm0, [0x00901E90]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDACu);  // 0004AE95 mulss xmm0, [0x0083EDAC]
    c.esp = c.esp + 0x10u;  // 0004AE9D add esp, 0x10
    Push(c, 0x34u);  // 0004AEA0 push 0x34
    c.edx = c.esp + 0x24u;  // 0004AEA2 lea edx, [esp+0x24]
    c.ecx = 0x6u;  // 0004AEA6 mov ecx, 0x06
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 0004AEAB movss [esp+0xE4], xmm0
    CallAt(c, 0x003E7490, 0x0004AEB9);  // 0004AEB4 call 0x003E7490
    c.ecx = R32(c.ebx + 0x14u);  // 0004AEB9 mov ecx, [ebx+0x14]
    c.edx = R32(c.ecx + 0x1Cu);  // 0004AEBC mov edx, [ecx+0x1C]
    c.esi = 0x3u;  // 0004AEBF mov esi, 0x03
    Push(c, c.esi);  // 0004AEC4 push esi
    Push(c, 0x2u);  // 0004AEC5 push 0x02
    Push(c, c.edx);  // 0004AEC7 push edx
    Push(c, 0x0u);  // 0004AEC8 push 0x00
    CallAt(c, 0x0006A760, 0x0004AECF);  // 0004AECA call 0x0006A760
    c.eax = R32(0x3F8320u);  // 0004AECF mov eax, [0x003F8320]
    c.edi = 0x1u;  // 0004AED4 mov edi, 0x01
    c.eax = c.eax | c.edi;  // 0004AED9 or eax, edi
    Push(c, 0x902024u);  // 0004AEDB push 0x902024
    W32(0x3F5C68u, c.esi);  // 0004AEE0 mov [0x003F5C68], esi
    W32(0x3F8320u, c.eax);  // 0004AEE6 mov [0x003F8320], eax
    W32(0x3F5C6Cu, c.esi);  // 0004AEEB mov [0x003F5C6C], esi
    CallAt(c, 0x000760C0, 0x0004AEF6);  // 0004AEF1 call 0x000760C0
    c.esp = c.esp + 0x14u;  // 0004AEF6 add esp, 0x14
    CallAt(c, 0x00045620, 0x0004AEFE);  // 0004AEF9 call 0x00045620
    if (c.eax == c.edi) {  // 0004AF00 jnz 0x0004AF09
        Push(c, 0x90202Cu);  // 0004AF02 push 0x90202C
        goto loc_0004AF0E;  // 0004AF07 jmp 0x0004AF0E
    }
    Push(c, 0x902030u);  // 0004AF09 push 0x902030
loc_0004AF0E:
    CallAt(c, 0x000760A0, 0x0004AF13);  // 0004AF0E call 0x000760A0
    c.eax = R32(0x90259Cu);  // 0004AF13 mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x394u);  // 0004AF18 mov ecx, [eax+0x394]
    c.edx = R32(c.eax + 0x390u);  // 0004AF1E mov edx, [eax+0x390]
    c.esp = c.esp + 0x4u;  // 0004AF24 add esp, 0x04
    Push(c, c.ecx);  // 0004AF27 push ecx
    c.ecx = R32(c.eax + 0x38Cu);  // 0004AF28 mov ecx, [eax+0x38C]
    Push(c, c.edx);  // 0004AF2E push edx
    c.edx = R32(c.eax + 0x388u);  // 0004AF2F mov edx, [eax+0x388]
    c.eax = R32(c.ebx + 0xCu);  // 0004AF35 mov eax, [ebx+0x0C]
    Push(c, c.ecx);  // 0004AF38 push ecx
    Push(c, c.edx);  // 0004AF39 push edx
    Push(c, c.eax);  // 0004AF3A push eax
    Push(c, 0xFFFFFFB6u);  // 0004AF3B push 0xFFFFFFB6
    CallAt(c, 0x000776F0, 0x0004AF42);  // 0004AF3D call 0x000776F0
    c.ecx = R32(0x90259Cu);  // 0004AF42 mov ecx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 0004AF48 movss xmm0, dword ptr [0x0083EB8C]
    { uint32_t ea = (uint32_t)(c.ecx + 0x3A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0004AF50 movaps xmm1, [ecx+0x3A0]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0004AF57 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0004AF5B mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0004AF5E movaps [esp+0x28], xmm1
    x87_push(c, double(F(c.esp + 0x34u)));  // 0004AF63 fld [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0004AF67 add esp, 0x18
    CallAt(c, 0x001F0BF4, 0x0004AF6F);  // 0004AF6A call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 0004AF6F fld [esp+0x10]
    c.esi = c.eax;  // 0004AF73 mov esi, eax
    c.esi = c.esi << 8u;  // 0004AF75 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004AF7D);  // 0004AF78 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 0004AF7D fld [esp+0x14]
    c.esi = c.esi | c.eax;  // 0004AF81 or esi, eax
    c.esi = c.esi << 8u;  // 0004AF83 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004AF8B);  // 0004AF86 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 0004AF8B fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 0004AF8F or esi, eax
    c.esi = c.esi << 8u;  // 0004AF91 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004AF99);  // 0004AF94 call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 0004AF99 or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 0004AFA1 jz 0x0004AFAF
        Push(c, c.esi);  // 0004AFA3 push esi
        CallAt(c, 0x003E8090, 0x0004AFA9);  // 0004AFA4 call 0x003E8090
        W32(0x902F94u, c.esi);  // 0004AFA9 mov [0x00902F94], esi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 0004AFB6 jz 0x0004AFCF
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 0004AFB8 or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, c.edi);  // 0004AFC2 mov [0x003F8498], edi
        W8(0x902F93u, uint8_t(0x1u));  // 0004AFC8 mov byte ptr [0x00902F93], 0x01
    }
    c.edx = R32(c.ebx + 0x10u);  // 0004AFCF mov edx, [ebx+0x10]
    Push(c, c.edx);  // 0004AFD2 push edx
    CallAt(c, 0x00078890, 0x0004AFD8);  // 0004AFD3 call 0x00078890
    c.esp = c.esp + 0x4u;  // 0004AFD8 add esp, 0x04
    c.edi = Pop(c);  // 0004AFDB pop edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 0004AFDC or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 0004AFDF pop esi
    W32(0x902FF0u, 0x9u);  // 0004AFE0 mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 0004AFEA mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 0004AFEF mov [0x00902FF8], eax
    c.ebx = Pop(c);  // 0004AFF4 pop ebx
    c.esp = c.ebp;  // 0004AFF5 mov esp, ebp
    c.ebp = Pop(c);  // 0004AFF7 pop ebp
    return Ret(c);  // 0004AFF8 ret
}


// helpers the drafts below use (in the file's anonymous namespace)
// st(i) of the x87 stack
inline double& ST_a1_r15(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// cdDecal_Draw (0004B560): (ecx mesh section) the decal shader's draw: render states, textures and vertex shader constants set for its pass and the mesh section drawn
void cdDecal_Draw(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0004B560 push ebp
    c.ebp = c.esp;  // 0004B561 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0004B563 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 0004B566 sub esp, 0x54
    Push(c, c.ebx);  // 0004B569 push ebx
    c.ebx = c.ecx;  // 0004B56A mov ebx, ecx
    c.eax = R32(c.ebx + 0x14u);  // 0004B56C mov eax, [ebx+0x14]
    Push(c, c.esi);  // 0004B56F push esi
    c.ecx = 0u;  // 0004B570 xor ecx, ecx
    Push(c, c.edi);  // 0004B572 push edi
    c.edi = R32(c.eax + 0x24u);  // 0004B573 mov edi, [eax+0x24]
    c.eax = R32(0x902FACu);  // 0004B576 mov eax, [0x00902FAC]
    SetLow8(c.ecx, (c.edi == 0x2u) ? 1u : 0u);  // 0004B57E setz cl
    c.ecx = c.ecx - 1u;  // 0004B581 dec ecx
    c.ecx = c.ecx & 0x900u;  // 0004B582 and ecx, 0x900
    c.esi = c.ecx;  // 0004B588 mov esi, ecx
    if (c.eax != c.esi) {  // 0004B58C jz 0x0004B59A
        Push(c, c.esi);  // 0004B58E push esi
        CallAt(c, 0x003E80F0, 0x0004B594);  // 0004B58F call 0x003E80F0
        W32(0x902FACu, c.esi);  // 0004B594 mov [0x00902FAC], esi
    }
    if (uint32_t(R8(0x902F58u)) != 0x1u) {  // 0004B5A1 jz 0x0004B5B9
        c.edx = 0x1u;  // 0004B5A3 mov edx, 0x01
        c.ecx = 0x40300u;  // 0004B5A8 mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x0004B5B2);  // 0004B5AD call 0x003E89F0
        W8(0x902F58u, uint8_t(0x1u));  // 0004B5B2 mov byte ptr [0x00902F58], 0x01
    }
    c.eax = R32(0x902F5Cu);  // 0004B5B9 mov eax, [0x00902F5C]
    c.esi = 0x204u;  // 0004B5BE mov esi, 0x204
    if (c.eax != c.esi) {  // 0004B5C5 jz 0x0004B5D9
        c.edx = c.esi;  // 0004B5C7 mov edx, esi
        c.ecx = 0x4033Cu;  // 0004B5C9 mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x0004B5D3);  // 0004B5CE call 0x003E89F0
        W32(0x902F5Cu, c.esi);  // 0004B5D3 mov [0x00902F5C], esi
    }
    c.eax = R32(0x902F60u);  // 0004B5D9 mov eax, [0x00902F60]
    if (c.eax != 0) {  // 0004B5E0 jz 0x0004B5F8
        c.edx = 0u;  // 0004B5E2 xor edx, edx
        c.ecx = 0x40340u;  // 0004B5E4 mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x0004B5EE);  // 0004B5E9 call 0x003E89F0
        W32(0x902F60u, 0x0u);  // 0004B5EE mov dword ptr [0x00902F60], 0x00
    }
    if (uint32_t(R8(0x902F64u)) != 0x1u) {  // 0004B5FF jz 0x0004B617
        c.edx = 0x1u;  // 0004B601 mov edx, 0x01
        c.ecx = 0x40304u;  // 0004B606 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x0004B610);  // 0004B60B call 0x003E89F0
        W8(0x902F64u, uint8_t(0x1u));  // 0004B610 mov byte ptr [0x00902F64], 0x01
    }
    c.eax = R32(0x902F78u);  // 0004B617 mov eax, [0x00902F78]
    c.esi = 0x8006u;  // 0004B61C mov esi, 0x8006
    if (c.eax != c.esi) {  // 0004B623 jz 0x0004B637
        c.edx = c.esi;  // 0004B625 mov edx, esi
        c.ecx = 0x40350u;  // 0004B627 mov ecx, 0x40350
        CallAt(c, 0x003E89F0, 0x0004B631);  // 0004B62C call 0x003E89F0
        W32(0x902F78u, c.esi);  // 0004B631 mov [0x00902F78], esi
    }
    c.eax = R32(0x902F68u);  // 0004B637 mov eax, [0x00902F68]
    c.esi = 0x302u;  // 0004B63C mov esi, 0x302
    if (c.eax != c.esi) {  // 0004B643 jz 0x0004B657
        c.edx = c.esi;  // 0004B645 mov edx, esi
        c.ecx = 0x40344u;  // 0004B647 mov ecx, 0x40344
        CallAt(c, 0x003E89F0, 0x0004B651);  // 0004B64C call 0x003E89F0
        W32(0x902F68u, c.esi);  // 0004B651 mov [0x00902F68], esi
    }
    c.eax = R32(0x902F6Cu);  // 0004B657 mov eax, [0x00902F6C]
    c.esi = 0x303u;  // 0004B65C mov esi, 0x303
    if (c.eax != c.esi) {  // 0004B663 jz 0x0004B677
        c.edx = c.esi;  // 0004B665 mov edx, esi
        c.ecx = 0x40348u;  // 0004B667 mov ecx, 0x40348
        CallAt(c, 0x003E89F0, 0x0004B671);  // 0004B66C call 0x003E89F0
        W32(0x902F6Cu, c.esi);  // 0004B671 mov [0x00902F6C], esi
    }
    Push(c, 0xAu);  // 0004B677 push 0x0A
    c.ecx = 0x902F08u;  // 0004B679 mov ecx, 0x902F08
    CallAt(c, 0x00047590, 0x0004B683);  // 0004B67E call 0x00047590
    c.eax = c.eax | 0xFFFFFFFFu;  // 0004B683 or eax, 0xFFFFFFFF
    c.ecx = c.ebx;  // 0004B686 mov ecx, ebx
    W32(0x902FF0u, 0x9u);  // 0004B688 mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 0004B692 mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 0004B697 mov [0x00902FF8], eax
    CallAt(c, 0x00046DF0, 0x0004B6A1);  // 0004B69C call 0x00046DF0
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST_a1_r15(c, 0); }  // 0004B6A1 fst [esp+0x0C]
    x87_push(c, double(F(0x83EC9Cu)));  // 0004B6A5 fld [0x0083EC9C]
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0004B6AB movss xmm0, dword ptr [0x0083EC9C]
    da = ST_a1_r15(c, 0); db = ST_a1_r15(c, 1); x87_pop(c);  // 0004B6B3 fcomip st0, st1
    { ST_a1_r15(c, 0) = ST_a1_r15(c, 0); x87_pop(c); }  // 0004B6B5 fstp st0
    if (!(da > db)) {  // 0004B6B7 jnbe 0x0004B6BF
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 0004B6B9 movss xmm0, dword ptr [esp+0x0C]
    }
    c.esi = R32(c.ebx + 0xCu);  // 0004B6BF mov esi, [ebx+0x0C]
    c.eax = R32(c.ebx + 0x14u);  // 0004B6C2 mov eax, [ebx+0x14]
    c.esi = c.esi + 0x40u;  // 0004B6C5 add esi, 0x40
    c.ecx = 0x10u;  // 0004B6C8 mov ecx, 0x10
    c.edi = c.esp + 0x20u;  // 0004B6CD lea edi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 0004B6D1 rep movsd
    LoadSS(c, 1, R32(c.eax + 0x20u));  // 0004B6D3 movss xmm1, dword ptr [eax+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 0004B6D8 divss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0004B6DC movss xmm0, dword ptr [esp+0x4C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83F010u);  // 0004B6E2 mulss xmm1, [0x0083F010]
    Push(c, 0x3u);  // 0004B6EA push 0x03
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0004B6EC subss xmm0, xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0004B6F0 movss [esp+0x50], xmm0
    c.edx = R32(c.eax + 0x1Cu);  // 0004B6F6 mov edx, [eax+0x1C]
    Push(c, 0x2u);  // 0004B6F9 push 0x02
    Push(c, c.edx);  // 0004B6FB push edx
    Push(c, 0x0u);  // 0004B6FC push 0x00
    CallAt(c, 0x0006A760, 0x0004B703);  // 0004B6FE call 0x0006A760
    c.eax = R32(0x3F8320u);  // 0004B703 mov eax, [0x003F8320]
    c.edi = 0x1u;  // 0004B708 mov edi, 0x01
    c.eax = c.eax | c.edi;  // 0004B70D or eax, edi
    Push(c, 0x902040u);  // 0004B70F push 0x902040
    W32(0x3F5C68u, c.edi);  // 0004B714 mov [0x003F5C68], edi
    W32(0x3F8320u, c.eax);  // 0004B71A mov [0x003F8320], eax
    W32(0x3F5C6Cu, c.edi);  // 0004B71F mov [0x003F5C6C], edi
    CallAt(c, 0x000760C0, 0x0004B72A);  // 0004B725 call 0x000760C0
    c.esp = c.esp + 0x14u;  // 0004B72A add esp, 0x14
    CallAt(c, 0x00045620, 0x0004B732);  // 0004B72D call 0x00045620
    if (c.eax == c.edi) {  // 0004B734 jnz 0x0004B73D
        Push(c, 0x902038u);  // 0004B736 push 0x902038
        goto loc_0004B742;  // 0004B73B jmp 0x0004B742
    }
    Push(c, 0x90203Cu);  // 0004B73D push 0x90203C
loc_0004B742:
    CallAt(c, 0x000760A0, 0x0004B747);  // 0004B742 call 0x000760A0
    c.esp = c.esp + 0x4u;  // 0004B747 add esp, 0x04
    Push(c, 0x10u);  // 0004B74A push 0x10
    c.edx = c.esp + 0x24u;  // 0004B74C lea edx, [esp+0x24]
    c.ecx = 0x6u;  // 0004B750 mov ecx, 0x06
    CallAt(c, 0x003E7490, 0x0004B75A);  // 0004B755 call 0x003E7490
    c.eax = R32(0x90259Cu);  // 0004B75A mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x394u);  // 0004B75F mov ecx, [eax+0x394]
    c.edx = R32(c.eax + 0x390u);  // 0004B765 mov edx, [eax+0x390]
    Push(c, c.ecx);  // 0004B76B push ecx
    c.ecx = R32(c.eax + 0x38Cu);  // 0004B76C mov ecx, [eax+0x38C]
    Push(c, c.edx);  // 0004B772 push edx
    c.edx = R32(c.eax + 0x388u);  // 0004B773 mov edx, [eax+0x388]
    c.eax = R32(c.ebx + 0xCu);  // 0004B779 mov eax, [ebx+0x0C]
    Push(c, c.ecx);  // 0004B77C push ecx
    Push(c, c.edx);  // 0004B77D push edx
    Push(c, c.eax);  // 0004B77E push eax
    Push(c, 0xFFFFFFB2u);  // 0004B77F push 0xFFFFFFB2
    CallAt(c, 0x000776F0, 0x0004B786);  // 0004B781 call 0x000776F0
    c.ecx = R32(0x90259Cu);  // 0004B786 mov ecx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 0004B78C movss xmm0, dword ptr [0x0083EB8C]
    { uint32_t ea = (uint32_t)(c.ecx + 0x3A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0004B794 movaps xmm1, [ecx+0x3A0]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0004B79B shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0004B79F mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0004B7A2 movaps [esp+0x28], xmm1
    x87_push(c, double(F(c.esp + 0x34u)));  // 0004B7A7 fld [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0004B7AB add esp, 0x18
    CallAt(c, 0x001F0BF4, 0x0004B7B3);  // 0004B7AE call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 0004B7B3 fld [esp+0x10]
    c.esi = c.eax;  // 0004B7B7 mov esi, eax
    c.esi = c.esi << 8u;  // 0004B7B9 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004B7C1);  // 0004B7BC call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 0004B7C1 fld [esp+0x14]
    c.esi = c.esi | c.eax;  // 0004B7C5 or esi, eax
    c.esi = c.esi << 8u;  // 0004B7C7 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004B7CF);  // 0004B7CA call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 0004B7CF fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 0004B7D3 or esi, eax
    c.esi = c.esi << 8u;  // 0004B7D5 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004B7DD);  // 0004B7D8 call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 0004B7DD or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 0004B7E5 jz 0x0004B7F3
        Push(c, c.esi);  // 0004B7E7 push esi
        CallAt(c, 0x003E8090, 0x0004B7ED);  // 0004B7E8 call 0x003E8090
        W32(0x902F94u, c.esi);  // 0004B7ED mov [0x00902F94], esi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 0004B7FA jz 0x0004B813
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 0004B7FC or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, c.edi);  // 0004B806 mov [0x003F8498], edi
        W8(0x902F93u, uint8_t(0x1u));  // 0004B80C mov byte ptr [0x00902F93], 0x01
    }
    c.edx = R32(c.ebx + 0x10u);  // 0004B813 mov edx, [ebx+0x10]
    Push(c, c.edx);  // 0004B816 push edx
    CallAt(c, 0x00078890, 0x0004B81C);  // 0004B817 call 0x00078890
    c.esp = c.esp + 0x4u;  // 0004B81C add esp, 0x04
    Push(c, 0x0u);  // 0004B81F push 0x00
    c.ecx = 0x902F08u;  // 0004B821 mov ecx, 0x902F08
    CallAt(c, 0x00047590, 0x0004B82B);  // 0004B826 call 0x00047590
    c.edi = Pop(c);  // 0004B82B pop edi
    c.esi = Pop(c);  // 0004B82C pop esi
    c.ebx = Pop(c);  // 0004B82D pop ebx
    c.esp = c.ebp;  // 0004B82E mov esp, ebp
    c.ebp = Pop(c);  // 0004B830 pop ebp
    return Ret(c);  // 0004B831 ret
}

// cdChar_Draw (0004BD00): (ecx mesh section) the character shader's draw: render states, textures and vertex shader constants set for its pass and the mesh section drawn
void cdChar_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0004BD00 push ebp
    c.ebp = c.esp;  // 0004BD01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0004BD03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xD4u;  // 0004BD06 sub esp, 0xD4
    c.eax = R32(0x902FACu);  // 0004BD0C mov eax, [0x00902FAC]
    ua = c.eax;
    Push(c, c.ebx);  // 0004BD13 push ebx
    Push(c, c.esi);  // 0004BD14 push esi
    Push(c, c.edi);  // 0004BD15 push edi
    c.ebx = c.ecx;  // 0004BD16 mov ebx, ecx
    if (ua != 0) {  // 0004BD18 jz 0x0004BD2B
        Push(c, 0x0u);  // 0004BD1A push 0x00
        CallAt(c, 0x003E80F0, 0x0004BD21);  // 0004BD1C call 0x003E80F0
        W32(0x902FACu, 0x0u);  // 0004BD21 mov dword ptr [0x00902FAC], 0x00
    }
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 0004BD2B mov al, byte ptr [0x00902F64]
    if ((c.eax & 0xFF) != 0) {  // 0004BD32 jz 0x0004BD47
        c.edx = 0u;  // 0004BD34 xor edx, edx
        c.ecx = 0x40304u;  // 0004BD36 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x0004BD40);  // 0004BD3B call 0x003E89F0
        W8(0x902F64u, uint8_t(0x0u));  // 0004BD40 mov byte ptr [0x00902F64], 0x00
    }
    ua = uint32_t(R8(0x902F58u)); ub = 0x1u;
    c.edi = 0x1u;  // 0004BD4E mov edi, 0x01
    if (ua != ub) {  // 0004BD53 jz 0x0004BD68
        c.edx = c.edi;  // 0004BD55 mov edx, edi
        c.ecx = 0x40300u;  // 0004BD57 mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x0004BD61);  // 0004BD5C call 0x003E89F0
        W8(0x902F58u, uint8_t(0x1u));  // 0004BD61 mov byte ptr [0x00902F58], 0x01
    }
    c.eax = R32(0x902F5Cu);  // 0004BD68 mov eax, [0x00902F5C]
    c.esi = 0x204u;  // 0004BD6D mov esi, 0x204
    if (c.eax != c.esi) {  // 0004BD74 jz 0x0004BD88
        c.edx = c.esi;  // 0004BD76 mov edx, esi
        c.ecx = 0x4033Cu;  // 0004BD78 mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x0004BD82);  // 0004BD7D call 0x003E89F0
        W32(0x902F5Cu, c.esi);  // 0004BD82 mov [0x00902F5C], esi
    }
    c.eax = R32(0x902F60u);  // 0004BD88 mov eax, [0x00902F60]
    c.esi = 0x80u;  // 0004BD8D mov esi, 0x80
    if (c.eax != c.esi) {  // 0004BD94 jz 0x0004BDA8
        c.edx = c.esi;  // 0004BD96 mov edx, esi
        c.ecx = 0x40340u;  // 0004BD98 mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x0004BDA2);  // 0004BD9D call 0x003E89F0
        W32(0x902F60u, c.esi);  // 0004BDA2 mov [0x00902F60], esi
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0004BDA8 or eax, 0xFFFFFFFF
    W32(0x902FF0u, 0x9u);  // 0004BDAB mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 0004BDB5 mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 0004BDBA mov [0x00902FF8], eax
    c.eax = R32(c.ebx + 0xCu);  // 0004BDBF mov eax, [ebx+0x0C]
    Push(c, c.eax);  // 0004BDC2 push eax
    CallAt(c, 0x0006FE00, 0x0004BDC8);  // 0004BDC3 call 0x0006FE00
    c.esp = c.esp + 0x4u;  // 0004BDC8 add esp, 0x04
    c.ecx = c.ebx;  // 0004BDCB mov ecx, ebx
    CallAt(c, 0x000476B0, 0x0004BDD2);  // 0004BDCD call 0x000476B0
    c.ecx = R32(c.ebx + 0x14u);  // 0004BDD2 mov ecx, [ebx+0x14]
    c.edx = R32(c.ecx + 0x1Cu);  // 0004BDD5 mov edx, [ecx+0x1C]
    Push(c, 0x3u);  // 0004BDD8 push 0x03
    Push(c, 0x2u);  // 0004BDDA push 0x02
    Push(c, c.edx);  // 0004BDDC push edx
    Push(c, 0x0u);  // 0004BDDD push 0x00
    CallAt(c, 0x0006A760, 0x0004BDE4);  // 0004BDDF call 0x0006A760
    c.edx = R32(0x3F8320u);  // 0004BDE4 mov edx, [0x003F8320]
    c.edx = c.edx | c.edi;  // 0004BDEA or edx, edi
    Push(c, 0x902054u);  // 0004BDEC push 0x902054
    W32(0x3F5C68u, c.edi);  // 0004BDF1 mov [0x003F5C68], edi
    W32(0x3F8320u, c.edx);  // 0004BDF7 mov [0x003F8320], edx
    W32(0x3F5C6Cu, c.edi);  // 0004BDFD mov [0x003F5C6C], edi
    CallAt(c, 0x000760C0, 0x0004BE08);  // 0004BE03 call 0x000760C0
    c.esp = c.esp + 0x14u;  // 0004BE08 add esp, 0x14
    c.esi = c.esp + 0x60u;  // 0004BE0B lea esi, [esp+0x60]
    c.edi = 0x2u;  // 0004BE0F mov edi, 0x02
loc_0004BE14:
    Push(c, 0x1B920u);  // 0004BE14 push 0x1B920
    Push(c, 0x4u);  // 0004BE19 push 0x04
    Push(c, 0x10u);  // 0004BE1B push 0x10
    Push(c, c.esi);  // 0004BE1D push esi
    CallAt(c, 0x00011240, 0x0004BE23);  // 0004BE1E call 0x00011240
    c.esi = c.esi + 0x40u;  // 0004BE23 add esi, 0x40
    c.edi = c.edi - 1u;  // 0004BE26 dec edi
    if (c.edi != 0) goto loc_0004BE14;  // 0004BE27 jnz 0x0004BE14
    c.eax = R32(c.ebx + 0xCu);  // 0004BE29 mov eax, [ebx+0x0C]
    c.esi = c.eax + 0x40u;  // 0004BE2C lea esi, [eax+0x40]
    c.ecx = 0x10u;  // 0004BE2F mov ecx, 0x10
    c.edi = c.esp + 0x20u;  // 0004BE34 lea edi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 0004BE38 rep movsd
    c.ecx = c.esp + 0xA0u;  // 0004BE3A lea ecx, [esp+0xA0]
    Push(c, c.ecx);  // 0004BE41 push ecx
    c.edx = c.esp + 0x64u;  // 0004BE42 lea edx, [esp+0x64]
    Push(c, c.edx);  // 0004BE46 push edx
    Push(c, c.eax);  // 0004BE47 push eax
    CallAt(c, 0x00070200, 0x0004BE4D);  // 0004BE48 call 0x00070200
    c.esp = c.esp + 0xCu;  // 0004BE4D add esp, 0x0C
    CallAt(c, 0x00045620, 0x0004BE55);  // 0004BE50 call 0x00045620
    if (c.eax == 0x1u) {  // 0004BE58 jnz 0x0004BE61
        Push(c, 0x902050u);  // 0004BE5A push 0x902050
        goto loc_0004BE66;  // 0004BE5F jmp 0x0004BE66
    }
    Push(c, 0x90204Cu);  // 0004BE61 push 0x90204C
loc_0004BE66:
    CallAt(c, 0x000760A0, 0x0004BE6B);  // 0004BE66 call 0x000760A0
    c.esp = c.esp + 0x4u;  // 0004BE6B add esp, 0x04
    Push(c, 0x30u);  // 0004BE6E push 0x30
    c.edx = c.esp + 0x24u;  // 0004BE70 lea edx, [esp+0x24]
    c.ecx = 0x6u;  // 0004BE74 mov ecx, 0x06
    CallAt(c, 0x003E7490, 0x0004BE7E);  // 0004BE79 call 0x003E7490
    c.eax = R32(c.ebx + 0x10u);  // 0004BE7E mov eax, [ebx+0x10]
    c.ecx = R32(c.ebx + 0xCu);  // 0004BE81 mov ecx, [ebx+0x0C]
    Push(c, c.eax);  // 0004BE84 push eax
    Push(c, c.ecx);  // 0004BE85 push ecx
    Push(c, 0xFFFFFFB4u);  // 0004BE86 push 0xFFFFFFB4
    CallAt(c, 0x00076620, 0x0004BE8D);  // 0004BE88 call 0x00076620
    c.eax = R32(0x90259Cu);  // 0004BE8D mov eax, [0x0090259C]
    c.edx = R32(c.eax + 0x394u);  // 0004BE92 mov edx, [eax+0x394]
    c.ecx = R32(c.eax + 0x390u);  // 0004BE98 mov ecx, [eax+0x390]
    Push(c, c.edx);  // 0004BE9E push edx
    c.edx = R32(c.eax + 0x38Cu);  // 0004BE9F mov edx, [eax+0x38C]
    c.eax = R32(c.eax + 0x388u);  // 0004BEA5 mov eax, [eax+0x388]
    Push(c, c.ecx);  // 0004BEAB push ecx
    c.ecx = R32(c.ebx + 0xCu);  // 0004BEAC mov ecx, [ebx+0x0C]
    Push(c, c.edx);  // 0004BEAF push edx
    Push(c, c.eax);  // 0004BEB0 push eax
    Push(c, c.ecx);  // 0004BEB1 push ecx
    Push(c, 0xFFFFFFB2u);  // 0004BEB2 push 0xFFFFFFB2
    CallAt(c, 0x000776F0, 0x0004BEB9);  // 0004BEB4 call 0x000776F0
    c.edx = R32(0x90259Cu);  // 0004BEB9 mov edx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 0004BEBF movss xmm0, dword ptr [0x0083EB8C]
    { uint32_t ea = (uint32_t)(c.edx + 0x3A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0004BEC7 movaps xmm1, [edx+0x3A0]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0004BECE shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0004BED2 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0004BED5 movaps [esp+0x34], xmm1
    x87_push(c, double(F(c.esp + 0x40u)));  // 0004BEDA fld [esp+0x40]
    c.esp = c.esp + 0x24u;  // 0004BEDE add esp, 0x24
    CallAt(c, 0x001F0BF4, 0x0004BEE6);  // 0004BEE1 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 0004BEE6 fld [esp+0x10]
    c.esi = c.eax;  // 0004BEEA mov esi, eax
    c.esi = c.esi << 8u;  // 0004BEEC shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004BEF4);  // 0004BEEF call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 0004BEF4 fld [esp+0x14]
    c.esi = c.esi | c.eax;  // 0004BEF8 or esi, eax
    c.esi = c.esi << 8u;  // 0004BEFA shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004BF02);  // 0004BEFD call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 0004BF02 fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 0004BF06 or esi, eax
    c.esi = c.esi << 8u;  // 0004BF08 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004BF10);  // 0004BF0B call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 0004BF10 or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 0004BF18 jz 0x0004BF26
        Push(c, c.esi);  // 0004BF1A push esi
        CallAt(c, 0x003E8090, 0x0004BF20);  // 0004BF1B call 0x003E8090
        W32(0x902F94u, c.esi);  // 0004BF20 mov [0x00902F94], esi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 0004BF2D jz 0x0004BF4A
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 0004BF2F or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, 0x1u);  // 0004BF39 mov dword ptr [0x003F8498], 0x01
        W8(0x902F93u, uint8_t(0x1u));  // 0004BF43 mov byte ptr [0x00902F93], 0x01
    }
    c.eax = R32(c.ebx + 0x10u);  // 0004BF4A mov eax, [ebx+0x10]
    Push(c, c.eax);  // 0004BF4D push eax
    CallAt(c, 0x00078890, 0x0004BF53);  // 0004BF4E call 0x00078890
    c.esp = c.esp + 0x4u;  // 0004BF53 add esp, 0x04
    c.edi = Pop(c);  // 0004BF56 pop edi
    c.esi = Pop(c);  // 0004BF57 pop esi
    c.ebx = Pop(c);  // 0004BF58 pop ebx
    c.esp = c.ebp;  // 0004BF59 mov esp, ebp
    c.ebp = Pop(c);  // 0004BF5B pop ebp
    return Ret(c);  // 0004BF5C ret
}

// cdPrelit_Draw (0004C450): (ecx mesh section) the prelit shader's draw: render states, textures and vertex shader constants set for its pass and the mesh section drawn
void cdPrelit_Draw(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0004C450 push ebp
    c.ebp = c.esp;  // 0004C451 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0004C453 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 0004C456 sub esp, 0x18
    SetLow8(c.eax, uint32_t(R8(0x902F58u)));  // 0004C459 mov al, byte ptr [0x00902F58]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 0004C460 push esi
    Push(c, c.edi);  // 0004C461 push edi
    c.edi = c.ecx;  // 0004C462 mov edi, ecx
    if (ua != 0) {  // 0004C464 jz 0x0004C479
        c.edx = 0u;  // 0004C466 xor edx, edx
        c.ecx = 0x40300u;  // 0004C468 mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x0004C472);  // 0004C46D call 0x003E89F0
        W8(0x902F58u, uint8_t(0x0u));  // 0004C472 mov byte ptr [0x00902F58], 0x00
    }
    c.eax = R32(0x902F60u);  // 0004C479 mov eax, [0x00902F60]
    c.esi = 0u;  // 0004C47E xor esi, esi
    if (c.eax != c.esi) {  // 0004C482 jz 0x0004C496
        c.edx = 0u;  // 0004C484 xor edx, edx
        c.ecx = 0x40340u;  // 0004C486 mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x0004C490);  // 0004C48B call 0x003E89F0
        W32(0x902F60u, c.esi);  // 0004C490 mov [0x00902F60], esi
    }
    if (R32(0x902F5Cu) != 0x206u) {  // 0004C4A0 jz 0x0004C4BB
        c.edx = 0x206u;  // 0004C4A2 mov edx, 0x206
        c.ecx = 0x4033Cu;  // 0004C4A7 mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x0004C4B1);  // 0004C4AC call 0x003E89F0
        W32(0x902F5Cu, 0x206u);  // 0004C4B1 mov dword ptr [0x00902F5C], 0x206
    }
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 0004C4BB mov al, byte ptr [0x00902F64]
    if ((c.eax & 0xFF) != 0) {  // 0004C4C2 jz 0x0004C4D7
        c.edx = 0u;  // 0004C4C4 xor edx, edx
        c.ecx = 0x40304u;  // 0004C4C6 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x0004C4D0);  // 0004C4CB call 0x003E89F0
        W8(0x902F64u, uint8_t(0x0u));  // 0004C4D0 mov byte ptr [0x00902F64], 0x00
    }
    if (R32(0x902FACu) != c.esi) {  // 0004C4DD jz 0x0004C4EB
        Push(c, c.esi);  // 0004C4DF push esi
        CallAt(c, 0x003E80F0, 0x0004C4E5);  // 0004C4E0 call 0x003E80F0
        W32(0x902FACu, c.esi);  // 0004C4E5 mov [0x00902FAC], esi
    }
    c.eax = R32(c.edi + 0x14u);  // 0004C4EB mov eax, [edi+0x14]
    c.ecx = R32(c.eax + 0x1Cu);  // 0004C4EE mov ecx, [eax+0x1C]
    Push(c, 0x3u);  // 0004C4F1 push 0x03
    Push(c, 0x2u);  // 0004C4F3 push 0x02
    Push(c, c.ecx);  // 0004C4F5 push ecx
    Push(c, c.esi);  // 0004C4F6 push esi
    CallAt(c, 0x0006A760, 0x0004C4FC);  // 0004C4F7 call 0x0006A760
    c.edx = R32(0x3F8320u);  // 0004C4FC mov edx, [0x003F8320]
    c.esi = 0x1u;  // 0004C502 mov esi, 0x01
    c.edx = c.edx | c.esi;  // 0004C507 or edx, esi
    W32(0x3F5C68u, c.esi);  // 0004C509 mov [0x003F5C68], esi
    W32(0x3F8320u, c.edx);  // 0004C50F mov [0x003F8320], edx
    W32(0x3F5C6Cu, c.esi);  // 0004C515 mov [0x003F5C6C], esi
    c.edx = R32(c.edi + 0x14u);  // 0004C51B mov edx, [edi+0x14]
    c.eax = R32(c.edx + 0x24u);  // 0004C51E mov eax, [edx+0x24]
    c.esp = c.esp + 0x10u;  // 0004C521 add esp, 0x10
    if (c.eax != 0) {  // 0004C526 jz 0x0004C557
        Push(c, 0x3u);  // 0004C528 push 0x03
        Push(c, 0x2u);  // 0004C52A push 0x02
        Push(c, c.eax);  // 0004C52C push eax
        Push(c, c.esi);  // 0004C52D push esi
        CallAt(c, 0x0006A760, 0x0004C533);  // 0004C52E call 0x0006A760
        c.eax = R32(0x3F8320u);  // 0004C533 mov eax, [0x003F8320]
        c.esp = c.esp + 0x10u;  // 0004C538 add esp, 0x10
        c.eax = c.eax | 0x2u;  // 0004C53B or eax, 0x02
        W32(0x3F5CE8u, 0x3u);  // 0004C53E mov dword ptr [0x003F5CE8], 0x03
        W32(0x3F8320u, c.eax);  // 0004C548 mov [0x003F8320], eax
        W32(0x3F5CECu, 0x3u);  // 0004C54D mov dword ptr [0x003F5CEC], 0x03
    }
    Push(c, 0x902064u);  // 0004C557 push 0x902064
    CallAt(c, 0x000760C0, 0x0004C561);  // 0004C55C call 0x000760C0
    c.esp = c.esp + 0x4u;  // 0004C561 add esp, 0x04
    CallAt(c, 0x00045620, 0x0004C569);  // 0004C564 call 0x00045620
    if (c.eax == c.esi) {  // 0004C56B jnz 0x0004C574
        Push(c, 0x902070u);  // 0004C56D push 0x902070
        goto loc_0004C579;  // 0004C572 jmp 0x0004C579
    }
    Push(c, 0x902060u);  // 0004C574 push 0x902060
loc_0004C579:
    CallAt(c, 0x000760A0, 0x0004C57E);  // 0004C579 call 0x000760A0
    c.edx = R32(c.edi + 0xCu);  // 0004C57E mov edx, [edi+0x0C]
    c.esp = c.esp + 0x4u;  // 0004C581 add esp, 0x04
    c.edx = c.edx + 0x40u;  // 0004C584 add edx, 0x40
    Push(c, 0x10u);  // 0004C587 push 0x10
    c.ecx = 0x6u;  // 0004C589 mov ecx, 0x06
    CallAt(c, 0x003E7490, 0x0004C593);  // 0004C58E call 0x003E7490
    c.eax = R32(0x90259Cu);  // 0004C593 mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x394u);  // 0004C598 mov ecx, [eax+0x394]
    c.edx = R32(c.eax + 0x390u);  // 0004C59E mov edx, [eax+0x390]
    Push(c, c.ecx);  // 0004C5A4 push ecx
    c.ecx = R32(c.eax + 0x38Cu);  // 0004C5A5 mov ecx, [eax+0x38C]
    Push(c, c.edx);  // 0004C5AB push edx
    c.edx = R32(c.eax + 0x388u);  // 0004C5AC mov edx, [eax+0x388]
    c.eax = R32(c.edi + 0xCu);  // 0004C5B2 mov eax, [edi+0x0C]
    Push(c, c.ecx);  // 0004C5B5 push ecx
    Push(c, c.edx);  // 0004C5B6 push edx
    Push(c, c.eax);  // 0004C5B7 push eax
    Push(c, 0xFFFFFFAAu);  // 0004C5B8 push 0xFFFFFFAA
    CallAt(c, 0x000776F0, 0x0004C5BF);  // 0004C5BA call 0x000776F0
    c.ecx = R32(0x90259Cu);  // 0004C5BF mov ecx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 0004C5C5 movss xmm0, dword ptr [0x0083EB8C]
    { uint32_t ea = (uint32_t)(c.ecx + 0x3A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0004C5CD movaps xmm1, [ecx+0x3A0]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0004C5D4 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0004C5D8 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0004C5DB movaps [esp+0x28], xmm1
    x87_push(c, double(F(c.esp + 0x34u)));  // 0004C5E0 fld [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0004C5E4 add esp, 0x18
    CallAt(c, 0x001F0BF4, 0x0004C5EC);  // 0004C5E7 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 0004C5EC fld [esp+0x10]
    c.esi = c.eax;  // 0004C5F0 mov esi, eax
    c.esi = c.esi << 8u;  // 0004C5F2 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004C5FA);  // 0004C5F5 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 0004C5FA fld [esp+0x14]
    c.esi = c.esi | c.eax;  // 0004C5FE or esi, eax
    c.esi = c.esi << 8u;  // 0004C600 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004C608);  // 0004C603 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 0004C608 fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 0004C60C or esi, eax
    c.esi = c.esi << 8u;  // 0004C60E shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004C616);  // 0004C611 call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 0004C616 or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 0004C61E jz 0x0004C62C
        Push(c, c.esi);  // 0004C620 push esi
        CallAt(c, 0x003E8090, 0x0004C626);  // 0004C621 call 0x003E8090
        W32(0x902F94u, c.esi);  // 0004C626 mov [0x00902F94], esi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F93u)));  // 0004C62C mov al, byte ptr [0x00902F93]
    if ((c.eax & 0xFF) != 0) {  // 0004C633 jz 0x0004C650
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 0004C635 or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, 0x0u);  // 0004C63F mov dword ptr [0x003F8498], 0x00
        W8(0x902F93u, uint8_t(0x0u));  // 0004C649 mov byte ptr [0x00902F93], 0x00
    }
    c.edx = R32(c.edi + 0x10u);  // 0004C650 mov edx, [edi+0x10]
    Push(c, c.edx);  // 0004C653 push edx
    CallAt(c, 0x00078890, 0x0004C659);  // 0004C654 call 0x00078890
    c.esp = c.esp + 0x4u;  // 0004C659 add esp, 0x04
    c.eax = c.eax | 0xFFFFFFFFu;  // 0004C65C or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 0004C65F pop edi
    W32(0x902FF0u, 0x9u);  // 0004C660 mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 0004C66A mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 0004C66F mov [0x00902FF8], eax
    c.esi = Pop(c);  // 0004C674 pop esi
    c.esp = c.ebp;  // 0004C675 mov esp, ebp
    c.ebp = Pop(c);  // 0004C677 pop ebp
    return Ret(c);  // 0004C678 ret
}

// cdAirplaneMetal_Draw (0004CBF0): (ecx mesh section) the airplane metal shader's draw: render states, textures and vertex shader constants set for its pass and the mesh section drawn
void cdAirplaneMetal_Draw(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0004CBF0 push ebp
    c.ebp = c.esp;  // 0004CBF1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0004CBF3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x134u;  // 0004CBF6 sub esp, 0x134
    SetLow8(c.eax, uint32_t(R8(0x902F58u)));  // 0004CBFC mov al, byte ptr [0x00902F58]
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 0004CC03 push ebx
    Push(c, c.esi);  // 0004CC04 push esi
    Push(c, c.edi);  // 0004CC05 push edi
    c.ebx = c.ecx;  // 0004CC06 mov ebx, ecx
    if (ua != 0) {  // 0004CC08 jz 0x0004CC1D
        c.edx = 0u;  // 0004CC0A xor edx, edx
        c.ecx = 0x40300u;  // 0004CC0C mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x0004CC16);  // 0004CC11 call 0x003E89F0
        W8(0x902F58u, uint8_t(0x0u));  // 0004CC16 mov byte ptr [0x00902F58], 0x00
    }
    c.eax = R32(0x902F60u);  // 0004CC1D mov eax, [0x00902F60]
    c.edi = 0u;  // 0004CC22 xor edi, edi
    if (c.eax != c.edi) {  // 0004CC26 jz 0x0004CC3A
        c.edx = 0u;  // 0004CC28 xor edx, edx
        c.ecx = 0x40340u;  // 0004CC2A mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x0004CC34);  // 0004CC2F call 0x003E89F0
        W32(0x902F60u, c.edi);  // 0004CC34 mov [0x00902F60], edi
    }
    c.eax = R32(0x902F5Cu);  // 0004CC3A mov eax, [0x00902F5C]
    c.esi = 0x206u;  // 0004CC3F mov esi, 0x206
    if (c.eax != c.esi) {  // 0004CC46 jz 0x0004CC5A
        c.edx = c.esi;  // 0004CC48 mov edx, esi
        c.ecx = 0x4033Cu;  // 0004CC4A mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x0004CC54);  // 0004CC4F call 0x003E89F0
        W32(0x902F5Cu, c.esi);  // 0004CC54 mov [0x00902F5C], esi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 0004CC5A mov al, byte ptr [0x00902F64]
    if ((c.eax & 0xFF) != 0) {  // 0004CC61 jz 0x0004CC76
        c.edx = 0u;  // 0004CC63 xor edx, edx
        c.ecx = 0x40304u;  // 0004CC65 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x0004CC6F);  // 0004CC6A call 0x003E89F0
        W8(0x902F64u, uint8_t(0x0u));  // 0004CC6F mov byte ptr [0x00902F64], 0x00
    }
    if (R32(0x902FACu) != c.edi) {  // 0004CC7C jz 0x0004CC8A
        Push(c, c.edi);  // 0004CC7E push edi
        CallAt(c, 0x003E80F0, 0x0004CC84);  // 0004CC7F call 0x003E80F0
        W32(0x902FACu, c.edi);  // 0004CC84 mov [0x00902FAC], edi
    }
    c.eax = R32(c.ebx + 0x14u);  // 0004CC8A mov eax, [ebx+0x14]
    c.ecx = R32(c.eax + 0x1Cu);  // 0004CC8D mov ecx, [eax+0x1C]
    Push(c, 0x3u);  // 0004CC90 push 0x03
    Push(c, 0x2u);  // 0004CC92 push 0x02
    Push(c, c.ecx);  // 0004CC94 push ecx
    Push(c, c.edi);  // 0004CC95 push edi
    CallAt(c, 0x0006A760, 0x0004CC9B);  // 0004CC96 call 0x0006A760
    c.eax = R32(0x3F8320u);  // 0004CC9B mov eax, [0x003F8320]
    c.esi = 0x1u;  // 0004CCA0 mov esi, 0x01
    c.eax = c.eax | c.esi;  // 0004CCA5 or eax, esi
    W32(0x3F5C68u, c.esi);  // 0004CCA7 mov [0x003F5C68], esi
    W32(0x3F8320u, c.eax);  // 0004CCAD mov [0x003F8320], eax
    W32(0x3F5C6Cu, c.esi);  // 0004CCB2 mov [0x003F5C6C], esi
    c.edx = R32(c.ebx + 0x14u);  // 0004CCB8 mov edx, [ebx+0x14]
    c.eax = R32(c.edx + 0x24u);  // 0004CCBB mov eax, [edx+0x24]
    Push(c, 0x3u);  // 0004CCBE push 0x03
    Push(c, 0x2u);  // 0004CCC0 push 0x02
    Push(c, c.eax);  // 0004CCC2 push eax
    Push(c, c.esi);  // 0004CCC3 push esi
    CallAt(c, 0x0006A760, 0x0004CCC9);  // 0004CCC4 call 0x0006A760
    c.edx = R32(0x3F8320u);  // 0004CCC9 mov edx, [0x003F8320]
    c.edx = c.edx | 0x2u;  // 0004CCCF or edx, 0x02
    Push(c, 0x902080u);  // 0004CCD2 push 0x902080
    W32(0x3F5CE8u, c.esi);  // 0004CCD7 mov [0x003F5CE8], esi
    W32(0x3F8320u, c.edx);  // 0004CCDD mov [0x003F8320], edx
    W32(0x3F5CECu, c.esi);  // 0004CCE3 mov [0x003F5CEC], esi
    CallAt(c, 0x000760C0, 0x0004CCEE);  // 0004CCE9 call 0x000760C0
    Push(c, 0x902078u);  // 0004CCEE push 0x902078
    CallAt(c, 0x000760A0, 0x0004CCF8);  // 0004CCF3 call 0x000760A0
    c.ecx = R32(c.ebx + 0xCu);  // 0004CCF8 mov ecx, [ebx+0x0C]
    Push(c, c.ecx);  // 0004CCFB push ecx
    CallAt(c, 0x0006FE00, 0x0004CD01);  // 0004CCFC call 0x0006FE00
    c.edx = R32(c.ebx + 0xCu);  // 0004CD01 mov edx, [ebx+0x0C]
    Push(c, c.edx);  // 0004CD04 push edx
    Push(c, 0xFFFFFFADu);  // 0004CD05 push 0xFFFFFFAD
    CallAt(c, 0x000765C0, 0x0004CD0C);  // 0004CD07 call 0x000765C0
    c.eax = R32(c.ebx + 0xCu);  // 0004CD0C mov eax, [ebx+0x0C]
    c.eax = c.eax + 0x30u;  // 0004CD0F add eax, 0x30
    Push(c, c.eax);  // 0004CD12 push eax
    c.ecx = c.esp + 0x118u;  // 0004CD13 lea ecx, [esp+0x118]
    Push(c, c.ecx);  // 0004CD1A push ecx
    CallAt(c, 0x00070160, 0x0004CD20);  // 0004CD1B call 0x00070160
    W32(c.esp + 0x98u, c.eax);  // 0004CD20 mov [esp+0x98], eax
    c.eax = R32(c.ebx + 0xCu);  // 0004CD27 mov eax, [ebx+0x0C]
    c.esi = c.eax + 0x40u;  // 0004CD2A lea esi, [eax+0x40]
    c.esp = c.esp + 0x3Cu;  // 0004CD2D add esp, 0x3C
    c.ecx = 0x10u;  // 0004CD30 mov ecx, 0x10
    c.edi = c.esp + 0x70u;  // 0004CD35 lea edi, [esp+0x70]
    c.edx = c.esp + 0x100u;  // 0004CD39 lea edx, [esp+0x100]
    x86_rep_movs(c, kernel::g_base, 4);  // 0004CD40 rep movsd
    Push(c, c.edx);  // 0004CD42 push edx
    c.ecx = c.eax;  // 0004CD43 mov ecx, eax
    CallAt(c, 0x00049750, 0x0004CD4A);  // 0004CD45 call 0x00049750
    c.ecx = c.eax;  // 0004CD4A mov ecx, eax
    c.edx = R32(c.ecx);  // 0004CD4C mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 0004CD4E mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 0004CD52 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0004CD55 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 0004CD59 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0004CD5C mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 0004CD5F mov [esp+0x38], edx
    c.edx = c.eax + 0x10u;  // 0004CD63 lea edx, [eax+0x10]
    W32(c.esp + 0x3Cu, c.ecx);  // 0004CD66 mov [esp+0x3C], ecx
    c.ecx = R32(c.edx);  // 0004CD6A mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 0004CD6C mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0004CD70 mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0004CD73 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0004CD77 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0004CD7A mov edx, [edx+0x0C]
    c.eax = c.eax + 0x20u;  // 0004CD7D add eax, 0x20
    W32(c.esp + 0x28u, c.ecx);  // 0004CD80 mov [esp+0x28], ecx
    c.ecx = R32(c.eax);  // 0004CD84 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 0004CD86 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x4u);  // 0004CD8A mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0004CD8D mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0004CD91 mov ecx, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 0004CD94 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0xCu);  // 0004CD98 mov edx, [eax+0x0C]
    c.eax = R32(c.esp + 0x5Cu);  // 0004CD9B mov eax, [esp+0x5C]
    W32(c.esp + 0x48u, c.ecx);  // 0004CD9F mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0004CDA3 mov [esp+0x4C], edx
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0004CDA7 movaps xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0004CDAA movaps xmm3, [esp+0x20]
    c.xmm[1] = c.xmm[0];  // 0004CDAF movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0004CDB2 shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 0004CDB6 movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0004CDB9 movaps xmm1, [esp+0x30]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0004CDBE mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0004CDC1 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0004CDC4 shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0004CDC8 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 0004CDCB movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0004CDCE shufps xmm2, xmm0, 0xAA
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0004CDD2 movaps xmm0, [esp+0x40]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0004CDD7 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0004CDDA addps xmm1, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0004CDDD addps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 0004CDE0 movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x7B58C0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0004CDE3 movaps xmm1, [0x007B58C0]
    c.xmm[2] = c.xmm[0];  // 0004CDEA movaps xmm2, xmm0
    c.ecx = c.esp + 0x100u;  // 0004CDED lea ecx, [esp+0x100]
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0004CDF4 shufps xmm2, xmm1, 0x0A
    Push(c, c.ecx);  // 0004CDF8 push ecx
    c.ecx = R32(c.ebx + 0xCu);  // 0004CDF9 mov ecx, [ebx+0x0C]
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 0004CDFC shufps xmm0, xmm2, 0x84
    { uint32_t ea = (uint32_t)(c.esp + 0xB4u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0004CE00 movaps [esp+0xB4], xmm0
    CallAt(c, 0x00049750, 0x0004CE0D);  // 0004CE08 call 0x00049750
    c.edx = c.eax;  // 0004CE0D mov edx, eax
    c.ecx = R32(c.edx);  // 0004CE0F mov ecx, [edx]
    W32(c.esp + 0x40u, c.ecx);  // 0004CE11 mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0004CE15 mov ecx, [edx+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 0004CE18 mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0004CE1C mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0004CE1F mov edx, [edx+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 0004CE22 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0004CE26 mov [esp+0x4C], edx
    c.ecx = c.eax + 0x10u;  // 0004CE2A lea ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 0004CE2D mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 0004CE2F mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 0004CE33 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0004CE36 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 0004CE3A mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0004CE3D mov ecx, [ecx+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0004CE40 movaps xmm2, [esp+0x40]
    W32(c.esp + 0x38u, c.edx);  // 0004CE45 mov [esp+0x38], edx
    c.edx = c.eax + 0x20u;  // 0004CE49 lea edx, [eax+0x20]
    W32(c.esp + 0x3Cu, c.ecx);  // 0004CE4C mov [esp+0x3C], ecx
    c.ecx = R32(c.edx);  // 0004CE50 mov ecx, [edx]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0004CE52 movaps xmm3, [esp+0x30]
    W32(c.esp + 0x10u, c.ecx);  // 0004CE57 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0004CE5B mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 0004CE5E mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0004CE62 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0004CE65 mov edx, [edx+0x0C]
    c.eax = c.eax + 0x30u;  // 0004CE68 add eax, 0x30
    W32(c.esp + 0x18u, c.ecx);  // 0004CE6B mov [esp+0x18], ecx
    c.ecx = R32(c.eax);  // 0004CE6F mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0004CE71 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 0004CE75 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 0004CE78 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0004CE7C mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 0004CE7F mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 0004CE83 mov edx, [eax+0x0C]
    c.eax = R32(0x90259Cu);  // 0004CE86 mov eax, [0x0090259C]
    { uint32_t ea = (uint32_t)(c.eax + 0x250u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0004CE8B movaps xmm0, [eax+0x250]
    c.xmm[1] = c.xmm[0];  // 0004CE92 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0004CE95 shufps xmm1, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0004CE99 mulps xmm2, xmm1
    W32(c.esp + 0x28u, c.ecx);  // 0004CE9C mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0004CEA0 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0004CEA4 movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0004CEA9 addps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0004CEAC movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0004CEAF shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0004CEB3 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 0004CEB6 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0004CEB9 shufps xmm2, xmm0, 0xAA
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0004CEBD movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0004CEC2 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0004CEC5 addps xmm1, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0004CEC8 addps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 0004CECB movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x7B58D0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0004CECE movaps xmm1, [0x007B58D0]
    c.eax = R32(c.ebx + 0x14u);  // 0004CED5 mov eax, [ebx+0x14]
    c.xmm[2] = c.xmm[0];  // 0004CED8 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0004CEDB shufps xmm2, xmm1, 0x0A
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 0004CEDF shufps xmm0, xmm2, 0x84
    LoadSS(c, 2, R32(0x901E90u));  // 0004CEE3 movss xmm2, dword ptr [0x00901E90]
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0004CEEB movaps [esp+0xC0], xmm0
    LoadSS(c, 0, R32(c.eax + 0x2Cu));  // 0004CEF3 movss xmm0, dword ptr [eax+0x2C]
    LoadSS(c, 1, R32(c.eax + 0x30u));  // 0004CEF8 movss xmm1, dword ptr [eax+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 0004CEFD mulss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0004CF01 mulss xmm1, xmm2
    LoadSS(c, 2, R32(0x83EB4Cu));  // 0004CF05 movss xmm2, dword ptr [0x0083EB4C]
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 0004CF0D movss [esp+0x1C], xmm2
    LoadSS(c, 2, R32(0x83F0E4u));  // 0004CF13 movss xmm2, dword ptr [0x0083F0E4]
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 0004CF1B cvttss2si ecx, xmm1
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0004CF1F movss [esp+0x18], xmm2
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 0004CF25 cvtsi2ss xmm2, ecx
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0004CF29 cvttss2si edx, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0004CF2D subss xmm1, xmm2
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0004CF31 movss [esp+0x14], xmm1
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 0004CF37 cvtsi2ss xmm1, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0004CF3B subss xmm0, xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0004CF3F movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0004CF45 movaps xmm0, [esp+0x10]
    Push(c, 0x1Cu);  // 0004CF4A push 0x1C
    c.edx = c.esp + 0x74u;  // 0004CF4C lea edx, [esp+0x74]
    c.ecx = 0x6u;  // 0004CF50 mov ecx, 0x06
    { uint32_t ea = (uint32_t)(c.esp + 0xD4u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0004CF55 movaps [esp+0xD4], xmm0
    CallAt(c, 0x003E7490, 0x0004CF62);  // 0004CF5D call 0x003E7490
    c.eax = R32(0x90259Cu);  // 0004CF62 mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x394u);  // 0004CF67 mov ecx, [eax+0x394]
    c.edx = R32(c.eax + 0x390u);  // 0004CF6D mov edx, [eax+0x390]
    Push(c, c.ecx);  // 0004CF73 push ecx
    c.ecx = R32(c.eax + 0x38Cu);  // 0004CF74 mov ecx, [eax+0x38C]
    Push(c, c.edx);  // 0004CF7A push edx
    c.edx = R32(c.eax + 0x388u);  // 0004CF7B mov edx, [eax+0x388]
    c.eax = R32(c.ebx + 0xCu);  // 0004CF81 mov eax, [ebx+0x0C]
    Push(c, c.ecx);  // 0004CF84 push ecx
    Push(c, c.edx);  // 0004CF85 push edx
    Push(c, c.eax);  // 0004CF86 push eax
    Push(c, 0xFFFFFFB5u);  // 0004CF87 push 0xFFFFFFB5
    CallAt(c, 0x000776F0, 0x0004CF8E);  // 0004CF89 call 0x000776F0
    c.ecx = R32(0x90259Cu);  // 0004CF8E mov ecx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 0004CF94 movss xmm0, dword ptr [0x0083EB8C]
    { uint32_t ea = (uint32_t)(c.ecx + 0x3A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0004CF9C movaps xmm1, [ecx+0x3A0]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0004CFA3 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0004CFA7 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0004CFAA movaps [esp+0x28], xmm1
    x87_push(c, double(F(c.esp + 0x34u)));  // 0004CFAF fld [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0004CFB3 add esp, 0x18
    CallAt(c, 0x001F0BF4, 0x0004CFBB);  // 0004CFB6 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 0004CFBB fld [esp+0x10]
    c.esi = c.eax;  // 0004CFBF mov esi, eax
    c.esi = c.esi << 8u;  // 0004CFC1 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004CFC9);  // 0004CFC4 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 0004CFC9 fld [esp+0x14]
    c.esi = c.esi | c.eax;  // 0004CFCD or esi, eax
    c.esi = c.esi << 8u;  // 0004CFCF shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004CFD7);  // 0004CFD2 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 0004CFD7 fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 0004CFDB or esi, eax
    c.esi = c.esi << 8u;  // 0004CFDD shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004CFE5);  // 0004CFE0 call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 0004CFE5 or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 0004CFED jz 0x0004CFFB
        Push(c, c.esi);  // 0004CFEF push esi
        CallAt(c, 0x003E8090, 0x0004CFF5);  // 0004CFF0 call 0x003E8090
        W32(0x902F94u, c.esi);  // 0004CFF5 mov [0x00902F94], esi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 0004D002 jz 0x0004D01F
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 0004D004 or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, 0x1u);  // 0004D00E mov dword ptr [0x003F8498], 0x01
        W8(0x902F93u, uint8_t(0x1u));  // 0004D018 mov byte ptr [0x00902F93], 0x01
    }
    c.edx = R32(c.ebx + 0x14u);  // 0004D01F mov edx, [ebx+0x14]
    LoadSS(c, 0, R32(c.edx + 0x28u));  // 0004D022 movss xmm0, dword ptr [edx+0x28]
    Push(c, 0x1u);  // 0004D027 push 0x01
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0004D029 movss [esp+0x20], xmm0
    c.xmm[0] = X86Xmm{};  // 0004D02F xorps xmm0, xmm0
    c.eax = c.esp + 0x64u;  // 0004D032 lea eax, [esp+0x64]
    Push(c, c.eax);  // 0004D036 push eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0004D037 movss [esp+0x20], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0004D03D movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0004D043 movss [esp+0x18], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0004D049 movaps xmm0, [esp+0x18]
    Push(c, 0x0u);  // 0004D04E push 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x6Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0004D050 movaps [esp+0x6C], xmm0
    CallAt(c, 0x003E7A50, 0x0004D05A);  // 0004D055 call 0x003E7A50
    c.ecx = R32(c.ebx + 0x10u);  // 0004D05A mov ecx, [ebx+0x10]
    Push(c, c.ecx);  // 0004D05D push ecx
    CallAt(c, 0x00078890, 0x0004D063);  // 0004D05E call 0x00078890
    c.esp = c.esp + 0x4u;  // 0004D063 add esp, 0x04
    c.edi = Pop(c);  // 0004D066 pop edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 0004D067 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 0004D06A pop esi
    W32(0x902FF0u, 0x9u);  // 0004D06B mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 0004D075 mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 0004D07A mov [0x00902FF8], eax
    c.ebx = Pop(c);  // 0004D07F pop ebx
    c.esp = c.ebp;  // 0004D080 mov esp, ebp
    c.ebp = Pop(c);  // 0004D082 pop ebp
    return Ret(c);  // 0004D083 ret
}

// cdSimpleUVAnim_Draw (0004D610): (ecx mesh section) the UV-animated simple shader's draw: render states, textures and vertex shader constants set for its pass and the mesh section drawn, with its UV scroll
void cdSimpleUVAnim_Draw(X86Context& c) {
    Push(c, c.ebp);  // 0004D610 push ebp
    c.ebp = c.esp;  // 0004D611 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0004D613 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xE4u;  // 0004D616 sub esp, 0xE4
    Push(c, c.ebx);  // 0004D61C push ebx
    c.ebx = c.ecx;  // 0004D61D mov ebx, ecx
    c.eax = R32(c.ebx + 0x14u);  // 0004D61F mov eax, [ebx+0x14]
    c.edx = R32(c.eax + 0x20u);  // 0004D622 mov edx, [eax+0x20]
    c.eax = R32(0x902FACu);  // 0004D625 mov eax, [0x00902FAC]
    Push(c, c.esi);  // 0004D62A push esi
    c.ecx = 0u;  // 0004D62B xor ecx, ecx
    Push(c, c.edi);  // 0004D62D push edi
    c.edi = 0x2u;  // 0004D62E mov edi, 0x02
    SetLow8(c.ecx, (c.edx == c.edi) ? 1u : 0u);  // 0004D635 setz cl
    c.ecx = c.ecx - 1u;  // 0004D638 dec ecx
    c.ecx = c.ecx & 0x900u;  // 0004D639 and ecx, 0x900
    c.esi = c.ecx;  // 0004D63F mov esi, ecx
    if (c.eax != c.esi) {  // 0004D643 jz 0x0004D651
        Push(c, c.esi);  // 0004D645 push esi
        CallAt(c, 0x003E80F0, 0x0004D64B);  // 0004D646 call 0x003E80F0
        W32(0x902FACu, c.esi);  // 0004D64B mov [0x00902FAC], esi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 0004D651 mov al, byte ptr [0x00902F64]
    if ((c.eax & 0xFF) != 0) {  // 0004D658 jz 0x0004D66D
        c.edx = 0u;  // 0004D65A xor edx, edx
        c.ecx = 0x40304u;  // 0004D65C mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x0004D666);  // 0004D661 call 0x003E89F0
        W8(0x902F64u, uint8_t(0x0u));  // 0004D666 mov byte ptr [0x00902F64], 0x00
    }
    if (uint32_t(R8(0x902F58u)) != 0x1u) {  // 0004D674 jz 0x0004D68C
        c.edx = 0x1u;  // 0004D676 mov edx, 0x01
        c.ecx = 0x40300u;  // 0004D67B mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x0004D685);  // 0004D680 call 0x003E89F0
        W8(0x902F58u, uint8_t(0x1u));  // 0004D685 mov byte ptr [0x00902F58], 0x01
    }
    c.eax = R32(0x902F5Cu);  // 0004D68C mov eax, [0x00902F5C]
    c.esi = 0x204u;  // 0004D691 mov esi, 0x204
    if (c.eax != c.esi) {  // 0004D698 jz 0x0004D6AC
        c.edx = c.esi;  // 0004D69A mov edx, esi
        c.ecx = 0x4033Cu;  // 0004D69C mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x0004D6A6);  // 0004D6A1 call 0x003E89F0
        W32(0x902F5Cu, c.esi);  // 0004D6A6 mov [0x00902F5C], esi
    }
    c.eax = R32(0x902F60u);  // 0004D6AC mov eax, [0x00902F60]
    c.esi = 0x80u;  // 0004D6B1 mov esi, 0x80
    if (c.eax != c.esi) {  // 0004D6B8 jz 0x0004D6CC
        c.edx = c.esi;  // 0004D6BA mov edx, esi
        c.ecx = 0x40340u;  // 0004D6BC mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x0004D6C6);  // 0004D6C1 call 0x003E89F0
        W32(0x902F60u, c.esi);  // 0004D6C6 mov [0x00902F60], esi
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0004D6CC or eax, 0xFFFFFFFF
    W32(0x902FF0u, 0x9u);  // 0004D6CF mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 0004D6D9 mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 0004D6DE mov [0x00902FF8], eax
    c.esi = c.esp + 0x60u;  // 0004D6E3 lea esi, [esp+0x60]
loc_0004D6E7:
    Push(c, 0x1B920u);  // 0004D6E7 push 0x1B920
    Push(c, 0x4u);  // 0004D6EC push 0x04
    Push(c, 0x10u);  // 0004D6EE push 0x10
    Push(c, c.esi);  // 0004D6F0 push esi
    CallAt(c, 0x00011240, 0x0004D6F6);  // 0004D6F1 call 0x00011240
    c.esi = c.esi + 0x40u;  // 0004D6F6 add esi, 0x40
    c.edi = c.edi - 1u;  // 0004D6F9 dec edi
    if (c.edi != 0) goto loc_0004D6E7;  // 0004D6FA jnz 0x0004D6E7
    c.edx = R32(c.ebx + 0xCu);  // 0004D6FC mov edx, [ebx+0x0C]
    Push(c, c.edx);  // 0004D6FF push edx
    CallAt(c, 0x0006FE00, 0x0004D705);  // 0004D700 call 0x0006FE00
    c.edx = R32(c.ebx + 0xCu);  // 0004D705 mov edx, [ebx+0x0C]
    c.eax = c.esp + 0xA4u;  // 0004D708 lea eax, [esp+0xA4]
    Push(c, c.eax);  // 0004D70F push eax
    c.ecx = c.esp + 0x68u;  // 0004D710 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0004D714 push ecx
    Push(c, c.edx);  // 0004D715 push edx
    CallAt(c, 0x00070200, 0x0004D71B);  // 0004D716 call 0x00070200
    c.esi = R32(c.ebx + 0xCu);  // 0004D71B mov esi, [ebx+0x0C]
    c.esp = c.esp + 0x10u;  // 0004D71E add esp, 0x10
    c.esi = c.esi + 0x40u;  // 0004D721 add esi, 0x40
    c.ecx = 0x10u;  // 0004D724 mov ecx, 0x10
    c.edi = c.esp + 0x20u;  // 0004D729 lea edi, [esp+0x20]
    c.eax = c.esp + 0xE0u;  // 0004D72D lea eax, [esp+0xE0]
    x86_rep_movs(c, kernel::g_base, 4);  // 0004D734 rep movsd
    Push(c, c.eax);  // 0004D736 push eax
    c.ecx = c.ebx;  // 0004D737 mov ecx, ebx
    CallAt(c, 0x0004D560, 0x0004D73E);  // 0004D739 call 0x0004D560
    Push(c, 0x34u);  // 0004D73E push 0x34
    c.edx = c.esp + 0x24u;  // 0004D740 lea edx, [esp+0x24]
    c.ecx = 0x6u;  // 0004D744 mov ecx, 0x06
    CallAt(c, 0x003E7490, 0x0004D74E);  // 0004D749 call 0x003E7490
    c.ecx = R32(c.ebx + 0x14u);  // 0004D74E mov ecx, [ebx+0x14]
    c.edx = R32(c.ecx + 0x1Cu);  // 0004D751 mov edx, [ecx+0x1C]
    Push(c, 0x3u);  // 0004D754 push 0x03
    Push(c, 0x2u);  // 0004D756 push 0x02
    Push(c, c.edx);  // 0004D758 push edx
    Push(c, 0x0u);  // 0004D759 push 0x00
    CallAt(c, 0x0006A760, 0x0004D760);  // 0004D75B call 0x0006A760
    c.eax = R32(0x3F8320u);  // 0004D760 mov eax, [0x003F8320]
    c.edi = 0x1u;  // 0004D765 mov edi, 0x01
    c.eax = c.eax | c.edi;  // 0004D76A or eax, edi
    Push(c, 0x902090u);  // 0004D76C push 0x902090
    W32(0x3F5C68u, c.edi);  // 0004D771 mov [0x003F5C68], edi
    W32(0x3F8320u, c.eax);  // 0004D777 mov [0x003F8320], eax
    W32(0x3F5C6Cu, c.edi);  // 0004D77C mov [0x003F5C6C], edi
    CallAt(c, 0x000760C0, 0x0004D787);  // 0004D782 call 0x000760C0
    c.esp = c.esp + 0x14u;  // 0004D787 add esp, 0x14
    CallAt(c, 0x00045620, 0x0004D78F);  // 0004D78A call 0x00045620
    if (c.eax == c.edi) {  // 0004D791 jnz 0x0004D79A
        Push(c, 0x902098u);  // 0004D793 push 0x902098
        goto loc_0004D79F;  // 0004D798 jmp 0x0004D79F
    }
    Push(c, 0x90208Cu);  // 0004D79A push 0x90208C
loc_0004D79F:
    CallAt(c, 0x000760A0, 0x0004D7A4);  // 0004D79F call 0x000760A0
    c.eax = R32(0x90259Cu);  // 0004D7A4 mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x394u);  // 0004D7A9 mov ecx, [eax+0x394]
    c.edx = R32(c.eax + 0x390u);  // 0004D7AF mov edx, [eax+0x390]
    c.esp = c.esp + 0x4u;  // 0004D7B5 add esp, 0x04
    Push(c, c.ecx);  // 0004D7B8 push ecx
    c.ecx = R32(c.eax + 0x38Cu);  // 0004D7B9 mov ecx, [eax+0x38C]
    Push(c, c.edx);  // 0004D7BF push edx
    c.edx = R32(c.eax + 0x388u);  // 0004D7C0 mov edx, [eax+0x388]
    c.eax = R32(c.ebx + 0xCu);  // 0004D7C6 mov eax, [ebx+0x0C]
    Push(c, c.ecx);  // 0004D7C9 push ecx
    Push(c, c.edx);  // 0004D7CA push edx
    Push(c, c.eax);  // 0004D7CB push eax
    Push(c, 0xFFFFFFB3u);  // 0004D7CC push 0xFFFFFFB3
    CallAt(c, 0x000776F0, 0x0004D7D3);  // 0004D7CE call 0x000776F0
    c.ecx = R32(0x90259Cu);  // 0004D7D3 mov ecx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 0004D7D9 movss xmm0, dword ptr [0x0083EB8C]
    { uint32_t ea = (uint32_t)(c.ecx + 0x3A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0004D7E1 movaps xmm1, [ecx+0x3A0]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0004D7E8 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0004D7EC mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0004D7EF movaps [esp+0x28], xmm1
    x87_push(c, double(F(c.esp + 0x34u)));  // 0004D7F4 fld [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0004D7F8 add esp, 0x18
    CallAt(c, 0x001F0BF4, 0x0004D800);  // 0004D7FB call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 0004D800 fld [esp+0x10]
    c.esi = c.eax;  // 0004D804 mov esi, eax
    c.esi = c.esi << 8u;  // 0004D806 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004D80E);  // 0004D809 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 0004D80E fld [esp+0x14]
    c.esi = c.esi | c.eax;  // 0004D812 or esi, eax
    c.esi = c.esi << 8u;  // 0004D814 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004D81C);  // 0004D817 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 0004D81C fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 0004D820 or esi, eax
    c.esi = c.esi << 8u;  // 0004D822 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004D82A);  // 0004D825 call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 0004D82A or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 0004D832 jz 0x0004D840
        Push(c, c.esi);  // 0004D834 push esi
        CallAt(c, 0x003E8090, 0x0004D83A);  // 0004D835 call 0x003E8090
        W32(0x902F94u, c.esi);  // 0004D83A mov [0x00902F94], esi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 0004D847 jz 0x0004D860
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 0004D849 or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, c.edi);  // 0004D853 mov [0x003F8498], edi
        W8(0x902F93u, uint8_t(0x1u));  // 0004D859 mov byte ptr [0x00902F93], 0x01
    }
    c.edx = R32(c.ebx + 0x10u);  // 0004D860 mov edx, [ebx+0x10]
    Push(c, c.edx);  // 0004D863 push edx
    CallAt(c, 0x00078890, 0x0004D869);  // 0004D864 call 0x00078890
    c.esp = c.esp + 0x4u;  // 0004D869 add esp, 0x04
    c.edi = Pop(c);  // 0004D86C pop edi
    c.esi = Pop(c);  // 0004D86D pop esi
    c.ebx = Pop(c);  // 0004D86E pop ebx
    c.esp = c.ebp;  // 0004D86F mov esp, ebp
    c.ebp = Pop(c);  // 0004D871 pop ebp
    return Ret(c);  // 0004D872 ret
}

// cdSimple_Draw (0004E450): (ecx mesh section) the simple shader's draw: render states, textures and vertex shader constants set for its pass and the mesh section drawn
void cdSimple_Draw(X86Context& c) {
    Push(c, c.ebp);  // 0004E450 push ebp
    c.ebp = c.esp;  // 0004E451 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0004E453 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xD4u;  // 0004E456 sub esp, 0xD4
    Push(c, c.ebx);  // 0004E45C push ebx
    c.ebx = c.ecx;  // 0004E45D mov ebx, ecx
    c.eax = R32(c.ebx + 0x14u);  // 0004E45F mov eax, [ebx+0x14]
    c.edx = R32(c.eax + 0x20u);  // 0004E462 mov edx, [eax+0x20]
    c.eax = R32(0x902FACu);  // 0004E465 mov eax, [0x00902FAC]
    Push(c, c.esi);  // 0004E46A push esi
    c.ecx = 0u;  // 0004E46B xor ecx, ecx
    Push(c, c.edi);  // 0004E46D push edi
    c.edi = 0x2u;  // 0004E46E mov edi, 0x02
    SetLow8(c.ecx, (c.edx == c.edi) ? 1u : 0u);  // 0004E475 setz cl
    c.ecx = c.ecx - 1u;  // 0004E478 dec ecx
    c.ecx = c.ecx & 0x900u;  // 0004E479 and ecx, 0x900
    c.esi = c.ecx;  // 0004E47F mov esi, ecx
    if (c.eax != c.esi) {  // 0004E483 jz 0x0004E491
        Push(c, c.esi);  // 0004E485 push esi
        CallAt(c, 0x003E80F0, 0x0004E48B);  // 0004E486 call 0x003E80F0
        W32(0x902FACu, c.esi);  // 0004E48B mov [0x00902FAC], esi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 0004E491 mov al, byte ptr [0x00902F64]
    if ((c.eax & 0xFF) != 0) {  // 0004E498 jz 0x0004E4AD
        c.edx = 0u;  // 0004E49A xor edx, edx
        c.ecx = 0x40304u;  // 0004E49C mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x0004E4A6);  // 0004E4A1 call 0x003E89F0
        W8(0x902F64u, uint8_t(0x0u));  // 0004E4A6 mov byte ptr [0x00902F64], 0x00
    }
    if (uint32_t(R8(0x902F58u)) != 0x1u) {  // 0004E4B4 jz 0x0004E4CC
        c.edx = 0x1u;  // 0004E4B6 mov edx, 0x01
        c.ecx = 0x40300u;  // 0004E4BB mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x0004E4C5);  // 0004E4C0 call 0x003E89F0
        W8(0x902F58u, uint8_t(0x1u));  // 0004E4C5 mov byte ptr [0x00902F58], 0x01
    }
    c.eax = R32(0x902F5Cu);  // 0004E4CC mov eax, [0x00902F5C]
    c.esi = 0x204u;  // 0004E4D1 mov esi, 0x204
    if (c.eax != c.esi) {  // 0004E4D8 jz 0x0004E4EC
        c.edx = c.esi;  // 0004E4DA mov edx, esi
        c.ecx = 0x4033Cu;  // 0004E4DC mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x0004E4E6);  // 0004E4E1 call 0x003E89F0
        W32(0x902F5Cu, c.esi);  // 0004E4E6 mov [0x00902F5C], esi
    }
    c.eax = R32(0x902F60u);  // 0004E4EC mov eax, [0x00902F60]
    c.esi = 0x80u;  // 0004E4F1 mov esi, 0x80
    if (c.eax != c.esi) {  // 0004E4F8 jz 0x0004E50C
        c.edx = c.esi;  // 0004E4FA mov edx, esi
        c.ecx = 0x40340u;  // 0004E4FC mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x0004E506);  // 0004E501 call 0x003E89F0
        W32(0x902F60u, c.esi);  // 0004E506 mov [0x00902F60], esi
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0004E50C or eax, 0xFFFFFFFF
    W32(0x902FF0u, 0x9u);  // 0004E50F mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 0004E519 mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 0004E51E mov [0x00902FF8], eax
    c.esi = c.esp + 0x60u;  // 0004E523 lea esi, [esp+0x60]
loc_0004E527:
    Push(c, 0x1B920u);  // 0004E527 push 0x1B920
    Push(c, 0x4u);  // 0004E52C push 0x04
    Push(c, 0x10u);  // 0004E52E push 0x10
    Push(c, c.esi);  // 0004E530 push esi
    CallAt(c, 0x00011240, 0x0004E536);  // 0004E531 call 0x00011240
    c.esi = c.esi + 0x40u;  // 0004E536 add esi, 0x40
    c.edi = c.edi - 1u;  // 0004E539 dec edi
    if (c.edi != 0) goto loc_0004E527;  // 0004E53A jnz 0x0004E527
    c.edx = R32(c.ebx + 0xCu);  // 0004E53C mov edx, [ebx+0x0C]
    Push(c, c.edx);  // 0004E53F push edx
    CallAt(c, 0x0006FE00, 0x0004E545);  // 0004E540 call 0x0006FE00
    c.edx = R32(c.ebx + 0xCu);  // 0004E545 mov edx, [ebx+0x0C]
    c.eax = c.esp + 0xA4u;  // 0004E548 lea eax, [esp+0xA4]
    Push(c, c.eax);  // 0004E54F push eax
    c.ecx = c.esp + 0x68u;  // 0004E550 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0004E554 push ecx
    Push(c, c.edx);  // 0004E555 push edx
    CallAt(c, 0x00070200, 0x0004E55B);  // 0004E556 call 0x00070200
    c.esi = R32(c.ebx + 0xCu);  // 0004E55B mov esi, [ebx+0x0C]
    c.esp = c.esp + 0x10u;  // 0004E55E add esp, 0x10
    c.esi = c.esi + 0x40u;  // 0004E561 add esi, 0x40
    c.ecx = 0x10u;  // 0004E564 mov ecx, 0x10
    c.edi = c.esp + 0x20u;  // 0004E569 lea edi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 0004E56D rep movsd
    Push(c, 0x30u);  // 0004E56F push 0x30
    c.edx = c.esp + 0x24u;  // 0004E571 lea edx, [esp+0x24]
    c.ecx = 0x6u;  // 0004E575 mov ecx, 0x06
    CallAt(c, 0x003E7490, 0x0004E57F);  // 0004E57A call 0x003E7490
    c.eax = R32(c.ebx + 0x14u);  // 0004E57F mov eax, [ebx+0x14]
    c.ecx = R32(c.eax + 0x1Cu);  // 0004E582 mov ecx, [eax+0x1C]
    Push(c, 0x3u);  // 0004E585 push 0x03
    Push(c, 0x2u);  // 0004E587 push 0x02
    Push(c, c.ecx);  // 0004E589 push ecx
    Push(c, 0x0u);  // 0004E58A push 0x00
    CallAt(c, 0x0006A760, 0x0004E591);  // 0004E58C call 0x0006A760
    c.eax = R32(0x3F8320u);  // 0004E591 mov eax, [0x003F8320]
    c.edi = 0x1u;  // 0004E596 mov edi, 0x01
    c.eax = c.eax | c.edi;  // 0004E59B or eax, edi
    Push(c, 0x9020B8u);  // 0004E59D push 0x9020B8
    W32(0x3F5C68u, c.edi);  // 0004E5A2 mov [0x003F5C68], edi
    W32(0x3F8320u, c.eax);  // 0004E5A8 mov [0x003F8320], eax
    W32(0x3F5C6Cu, c.edi);  // 0004E5AD mov [0x003F5C6C], edi
    CallAt(c, 0x000760C0, 0x0004E5B8);  // 0004E5B3 call 0x000760C0
    c.esp = c.esp + 0x14u;  // 0004E5B8 add esp, 0x14
    CallAt(c, 0x00045620, 0x0004E5C0);  // 0004E5BB call 0x00045620
    if (c.eax == c.edi) {  // 0004E5C2 jnz 0x0004E5CB
        Push(c, 0x9020B0u);  // 0004E5C4 push 0x9020B0
        goto loc_0004E5D0;  // 0004E5C9 jmp 0x0004E5D0
    }
    Push(c, 0x9020B4u);  // 0004E5CB push 0x9020B4
loc_0004E5D0:
    CallAt(c, 0x000760A0, 0x0004E5D5);  // 0004E5D0 call 0x000760A0
    c.eax = R32(0x90259Cu);  // 0004E5D5 mov eax, [0x0090259C]
    c.edx = R32(c.eax + 0x394u);  // 0004E5DA mov edx, [eax+0x394]
    c.ecx = R32(c.eax + 0x390u);  // 0004E5E0 mov ecx, [eax+0x390]
    c.esp = c.esp + 0x4u;  // 0004E5E6 add esp, 0x04
    Push(c, c.edx);  // 0004E5E9 push edx
    c.edx = R32(c.eax + 0x38Cu);  // 0004E5EA mov edx, [eax+0x38C]
    c.eax = R32(c.eax + 0x388u);  // 0004E5F0 mov eax, [eax+0x388]
    Push(c, c.ecx);  // 0004E5F6 push ecx
    c.ecx = R32(c.ebx + 0xCu);  // 0004E5F7 mov ecx, [ebx+0x0C]
    Push(c, c.edx);  // 0004E5FA push edx
    Push(c, c.eax);  // 0004E5FB push eax
    Push(c, c.ecx);  // 0004E5FC push ecx
    Push(c, 0xFFFFFFB2u);  // 0004E5FD push 0xFFFFFFB2
    CallAt(c, 0x000776F0, 0x0004E604);  // 0004E5FF call 0x000776F0
    c.edx = R32(0x90259Cu);  // 0004E604 mov edx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 0004E60A movss xmm0, dword ptr [0x0083EB8C]
    { uint32_t ea = (uint32_t)(c.edx + 0x3A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0004E612 movaps xmm1, [edx+0x3A0]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0004E619 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0004E61D mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0004E620 movaps [esp+0x28], xmm1
    x87_push(c, double(F(c.esp + 0x34u)));  // 0004E625 fld [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0004E629 add esp, 0x18
    CallAt(c, 0x001F0BF4, 0x0004E631);  // 0004E62C call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 0004E631 fld [esp+0x10]
    c.esi = c.eax;  // 0004E635 mov esi, eax
    c.esi = c.esi << 8u;  // 0004E637 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004E63F);  // 0004E63A call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 0004E63F fld [esp+0x14]
    c.esi = c.esi | c.eax;  // 0004E643 or esi, eax
    c.esi = c.esi << 8u;  // 0004E645 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004E64D);  // 0004E648 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 0004E64D fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 0004E651 or esi, eax
    c.esi = c.esi << 8u;  // 0004E653 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004E65B);  // 0004E656 call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 0004E65B or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 0004E663 jz 0x0004E671
        Push(c, c.esi);  // 0004E665 push esi
        CallAt(c, 0x003E8090, 0x0004E66B);  // 0004E666 call 0x003E8090
        W32(0x902F94u, c.esi);  // 0004E66B mov [0x00902F94], esi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 0004E678 jz 0x0004E691
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 0004E67A or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, c.edi);  // 0004E684 mov [0x003F8498], edi
        W8(0x902F93u, uint8_t(0x1u));  // 0004E68A mov byte ptr [0x00902F93], 0x01
    }
    c.eax = R32(c.ebx + 0x10u);  // 0004E691 mov eax, [ebx+0x10]
    Push(c, c.eax);  // 0004E694 push eax
    CallAt(c, 0x00078890, 0x0004E69A);  // 0004E695 call 0x00078890
    c.esp = c.esp + 0x4u;  // 0004E69A add esp, 0x04
    c.edi = Pop(c);  // 0004E69D pop edi
    c.esi = Pop(c);  // 0004E69E pop esi
    c.ebx = Pop(c);  // 0004E69F pop ebx
    c.esp = c.ebp;  // 0004E6A0 mov esp, ebp
    c.ebp = Pop(c);  // 0004E6A2 pop ebp
    return Ret(c);  // 0004E6A3 ret
}

// cdWater_Draw (000511C0): (ecx mesh section) the water shader's draw: render states, textures and vertex shader constants set for its pass and the mesh section drawn
void cdWater_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000511C0 push ebp
    c.ebp = c.esp;  // 000511C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000511C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x64u;  // 000511C6 sub esp, 0x64
    c.eax = R32(0x90259Cu);  // 000511C9 mov eax, [0x0090259C]
    Push(c, c.ebx);  // 000511CE push ebx
    Push(c, c.esi);  // 000511CF push esi
    c.ebx = c.ecx;  // 000511D0 mov ebx, ecx
    c.ecx = R32(c.eax + 0x3D4u);  // 000511D2 mov ecx, [eax+0x3D4]
    c.eax = R32(0x902FACu);  // 000511D8 mov eax, [0x00902FAC]
    c.esi = 0x900u;  // 000511DD mov esi, 0x900
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 000511E4 push edi
    W32(0x9026FCu, c.ecx);  // 000511E5 mov [0x009026FC], ecx
    if (ua != ub) {  // 000511EB jz 0x000511F9
        Push(c, c.esi);  // 000511ED push esi
        CallAt(c, 0x003E80F0, 0x000511F3);  // 000511EE call 0x003E80F0
        W32(0x902FACu, c.esi);  // 000511F3 mov [0x00902FAC], esi
    }
    if (uint32_t(R8(0x902F58u)) != 0x1u) {  // 00051200 jz 0x00051218
        c.edx = 0x1u;  // 00051202 mov edx, 0x01
        c.ecx = 0x40300u;  // 00051207 mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x00051211);  // 0005120C call 0x003E89F0
        W8(0x902F58u, uint8_t(0x1u));  // 00051211 mov byte ptr [0x00902F58], 0x01
    }
    c.eax = R32(0x902F5Cu);  // 00051218 mov eax, [0x00902F5C]
    c.esi = 0x204u;  // 0005121D mov esi, 0x204
    if (c.eax != c.esi) {  // 00051224 jz 0x00051238
        c.edx = c.esi;  // 00051226 mov edx, esi
        c.ecx = 0x4033Cu;  // 00051228 mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x00051232);  // 0005122D call 0x003E89F0
        W32(0x902F5Cu, c.esi);  // 00051232 mov [0x00902F5C], esi
    }
    c.eax = R32(0x902F60u);  // 00051238 mov eax, [0x00902F60]
    if (c.eax != 0) {  // 0005123F jz 0x00051257
        c.edx = 0u;  // 00051241 xor edx, edx
        c.ecx = 0x40340u;  // 00051243 mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x0005124D);  // 00051248 call 0x003E89F0
        W32(0x902F60u, 0x0u);  // 0005124D mov dword ptr [0x00902F60], 0x00
    }
    if (uint32_t(R8(0x902F64u)) != 0x1u) {  // 0005125E jz 0x00051276
        c.edx = 0x1u;  // 00051260 mov edx, 0x01
        c.ecx = 0x40304u;  // 00051265 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x0005126F);  // 0005126A call 0x003E89F0
        W8(0x902F64u, uint8_t(0x1u));  // 0005126F mov byte ptr [0x00902F64], 0x01
    }
    c.eax = R32(0x902F78u);  // 00051276 mov eax, [0x00902F78]
    c.esi = 0x8006u;  // 0005127B mov esi, 0x8006
    if (c.eax != c.esi) {  // 00051282 jz 0x00051296
        c.edx = c.esi;  // 00051284 mov edx, esi
        c.ecx = 0x40350u;  // 00051286 mov ecx, 0x40350
        CallAt(c, 0x003E89F0, 0x00051290);  // 0005128B call 0x003E89F0
        W32(0x902F78u, c.esi);  // 00051290 mov [0x00902F78], esi
    }
    c.eax = R32(0x902F68u);  // 00051296 mov eax, [0x00902F68]
    c.esi = 0x302u;  // 0005129B mov esi, 0x302
    if (c.eax != c.esi) {  // 000512A2 jz 0x000512B6
        c.edx = c.esi;  // 000512A4 mov edx, esi
        c.ecx = 0x40344u;  // 000512A6 mov ecx, 0x40344
        CallAt(c, 0x003E89F0, 0x000512B0);  // 000512AB call 0x003E89F0
        W32(0x902F68u, c.esi);  // 000512B0 mov [0x00902F68], esi
    }
    c.eax = R32(0x902F6Cu);  // 000512B6 mov eax, [0x00902F6C]
    c.esi = 0x303u;  // 000512BB mov esi, 0x303
    if (c.eax != c.esi) {  // 000512C2 jz 0x000512D6
        c.edx = c.esi;  // 000512C4 mov edx, esi
        c.ecx = 0x40348u;  // 000512C6 mov ecx, 0x40348
        CallAt(c, 0x003E89F0, 0x000512D0);  // 000512CB call 0x003E89F0
        W32(0x902F6Cu, c.esi);  // 000512D0 mov [0x00902F6C], esi
    }
    c.esi = R32(c.ebx + 0xCu);  // 000512D6 mov esi, [ebx+0x0C]
    c.eax = R32(c.ebx + 0x14u);  // 000512D9 mov eax, [ebx+0x14]
    LoadSS(c, 2, R32(0x901E90u));  // 000512DC movss xmm2, dword ptr [0x00901E90]
    c.esi = c.esi + 0x40u;  // 000512E4 add esi, 0x40
    c.ecx = 0x10u;  // 000512E7 mov ecx, 0x10
    c.edi = c.esp + 0x20u;  // 000512EC lea edi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 000512F0 rep movsd
    LoadSS(c, 0, R32(c.eax + 0x28u));  // 000512F2 movss xmm0, dword ptr [eax+0x28]
    LoadSS(c, 1, R32(c.eax + 0x2Cu));  // 000512F7 movss xmm1, dword ptr [eax+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 000512FC mulss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00051300 mulss xmm1, xmm2
    c.xmm[2] = X86Xmm{};  // 00051304 xorps xmm2, xmm2
    c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00051307 cvttss2si edx, xmm1
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 0005130B movss [esp+0x1C], xmm2
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00051311 movss [esp+0x18], xmm2
    c.xmm[2].f[0] = float(int32_t(c.edx));  // 00051317 cvtsi2ss xmm2, edx
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0005131B subss xmm1, xmm2
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0005131F cvttss2si eax, xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00051323 movss [esp+0x14], xmm1
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00051329 cvtsi2ss xmm1, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0005132D subss xmm0, xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00051331 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00051337 movaps xmm0, [esp+0x10]
    Push(c, 0x14u);  // 0005133C push 0x14
    c.edx = c.esp + 0x24u;  // 0005133E lea edx, [esp+0x24]
    c.ecx = 0x6u;  // 00051342 mov ecx, 0x06
    { uint32_t ea = (uint32_t)(c.esp + 0x64u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00051347 movaps [esp+0x64], xmm0
    CallAt(c, 0x003E7490, 0x00051351);  // 0005134C call 0x003E7490
    c.ecx = R32(c.ebx + 0x14u);  // 00051351 mov ecx, [ebx+0x14]
    c.edx = R32(c.ecx + 0x1Cu);  // 00051354 mov edx, [ecx+0x1C]
    c.esi = 0x3u;  // 00051357 mov esi, 0x03
    Push(c, c.esi);  // 0005135C push esi
    Push(c, 0x2u);  // 0005135D push 0x02
    Push(c, c.edx);  // 0005135F push edx
    Push(c, 0x0u);  // 00051360 push 0x00
    CallAt(c, 0x0006A760, 0x00051367);  // 00051362 call 0x0006A760
    c.eax = R32(0x3F8320u);  // 00051367 mov eax, [0x003F8320]
    c.edi = 0x1u;  // 0005136C mov edi, 0x01
    c.eax = c.eax | c.edi;  // 00051371 or eax, edi
    W32(0x3F5C68u, c.edi);  // 00051373 mov [0x003F5C68], edi
    W32(0x3F8320u, c.eax);  // 00051379 mov [0x003F8320], eax
    W32(0x3F5C6Cu, c.edi);  // 0005137E mov [0x003F5C6C], edi
    c.eax = R32(c.ebx + 0x14u);  // 00051384 mov eax, [ebx+0x14]
    c.ecx = R32(c.eax + 0x24u);  // 00051387 mov ecx, [eax+0x24]
    Push(c, c.esi);  // 0005138A push esi
    Push(c, 0x2u);  // 0005138B push 0x02
    Push(c, c.ecx);  // 0005138D push ecx
    Push(c, c.edi);  // 0005138E push edi
    CallAt(c, 0x0006A760, 0x00051394);  // 0005138F call 0x0006A760
    c.eax = R32(0x3F8320u);  // 00051394 mov eax, [0x003F8320]
    c.eax = c.eax | 0x2u;  // 00051399 or eax, 0x02
    Push(c, 0x9021A4u);  // 0005139C push 0x9021A4
    W32(0x3F5CE8u, c.esi);  // 000513A1 mov [0x003F5CE8], esi
    W32(0x3F8320u, c.eax);  // 000513A7 mov [0x003F8320], eax
    W32(0x3F5CECu, c.esi);  // 000513AC mov [0x003F5CEC], esi
    CallAt(c, 0x000760C0, 0x000513B7);  // 000513B2 call 0x000760C0
    c.edx = R32(c.ebx + 0x14u);  // 000513B7 mov edx, [ebx+0x14]
    c.eax = R32(c.edx + 0x24u);  // 000513BA mov eax, [edx+0x24]
    c.esp = c.esp + 0x24u;  // 000513BD add esp, 0x24
    if (c.eax == 0) goto loc_000513D4;  // 000513C2 jz 0x000513D4
    CallAt(c, 0x00045620, 0x000513C9);  // 000513C4 call 0x00045620
    if (c.eax == c.edi) goto loc_000513D4;  // 000513CB jz 0x000513D4
    Push(c, 0x9021A0u);  // 000513CD push 0x9021A0
    goto loc_000513D9;  // 000513D2 jmp 0x000513D9
loc_000513D4:
    Push(c, 0x9021ACu);  // 000513D4 push 0x9021AC
loc_000513D9:
    CallAt(c, 0x000760A0, 0x000513DE);  // 000513D9 call 0x000760A0
    c.eax = R32(0x90259Cu);  // 000513DE mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x394u);  // 000513E3 mov ecx, [eax+0x394]
    c.edx = R32(c.eax + 0x390u);  // 000513E9 mov edx, [eax+0x390]
    c.esp = c.esp + 0x4u;  // 000513EF add esp, 0x04
    Push(c, c.ecx);  // 000513F2 push ecx
    c.ecx = R32(c.eax + 0x38Cu);  // 000513F3 mov ecx, [eax+0x38C]
    Push(c, c.edx);  // 000513F9 push edx
    c.edx = R32(c.eax + 0x388u);  // 000513FA mov edx, [eax+0x388]
    c.eax = R32(c.ebx + 0xCu);  // 00051400 mov eax, [ebx+0x0C]
    Push(c, c.ecx);  // 00051403 push ecx
    Push(c, c.edx);  // 00051404 push edx
    Push(c, c.eax);  // 00051405 push eax
    Push(c, 0xFFFFFFAAu);  // 00051406 push 0xFFFFFFAA
    CallAt(c, 0x000776F0, 0x0005140D);  // 00051408 call 0x000776F0
    c.ecx = R32(0x90259Cu);  // 0005140D mov ecx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 00051413 movss xmm0, dword ptr [0x0083EB8C]
    { uint32_t ea = (uint32_t)(c.ecx + 0x3A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0005141B movaps xmm1, [ecx+0x3A0]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00051422 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00051426 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00051429 movaps [esp+0x28], xmm1
    x87_push(c, double(F(c.esp + 0x34u)));  // 0005142E fld [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00051432 add esp, 0x18
    CallAt(c, 0x001F0BF4, 0x0005143A);  // 00051435 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 0005143A fld [esp+0x10]
    c.esi = c.eax;  // 0005143E mov esi, eax
    c.esi = c.esi << 8u;  // 00051440 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00051448);  // 00051443 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 00051448 fld [esp+0x14]
    c.esi = c.esi | c.eax;  // 0005144C or esi, eax
    c.esi = c.esi << 8u;  // 0005144E shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00051456);  // 00051451 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 00051456 fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 0005145A or esi, eax
    c.esi = c.esi << 8u;  // 0005145C shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00051464);  // 0005145F call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 00051464 or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 0005146C jz 0x0005147A
        Push(c, c.esi);  // 0005146E push esi
        CallAt(c, 0x003E8090, 0x00051474);  // 0005146F call 0x003E8090
        W32(0x902F94u, c.esi);  // 00051474 mov [0x00902F94], esi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 00051481 jz 0x0005149A
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 00051483 or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, c.edi);  // 0005148D mov [0x003F8498], edi
        W8(0x902F93u, uint8_t(0x1u));  // 00051493 mov byte ptr [0x00902F93], 0x01
    }
    c.edx = R32(c.ebx + 0x10u);  // 0005149A mov edx, [ebx+0x10]
    Push(c, c.edx);  // 0005149D push edx
    CallAt(c, 0x00078890, 0x000514A3);  // 0005149E call 0x00078890
    c.esp = c.esp + 0x4u;  // 000514A3 add esp, 0x04
    c.edi = Pop(c);  // 000514A6 pop edi
    c.esi = Pop(c);  // 000514A7 pop esi
    c.ebx = Pop(c);  // 000514A8 pop ebx
    c.esp = c.ebp;  // 000514A9 mov esp, ebp
    c.ebp = Pop(c);  // 000514AB pop ebp
    return Ret(c);  // 000514AC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00046560) { decomp::cdSimpleInstance_AddListToScene(ctx); }
DECOMP_FUNC(000472E0) { decomp::ShaderPCUV_Draw(ctx); }
DECOMP_FUNC(00047B10) { decomp::cdGunSight_Draw(ctx); }
DECOMP_FUNC(00048320) { decomp::cdGun_Draw(ctx); }
DECOMP_FUNC(0004AD60) { decomp::cdPropeller_Draw(ctx); }
DECOMP_FUNC(0004B560) { decomp::cdDecal_Draw(ctx); }
DECOMP_FUNC(0004BD00) { decomp::cdChar_Draw(ctx); }
DECOMP_FUNC(0004C450) { decomp::cdPrelit_Draw(ctx); }
DECOMP_FUNC(0004CBF0) { decomp::cdAirplaneMetal_Draw(ctx); }
DECOMP_FUNC(0004D610) { decomp::cdSimpleUVAnim_Draw(ctx); }
DECOMP_FUNC(0004E450) { decomp::cdSimple_Draw(ctx); }
DECOMP_FUNC(000511C0) { decomp::cdWater_Draw(ctx); }
