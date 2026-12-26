// client / cl, agent 3 round 18: small functions (0x221100, 0x221760, 0x221880, 0x221C90, 0x2236F0, 0x2AB730, 0x2B2B40,
// 0x2B2BD0, 0x2B2D30, 0x2B2DB0, 0x2B3340).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// CL_CallMenuMethod3C (00221100): (the menu and three arguments; ret 0x10) the menu's +0x3C called with them; returns 0
void CL_CallMenuMethod3C(X86Context& c) {
    c.edx = R32(c.esp + 0x10u);  // 00221100 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0x4u);  // 00221104 mov ecx, [esp+0x04]
    c.eax = R32(c.ecx);  // 00221108 mov eax, [ecx]
    Push(c, c.edx);  // 0022110A push edx
    c.edx = R32(c.esp + 0x10u);  // 0022110B mov edx, [esp+0x10]
    Push(c, c.edx);  // 0022110F push edx
    c.edx = R32(c.esp + 0x10u);  // 00221110 mov edx, [esp+0x10]
    Push(c, c.edx);  // 00221114 push edx
    CallAt(c, R32(c.eax + 0x3Cu), 0x00221118);  // 00221115 call [eax+0x3C]
    c.eax = 0u;  // 00221118 xor eax, eax
    return Ret(c, 0x10);  // 0022111A ret 0x10
}

// CL_UpdateControllerState (00221760): (esi the clients, the index) the client's controller flags updated
void CL_UpdateControllerState(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (R32(c.esi + 0x4470u) == 0x1u) {  // 00221767 jnz 0x0022176B
        c.eax = 0u;  // 00221769 xor eax, eax
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 0022176B imul eax, eax, 0xFE8
    c.ecx = R32(c.eax + c.esi * 1 + 0x3Cu);  // 00221771 mov ecx, [eax+esi*1+0x3C]
    ua = c.ecx; ub = 0x10003u;
    c.eax = c.eax + c.esi * 1 + 0x30u;  // 0022177B lea eax, [eax+esi*1+0x30]
    Push(c, c.ebx);  // 0022177F push ebx
    if ((ua & ub) != 0) goto loc_002217C0;  // 00221780 jnz 0x002217C0
    c.ecx = R32(c.eax + 0x34u);  // 00221782 mov ecx, [eax+0x34]
    c.ebx = uint32_t(R8(c.esp + 0x8u));  // 00221785 movzx ebx, byte ptr [esp+0x08]
    c.edx = 0u;  // 0022178A xor edx, edx
    SetLow8(c.edx, (c.ecx == 0x1u) ? 1u : 0u);  // 0022178F setz dl
    if (c.ebx == c.edx) goto loc_002217C0;  // 00221794 jz 0x002217C0
    if (c.ecx == 0x1u) {  // 00221799 jnz 0x002217AE
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x40u)));  // 0022179B mov dl, byte ptr [eax+0x40]
        c.ecx = 0u;  // 0022179E xor ecx, ecx
        SetLow8(c.ecx, ((c.edx & 0xFF) != 0) ? 1u : 0u);  // 002217A2 setnz cl
        c.ecx = c.ecx - 1u;  // 002217A5 dec ecx
        c.ecx = c.ecx & 0x2u;  // 002217A6 and ecx, 0x02
        W32(c.eax + 0x34u, c.ecx);  // 002217A9 mov [eax+0x34], ecx
        goto loc_002217B5;  // 002217AC jmp 0x002217B5
    }
    W32(c.eax + 0x34u, 0x1u);  // 002217AE mov dword ptr [eax+0x34], 0x01
loc_002217B5:
    c.eax = R32(c.eax + 0x34u);  // 002217B5 mov eax, [eax+0x34]
    c.edx = R32(c.esi);  // 002217B8 mov edx, [esi]
    Push(c, c.eax);  // 002217BA push eax
    c.ecx = c.esi;  // 002217BB mov ecx, esi
    CallAt(c, R32(c.edx + 0x40u), 0x002217C0);  // 002217BD call [edx+0x40]
loc_002217C0:
    c.ebx = c.esi;  // 002217C0 mov ebx, esi
    CallAt(c, 0x002214B0, 0x002217C7);  // 002217C2 call 0x002214B0
    c.ebx = Pop(c);  // 002217C7 pop ebx
    return Ret(c, 0x4);  // 002217C8 ret 0x04
}

// CL_SetLiveContext (00221880): (esi the client, eax the value) the context saved and passed to each signed-in user
// (0xD3EE3)
void CL_SetLiveContext(X86Context& c) {
    c.ecx = R32(c.eax);  // 00221880 mov ecx, [eax]
    Push(c, c.ebx);  // 00221882 push ebx
    W32(c.esi + 0x4410u, c.ecx);  // 00221883 mov [esi+0x4410], ecx
    c.edx = R32(c.eax + 0x4u);  // 00221889 mov edx, [eax+0x04]
    Push(c, c.edi);  // 0022188C push edi
    W32(c.esi + 0x4414u, c.edx);  // 0022188D mov [esi+0x4414], edx
    c.edi = 0u;  // 00221893 xor edi, edi
    c.ebx = c.esi + 0x6Cu;  // 00221895 lea ebx, [esi+0x6C]
loc_00221898:
    c.eax = R32(c.ebx - 0x38u);  // 00221898 mov eax, [ebx-0x38]
    c.eax = c.eax | R32(c.ebx - 0x34u);  // 0022189B or eax, [ebx-0x34]
    if (c.eax != 0) {  // 0022189E jz 0x002218BF
        c.ecx = R32(c.esi + 0x4414u);  // 002218A0 mov ecx, [esi+0x4414]
        c.edx = R32(c.esi + 0x4410u);  // 002218A6 mov edx, [esi+0x4410]
        c.eax = R32(c.ebx);  // 002218AC mov eax, [ebx]
        Push(c, 0x0u);  // 002218AE push 0x00
        Push(c, 0x0u);  // 002218B0 push 0x00
        Push(c, c.ecx);  // 002218B2 push ecx
        c.ecx = R32(c.esi + 0x14u);  // 002218B3 mov ecx, [esi+0x14]
        Push(c, c.edx);  // 002218B6 push edx
        Push(c, c.eax);  // 002218B7 push eax
        Push(c, c.edi);  // 002218B8 push edi
        Push(c, c.ecx);  // 002218B9 push ecx
        CallAt(c, 0x000D3EE3, 0x002218BF);  // 002218BA call 0x000D3EE3
    }
    c.edi = c.edi + 1u;  // 002218BF inc edi
    c.ebx = c.ebx + 0xFE8u;  // 002218C0 add ebx, 0xFE8
    if (int32_t(c.edi) < int32_t(0x4u)) goto loc_00221898;  // 002218C9 jl 0x00221898
    c.edi = Pop(c);  // 002218CB pop edi
    c.ebx = Pop(c);  // 002218CC pop ebx
    return Ret(c);  // 002218CD ret
}

// CL_SetUserSlot (00221C90): (eax the client, ecx the user; ret 4) a free 0x48-byte slot from +0x3FD4 taken for the
// user (0x2214B0)
void CL_SetUserSlot(X86Context& c) {
    c.edx = R32(c.ecx);  // 00221C90 mov edx, [ecx]
    Push(c, c.ebx);  // 00221C92 push ebx
    Push(c, c.esi);  // 00221C93 push esi
    c.esi = R32(c.ecx + 0x4u);  // 00221C94 mov esi, [ecx+0x04]
    c.ebx = c.eax;  // 00221C97 mov ebx, eax
    c.eax = 0u;  // 00221C99 xor eax, eax
    c.ecx = c.ebx + 0x3FD4u;  // 00221C9B lea ecx, [ebx+0x3FD4]
loc_00221CA1:
    if (c.edx == R32(c.ecx)) {  // 00221CA3 jnz 0x00221CAA
        if (c.esi == R32(c.ecx + 0x4u)) goto loc_00221CB8;  // 00221CA8 jz 0x00221CB8
    }
    c.eax = c.eax + 1u;  // 00221CAA inc eax
    c.ecx = c.ecx + 0x48u;  // 00221CAB add ecx, 0x48
    if (int32_t(c.eax) < int32_t(0xFu)) goto loc_00221CA1;  // 00221CB1 jl 0x00221CA1
    c.esi = Pop(c);  // 00221CB3 pop esi
    c.ebx = Pop(c);  // 00221CB4 pop ebx
    return Ret(c, 0x4);  // 00221CB5 ret 0x04
loc_00221CB8:
    c.ecx = R32(c.esp + 0xCu);  // 00221CB8 mov ecx, [esp+0x0C]
    c.eax = c.eax + c.eax * 8;  // 00221CBC lea eax, [eax+eax*8]
    W32(c.ebx + c.eax * 8 + 0x4004u, c.ecx);  // 00221CBF mov [ebx+eax*8+0x4004], ecx
    CallAt(c, 0x002214B0, 0x00221CCB);  // 00221CC6 call 0x002214B0
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x4428u)));  // 00221CCB mov al, byte ptr [ebx+0x4428]
    if ((c.eax & 0xFF) != 0) {  // 00221CD3 jz 0x00221CDE
        c.ebx = R32(c.ebx + 0x24u);  // 00221CD5 mov ebx, [ebx+0x24]
        c.edx = R32(c.ebx);  // 00221CD8 mov edx, [ebx]
        Push(c, c.ebx);  // 00221CDA push ebx
        CallAt(c, R32(c.edx + 0x8u), 0x00221CDE);  // 00221CDB call [edx+0x08]
    }
    c.esi = Pop(c);  // 00221CDE pop esi
    c.ebx = Pop(c);  // 00221CDF pop ebx
    return Ret(c, 0x4);  // 00221CE0 ret 0x04
}

// CL_ResetLiveSession (002236F0): (esi the session) stopped (0x2233B0, 0xD35BD twice, 0x222AA0) and its +0x4C method
// called
void CL_ResetLiveSession(X86Context& c) {
    c.eax = c.esi;  // 002236F0 mov eax, esi
    CallAt(c, 0x002233B0, 0x002236F7);  // 002236F2 call 0x002233B0
    c.eax = R32(c.esi + 0x14u);  // 002236F7 mov eax, [esi+0x14]
    Push(c, c.eax);  // 002236FA push eax
    CallAt(c, 0x000D35BD, 0x00223700);  // 002236FB call 0x000D35BD
    c.ecx = R32(c.esi + 0x14u);  // 00223700 mov ecx, [esi+0x14]
    Push(c, c.ecx);  // 00223703 push ecx
    W32(c.esi + 0x4u, 0x0u);  // 00223704 mov dword ptr [esi+0x04], 0x00
    CallAt(c, 0x000D35BD, 0x00223710);  // 0022370B call 0x000D35BD
    c.eax = c.esi;  // 00223710 mov eax, esi
    CallAt(c, 0x00222AA0, 0x00223717);  // 00223712 call 0x00222AA0
    c.edx = R32(c.esi);  // 00223717 mov edx, [esi]
    c.ecx = c.esi;  // 00223719 mov ecx, esi
    CallAt(c, R32(c.edx + 0x4Cu), 0x0022371E);  // 0022371B call [edx+0x4C]
    W32(c.esi + 0xCu, 0x0u);  // 0022371E mov dword ptr [esi+0x0C], 0x00
    return Ret(c);  // 00223725 ret
}

// CL_ShutdownRenderer (002AB730): the renderer's shutdown (0x9284E8) called and its imports cleared
void CL_ShutdownRenderer(X86Context& c) {
    c.eax = R32(0x9284E8u);  // 002AB730 mov eax, [0x009284E8]
    if (c.eax != 0) {  // 002AB737 jz 0x002AB750
        Push(c, c.edi);  // 002AB739 push edi
        Push(c, 0x1u);  // 002AB73A push 0x01
        CallAt(c, c.eax, 0x002AB73E);  // 002AB73C call eax
        c.esp = c.esp + 0x4u;  // 002AB73E add esp, 0x04
        c.ecx = 0x28u;  // 002AB741 mov ecx, 0x28
        c.eax = 0u;  // 002AB746 xor eax, eax
        c.edi = 0x9284E8u;  // 002AB748 mov edi, 0x9284E8
        x86_rep_stos(c, kernel::g_base, 4);  // 002AB74D rep stosd
        c.edi = Pop(c);  // 002AB74F pop edi
    }
    return Ret(c);  // 002AB750 ret
}

// CL_DrawStretchPic (002B2B40): a picture drawn scaled to the screen (0x92BF3C)
void CL_DrawStretchPic(X86Context& c) {
    c.xmm[1].f[0] = float(int32_t(R32(0x92BF3Cu)));  // 002B2B40 cvtsi2ss xmm1, [0x0092BF3C]
    LoadSS(c, 0, R32(0x83EC0Cu));  // 002B2B48 movss xmm0, dword ptr [0x0083EC0C]
    c.xmm[2].f[0] = float(int32_t(R32(0x92BF40u)));  // 002B2B50 cvtsi2ss xmm2, [0x0092BF40]
    Push(c, 0x0u);  // 002B2B58 push 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002B2B5A divss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EC08u));  // 002B2B5E movss xmm1, dword ptr [0x0083EC08]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 002B2B66 divss xmm1, xmm2
    Push(c, c.eax);  // 002B2B6A push eax
    Push(c, c.ecx);  // 002B2B6B push ecx
    c.xmm[2] = c.xmm[0];  // 002B2B6C movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83ED78u));  // 002B2B6F mulss xmm2, [0x0083ED78]
    W32(c.esp, c.xmm[2].u[0]);  // 002B2B77 movss [esp], xmm2
    Push(c, c.ecx);  // 002B2B7C push ecx
    Push(c, c.edx);  // 002B2B7D push edx
    c.xmm[2] = c.xmm[1];  // 002B2B7E movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83ED74u));  // 002B2B81 mulss xmm2, [0x0083ED74]
    Push(c, c.ecx);  // 002B2B89 push ecx
    W32(c.esp, c.xmm[2].u[0]);  // 002B2B8A movss [esp], xmm2
    c.xmm[2].f[0] = float(int32_t(R32(c.esp + 0x20u)));  // 002B2B8F cvtsi2ss xmm2, [esp+0x20]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EBB8u));  // 002B2B95 addss xmm2, [0x0083EBB8]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002B2B9D mulss xmm2, xmm1
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x1Cu)));  // 002B2BA1 cvtsi2ss xmm1, [esp+0x1C]
    Push(c, 0x5u);  // 002B2BA7 push 0x05
    c.esp = c.esp - 0x8u;  // 002B2BA9 sub esp, 0x08
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 002B2BAC movss [esp+0x04], xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002B2BB2 mulss xmm1, xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 002B2BB6 movss [esp], xmm1
    CallAt(c, R32(0x928580u), 0x002B2BC1);  // 002B2BBB call [0x00928580]
    c.esp = c.esp + 0x24u;  // 002B2BC1 add esp, 0x24
    return Ret(c);  // 002B2BC4 ret
}

// CL_DrawStretchPic2 (002B2BD0): a second scaled picture draw
void CL_DrawStretchPic2(X86Context& c) {
    c.xmm[1].f[0] = float(int32_t(R32(0x92BF3Cu)));  // 002B2BD0 cvtsi2ss xmm1, [0x0092BF3C]
    LoadSS(c, 0, R32(0x83EC0Cu));  // 002B2BD8 movss xmm0, dword ptr [0x0083EC0C]
    c.xmm[2].f[0] = float(int32_t(R32(0x92BF40u)));  // 002B2BE0 cvtsi2ss xmm2, [0x0092BF40]
    Push(c, 0x0u);  // 002B2BE8 push 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002B2BEA divss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EC08u));  // 002B2BEE movss xmm1, dword ptr [0x0083EC08]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 002B2BF6 divss xmm1, xmm2
    Push(c, 0x0u);  // 002B2BFA push 0x00
    Push(c, c.ecx);  // 002B2BFC push ecx
    c.xmm[2] = c.xmm[0];  // 002B2BFD movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83ED78u));  // 002B2C00 mulss xmm2, [0x0083ED78]
    W32(c.esp, c.xmm[2].u[0]);  // 002B2C08 movss [esp], xmm2
    Push(c, c.eax);  // 002B2C0D push eax
    Push(c, c.ecx);  // 002B2C0E push ecx
    c.xmm[2] = c.xmm[1];  // 002B2C0F movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83ED74u));  // 002B2C12 mulss xmm2, [0x0083ED74]
    Push(c, c.ecx);  // 002B2C1A push ecx
    W32(c.esp, c.xmm[2].u[0]);  // 002B2C1B movss [esp], xmm2
    c.xmm[2].f[0] = float(int32_t(R32(c.esp + 0x20u)));  // 002B2C20 cvtsi2ss xmm2, [esp+0x20]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EBB8u));  // 002B2C26 addss xmm2, [0x0083EBB8]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002B2C2E mulss xmm2, xmm1
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x1Cu)));  // 002B2C32 cvtsi2ss xmm1, [esp+0x1C]
    Push(c, 0x5u);  // 002B2C38 push 0x05
    c.esp = c.esp - 0x8u;  // 002B2C3A sub esp, 0x08
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 002B2C3D movss [esp+0x04], xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002B2C43 mulss xmm1, xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 002B2C47 movss [esp], xmm1
    CallAt(c, R32(0x928578u), 0x002B2C52);  // 002B2C4C call [0x00928578]
    c.esp = c.esp + 0x24u;  // 002B2C52 add esp, 0x24
    return Ret(c);  // 002B2C55 ret
}

// CL_DrawScreenRect (002B2D30): a rectangle drawn scaled to the screen
void CL_DrawScreenRect(X86Context& c) {
    c.xmm[1].f[0] = float(int32_t(R32(0x92BF40u)));  // 002B2D30 cvtsi2ss xmm1, [0x0092BF40]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EC10u));  // 002B2D38 mulss xmm1, [0x0083EC10]
    c.xmm[0].f[0] = float(int32_t(R32(0x92BF3Cu)));  // 002B2D40 cvtsi2ss xmm0, [0x0092BF3C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC14u));  // 002B2D48 mulss xmm0, [0x0083EC14]
    Push(c, c.eax);  // 002B2D50 push eax
    Push(c, 0x3F800000u);  // 002B2D51 push 0x3F800000
    Push(c, 0x3F800000u);  // 002B2D56 push 0x3F800000
    Push(c, 0x0u);  // 002B2D5B push 0x00
    Push(c, 0x0u);  // 002B2D5D push 0x00
    c.esp = c.esp - 0x10u;  // 002B2D5F sub esp, 0x10
    c.xmm[2] = c.xmm[1];  // 002B2D62 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x34u));  // 002B2D65 mulss xmm2, [esp+0x34]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x2Cu));  // 002B2D6B mulss xmm1, [esp+0x2C]
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 002B2D71 movss [esp+0x0C], xmm2
    c.xmm[2] = c.xmm[0];  // 002B2D77 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x30u));  // 002B2D7A mulss xmm2, [esp+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 002B2D80 mulss xmm0, [esp+0x28]
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 002B2D86 movss [esp+0x08], xmm2
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002B2D8C movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 002B2D92 movss [esp], xmm0
    CallAt(c, R32(0x928530u), 0x002B2D9D);  // 002B2D97 call [0x00928530]
    c.esp = c.esp + 0x24u;  // 002B2D9D add esp, 0x24
    return Ret(c);  // 002B2DA0 ret
}

// CL_DrawScreenRectColor (002B2DB0): a coloured rectangle drawn scaled to the screen
void CL_DrawScreenRectColor(X86Context& c) {
    Push(c, c.eax);  // 002B2DB0 push eax
    CallAt(c, R32(0x92852Cu), 0x002B2DB7);  // 002B2DB1 call [0x0092852C]
    c.ecx = R32(0x92BF58u);  // 002B2DB7 mov ecx, [0x0092BF58]
    c.xmm[1].f[0] = float(int32_t(R32(0x92BF40u)));  // 002B2DBD cvtsi2ss xmm1, [0x0092BF40]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EC10u));  // 002B2DC5 mulss xmm1, [0x0083EC10]
    c.xmm[0].f[0] = float(int32_t(R32(0x92BF3Cu)));  // 002B2DCD cvtsi2ss xmm0, [0x0092BF3C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC14u));  // 002B2DD5 mulss xmm0, [0x0083EC14]
    c.esp = c.esp + 0x4u;  // 002B2DDD add esp, 0x04
    Push(c, c.ecx);  // 002B2DE0 push ecx
    Push(c, 0x0u);  // 002B2DE1 push 0x00
    Push(c, 0x0u);  // 002B2DE3 push 0x00
    Push(c, 0x0u);  // 002B2DE5 push 0x00
    Push(c, 0x0u);  // 002B2DE7 push 0x00
    c.esp = c.esp - 0x10u;  // 002B2DE9 sub esp, 0x10
    c.xmm[2] = c.xmm[1];  // 002B2DEC movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x34u));  // 002B2DEF mulss xmm2, [esp+0x34]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x2Cu));  // 002B2DF5 mulss xmm1, [esp+0x2C]
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 002B2DFB movss [esp+0x0C], xmm2
    c.xmm[2] = c.xmm[0];  // 002B2E01 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x30u));  // 002B2E04 mulss xmm2, [esp+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 002B2E0A mulss xmm0, [esp+0x28]
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 002B2E10 movss [esp+0x08], xmm2
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002B2E16 movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 002B2E1C movss [esp], xmm0
    CallAt(c, R32(0x928530u), 0x002B2E27);  // 002B2E21 call [0x00928530]
    Push(c, 0x0u);  // 002B2E27 push 0x00
    CallAt(c, R32(0x92852Cu), 0x002B2E2F);  // 002B2E29 call [0x0092852C]
    c.esp = c.esp + 0x28u;  // 002B2E2F add esp, 0x28
    return Ret(c);  // 002B2E32 ret
}

// CL_FreeBindings (002B3340): the 256 key bindings (0x93425C) freed and cleared
void CL_FreeBindings(X86Context& c) {
    Push(c, c.esi);  // 002B3340 push esi
    c.esi = 0u;  // 002B3341 xor esi, esi
loc_002B3343:
    c.eax = R32(c.esi + 0x93425Cu);  // 002B3343 mov eax, [esi+0x93425C]
    if (c.eax != 0) {  // 002B334B jz 0x002B3360
        Push(c, c.eax);  // 002B334D push eax
        CallAt(c, 0x000428D0, 0x002B3353);  // 002B334E call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002B3353 add esp, 0x04
        W32(c.esi + 0x93425Cu, 0x0u);  // 002B3356 mov dword ptr [esi+0x93425C], 0x00
    }
    c.esi = c.esi + 0x8u;  // 002B3360 add esi, 0x08
    if (c.esi < 0x800u) goto loc_002B3343;  // 002B3369 jb 0x002B3343
    c.esi = Pop(c);  // 002B336B pop esi
    return Ret(c);  // 002B336C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00221100) { decomp::CL_CallMenuMethod3C(ctx); }
DECOMP_FUNC(00221760) { decomp::CL_UpdateControllerState(ctx); }
DECOMP_FUNC(00221880) { decomp::CL_SetLiveContext(ctx); }
DECOMP_FUNC(00221C90) { decomp::CL_SetUserSlot(ctx); }
DECOMP_FUNC(002236F0) { decomp::CL_ResetLiveSession(ctx); }
DECOMP_FUNC(002AB730) { decomp::CL_ShutdownRenderer(ctx); }
DECOMP_FUNC(002B2B40) { decomp::CL_DrawStretchPic(ctx); }
DECOMP_FUNC(002B2BD0) { decomp::CL_DrawStretchPic2(ctx); }
DECOMP_FUNC(002B2D30) { decomp::CL_DrawScreenRect(ctx); }
DECOMP_FUNC(002B2DB0) { decomp::CL_DrawScreenRectColor(ctx); }
DECOMP_FUNC(002B3340) { decomp::CL_FreeBindings(ctx); }
