// ui/fe_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// UIText_ScrollBy (0030F730)
// UIText_ScrollBy: a scrolling text (+0x94 set) moved by delta: its offset (+0x90) clamped between minus the text's
// height (its line count +0x78 times the line height +0x6c, less the box height +0x84 and at least it, or plus twice
// the box height when it wraps, +0x95) and 0 (the box height when it wraps); the lines moved by the change (vtable
// +0x70: 0, dy); the first (+0x88) and last (+0x8c) visible lines worked out again. eax the first line, or the flag
void UIText_ScrollBy(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0030F730 push esi
    c.esi = c.ecx;  // 0030F731 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x94u)));  // 0030F733 mov al, byte ptr [esi+0x94]
    if ((c.eax & 0xFF) == 0) goto loc_0030F82B;  // 0030F73B jz 0x0030F82B
    LoadSS(c, 3, R32(c.esi + 0x90u));  // 0030F741 movss xmm3, dword ptr [esi+0x90]
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x95u)));  // 0030F749 mov cl, byte ptr [esi+0x95]
    ua = (c.ecx & 0xFF);
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 0030F751 movss xmm2, dword ptr [esp+0x08]
    c.xmm[0].f[0] = float(int32_t(R32(c.esi + 0x78u)));  // 0030F757 cvtsi2ss xmm0, [esi+0x78]
    c.eax = R32(c.esi + 0x84u);  // 0030F75C mov eax, [esi+0x84]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x6Cu));  // 0030F762 mulss xmm0, [esi+0x6C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0030F767 addss xmm2, xmm3
    W32(c.esi + 0x90u, c.xmm[2].u[0]);  // 0030F76B movss [esi+0x90], xmm2
    if (ua != 0) {  // 0030F773 jz 0x0030F782
        c.edx = c.eax + c.eax * 1;  // 0030F775 lea edx, [eax+eax*1]
        c.xmm[1].f[0] = float(int32_t(c.edx));  // 0030F778 cvtsi2ss xmm1, edx
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0030F77C addss xmm0, xmm1
        goto loc_0030F792;  // 0030F780 jmp 0x0030F792
    }
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0030F782 cvtsi2ss xmm1, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0030F786 subss xmm0, xmm1
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0030F792;  // 0030F78D jbe 0x0030F792
    c.xmm[0] = c.xmm[1];  // 0030F78F movaps xmm0, xmm1
loc_0030F792:
    ua = (c.ecx & 0xFF);
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0030F794 cvtsi2ss xmm1, eax
    if (ua == 0) {  // 0030F798 jnz 0x0030F79D
        c.xmm[1] = X86Xmm{};  // 0030F79A xorps xmm1, xmm1
    }
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {  // 0030F7A0 jbe 0x0030F7AA
        W32(c.esi + 0x90u, c.xmm[1].u[0]);  // 0030F7A2 movss [esi+0x90], xmm1
    }
    c.xmm[1] = X86Xmm{};  // 0030F7AA xorps xmm1, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0030F7AD subss xmm1, xmm0
    if (c.xmm[1].f[0] > F(c.esi + 0x90u)) {  // 0030F7B8 jbe 0x0030F7C2
        W32(c.esi + 0x90u, c.xmm[1].u[0]);  // 0030F7BA movss [esi+0x90], xmm1
    }
    LoadSS(c, 0, R32(c.esi + 0x90u));  // 0030F7C2 movss xmm0, dword ptr [esi+0x90]
    c.eax = R32(c.esi);  // 0030F7CA mov eax, [esi]
    Push(c, c.ecx);  // 0030F7CC push ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0030F7CD subss xmm0, xmm3
    W32(c.esp, c.xmm[0].u[0]);  // 0030F7D1 movss [esp], xmm0
    Push(c, 0x0u);  // 0030F7D6 push 0x00
    c.ecx = c.esi;  // 0030F7D8 mov ecx, esi
    CallAt(c, R32(c.eax + 0x70u), 0x0030F7DD);  // 0030F7DA call [eax+0x70]
    LoadSS(c, 2, R32(0x83EB20u));  // 0030F7DD movss xmm2, dword ptr [0x0083EB20]
    c.xmm[1] = X86Xmm{};  // 0030F7E5 xorps xmm1, xmm1
    c.xmm[0] = c.xmm[2];  // 0030F7E8 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esi + 0x6Cu);  // 0030F7EB divss xmm0, [esi+0x6C]
    c.xmm[3] = c.xmm[0];  // 0030F7F0 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esi + 0x90u));  // 0030F7F3 mulss xmm3, [esi+0x90]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 0030F7FB subss xmm1, xmm3
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 0030F7FF cvttss2si eax, xmm1
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x84u)));  // 0030F803 cvtsi2ss xmm1, [esi+0x84]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0030F80B mulss xmm1, xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0030F80F cvtsi2ss xmm0, eax
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0030F813 addss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0030F817 addss xmm1, xmm2
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 0030F81B cvttss2si ecx, xmm1
    W32(c.esi + 0x88u, c.eax);  // 0030F81F mov [esi+0x88], eax
    W32(c.esi + 0x8Cu, c.ecx);  // 0030F825 mov [esi+0x8C], ecx
loc_0030F82B:
    c.esi = Pop(c);  // 0030F82B pop esi
    return Ret(c, 0x4);  // 0030F82C ret 0x04
}

// UITextBase_SetAlign (0030FB60)
// UITextBase's alignment: the mask's flags cleared through vtable +0xdc (flags, 0), the given one set (flags, 1) when
// it is one of the two; eax the set's, else the alignment
void UITextBase_SetAlign(X86Context& c) {
    Push(c, c.esi);  // 0030FB60 push esi
    c.esi = c.ecx;  // 0030FB61 mov esi, ecx
    c.eax = R32(c.esi);  // 0030FB63 mov eax, [esi]
    Push(c, 0x0u);  // 0030FB65 push 0x00
    Push(c, 0xC0u);  // 0030FB67 push 0xC0
    CallAt(c, R32(c.eax + 0xDCu), 0x0030FB72);  // 0030FB6C call [eax+0xDC]
    c.eax = R32(c.esp + 0x8u);  // 0030FB72 mov eax, [esp+0x08]
    if (c.eax != 0x40u) {  // 0030FB79 jz 0x0030FB82
        if (c.eax != 0x80u) goto loc_0030FB8F;  // 0030FB80 jnz 0x0030FB8F
    }
    c.edx = R32(c.esi);  // 0030FB82 mov edx, [esi]
    Push(c, 0x1u);  // 0030FB84 push 0x01
    Push(c, c.eax);  // 0030FB86 push eax
    c.ecx = c.esi;  // 0030FB87 mov ecx, esi
    CallAt(c, R32(c.edx + 0xDCu), 0x0030FB8F);  // 0030FB89 call [edx+0xDC]
loc_0030FB8F:
    c.esi = Pop(c);  // 0030FB8F pop esi
    return Ret(c, 0x4);  // 0030FB90 ret 0x04
}

// UITextBase_SetAlign_0030FBA0 (0030FBA0)
// UITextBase's alignment: the mask's flags cleared through vtable +0xdc (flags, 0), the given one set (flags, 1) when
// it is one of the two; eax the set's, else the alignment
void UITextBase_SetAlign_0030FBA0(X86Context& c) {
    Push(c, c.esi);  // 0030FBA0 push esi
    c.esi = c.ecx;  // 0030FBA1 mov esi, ecx
    c.eax = R32(c.esi);  // 0030FBA3 mov eax, [esi]
    Push(c, 0x0u);  // 0030FBA5 push 0x00
    Push(c, 0x30u);  // 0030FBA7 push 0x30
    CallAt(c, R32(c.eax + 0xDCu), 0x0030FBAF);  // 0030FBA9 call [eax+0xDC]
    c.eax = R32(c.esp + 0x8u);  // 0030FBAF mov eax, [esp+0x08]
    if (c.eax != 0x10u) {  // 0030FBB6 jz 0x0030FBBD
        if (c.eax != 0x20u) goto loc_0030FBCA;  // 0030FBBB jnz 0x0030FBCA
    }
    c.edx = R32(c.esi);  // 0030FBBD mov edx, [esi]
    Push(c, 0x1u);  // 0030FBBF push 0x01
    Push(c, c.eax);  // 0030FBC1 push eax
    c.ecx = c.esi;  // 0030FBC2 mov ecx, esi
    CallAt(c, R32(c.edx + 0xDCu), 0x0030FBCA);  // 0030FBC4 call [edx+0xDC]
loc_0030FBCA:
    c.esi = Pop(c);  // 0030FBCA pop esi
    return Ret(c, 0x4);  // 0030FBCB ret 0x04
}

// UIQuad_Translate (00310400)
// a quad's 4 vertices (the engine quad at +0x40) moved by (dx, dy) from where they are (x +0, y +4, 0x14 a vertex);
// eax the last set's
void UIQuad_Translate(X86Context& c) {
    Push(c, c.ebx);  // 00310400 push ebx
    Push(c, c.esi);  // 00310401 push esi
    c.ebx = c.eax;  // 00310402 mov ebx, eax
    c.esi = 0u;  // 00310404 xor esi, esi
    c.ebx = c.ebx + 0x40u;  // 00310406 add ebx, 0x40
    Push(c, c.edi);  // 00310409 push edi
    c.edi = c.ebx;  // 0031040A mov edi, ebx
    // 0031040C lea esp, [esp] (filler)
loc_00310410:
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 00310410 movss xmm0, dword ptr [edi+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00310415 addss xmm0, [esp+0x14]
    c.esp = c.esp - 0x8u;  // 0031041B sub esp, 0x08
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0031041E movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.edi));  // 00310424 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 00310428 addss xmm0, [esp+0x18]
    W32(c.esp, c.xmm[0].u[0]);  // 0031042E movss [esp], xmm0
    Push(c, c.esi);  // 00310433 push esi
    Push(c, c.ebx);  // 00310434 push ebx
    CallAt(c, 0x0005DF30, 0x0031043A);  // 00310435 call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 0031043A add esp, 0x10
    c.esi = c.esi + 1u;  // 0031043D inc esi
    c.edi = c.edi + 0x14u;  // 0031043E add edi, 0x14
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00310410;  // 00310444 jl 0x00310410
    c.edi = Pop(c);  // 00310446 pop edi
    c.esi = Pop(c);  // 00310447 pop esi
    c.ebx = Pop(c);  // 00310448 pop ebx
    return Ret(c, 0x8);  // 00310449 ret 0x08
}

// UIQuad_SetFromVectors (00310450)
// a quad's 4 vertices set from 4 points (x, y of each 12-byte vector) through set (position or uv); eax the last set's
void UIQuad_SetFromVectors(X86Context& c) {
    Push(c, c.ebx);  // 00310450 push ebx
    Push(c, c.esi);  // 00310451 push esi
    Push(c, c.edi);  // 00310452 push edi
    c.edi = c.eax;  // 00310453 mov edi, eax
    c.esi = 0u;  // 00310455 xor esi, esi
    c.ebx = c.edi + 0x40u;  // 00310457 lea ebx, [edi+0x40]
    // 0031045A lea ebx, [ebx] (filler)
loc_00310460:
    c.eax = R32(c.edi + 0x4u);  // 00310460 mov eax, [edi+0x04]
    c.ecx = R32(c.edi);  // 00310463 mov ecx, [edi]
    Push(c, c.eax);  // 00310465 push eax
    Push(c, c.ecx);  // 00310466 push ecx
    Push(c, c.esi);  // 00310467 push esi
    Push(c, c.ebx);  // 00310468 push ebx
    CallAt(c, 0x0005DF30, 0x0031046E);  // 00310469 call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 0031046E add esp, 0x10
    c.esi = c.esi + 1u;  // 00310471 inc esi
    c.edi = c.edi + 0xCu;  // 00310472 add edi, 0x0C
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00310460;  // 00310478 jl 0x00310460
    c.edi = Pop(c);  // 0031047A pop edi
    c.esi = Pop(c);  // 0031047B pop esi
    c.ebx = Pop(c);  // 0031047C pop ebx
    return Ret(c);  // 0031047D ret
}

// UIQuad_SetFromVectors_00310480 (00310480)
// a quad's 4 vertices set from 4 points (x, y of each 12-byte vector) through set (position or uv); eax the last set's
void UIQuad_SetFromVectors_00310480(X86Context& c) {
    Push(c, c.ebx);  // 00310480 push ebx
    Push(c, c.esi);  // 00310481 push esi
    c.ebx = c.eax;  // 00310482 mov ebx, eax
    Push(c, c.edi);  // 00310484 push edi
    c.esi = 0u;  // 00310485 xor esi, esi
    c.ebx = c.ebx + 0x40u;  // 00310487 add ebx, 0x40
    c.edi = c.ecx;  // 0031048A mov edi, ecx
    // 0031048C lea esp, [esp] (filler)
loc_00310490:
    c.eax = R32(c.edi + 0x4u);  // 00310490 mov eax, [edi+0x04]
    c.ecx = R32(c.edi);  // 00310493 mov ecx, [edi]
    Push(c, c.eax);  // 00310495 push eax
    Push(c, c.ecx);  // 00310496 push ecx
    Push(c, c.esi);  // 00310497 push esi
    Push(c, c.ebx);  // 00310498 push ebx
    CallAt(c, 0x0005DF30, 0x0031049E);  // 00310499 call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 0031049E add esp, 0x10
    c.esi = c.esi + 1u;  // 003104A1 inc esi
    c.edi = c.edi + 0xCu;  // 003104A2 add edi, 0x0C
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00310490;  // 003104A8 jl 0x00310490
    c.edi = Pop(c);  // 003104AA pop edi
    c.esi = Pop(c);  // 003104AB pop esi
    c.ebx = Pop(c);  // 003104AC pop ebx
    return Ret(c);  // 003104AD ret
}

// UIQuad_SetFromArrays (003104B0)
// a quad's 4 vertices set from two arrays of 4 floats (xs, ys) through set (position or uv); eax the last set's
void UIQuad_SetFromArrays(X86Context& c) {
    Push(c, c.ebx);  // 003104B0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 003104B1 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 003104B5 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 003104B6 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 003104BA push esi
    Push(c, c.edi);  // 003104BB push edi
    c.edi = c.eax;  // 003104BC mov edi, eax
    c.esi = 0u;  // 003104BE xor esi, esi
    c.ebp = c.ebp + 0x40u;  // 003104C0 add ebp, 0x40
    c.ebx = c.ebx - c.edi;  // 003104C3 sub ebx, edi
loc_003104C5:
    c.eax = R32(c.ebx + c.edi * 1);  // 003104C5 mov eax, [ebx+edi*1]
    c.ecx = R32(c.edi);  // 003104C8 mov ecx, [edi]
    Push(c, c.eax);  // 003104CA push eax
    Push(c, c.ecx);  // 003104CB push ecx
    Push(c, c.esi);  // 003104CC push esi
    Push(c, c.ebp);  // 003104CD push ebp
    CallAt(c, 0x0005DF30, 0x003104D3);  // 003104CE call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 003104D3 add esp, 0x10
    c.esi = c.esi + 1u;  // 003104D6 inc esi
    c.edi = c.edi + 0x4u;  // 003104D7 add edi, 0x04
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_003104C5;  // 003104DD jl 0x003104C5
    c.edi = Pop(c);  // 003104DF pop edi
    c.esi = Pop(c);  // 003104E0 pop esi
    c.ebp = Pop(c);  // 003104E1 pop ebp
    c.ebx = Pop(c);  // 003104E2 pop ebx
    return Ret(c, 0x8);  // 003104E3 ret 0x08
}

// UIQuad_SetFromVectors_003104F0 (003104F0)
// a quad's 4 vertices set from 4 points (x, y of each 12-byte vector) through set (position or uv); eax the last set's
void UIQuad_SetFromVectors_003104F0(X86Context& c) {
    Push(c, c.ebx);  // 003104F0 push ebx
    Push(c, c.esi);  // 003104F1 push esi
    c.ebx = c.eax;  // 003104F2 mov ebx, eax
    Push(c, c.edi);  // 003104F4 push edi
    c.esi = 0u;  // 003104F5 xor esi, esi
    c.ebx = c.ebx + 0x40u;  // 003104F7 add ebx, 0x40
    c.edi = c.ecx;  // 003104FA mov edi, ecx
    // 003104FC lea esp, [esp] (filler)
loc_00310500:
    c.eax = R32(c.edi + 0x4u);  // 00310500 mov eax, [edi+0x04]
    c.ecx = R32(c.edi);  // 00310503 mov ecx, [edi]
    Push(c, c.eax);  // 00310505 push eax
    Push(c, c.ecx);  // 00310506 push ecx
    Push(c, c.esi);  // 00310507 push esi
    Push(c, c.ebx);  // 00310508 push ebx
    CallAt(c, 0x0005DF60, 0x0031050E);  // 00310509 call 0x0005DF60
    c.esp = c.esp + 0x10u;  // 0031050E add esp, 0x10
    c.esi = c.esi + 1u;  // 00310511 inc esi
    c.edi = c.edi + 0xCu;  // 00310512 add edi, 0x0C
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00310500;  // 00310518 jl 0x00310500
    c.edi = Pop(c);  // 0031051A pop edi
    c.esi = Pop(c);  // 0031051B pop esi
    c.ebx = Pop(c);  // 0031051C pop ebx
    return Ret(c);  // 0031051D ret
}

// UIQuad_SetFromArrays_00310520 (00310520)
// a quad's 4 vertices set from two arrays of 4 floats (xs, ys) through set (position or uv); eax the last set's
void UIQuad_SetFromArrays_00310520(X86Context& c) {
    Push(c, c.ebx);  // 00310520 push ebx
    Push(c, c.ebp);  // 00310521 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00310522 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00310526 push esi
    Push(c, c.edi);  // 00310527 push edi
    c.edi = c.eax;  // 00310528 mov edi, eax
    c.ebx = c.ecx;  // 0031052A mov ebx, ecx
    c.esi = 0u;  // 0031052C xor esi, esi
    c.ebp = c.ebp + 0x40u;  // 0031052E add ebp, 0x40
    c.ebx = c.ebx - c.edi;  // 00310531 sub ebx, edi
loc_00310533:
    c.eax = R32(c.ebx + c.edi * 1);  // 00310533 mov eax, [ebx+edi*1]
    c.ecx = R32(c.edi);  // 00310536 mov ecx, [edi]
    Push(c, c.eax);  // 00310538 push eax
    Push(c, c.ecx);  // 00310539 push ecx
    Push(c, c.esi);  // 0031053A push esi
    Push(c, c.ebp);  // 0031053B push ebp
    CallAt(c, 0x0005DF60, 0x00310541);  // 0031053C call 0x0005DF60
    c.esp = c.esp + 0x10u;  // 00310541 add esp, 0x10
    c.esi = c.esi + 1u;  // 00310544 inc esi
    c.edi = c.edi + 0x4u;  // 00310545 add edi, 0x04
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00310533;  // 0031054B jl 0x00310533
    c.edi = Pop(c);  // 0031054D pop edi
    c.esi = Pop(c);  // 0031054E pop esi
    c.ebp = Pop(c);  // 0031054F pop ebp
    c.ebx = Pop(c);  // 00310550 pop ebx
    return Ret(c, 0x4);  // 00310551 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0030F730) { decomp::exact::UIText_ScrollBy(ctx); }
DECOMP_FUNC(0030FB60) { decomp::exact::UITextBase_SetAlign(ctx); }
DECOMP_FUNC(0030FBA0) { decomp::exact::UITextBase_SetAlign_0030FBA0(ctx); }
DECOMP_FUNC(00310400) { decomp::exact::UIQuad_Translate(ctx); }
DECOMP_FUNC(00310450) { decomp::exact::UIQuad_SetFromVectors(ctx); }
DECOMP_FUNC(00310480) { decomp::exact::UIQuad_SetFromVectors_00310480(ctx); }
DECOMP_FUNC(003104B0) { decomp::exact::UIQuad_SetFromArrays(ctx); }
DECOMP_FUNC(003104F0) { decomp::exact::UIQuad_SetFromVectors_003104F0(ctx); }
DECOMP_FUNC(00310520) { decomp::exact::UIQuad_SetFromArrays_00310520(ctx); }
