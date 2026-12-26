// effects/fx_load: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// FxEffectStage_CollectFormat (000963C0)
// a stage's (ecx) vertex format (+0x18) collected: its actions' (list +0x14, 0x9c9b0), its renderer's (+0x10, its
// +4) and 0x600, each added through 0xa0860; eax what the last add leaves
void FxEffectStage_CollectFormat(X86Context& c) {
    Push(c, c.esi);  // 000963C0 push esi
    c.esi = c.ecx;  // 000963C1 mov esi, ecx
    c.ecx = R32(c.esi + 0x14u);  // 000963C3 mov ecx, [esi+0x14]
    if (c.ecx != 0) {  // 000963C8 jz 0x000963D3
        c.eax = c.esi + 0x18u;  // 000963CA lea eax, [esi+0x18]
        Push(c, c.eax);  // 000963CD push eax
        CallAt(c, 0x0009C9B0, 0x000963D3);  // 000963CE call 0x0009C9B0
    }
    c.eax = R32(c.esi + 0x10u);  // 000963D3 mov eax, [esi+0x10]
    if (c.eax != 0) {  // 000963D8 jz 0x000963E6
        c.ecx = R32(c.eax + 0x4u);  // 000963DA mov ecx, [eax+0x04]
        Push(c, c.ecx);  // 000963DD push ecx
        c.ecx = c.esi + 0x18u;  // 000963DE lea ecx, [esi+0x18]
        CallAt(c, 0x000A0860, 0x000963E6);  // 000963E1 call 0x000A0860
    }
    Push(c, 0x600u);  // 000963E6 push 0x600
    c.ecx = c.esi + 0x18u;  // 000963EB lea ecx, [esi+0x18]
    CallAt(c, 0x000A0860, 0x000963F3);  // 000963EE call 0x000A0860
    c.esi = Pop(c);  // 000963F3 pop esi
    return Ret(c);  // 000963F4 ret
}

// FxEffectStage_Release (000967C0)
// a stage's (ecx) renderer (+0x10: its destructor, table +0, with 0) and action list (+0x14: 0x9ca90) destroyed and
// given back to the allocator (its table +8); eax what the last call leaves
void FxEffectStage_Release(X86Context& c) {
    Push(c, c.esi);  // 000967C0 push esi
    c.esi = c.ecx;  // 000967C1 mov esi, ecx
    c.ecx = R32(c.esi + 0x10u);  // 000967C3 mov ecx, [esi+0x10]
    if (c.ecx != 0) {  // 000967C8 jz 0x000967DF
        c.eax = R32(c.ecx);  // 000967CA mov eax, [ecx]
        Push(c, 0x0u);  // 000967CC push 0x00
        CallAt(c, R32(c.eax), 0x000967D0);  // 000967CE call [eax]
        c.ecx = R32(0x8BB760u);  // 000967D0 mov ecx, [0x008BB760]
        c.eax = R32(c.esi + 0x10u);  // 000967D6 mov eax, [esi+0x10]
        c.edx = R32(c.ecx);  // 000967D9 mov edx, [ecx]
        Push(c, c.eax);  // 000967DB push eax
        CallAt(c, R32(c.edx + 0x8u), 0x000967DF);  // 000967DC call [edx+0x08]
    }
    c.ecx = R32(c.esi + 0x14u);  // 000967DF mov ecx, [esi+0x14]
    if (c.ecx != 0) {  // 000967E4 jz 0x000967FA
        CallAt(c, 0x0009CA90, 0x000967EB);  // 000967E6 call 0x0009CA90
        c.ecx = R32(0x8BB760u);  // 000967EB mov ecx, [0x008BB760]
        c.eax = R32(c.esi + 0x14u);  // 000967F1 mov eax, [esi+0x14]
        c.edx = R32(c.ecx);  // 000967F4 mov edx, [ecx]
        Push(c, c.eax);  // 000967F6 push eax
        CallAt(c, R32(c.edx + 0x8u), 0x000967FA);  // 000967F7 call [edx+0x08]
    }
    c.esi = Pop(c);  // 000967FA pop esi
    return Ret(c);  // 000967FB ret
}

// FxEffectDef_Release (00096800)
// an effect definition (ecx) released: each stage's renderer and action list destroyed and given back (as in
// FxEffectStage_Release), then the emitter table (+0x58) and the stage table (+0x50) given back to the allocator
// with its flag (0x909948) off around each and cleared; eax what the last free leaves
void FxEffectDef_Release(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00096800 push ecx
    Push(c, c.ebp);  // 00096801 push ebp
    Push(c, c.esi);  // 00096802 push esi
    Push(c, c.edi);  // 00096803 push edi
    c.edi = c.ecx;  // 00096804 mov edi, ecx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x56u)))));  // 00096806 movsx eax, word ptr [edi+0x56]
    c.ebp = 0u;  // 0009680A xor ebp, ebp
    if (int32_t(c.eax) <= int32_t(c.ebp)) goto loc_00096862;  // 0009680E jle 0x00096862
    Push(c, c.ebx);  // 00096810 push ebx
    c.ebx = 0u;  // 00096811 xor ebx, ebx
    W32(c.esp + 0x10u, c.eax);  // 00096813 mov [esp+0x10], eax
loc_00096817:
    c.esi = R32(c.edi + 0x50u);  // 00096817 mov esi, [edi+0x50]
    c.ecx = R32(c.esi + c.ebx * 1 + 0x10u);  // 0009681A mov ecx, [esi+ebx*1+0x10]
    c.esi = c.esi + c.ebx;  // 0009681E add esi, ebx
    if (c.ecx != c.ebp) {  // 00096822 jz 0x00096838
        c.eax = R32(c.ecx);  // 00096824 mov eax, [ecx]
        Push(c, c.ebp);  // 00096826 push ebp
        CallAt(c, R32(c.eax), 0x00096829);  // 00096827 call [eax]
        c.ecx = R32(0x8BB760u);  // 00096829 mov ecx, [0x008BB760]
        c.eax = R32(c.esi + 0x10u);  // 0009682F mov eax, [esi+0x10]
        c.edx = R32(c.ecx);  // 00096832 mov edx, [ecx]
        Push(c, c.eax);  // 00096834 push eax
        CallAt(c, R32(c.edx + 0x8u), 0x00096838);  // 00096835 call [edx+0x08]
    }
    c.ecx = R32(c.esi + 0x14u);  // 00096838 mov ecx, [esi+0x14]
    if (c.ecx != c.ebp) {  // 0009683D jz 0x00096853
        CallAt(c, 0x0009CA90, 0x00096844);  // 0009683F call 0x0009CA90
        c.ecx = R32(0x8BB760u);  // 00096844 mov ecx, [0x008BB760]
        c.eax = R32(c.esi + 0x14u);  // 0009684A mov eax, [esi+0x14]
        c.edx = R32(c.ecx);  // 0009684D mov edx, [ecx]
        Push(c, c.eax);  // 0009684F push eax
        CallAt(c, R32(c.edx + 0x8u), 0x00096853);  // 00096850 call [edx+0x08]
    }
    c.eax = R32(c.esp + 0x10u);  // 00096853 mov eax, [esp+0x10]
    c.ebx = c.ebx + 0x3Cu;  // 00096857 add ebx, 0x3C
    c.eax = c.eax - 1u;  // 0009685A dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 0009685B mov [esp+0x10], eax
    if (ua != 0) goto loc_00096817;  // 0009685F jnz 0x00096817
    c.ebx = Pop(c);  // 00096861 pop ebx
loc_00096862:
    if (R32(c.edi + 0x58u) != c.ebp) {  // 00096865 jz 0x00096893
        c.esi = R32(0x909948u);  // 00096867 mov esi, [0x00909948]
        c.ecx = R32(0x8BB760u);  // 0009686D mov ecx, [0x008BB760]
        W32(0x909948u, c.ebp);  // 00096873 mov [0x00909948], ebp
        c.eax = R32(c.edi + 0x58u);  // 00096879 mov eax, [edi+0x58]
        c.edx = R32(c.ecx);  // 0009687C mov edx, [ecx]
        Push(c, c.eax);  // 0009687E push eax
        CallAt(c, R32(c.edx + 0x8u), 0x00096882);  // 0009687F call [edx+0x08]
        W32(0x909948u, c.esi);  // 00096882 mov [0x00909948], esi
        W32(c.edi + 0x58u, c.ebp);  // 00096888 mov [edi+0x58], ebp
        W16(c.edi + 0x5Cu, uint16_t((c.ebp & 0xFFFF)));  // 0009688B mov word ptr [edi+0x5C], bp
        W16(c.edi + 0x5Eu, uint16_t((c.ebp & 0xFFFF)));  // 0009688F mov word ptr [edi+0x5E], bp
    }
    if (R32(c.edi + 0x50u) != c.ebp) {  // 00096896 jz 0x000968C4
        c.esi = R32(0x909948u);  // 00096898 mov esi, [0x00909948]
        c.ecx = R32(0x8BB760u);  // 0009689E mov ecx, [0x008BB760]
        W32(0x909948u, c.ebp);  // 000968A4 mov [0x00909948], ebp
        c.eax = R32(c.edi + 0x50u);  // 000968AA mov eax, [edi+0x50]
        c.edx = R32(c.ecx);  // 000968AD mov edx, [ecx]
        Push(c, c.eax);  // 000968AF push eax
        CallAt(c, R32(c.edx + 0x8u), 0x000968B3);  // 000968B0 call [edx+0x08]
        W32(0x909948u, c.esi);  // 000968B3 mov [0x00909948], esi
        W32(c.edi + 0x50u, c.ebp);  // 000968B9 mov [edi+0x50], ebp
        W16(c.edi + 0x54u, uint16_t((c.ebp & 0xFFFF)));  // 000968BC mov word ptr [edi+0x54], bp
        W16(c.edi + 0x56u, uint16_t((c.ebp & 0xFFFF)));  // 000968C0 mov word ptr [edi+0x56], bp
    }
    c.edi = Pop(c);  // 000968C4 pop edi
    c.esi = Pop(c);  // 000968C5 pop esi
    c.ebp = Pop(c);  // 000968C6 pop ebp
    c.ecx = Pop(c);  // 000968C7 pop ecx
    return Ret(c);  // 000968C8 ret
}

// FxEffect_AddEntry (00096960)
// a stage or emitter added to an effect (ecx): its array (stages +0x50, count +0x56; emitters +0x58, count +0x5e)
// grown by one (0x96df0 / 0x96f00), the most any effect has (0x909b90 / 0x909b94) kept; eax the new one's index
void FxEffect_AddEntry(X86Context& c) {
    Push(c, c.esi);  // 00096960 push esi
    c.esi = c.ecx;  // 00096961 mov esi, ecx
    Push(c, c.edi);  // 00096963 push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x56u)))));  // 00096964 movsx edi, word ptr [esi+0x56]
    c.eax = c.edi + 0x1u;  // 00096968 lea eax, [edi+0x01]
    Push(c, c.eax);  // 0009696B push eax
    c.ecx = c.esi + 0x50u;  // 0009696C lea ecx, [esi+0x50]
    CallAt(c, 0x00096DF0, 0x00096974);  // 0009696F call 0x00096DF0
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x56u)))));  // 00096974 movsx eax, word ptr [esi+0x56]
    if (int32_t(c.eax) > int32_t(R32(0x909B90u))) {  // 0009697E jle 0x00096985
        W32(0x909B90u, c.eax);  // 00096980 mov [0x00909B90], eax
    }
    c.eax = c.edi;  // 00096985 mov eax, edi
    c.edi = Pop(c);  // 00096987 pop edi
    c.esi = Pop(c);  // 00096988 pop esi
    return Ret(c);  // 00096989 ret
}

// FxEffect_AddEntry_00096BD0 (00096BD0)
// a stage or emitter added to an effect (ecx): its array (stages +0x50, count +0x56; emitters +0x58, count +0x5e)
// grown by one (0x96df0 / 0x96f00), the most any effect has (0x909b90 / 0x909b94) kept; eax the new one's index
void FxEffect_AddEntry_00096BD0(X86Context& c) {
    Push(c, c.esi);  // 00096BD0 push esi
    c.esi = c.ecx;  // 00096BD1 mov esi, ecx
    Push(c, c.edi);  // 00096BD3 push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x5Eu)))));  // 00096BD4 movsx edi, word ptr [esi+0x5E]
    c.eax = c.edi + 0x1u;  // 00096BD8 lea eax, [edi+0x01]
    Push(c, c.eax);  // 00096BDB push eax
    c.ecx = c.esi + 0x58u;  // 00096BDC lea ecx, [esi+0x58]
    CallAt(c, 0x00096F00, 0x00096BE4);  // 00096BDF call 0x00096F00
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x5Eu)))));  // 00096BE4 movsx eax, word ptr [esi+0x5E]
    if (int32_t(c.eax) > int32_t(R32(0x909B94u))) {  // 00096BEE jle 0x00096BF5
        W32(0x909B94u, c.eax);  // 00096BF0 mov [0x00909B94], eax
    }
    c.eax = c.edi;  // 00096BF5 mov eax, edi
    c.edi = Pop(c);  // 00096BF7 pop edi
    c.esi = Pop(c);  // 00096BF8 pop esi
    return Ret(c);  // 00096BF9 ret
}

// FxRenderer_NewOp5b (0009A5A0)
// FxRenderer_NewOp5b
void FxRenderer_NewOp5b(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 0009A5A0 sub esp, 0x40
    c.ecx = R32(c.esp + 0x44u);  // 0009A5A3 mov ecx, [esp+0x44]
    c.eax = R32(c.ecx);  // 0009A5A7 mov eax, [ecx]
    c.xmm[0] = X86Xmm{};  // 0009A5A9 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 0009A5AC movss xmm1, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 0009A5B4 push esi
    W32(c.esp + 0x14u, 0x0u);  // 0009A5B5 mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x18u, 0x0u);  // 0009A5BD mov dword ptr [esp+0x18], 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0009A5C5 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0009A5CB movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0009A5D1 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0009A5D7 movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0009A5DD movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0009A5E3 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0009A5E9 movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, 0x0u);  // 0009A5EF mov dword ptr [esp+0x38], 0x00
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0009A5F7 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0009A5FD movss [esp+0x40], xmm0
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 0009A603 movsx ecx, word ptr [ecx+0x06]
    Push(c, c.edi);  // 0009A607 push edi
    c.esi = c.eax;  // 0009A608 mov esi, eax
    c.edx = R32(c.esi);  // 0009A60A mov edx, [esi]
    W32(c.esp + 0x8u, c.edx);  // 0009A60C mov [esp+0x08], edx
    c.edx = R32(c.esi + 0x4u);  // 0009A610 mov edx, [esi+0x04]
    c.edi = R32(c.esi + 0x8u);  // 0009A613 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 0009A616 mov esi, [esi+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 0009A619 mov [esp+0x18], edx
    W32(c.esp + 0x14u, c.esi);  // 0009A61D mov [esp+0x14], esi
    c.edx = c.eax + 0x10u;  // 0009A621 lea edx, [eax+0x10]
    c.esi = c.edx;  // 0009A624 mov esi, edx
    c.edx = R32(c.esi);  // 0009A626 mov edx, [esi]
    W32(c.esp + 0x10u, c.edi);  // 0009A628 mov [esp+0x10], edi
    W32(c.esp + 0x8u, c.edx);  // 0009A62C mov [esp+0x08], edx
    c.edx = R32(c.esi + 0x4u);  // 0009A630 mov edx, [esi+0x04]
    c.edi = R32(c.esi + 0x8u);  // 0009A633 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 0009A636 mov esi, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 0009A639 mov [esp+0x1C], edx
    W32(c.esp + 0x10u, c.edi);  // 0009A63D mov [esp+0x10], edi
    c.edx = c.eax + 0x20u;  // 0009A641 lea edx, [eax+0x20]
    c.edi = c.edx;  // 0009A644 mov edi, edx
    c.edx = R32(c.edi);  // 0009A646 mov edx, [edi]
    W32(c.esp + 0x8u, c.edx);  // 0009A648 mov [esp+0x08], edx
    c.edx = R32(c.edi + 0x4u);  // 0009A64C mov edx, [edi+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0009A64F mov [esp+0x14], esi
    c.esi = R32(c.edi + 0x8u);  // 0009A653 mov esi, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 0009A656 mov edi, [edi+0x0C]
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 0009A659 add ecx, 0xFFFFFFFC
    ua = c.ecx; ub = 0x3u;
    W32(c.esp + 0x20u, c.edx);  // 0009A65F mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.esi);  // 0009A663 mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.edi);  // 0009A667 mov [esp+0x28], edi
    if (ua > ub) goto loc_0009A80A;  // 0009A66B jnbe 0x0009A80A
    switch (R32(c.ecx * 4 + 0x9A838u)) {  // 0009A671 jmp [ecx*4+0x9A838]
    case 0x9A678u: goto loc_0009A678;
    case 0x9A69Du: goto loc_0009A69D;
    case 0x9A6F6u: goto loc_0009A6F6;
    case 0x9A76Fu: goto loc_0009A76F;
    default: return Jump(c, R32(c.ecx * 4 + 0x9A838u));
    }
loc_0009A678:
    c.eax = c.eax + 0x30u;  // 0009A678 add eax, 0x30
    c.ecx = c.eax;  // 0009A67B mov ecx, eax
    c.edx = R32(c.ecx);  // 0009A67D mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 0009A67F mov eax, [ecx+0x04]
    W32(c.esp + 0x8u, c.edx);  // 0009A682 mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009A686 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009A689 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x10u, c.edx);  // 0009A68C mov [esp+0x10], edx
    W32(c.esp + 0x14u, c.ecx);  // 0009A690 mov [esp+0x14], ecx
    W32(c.esp + 0x3Cu, c.eax);  // 0009A694 mov [esp+0x3C], eax
    goto loc_0009A80A;  // 0009A698 jmp 0x0009A80A
loc_0009A69D:
    c.edx = c.eax + 0x30u;  // 0009A69D lea edx, [eax+0x30]
    c.ecx = R32(c.edx);  // 0009A6A0 mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 0009A6A2 mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009A6A6 mov ecx, [edx+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 0009A6A9 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009A6AD mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009A6B0 mov edx, [edx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009A6B3 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0009A6B9 movss [esp+0x40], xmm0
    c.eax = c.eax + 0x40u;  // 0009A6BF add eax, 0x40
    W32(c.esp + 0x10u, c.ecx);  // 0009A6C2 mov [esp+0x10], ecx
    c.ecx = R32(c.eax);  // 0009A6C6 mov ecx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 0009A6C8 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x4u);  // 0009A6CC mov edx, [eax+0x04]
    W32(c.esp + 0x8u, c.ecx);  // 0009A6CF mov [esp+0x08], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009A6D3 mov ecx, [eax+0x08]
    W32(c.esp + 0xCu, c.edx);  // 0009A6D6 mov [esp+0x0C], edx
    c.edx = R32(c.eax + 0xCu);  // 0009A6DA mov edx, [eax+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009A6DD movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x10u, c.ecx);  // 0009A6E3 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 0009A6E7 mov [esp+0x14], edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009A6EB movss [esp+0x44], xmm0
    goto loc_0009A80A;  // 0009A6F1 jmp 0x0009A80A
loc_0009A6F6:
    c.ecx = c.eax + 0x30u;  // 0009A6F6 lea ecx, [eax+0x30]
    c.edx = c.ecx;  // 0009A6F9 mov edx, ecx
    c.ecx = R32(c.edx);  // 0009A6FB mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 0009A6FD mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009A701 mov ecx, [edx+0x04]
    c.esi = R32(c.edx + 0x8u);  // 0009A704 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009A707 mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.ecx);  // 0009A70A mov [esp+0x3C], ecx
    c.ecx = c.eax + 0x40u;  // 0009A70E lea ecx, [eax+0x40]
    W32(c.esp + 0x14u, c.edx);  // 0009A711 mov [esp+0x14], edx
    c.edx = R32(c.ecx);  // 0009A715 mov edx, [ecx]
    W32(c.esp + 0x8u, c.edx);  // 0009A717 mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009A71B mov edx, [ecx+0x04]
    W32(c.esp + 0xCu, c.edx);  // 0009A71E mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009A722 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009A725 mov ecx, [ecx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009A728 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0009A72E movss [esp+0x40], xmm0
    c.eax = c.eax + 0x50u;  // 0009A734 add eax, 0x50
    W32(c.esp + 0x10u, c.esi);  // 0009A737 mov [esp+0x10], esi
    W32(c.esp + 0x10u, c.edx);  // 0009A73B mov [esp+0x10], edx
    c.edx = R32(c.eax);  // 0009A73F mov edx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 0009A741 mov [esp+0x14], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0009A745 mov ecx, [eax+0x04]
    W32(c.esp + 0x8u, c.edx);  // 0009A748 mov [esp+0x08], edx
    c.edx = R32(c.eax + 0x8u);  // 0009A74C mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009A74F mov eax, [eax+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0009A752 mov [esp+0x0C], ecx
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009A756 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x10u, c.edx);  // 0009A75C mov [esp+0x10], edx
    W32(c.esp + 0x14u, c.eax);  // 0009A760 mov [esp+0x14], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009A764 movss [esp+0x44], xmm0
    goto loc_0009A80A;  // 0009A76A jmp 0x0009A80A
loc_0009A76F:
    c.ecx = c.eax + 0x30u;  // 0009A76F lea ecx, [eax+0x30]
    c.edx = c.ecx;  // 0009A772 mov edx, ecx
    c.ecx = R32(c.edx);  // 0009A774 mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 0009A776 mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009A77A mov ecx, [edx+0x04]
    c.esi = R32(c.edx + 0x8u);  // 0009A77D mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009A780 mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.ecx);  // 0009A783 mov [esp+0x3C], ecx
    W32(c.esp + 0x14u, c.edx);  // 0009A787 mov [esp+0x14], edx
    c.ecx = c.eax + 0x40u;  // 0009A78B lea ecx, [eax+0x40]
    c.edx = R32(c.ecx);  // 0009A78E mov edx, [ecx]
    W32(c.esp + 0x8u, c.edx);  // 0009A790 mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009A794 mov edx, [ecx+0x04]
    W32(c.esp + 0xCu, c.edx);  // 0009A797 mov [esp+0x0C], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009A79B mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009A79E mov ecx, [ecx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009A7A1 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x14u, c.ecx);  // 0009A7A7 mov [esp+0x14], ecx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0009A7AB movss [esp+0x40], xmm0
    W32(c.esp + 0x10u, c.esi);  // 0009A7B1 mov [esp+0x10], esi
    W32(c.esp + 0x10u, c.edx);  // 0009A7B5 mov [esp+0x10], edx
    c.edx = c.eax + 0x50u;  // 0009A7B9 lea edx, [eax+0x50]
    c.ecx = R32(c.edx);  // 0009A7BC mov ecx, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 0009A7BE mov [esp+0x08], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009A7C2 mov ecx, [edx+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 0009A7C5 mov [esp+0x0C], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009A7C9 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009A7CC mov edx, [edx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009A7CF movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x10u, c.ecx);  // 0009A7D5 mov [esp+0x10], ecx
    c.eax = c.eax + 0x60u;  // 0009A7D9 add eax, 0x60
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009A7DC movss [esp+0x44], xmm0
    W32(c.esp + 0x14u, c.edx);  // 0009A7E2 mov [esp+0x14], edx
    c.edx = R32(c.eax);  // 0009A7E6 mov edx, [eax]
    c.esp = c.esp - 0x10u;  // 0009A7E8 sub esp, 0x10
    c.ecx = c.esp;  // 0009A7EB mov ecx, esp
    W32(c.ecx, c.edx);  // 0009A7ED mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0009A7EF mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0009A7F2 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 0009A7F5 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009A7F8 mov eax, [eax+0x0C]
    W32(c.ecx + 0x8u, c.edx);  // 0009A7FB mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 0009A7FE mov [ecx+0x0C], eax
    c.ecx = c.esp + 0x28u;  // 0009A801 lea ecx, [esp+0x28]
    CallAt(c, 0x00099100, 0x0009A80A);  // 0009A805 call 0x00099100
loc_0009A80A:
    c.ecx = R32(0x8BB760u);  // 0009A80A mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 0009A810 mov edx, [ecx]
    Push(c, 0x10u);  // 0009A812 push 0x10
    Push(c, 0x40u);  // 0009A814 push 0x40
    CallAt(c, R32(c.edx + 0x4u), 0x0009A819);  // 0009A816 call [edx+0x04]
    if (c.eax != 0) {  // 0009A81B jz 0x0009A82F
        c.ecx = c.esp + 0x18u;  // 0009A81D lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0009A821 push ecx
        c.ecx = c.eax;  // 0009A822 mov ecx, eax
        CallAt(c, 0x0009EBC0, 0x0009A829);  // 0009A824 call 0x0009EBC0
        c.edi = Pop(c);  // 0009A829 pop edi
        c.esi = Pop(c);  // 0009A82A pop esi
        c.esp = c.esp + 0x40u;  // 0009A82B add esp, 0x40
        return Ret(c);  // 0009A82E ret
    }
    c.edi = Pop(c);  // 0009A82F pop edi
    c.eax = 0u;  // 0009A830 xor eax, eax
    c.esi = Pop(c);  // 0009A832 pop esi
    c.esp = c.esp + 0x40u;  // 0009A833 add esp, 0x40
    return Ret(c);  // 0009A836 ret
}

// apsMemoryPool_FreeSlots (0009BA60)
// a memory pool's (ecx) slot table (+0x1c) freed unless it is the pool's own (+0x24), the slots cleared; eax the
// table, or what the allocator left
void apsMemoryPool_FreeSlots(X86Context& c) {
    Push(c, c.esi);  // 0009BA60 push esi
    c.esi = c.ecx;  // 0009BA61 mov esi, ecx
    c.eax = R32(c.esi + 0x1Cu);  // 0009BA63 mov eax, [esi+0x1C]
    if (c.eax != 0) {  // 0009BA68 jz 0x0009BA84
        c.ecx = c.esi + 0x24u;  // 0009BA6A lea ecx, [esi+0x24]
        if (c.ecx != c.eax) {  // 0009BA6F jz 0x0009BA7D
            c.ecx = R32(0x8BB760u);  // 0009BA71 mov ecx, [0x008BB760]
            c.edx = R32(c.ecx);  // 0009BA77 mov edx, [ecx]
            Push(c, c.eax);  // 0009BA79 push eax
            CallAt(c, R32(c.edx + 0x8u), 0x0009BA7D);  // 0009BA7A call [edx+0x08]
        }
        W32(c.esi + 0x1Cu, 0x0u);  // 0009BA7D mov dword ptr [esi+0x1C], 0x00
    }
    W32(c.esi + 0x18u, 0x0u);  // 0009BA84 mov dword ptr [esi+0x18], 0x00
    c.esi = Pop(c);  // 0009BA8B pop esi
    return Ret(c);  // 0009BA8C ret
}

// FxPools_SetSlotTag (0009BCE0)
// the pool of a pool set (ecx: pools +0, count word +6) that holds `address` (base +0x18 set, the address at most
// (slots +0 - 1) times the slot size +0x14 past it) given the slot's tag (0x9b710); 0 when the address is 0 or no
// pool holds it
void FxPools_SetSlotTag(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0009BCE0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0009BCE1 mov esi, [esp+0x08]
    if (c.esi == 0) {  // 0009BCE7 jnz 0x0009BCEF
        c.eax = 0u;  // 0009BCE9 xor eax, eax
        c.esi = Pop(c);  // 0009BCEB pop esi
        return Ret(c, 0x8);  // 0009BCEC ret 0x08
    }
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 0009BCEF movsx eax, word ptr [ecx+0x06]
    c.edx = R32(c.ecx);  // 0009BCF3 mov edx, [ecx]
    Push(c, c.ebx);  // 0009BCF5 push ebx
    Push(c, c.edi);  // 0009BCF6 push edi
    c.edi = c.edx + c.eax * 4;  // 0009BCF7 lea edi, [edx+eax*4]
    if (c.edx == c.edi) goto loc_0009BD23;  // 0009BCFC jz 0x0009BD23
    // 0009BCFE mov edi, edi (filler)
loc_0009BD00:
    c.eax = R32(c.edx);  // 0009BD00 mov eax, [edx]
    c.ecx = R32(c.eax + 0x18u);  // 0009BD02 mov ecx, [eax+0x18]
    if (c.ecx == 0) goto loc_0009BD1C;  // 0009BD07 jz 0x0009BD1C
    c.ebx = c.esi;  // 0009BD09 mov ebx, esi
    ua = c.ebx; ub = c.ecx;
    c.ebx = c.ebx - c.ecx;  // 0009BD0B sub ebx, ecx
    if (int32_t(ua - ub) < 0) goto loc_0009BD1C;  // 0009BD0D js 0x0009BD1C
    c.ebx = R32(c.eax);  // 0009BD0F mov ebx, [eax]
    c.ebx = c.ebx - 1u;  // 0009BD11 dec ebx
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(R32(c.eax + 0x14u)));  // 0009BD12 imul ebx, [eax+0x14]
    c.ebx = c.ebx - c.esi;  // 0009BD16 sub ebx, esi
    c.ebx = c.ebx + c.ecx;  // 0009BD18 add ebx, ecx
    if (int32_t(c.ebx) >= 0) goto loc_0009BD2B;  // 0009BD1A jns 0x0009BD2B
loc_0009BD1C:
    c.edx = c.edx + 0x4u;  // 0009BD1C add edx, 0x04
    if (c.edx != c.edi) goto loc_0009BD00;  // 0009BD21 jnz 0x0009BD00
loc_0009BD23:
    c.edi = Pop(c);  // 0009BD23 pop edi
    c.ebx = Pop(c);  // 0009BD24 pop ebx
    c.eax = 0u;  // 0009BD25 xor eax, eax
    c.esi = Pop(c);  // 0009BD27 pop esi
    return Ret(c, 0x8);  // 0009BD28 ret 0x08
loc_0009BD2B:
    c.ecx = R32(c.esp + 0x14u);  // 0009BD2B mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0009BD2F push ecx
    c.ecx = R32(c.edx);  // 0009BD30 mov ecx, [edx]
    Push(c, c.esi);  // 0009BD32 push esi
    CallAt(c, 0x0009B710, 0x0009BD38);  // 0009BD33 call 0x0009B710
    c.edi = Pop(c);  // 0009BD38 pop edi
    c.ebx = Pop(c);  // 0009BD39 pop ebx
    c.esi = Pop(c);  // 0009BD3A pop esi
    return Ret(c, 0x8);  // 0009BD3B ret 0x08
}

// FxPools_Destroy (0009C120)
// a pool set (ecx) destroyed: cleared (0x9bff0), its array given back to the allocator with the allocator's flag
// (0x909948) off around it, and the global pool set (0x909f08) cleared; eax what the free leaves, or 0
void FxPools_Destroy(X86Context& c) {
    Push(c, c.esi);  // 0009C120 push esi
    Push(c, c.edi);  // 0009C121 push edi
    c.esi = c.ecx;  // 0009C122 mov esi, ecx
    CallAt(c, 0x0009BFF0, 0x0009C129);  // 0009C124 call 0x0009BFF0
    c.eax = R32(c.esi);  // 0009C129 mov eax, [esi]
    c.edi = 0u;  // 0009C12B xor edi, edi
    if (c.eax != c.edi) {  // 0009C12F jz 0x0009C15D
        c.ecx = R32(0x8BB760u);  // 0009C131 mov ecx, [0x008BB760]
        Push(c, c.ebx);  // 0009C137 push ebx
        c.ebx = R32(0x909948u);  // 0009C138 mov ebx, [0x00909948]
        W32(0x909948u, c.edi);  // 0009C13E mov [0x00909948], edi
        c.edx = R32(c.esi);  // 0009C144 mov edx, [esi]
        c.eax = R32(c.ecx);  // 0009C146 mov eax, [ecx]
        Push(c, c.edx);  // 0009C148 push edx
        CallAt(c, R32(c.eax + 0x8u), 0x0009C14C);  // 0009C149 call [eax+0x08]
        W32(0x909948u, c.ebx);  // 0009C14C mov [0x00909948], ebx
        W32(c.esi, c.edi);  // 0009C152 mov [esi], edi
        W16(c.esi + 0x4u, uint16_t((c.edi & 0xFFFF)));  // 0009C154 mov word ptr [esi+0x04], di
        W16(c.esi + 0x6u, uint16_t((c.edi & 0xFFFF)));  // 0009C158 mov word ptr [esi+0x06], di
        c.ebx = Pop(c);  // 0009C15C pop ebx
    }
    W32(0x909F08u, c.edi);  // 0009C15D mov [0x00909F08], edi
    c.edi = Pop(c);  // 0009C163 pop edi
    c.esi = Pop(c);  // 0009C164 pop esi
    return Ret(c);  // 0009C165 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000963C0) { decomp::exact::FxEffectStage_CollectFormat(ctx); }
DECOMP_FUNC(000967C0) { decomp::exact::FxEffectStage_Release(ctx); }
DECOMP_FUNC(00096800) { decomp::exact::FxEffectDef_Release(ctx); }
DECOMP_FUNC(00096960) { decomp::exact::FxEffect_AddEntry(ctx); }
DECOMP_FUNC(00096BD0) { decomp::exact::FxEffect_AddEntry_00096BD0(ctx); }
DECOMP_FUNC(0009A5A0) { decomp::exact::FxRenderer_NewOp5b(ctx); }
DECOMP_FUNC(0009BA60) { decomp::exact::apsMemoryPool_FreeSlots(ctx); }
DECOMP_FUNC(0009BCE0) { decomp::exact::FxPools_SetSlotTag(ctx); }
DECOMP_FUNC(0009C120) { decomp::exact::FxPools_Destroy(ctx); }
