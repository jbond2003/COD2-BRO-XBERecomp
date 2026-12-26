// script / g_script, agent 3 round 22: small functions (0x3198B0, 0x324710).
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

// Scr_MeterUpdate (003198B0): (ecx the meter; ret 8) its three slots faded toward shown or hidden
void Scr_MeterUpdate(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 003198B0 movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 2, R32(0x83EB58u));  // 003198B6 movss xmm2, dword ptr [0x0083EB58]
    LoadSS(c, 3, R32(0x83EB80u));  // 003198BE movss xmm3, dword ptr [0x0083EB80]
    Push(c, c.ebx);  // 003198C6 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 003198C7 mov bl, byte ptr [esp+0x08]
    Push(c, c.ebp);  // 003198CB push ebp
    Push(c, c.esi);  // 003198CC push esi
    Push(c, c.edi);  // 003198CD push edi
    c.edi = c.ecx + 0xCu;  // 003198CE lea edi, [ecx+0x0C]
    c.ebp = 0x3u;  // 003198D1 mov ebp, 0x03
loc_003198D6:
    ua = (c.ebx & 0xFF);
    c.edx = R32(c.edi - 0x4u);  // 003198D8 mov edx, [edi-0x04]
    c.xmm[1] = c.xmm[2];  // 003198DB movaps xmm1, xmm2
    if (ua == 0) {  // 003198DE jnz 0x003198E3
        c.xmm[1] = c.xmm[3];  // 003198E0 movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 003198E3 mov eax, [edx+0x28]
    c.esi = 0u;  // 003198E6 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_00319956;  // 003198EA jbe 0x00319956
    c.esp = c.esp;  // 003198EC lea esp, [esp]
loc_003198F0:
    c.eax = R32(c.edx + 0x20u);  // 003198F0 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.esi * 4);  // 003198F3 mov eax, [eax+esi*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 003198F6 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003198FB subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 003198FF mulss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00319903 addss xmm4, xmm0
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 00319907 movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 0031990C movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00319911 subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00319915 mulss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00319919 addss xmm4, xmm0
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 0031991D movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 00319922 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00319927 subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0031992B mulss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0031992F addss xmm4, xmm0
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 00319933 movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 00319938 movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0031993D subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00319941 mulss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00319945 addss xmm4, xmm0
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 00319949 movss [eax+0x7C], xmm4
    c.eax = R32(c.edx + 0x28u);  // 0031994E mov eax, [edx+0x28]
    c.esi = c.esi + 1u;  // 00319951 inc esi
    if (c.esi < c.eax) goto loc_003198F0;  // 00319954 jb 0x003198F0
loc_00319956:
    ua = (c.ebx & 0xFF);
    LoadSS(c, 4, R32(c.edx + 0x14u));  // 00319958 movss xmm4, dword ptr [edx+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0031995D subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00319961 mulss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00319965 addss xmm4, xmm0
    W32(c.edx + 0x14u, c.xmm[4].u[0]);  // 00319969 movss [edx+0x14], xmm4
    c.edx = R32(c.edi);  // 0031996E mov edx, [edi]
    c.xmm[1] = c.xmm[2];  // 00319970 movaps xmm1, xmm2
    if (ua == 0) {  // 00319973 jnz 0x00319978
        c.xmm[1] = c.xmm[3];  // 00319975 movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 00319978 mov eax, [edx+0x28]
    c.esi = 0u;  // 0031997B xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_003199E7;  // 0031997F jbe 0x003199E7
loc_00319981:
    c.eax = R32(c.edx + 0x20u);  // 00319981 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.esi * 4);  // 00319984 mov eax, [eax+esi*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 00319987 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0031998C subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00319990 mulss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00319994 addss xmm4, xmm0
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 00319998 movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 0031999D movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003199A2 subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 003199A6 mulss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 003199AA addss xmm4, xmm0
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 003199AE movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 003199B3 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003199B8 subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 003199BC mulss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 003199C0 addss xmm4, xmm0
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 003199C4 movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 003199C9 movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003199CE subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 003199D2 mulss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 003199D6 addss xmm4, xmm0
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 003199DA movss [eax+0x7C], xmm4
    c.eax = R32(c.edx + 0x28u);  // 003199DF mov eax, [edx+0x28]
    c.esi = c.esi + 1u;  // 003199E2 inc esi
    if (c.esi < c.eax) goto loc_00319981;  // 003199E5 jb 0x00319981
loc_003199E7:
    LoadSS(c, 4, R32(c.edx + 0x14u));  // 003199E7 movss xmm4, dword ptr [edx+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003199EC subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 003199F0 mulss xmm4, xmm1
    c.edi = c.edi + 0x8u;  // 003199F4 add edi, 0x08
    c.ebp = c.ebp - 1u;  // 003199F7 dec ebp
    ua = c.ebp;
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 003199F8 addss xmm4, xmm0
    W32(c.edx + 0x14u, c.xmm[4].u[0]);  // 003199FC movss [edx+0x14], xmm4
    if (ua != 0) goto loc_003198D6;  // 00319A01 jnz 0x003198D6
    c.edx = R32(c.ecx + 0x20u);  // 00319A07 mov edx, [ecx+0x20]
    c.edi = Pop(c);  // 00319A0A pop edi
    c.esi = Pop(c);  // 00319A0B pop esi
    c.ebp = Pop(c);  // 00319A0C pop ebp
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 00319A0F pop ebx
    c.xmm[1] = c.xmm[2];  // 00319A10 movaps xmm1, xmm2
    if (ua == 0) {  // 00319A13 jnz 0x00319A18
        c.xmm[1] = c.xmm[3];  // 00319A15 movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 00319A18 mov eax, [edx+0x28]
    c.ecx = 0u;  // 00319A1B xor ecx, ecx
    if (int32_t(c.eax) == 0) goto loc_00319A87;  // 00319A1F jbe 0x00319A87
loc_00319A21:
    c.eax = R32(c.edx + 0x20u);  // 00319A21 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.ecx * 4);  // 00319A24 mov eax, [eax+ecx*4]
    LoadSS(c, 2, R32(c.eax + 0x40u));  // 00319A27 movss xmm2, dword ptr [eax+0x40]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00319A2C subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00319A30 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00319A34 addss xmm2, xmm0
    W32(c.eax + 0x40u, c.xmm[2].u[0]);  // 00319A38 movss [eax+0x40], xmm2
    LoadSS(c, 2, R32(c.eax + 0x54u));  // 00319A3D movss xmm2, dword ptr [eax+0x54]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00319A42 subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00319A46 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00319A4A addss xmm2, xmm0
    W32(c.eax + 0x54u, c.xmm[2].u[0]);  // 00319A4E movss [eax+0x54], xmm2
    LoadSS(c, 2, R32(c.eax + 0x68u));  // 00319A53 movss xmm2, dword ptr [eax+0x68]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00319A58 subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00319A5C mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00319A60 addss xmm2, xmm0
    W32(c.eax + 0x68u, c.xmm[2].u[0]);  // 00319A64 movss [eax+0x68], xmm2
    LoadSS(c, 2, R32(c.eax + 0x7Cu));  // 00319A69 movss xmm2, dword ptr [eax+0x7C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00319A6E subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00319A72 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00319A76 addss xmm2, xmm0
    W32(c.eax + 0x7Cu, c.xmm[2].u[0]);  // 00319A7A movss [eax+0x7C], xmm2
    c.eax = R32(c.edx + 0x28u);  // 00319A7F mov eax, [edx+0x28]
    c.ecx = c.ecx + 1u;  // 00319A82 inc ecx
    if (c.ecx < c.eax) goto loc_00319A21;  // 00319A85 jb 0x00319A21
loc_00319A87:
    LoadSS(c, 2, R32(c.edx + 0x14u));  // 00319A87 movss xmm2, dword ptr [edx+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00319A8C subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00319A90 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00319A94 addss xmm2, xmm0
    W32(c.edx + 0x14u, c.xmm[2].u[0]);  // 00319A98 movss [edx+0x14], xmm2
    return Ret(c, 0x8);  // 00319A9D ret 0x08
}

// Scr_JumpTo319CB0 (00324710): a jump to 0x319CB0
void Scr_JumpTo319CB0(X86Context& c) {
    return Jump(c, 0x00319CB0);  // 00324710 jmp 0x00319CB0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(003198B0) { decomp::Scr_MeterUpdate(ctx); }
DECOMP_FUNC(00324710) { decomp::Scr_JumpTo319CB0(ctx); }
