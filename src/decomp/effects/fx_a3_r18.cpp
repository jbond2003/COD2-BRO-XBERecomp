// effects / fx, agent 3 round 18: small functions (0x234BC0, 0x236C40, 0x23B9C0, 0x29B2C0).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// FX_CallImport18 (00234BC0): (eax, ecx; one argument) the import at 0x928518 called
void FX_CallImport18(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 00234BC0 mov edx, [esp+0x04]
    Push(c, c.eax);  // 00234BC4 push eax
    Push(c, c.ecx);  // 00234BC5 push ecx
    Push(c, c.edx);  // 00234BC6 push edx
    CallAt(c, R32(0x928518u), 0x00234BCD);  // 00234BC7 call [0x00928518]
    c.esp = c.esp + 0xCu;  // 00234BCD add esp, 0x0C
    return Ret(c);  // 00234BD0 ret
}

// FX_CountActiveSystems (00236C40): the systems of 0x909908 of kind 2 handled (0x42460), their count returned
void FX_CountActiveSystems(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x909908u);  // 00236C40 mov ecx, [0x00909908]
    Push(c, c.edi);  // 00236C46 push edi
    c.edi = R32(c.ecx);  // 00236C47 mov edi, [ecx]
    if (int32_t(c.edi) <= 0) goto loc_00236C74;  // 00236C4B jle 0x00236C74
    Push(c, c.ebx);  // 00236C4D push ebx
    Push(c, c.esi);  // 00236C4E push esi
    c.esi = 0u;  // 00236C4F xor esi, esi
    c.ebx = c.edi;  // 00236C51 mov ebx, edi
loc_00236C53:
    c.eax = R32(c.ecx + 0x4u);  // 00236C53 mov eax, [ecx+0x04]
    c.eax = R32(c.eax + c.esi * 1);  // 00236C56 mov eax, [eax+esi*1]
    ua = c.eax; ub = 0x2u;
    c.eax = c.eax - 0x2u;  // 00236C59 sub eax, 0x02
    if (ua == ub) {  // 00236C5C jnz 0x00236C69
        CallAt(c, 0x00042460, 0x00236C63);  // 00236C5E call 0x00042460
        c.ecx = R32(0x909908u);  // 00236C63 mov ecx, [0x00909908]
    }
    c.esi = c.esi + 0x104u;  // 00236C69 add esi, 0x104
    c.ebx = c.ebx - 1u;  // 00236C6F dec ebx
    if (c.ebx != 0) goto loc_00236C53;  // 00236C70 jnz 0x00236C53
    c.esi = Pop(c);  // 00236C72 pop esi
    c.ebx = Pop(c);  // 00236C73 pop ebx
loc_00236C74:
    c.eax = c.edi;  // 00236C74 mov eax, edi
    W32(c.ecx, 0x0u);  // 00236C76 mov dword ptr [ecx], 0x00
    c.edi = Pop(c);  // 00236C7C pop edi
    return Ret(c);  // 00236C7D ret
}

// FX_GetFrameOrigin (0023B9C0): (ebx the out, ecx the frame) the frame's origin and rotation, or the identity
void FX_GetFrameOrigin(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 0023B9C0 sub esp, 0x10
    if (c.ecx == 0) {  // 0023B9C5 jnz 0x0023B9E9
        LoadSS(c, 0, R32(0x83EB20u));  // 0023B9C7 movss xmm0, dword ptr [0x0083EB20]
        c.eax = 0u;  // 0023B9CF xor eax, eax
        c.ecx = c.ebx;  // 0023B9D1 mov ecx, ebx
        W32(c.ecx, c.eax);  // 0023B9D3 mov [ecx], eax
        W32(c.ecx + 0x4u, c.eax);  // 0023B9D5 mov [ecx+0x04], eax
        W32(c.ecx + 0x8u, c.eax);  // 0023B9D8 mov [ecx+0x08], eax
        W32(c.ecx + 0xCu, c.eax);  // 0023B9DB mov [ecx+0x0C], eax
        W32(c.ecx + 0x10u, c.eax);  // 0023B9DE mov [ecx+0x10], eax
        W32(c.ebx, c.xmm[0].u[0]);  // 0023B9E1 movss [ebx], xmm0
        c.esp = c.esp + 0x10u;  // 0023B9E5 add esp, 0x10
        return Ret(c);  // 0023B9E8 ret
    }
    c.eax = R32(c.ecx);  // 0023B9E9 mov eax, [ecx]
    ua = c.eax; ub = 0x14u;
    Push(c, c.esi);  // 0023B9EE push esi
    Push(c, c.edi);  // 0023B9EF push edi
    if (int32_t(ua) >= int32_t(ub)) {  // 0023B9F0 jl 0x0023BA13
        c.edx = uint32_t(R16(c.ecx + 0x44u));  // 0023B9F2 movzx edx, word ptr [ecx+0x44]
        c.esi = R32(c.ecx + 0x3Cu);  // 0023B9F6 mov esi, [ecx+0x3C]
        c.eax = uint32_t(R16(c.ecx + 0x48u));  // 0023B9F9 movzx eax, word ptr [ecx+0x48]
        c.ecx = uint32_t(R16(c.ecx + 0x46u));  // 0023B9FD movzx ecx, word ptr [ecx+0x46]
        c.eax = c.eax - c.edx;  // 0023BA01 sub eax, edx
        c.ecx = c.ecx - c.edx;  // 0023BA03 sub ecx, edx
        c.eax = c.eax + c.eax * 2;  // 0023BA05 lea eax, [eax+eax*2]
        c.ecx = c.ecx + c.ecx * 2;  // 0023BA08 lea ecx, [ecx+ecx*2]
        c.eax = c.esi + c.eax * 4;  // 0023BA0B lea eax, [esi+eax*4]
        c.ecx = c.esi + c.ecx * 4;  // 0023BA0E lea ecx, [esi+ecx*4]
        goto loc_0023BA21;  // 0023BA11 jmp 0x0023BA21
    }
    if (c.eax != 0x2u) goto loc_0023BA5B;  // 0023BA16 jnz 0x0023BA5B
    c.esi = R32(c.ecx + 0xCu);  // 0023BA18 mov esi, [ecx+0x0C]
    c.eax = c.esi + 0x40u;  // 0023BA1B lea eax, [esi+0x40]
    c.ecx = c.esi + 0x20u;  // 0023BA1E lea ecx, [esi+0x20]
loc_0023BA21:
    c.edi = c.esp + 0x8u;  // 0023BA21 lea edi, [esp+0x08]
    CallAt(c, 0x00299D50, 0x0023BA2A);  // 0023BA25 call 0x00299D50
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0023BA2A movss xmm0, dword ptr [esp+0x08]
    W32(c.ebx, c.xmm[0].u[0]);  // 0023BA30 movss [ebx], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0023BA34 movss xmm0, dword ptr [esp+0x0C]
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 0023BA3A movss [ebx+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0023BA3F movss xmm0, dword ptr [esp+0x10]
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 0023BA45 movss [ebx+0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0023BA4A movss xmm0, dword ptr [esp+0x14]
    c.edi = Pop(c);  // 0023BA50 pop edi
    W32(c.ebx + 0xCu, c.xmm[0].u[0]);  // 0023BA51 movss [ebx+0x0C], xmm0
    c.esi = Pop(c);  // 0023BA56 pop esi
    c.esp = c.esp + 0x10u;  // 0023BA57 add esp, 0x10
    return Ret(c);  // 0023BA5A ret
loc_0023BA5B:
    LoadSS(c, 0, R32(0x83EB20u));  // 0023BA5B movss xmm0, dword ptr [0x0083EB20]
    c.edx = 0u;  // 0023BA63 xor edx, edx
    c.eax = c.ebx;  // 0023BA65 mov eax, ebx
    W32(c.eax, c.edx);  // 0023BA67 mov [eax], edx
    W32(c.eax + 0x4u, c.edx);  // 0023BA69 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.edx);  // 0023BA6C mov [eax+0x08], edx
    W32(c.eax + 0xCu, c.edx);  // 0023BA6F mov [eax+0x0C], edx
    c.edi = Pop(c);  // 0023BA72 pop edi
    W32(c.eax + 0x10u, c.edx);  // 0023BA73 mov [eax+0x10], edx
    W32(c.ebx, c.xmm[0].u[0]);  // 0023BA76 movss [ebx], xmm0
    c.esi = Pop(c);  // 0023BA7A pop esi
    c.esp = c.esp + 0x10u;  // 0023BA7B add esp, 0x10
    return Ret(c);  // 0023BA7E ret
}

// FX_FreeEffects (0029B2C0): (esi the list) its effects freed (0x296D10, 0x44910)
void FX_FreeEffects(X86Context& c) {
    c.eax = R32(c.esi);  // 0029B2C0 mov eax, [esi]
    Push(c, c.ebp);  // 0029B2C2 push ebp
    c.ebp = 0u;  // 0029B2C3 xor ebp, ebp
    if (int32_t(c.eax) == 0) goto loc_0029B30D;  // 0029B2C7 jbe 0x0029B30D
    Push(c, c.ebx);  // 0029B2C9 push ebx
    Push(c, c.edi);  // 0029B2CA push edi
    c.ebx = c.esi + 0x4u;  // 0029B2CB lea ebx, [esi+0x04]
    c.edi = c.edi;  // 0029B2CE mov edi, edi
loc_0029B2D0:
    c.edi = R32(c.ebx);  // 0029B2D0 mov edi, [ebx]
    c.eax = R32(c.esp + 0x10u);  // 0029B2D2 mov eax, [esp+0x10]
    if (R32(c.edi + 0x44u) == c.eax) {  // 0029B2D9 jnz 0x0029B303
        if (c.edi != 0) {  // 0029B2DD jz 0x0029B2F1
            Push(c, c.edi);  // 0029B2DF push edi
            CallAt(c, 0x00296D10, 0x0029B2E5);  // 0029B2E0 call 0x00296D10
            c.ecx = R32(0x95F5BCu);  // 0029B2E5 mov ecx, [0x0095F5BC]
            Push(c, c.edi);  // 0029B2EB push edi
            CallAt(c, 0x00044910, 0x0029B2F1);  // 0029B2EC call 0x00044910
        }
        c.ecx = R32(c.esi);  // 0029B2F1 mov ecx, [esi]
        c.edx = R32(c.esi + c.ecx * 4);  // 0029B2F3 mov edx, [esi+ecx*4]
        W32(c.ebx, c.edx);  // 0029B2F6 mov [ebx], edx
        c.eax = R32(c.esi);  // 0029B2F8 mov eax, [esi]
        if (c.eax == 0) goto loc_0029B307;  // 0029B2FC jz 0x0029B307
        c.eax = c.eax - 1u;  // 0029B2FE dec eax
        W32(c.esi, c.eax);  // 0029B2FF mov [esi], eax
        goto loc_0029B307;  // 0029B301 jmp 0x0029B307
    }
    c.ebp = c.ebp + 1u;  // 0029B303 inc ebp
    c.ebx = c.ebx + 0x4u;  // 0029B304 add ebx, 0x04
loc_0029B307:
    if (c.ebp < R32(c.esi)) goto loc_0029B2D0;  // 0029B309 jb 0x0029B2D0
    c.edi = Pop(c);  // 0029B30B pop edi
    c.ebx = Pop(c);  // 0029B30C pop ebx
loc_0029B30D:
    c.ebp = Pop(c);  // 0029B30D pop ebp
    return Ret(c, 0x4);  // 0029B30E ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00234BC0) { decomp::FX_CallImport18(ctx); }
DECOMP_FUNC(00236C40) { decomp::FX_CountActiveSystems(ctx); }
DECOMP_FUNC(0023B9C0) { decomp::FX_GetFrameOrigin(ctx); }
DECOMP_FUNC(0029B2C0) { decomp::FX_FreeEffects(ctx); }
