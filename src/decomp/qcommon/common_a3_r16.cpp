// qcommon / common, agent 3 round 16: small functions (0x248D90, 0x293CE0, 0x295290, 0x295F00, 0x295FF0).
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

// Com_ShutdownThunk (00248D90): a tail call of 0x6BB40
void Com_ShutdownThunk(X86Context& c) {
    goto loc_00248D90;
loc_0006BB40:
    return Ret(c);  // 0006BB40 ret
loc_00248D90:
    goto loc_0006BB40;  // 00248D90 jmp 0x0006BB40
}

// Com_HashString (00293CE0): (eax the string, the length) the game's string hash folded by 10 bits
void Com_HashString(X86Context& c) {
    Push(c, c.esi);  // 00293CE0 push esi
    c.esi = 0u;  // 00293CE1 xor esi, esi
    c.ecx = 0u;  // 00293CE3 xor ecx, ecx
    if (int32_t(c.ebx) <= 0) goto loc_00293D0B;  // 00293CE7 jle 0x00293D0B
    Push(c, c.edi);  // 00293CE9 push edi
    c.edi = 0x77u;  // 00293CEA mov edi, 0x77
    c.edi = c.edi - c.eax;  // 00293CEF sub edi, eax
    Push(c, c.ebp);  // 00293CF1 push ebp
loc_00293CF2:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 00293CF2 mov dl, byte ptr [eax]
    if ((c.edx & 0xFF) != 0) {  // 00293CF6 jz 0x00293D09
        c.edx = uint32_t(int32_t(int8_t((c.edx & 0xFF))));  // 00293CF8 movsx edx, dl
        c.ebp = c.edi + c.eax * 1;  // 00293CFB lea ebp, [edi+eax*1]
        c.ebp = uint32_t(uint32_t(c.ebp) * uint32_t(c.edx));  // 00293CFE imul ebp, edx
        c.esi = c.esi + c.ebp;  // 00293D01 add esi, ebp
        c.ecx = c.ecx + 1u;  // 00293D03 inc ecx
        c.eax = c.eax + 1u;  // 00293D04 inc eax
        if (int32_t(c.ecx) < int32_t(c.ebx)) goto loc_00293CF2;  // 00293D07 jl 0x00293CF2
    }
    c.ebp = Pop(c);  // 00293D09 pop ebp
    c.edi = Pop(c);  // 00293D0A pop edi
loc_00293D0B:
    c.eax = c.esi;  // 00293D0B mov eax, esi
    c.eax = uint32_t(int32_t(c.eax) >> 10u);  // 00293D0D sar eax, 0x0A
    c.eax = c.eax ^ c.esi;  // 00293D10 xor eax, esi
    c.eax = uint32_t(int32_t(c.eax) >> 10u);  // 00293D12 sar eax, 0x0A
    c.eax = c.eax ^ c.esi;  // 00293D15 xor eax, esi
    c.esi = Pop(c);  // 00293D17 pop esi
    return Ret(c);  // 00293D18 ret
}

// MatrixMultiply33 (00295290): (eax, ecx the matrices, edx the out) a 3x3 matrix product
void MatrixMultiply33(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx));  // 00295290 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax));  // 00295294 mulss xmm0, [eax]
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 00295298 movss xmm1, dword ptr [ecx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0xCu));  // 0029529D mulss xmm1, [eax+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002952A2 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002952A6 movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 002952AB mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002952B0 addss xmm0, xmm1
    W32(c.edx, c.xmm[0].u[0]);  // 002952B4 movss [edx], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x14u));  // 002952B8 movss xmm0, dword ptr [ecx+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0xCu));  // 002952BD mulss xmm0, [eax+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x10u));  // 002952C2 movss xmm1, dword ptr [ecx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 002952C7 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002952CB addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x18u));  // 002952CF movss xmm1, dword ptr [ecx+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x18u));  // 002952D4 mulss xmm1, [eax+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002952D9 addss xmm0, xmm1
    W32(c.edx + 0xCu, c.xmm[0].u[0]);  // 002952DD movss [edx+0x0C], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 002952E2 movss xmm0, dword ptr [ecx+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0xCu));  // 002952E7 mulss xmm0, [eax+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x20u));  // 002952EC movss xmm1, dword ptr [ecx+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 002952F1 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002952F5 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x28u));  // 002952F9 movss xmm1, dword ptr [ecx+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x18u));  // 002952FE mulss xmm1, [eax+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295303 addss xmm0, xmm1
    W32(c.edx + 0x18u, c.xmm[0].u[0]);  // 00295307 movss [edx+0x18], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 0029530C movss xmm0, dword ptr [ecx+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x10u));  // 00295311 mulss xmm0, [eax+0x10]
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 00295316 movss xmm1, dword ptr [eax+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 0029531B mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295320 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00295324 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx));  // 00295329 mulss xmm1, [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029532D addss xmm0, xmm1
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 00295331 movss [edx+0x04], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x18u));  // 00295336 movss xmm0, dword ptr [ecx+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x1Cu));  // 0029533B mulss xmm0, [eax+0x1C]
    LoadSS(c, 1, R32(c.ecx + 0x14u));  // 00295340 movss xmm1, dword ptr [ecx+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x10u));  // 00295345 mulss xmm1, [eax+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029534A addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x10u));  // 0029534E movss xmm1, dword ptr [ecx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00295353 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295358 addss xmm0, xmm1
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 0029535C movss [edx+0x10], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x28u));  // 00295361 movss xmm0, dword ptr [ecx+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x1Cu));  // 00295366 mulss xmm0, [eax+0x1C]
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 0029536B movss xmm1, dword ptr [ecx+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x10u));  // 00295370 mulss xmm1, [eax+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295375 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x20u));  // 00295379 movss xmm1, dword ptr [ecx+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 0029537E mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295383 addss xmm0, xmm1
    W32(c.edx + 0x1Cu, c.xmm[0].u[0]);  // 00295387 movss [edx+0x1C], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 0029538C movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 00295390 mulss xmm0, [eax+0x08]
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 00295395 movss xmm1, dword ptr [ecx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x14u));  // 0029539A mulss xmm1, [eax+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029539F addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x20u));  // 002953A3 movss xmm1, dword ptr [eax+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 002953A8 mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002953AD addss xmm0, xmm1
    W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 002953B1 movss [edx+0x08], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x18u));  // 002953B6 movss xmm0, dword ptr [ecx+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x20u));  // 002953BB mulss xmm0, [eax+0x20]
    LoadSS(c, 1, R32(c.ecx + 0x14u));  // 002953C0 movss xmm1, dword ptr [ecx+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x14u));  // 002953C5 mulss xmm1, [eax+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002953CA addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x10u));  // 002953CE movss xmm1, dword ptr [ecx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 002953D3 mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002953D8 addss xmm0, xmm1
    W32(c.edx + 0x14u, c.xmm[0].u[0]);  // 002953DC movss [edx+0x14], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x28u));  // 002953E1 movss xmm0, dword ptr [ecx+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x20u));  // 002953E6 mulss xmm0, [eax+0x20]
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 002953EB movss xmm1, dword ptr [ecx+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x14u));  // 002953F0 mulss xmm1, [eax+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002953F5 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x20u));  // 002953F9 movss xmm1, dword ptr [ecx+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 002953FE mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295403 addss xmm0, xmm1
    W32(c.edx + 0x20u, c.xmm[0].u[0]);  // 00295407 movss [edx+0x20], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x34u));  // 0029540C movss xmm0, dword ptr [ecx+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0xCu));  // 00295411 mulss xmm0, [eax+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x30u));  // 00295416 movss xmm1, dword ptr [ecx+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 0029541B mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029541F addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x38u));  // 00295423 movss xmm1, dword ptr [ecx+0x38]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x18u));  // 00295428 mulss xmm1, [eax+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029542D addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x24u));  // 00295431 addss xmm0, [eax+0x24]
    W32(c.edx + 0x24u, c.xmm[0].u[0]);  // 00295436 movss [edx+0x24], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x38u));  // 0029543B movss xmm0, dword ptr [ecx+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x1Cu));  // 00295440 mulss xmm0, [eax+0x1C]
    LoadSS(c, 1, R32(c.ecx + 0x34u));  // 00295445 movss xmm1, dword ptr [ecx+0x34]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x10u));  // 0029544A mulss xmm1, [eax+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029544F addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x30u));  // 00295453 movss xmm1, dword ptr [ecx+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00295458 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029545D addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x28u));  // 00295461 addss xmm0, [eax+0x28]
    W32(c.edx + 0x28u, c.xmm[0].u[0]);  // 00295466 movss [edx+0x28], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x38u));  // 0029546B movss xmm0, dword ptr [ecx+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x20u));  // 00295470 mulss xmm0, [eax+0x20]
    LoadSS(c, 1, R32(c.ecx + 0x34u));  // 00295475 movss xmm1, dword ptr [ecx+0x34]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x14u));  // 0029547A mulss xmm1, [eax+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029547F addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x30u));  // 00295483 movss xmm1, dword ptr [ecx+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 00295488 mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029548D addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x2Cu));  // 00295491 addss xmm0, [eax+0x2C]
    W32(c.edx + 0x2Cu, c.xmm[0].u[0]);  // 00295496 movss [edx+0x2C], xmm0
    return Ret(c);  // 0029549B ret
}

// Com_BackslashPath (00295F00): (eax the path) its forward slashes made backslashes
void Com_BackslashPath(X86Context& c) {
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00295F1C;  // 00295F03 jz 0x00295F1C
loc_00295F05:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00295F05 mov cl, byte ptr [eax]
    if ((c.ecx & 0xFF) != 0x2Fu) {  // 00295F0A jz 0x00295F11
        if ((c.ecx & 0xFF) != 0x5Cu) goto loc_00295F14;  // 00295F0F jnz 0x00295F14
    }
    W8(c.eax, uint8_t(0x5Cu));  // 00295F11 mov byte ptr [eax], 0x5C
loc_00295F14:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 00295F14 mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 00295F17 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00295F05;  // 00295F1A jnz 0x00295F05
loc_00295F1C:
    return Ret(c);  // 00295F1C ret
}

// Com_HasAllocOfSize (00295FF0): (the size) 1 when a block of the list at 0x95F578 has it at +0xC
void Com_HasAllocOfSize(X86Context& c) {
    c.eax = R32(0x95F578u);  // 00295FF0 mov eax, [0x0095F578]
    if (c.eax == 0) goto loc_00296012;  // 00295FF7 jz 0x00296012
    c.esp = c.esp;  // 00295FF9 lea esp, [esp]
loc_00296000:
    c.edx = R32(c.eax + 0xCu);  // 00296000 mov edx, [eax+0x0C]
    if (c.edx != 0) {  // 00296005 jz 0x0029600C
        if (R32(c.eax + 0x10u) == c.ecx) goto loc_00296015;  // 0029600A jz 0x00296015
    }
    c.eax = R32(c.eax);  // 0029600C mov eax, [eax]
    if (c.eax != 0) goto loc_00296000;  // 00296010 jnz 0x00296000
loc_00296012:
    c.eax = 0u;  // 00296012 xor eax, eax
    return Ret(c);  // 00296014 ret
loc_00296015:
    c.eax = 0x1u;  // 00296015 mov eax, 0x01
    return Ret(c);  // 0029601A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00248D90) { decomp::Com_ShutdownThunk(ctx); }
DECOMP_FUNC(00293CE0) { decomp::Com_HashString(ctx); }
DECOMP_FUNC(00295290) { decomp::MatrixMultiply33(ctx); }
DECOMP_FUNC(00295F00) { decomp::Com_BackslashPath(ctx); }
DECOMP_FUNC(00295FF0) { decomp::Com_HasAllocOfSize(ctx); }
