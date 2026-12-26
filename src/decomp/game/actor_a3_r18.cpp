// game / actor, agent 3 round 18: small functions (0x1FC260, 0x1FD8E0, 0x1FDE60, 0x1FEE40, 0x20F3B0, 0x20F450,
// 0x21AF00, 0x225560).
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

// Actor_LinkListNode (001FC260): (esi the node; the list and the index; ret 8) the node's +0x18 rebased, 0x55B00 called
// on it and the node put in the list's slot
void Actor_LinkListNode(X86Context& c) {
    c.ecx = R32(c.esi + 0x18u);  // 001FC260 mov ecx, [esi+0x18]
    c.ecx = c.ecx + c.esi;  // 001FC263 add ecx, esi
    Push(c, c.esi);  // 001FC265 push esi
    W32(c.esi + 0x18u, c.ecx);  // 001FC266 mov [esi+0x18], ecx
    CallAt(c, 0x00055B00, 0x001FC26E);  // 001FC269 call 0x00055B00
    c.eax = R32(c.esp + 0x4u);  // 001FC26E mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 001FC272 mov ecx, [esp+0x08]
    W32(c.eax + c.ecx * 4 + 0x4u, c.esi);  // 001FC276 mov [eax+ecx*4+0x04], esi
    return Ret(c, 0x8);  // 001FC27A ret 0x08
}

// Actor_RunStateHandlers (001FD8E0): (eax the actor) the current state's handler (table 0x830C34) called; when it
// returns a next state, the transition handler (0x830C2C) and 0x1FC020 run
void Actor_RunStateHandlers(X86Context& c) {
    Push(c, c.esi);  // 001FD8E0 push esi
    c.esi = c.eax;  // 001FD8E1 mov esi, eax
    c.eax = R32(c.esi + 0x20u);  // 001FD8E3 mov eax, [esi+0x20]
    c.eax = R32(c.esi + c.eax * 4 + 0x8u);  // 001FD8E6 mov eax, [esi+eax*4+0x08]
    Push(c, c.edi);  // 001FD8EA push edi
    c.eax = c.eax + c.eax * 8;  // 001FD8EB lea eax, [eax+eax*8]
    c.ecx = c.esi;  // 001FD8EE mov ecx, esi
    CallAt(c, R32(c.eax * 4 + 0x830C34u), 0x001FD8F7);  // 001FD8F0 call [eax*4+0x830C34]
    c.edi = c.eax;  // 001FD8F7 mov edi, eax
    if (c.edi != 0) {  // 001FD8FB jz 0x001FD918
        c.ecx = R32(c.esi + 0x20u);  // 001FD8FD mov ecx, [esi+0x20]
        c.eax = R32(c.esi + c.ecx * 4 + 0x8u);  // 001FD900 mov eax, [esi+ecx*4+0x08]
        c.eax = c.eax + c.eax * 8;  // 001FD904 lea eax, [eax+eax*8]
        c.edx = c.edi;  // 001FD907 mov edx, edi
        c.ecx = c.esi;  // 001FD909 mov ecx, esi
        CallAt(c, R32(c.eax * 4 + 0x830C2Cu), 0x001FD912);  // 001FD90B call [eax*4+0x830C2C]
        Push(c, c.edi);  // 001FD912 push edi
        CallAt(c, 0x001FC020, 0x001FD918);  // 001FD913 call 0x001FC020
    }
    c.edi = Pop(c);  // 001FD918 pop edi
    c.esi = Pop(c);  // 001FD919 pop esi
    return Ret(c);  // 001FD91A ret
}

// Actor_AllocSettings (001FDE60): a 0x28-byte block (0x42C20) filled from 0x95F424
void Actor_AllocSettings(X86Context& c) {
    Push(c, c.esi);  // 001FDE60 push esi
    Push(c, c.edi);  // 001FDE61 push edi
    Push(c, 0x26Au);  // 001FDE62 push 0x26A
    Push(c, 0x832E14u);  // 001FDE67 push 0x832E14
    Push(c, 0x83534Cu);  // 001FDE6C push 0x83534C
    Push(c, 0x28u);  // 001FDE71 push 0x28
    CallAt(c, 0x00042C20, 0x001FDE78);  // 001FDE73 call 0x00042C20
    c.esp = c.esp + 0x10u;  // 001FDE78 add esp, 0x10
    c.ecx = 0xAu;  // 001FDE7B mov ecx, 0x0A
    c.esi = 0x95F424u;  // 001FDE80 mov esi, 0x95F424
    c.edi = c.eax;  // 001FDE85 mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 001FDE87 rep movsd
    c.edi = Pop(c);  // 001FDE89 pop edi
    c.esi = Pop(c);  // 001FDE8A pop esi
    return Ret(c);  // 001FDE8B ret
}

// Actor_TraceWrapper (001FEE40): (five arguments; ret 0x14) 0x1FDA90 called with them, a local out and flag 1
void Actor_TraceWrapper(X86Context& c) {
    Push(c, c.ecx);  // 001FEE40 push ecx
    c.ecx = c.esp;  // 001FEE41 lea ecx, [esp]
    Push(c, c.ecx);  // 001FEE44 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 001FEE45 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 001FEE49 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 001FEE4A mov edx, [esp+0x1C]
    Push(c, 0x1u);  // 001FEE4E push 0x01
    W32(c.esp + 0xCu, c.eax);  // 001FEE50 mov [esp+0x0C], eax
    c.eax = R32(c.esp + 0x24u);  // 001FEE54 mov eax, [esp+0x24]
    Push(c, c.eax);  // 001FEE58 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 001FEE59 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 001FEE5D push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 001FEE5E mov ecx, [esp+0x1C]
    Push(c, c.edx);  // 001FEE62 push edx
    Push(c, c.eax);  // 001FEE63 push eax
    Push(c, c.ecx);  // 001FEE64 push ecx
    CallAt(c, 0x001FDA90, 0x001FEE6A);  // 001FEE65 call 0x001FDA90
    c.esp = c.esp + 0x24u;  // 001FEE6A add esp, 0x24
    return Ret(c, 0x14);  // 001FEE6D ret 0x14
}

// Actor_FindPathPointAhead (0020F3B0): (eax the path, edi the actor) the path's lengths (0x20BE80) walked back to find
// the point past the actor's +0x7E4 range
void Actor_FindPathPointAhead(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x80u;  // 0020F3B0 sub esp, 0x80
    Push(c, c.esi);  // 0020F3B6 push esi
    c.esi = c.eax;  // 0020F3B7 mov esi, eax
    c.eax = c.esp + 0x4u;  // 0020F3B9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0020F3BD push eax
    Push(c, c.edi);  // 0020F3BE push edi
    Push(c, c.esi);  // 0020F3BF push esi
    CallAt(c, 0x0020BE80, 0x0020F3C5);  // 0020F3C0 call 0x0020BE80
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x380u)))));  // 0020F3C5 movsx ecx, word ptr [esi+0x380]
    LoadSS(c, 0, R32(c.edi + 0x7E4u));  // 0020F3CC movss xmm0, dword ptr [edi+0x7E4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECA0u));  // 0020F3D4 mulss xmm0, [0x0083ECA0]
    c.eax = c.ecx - 0x2u;  // 0020F3DC lea eax, [ecx-0x02]
    if (int32_t(c.eax) < 0) goto loc_0020F3F1;  // 0020F3E1 jl 0x0020F3F1
loc_0020F3E3:
    LoadSS(c, 1, R32(c.esp + c.eax * 4 + 0x4u));  // 0020F3E3 movss xmm1, dword ptr [esp+eax*4+0x04]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_0020F3FB;  // 0020F3EC jnbe 0x0020F3FB
    c.eax = c.eax - 1u;  // 0020F3EE dec eax
    if (int32_t(c.eax) >= 0) goto loc_0020F3E3;  // 0020F3EF jns 0x0020F3E3
loc_0020F3F1:
    c.eax = 0u;  // 0020F3F1 xor eax, eax
    c.esi = Pop(c);  // 0020F3F3 pop esi
    c.esp = c.esp + 0x80u;  // 0020F3F4 add esp, 0x80
    return Ret(c);  // 0020F3FA ret
loc_0020F3FB:
    c.ecx = c.ecx - c.eax;  // 0020F3FB sub ecx, eax
    ua = c.eax;
    Push(c, c.ebp);  // 0020F3FF push ebp
    c.ebp = c.ecx;  // 0020F400 mov ebp, ecx
    if (ua == 0) {  // 0020F402 jnz 0x0020F43A
        Push(c, c.ebx);  // 0020F404 push ebx
        c.ebx = R32(c.edi);  // 0020F405 mov ebx, [edi]
        c.esi = c.edi + 0x3C0u;  // 0020F407 lea esi, [edi+0x3C0]
        c.ebx = c.ebx + 0x140u;  // 0020F40D add ebx, 0x140
        CallAt(c, 0x001FEE70, 0x0020F418);  // 0020F413 call 0x001FEE70
        c.eax = 0u;  // 0020F418 xor eax, eax
        W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));  // 0020F41A mov word ptr [esi+0x380], ax
        W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));  // 0020F421 mov word ptr [esi+0x382], ax
        c.ebx = Pop(c);  // 0020F428 pop ebx
        W32(c.edi + 0x7C4u, c.eax);  // 0020F429 mov [edi+0x7C4], eax
        c.eax = c.ebp;  // 0020F42F mov eax, ebp
        c.ebp = Pop(c);  // 0020F431 pop ebp
        c.esi = Pop(c);  // 0020F432 pop esi
        c.esp = c.esp + 0x80u;  // 0020F433 add esp, 0x80
        return Ret(c);  // 0020F439 ret
    }
    c.eax = c.ebp;  // 0020F43A mov eax, ebp
    CallAt(c, 0x001FED20, 0x0020F441);  // 0020F43C call 0x001FED20
    c.eax = c.ebp;  // 0020F441 mov eax, ebp
    c.ebp = Pop(c);  // 0020F443 pop ebp
    c.esi = Pop(c);  // 0020F444 pop esi
    c.esp = c.esp + 0x80u;  // 0020F445 add esp, 0x80
    return Ret(c);  // 0020F44B ret
}

// Actor_PathLengthToEnd (0020F450): (eax the path, ecx the actor) the path's lengths (0x20BE80) summed
void Actor_PathLengthToEnd(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x80u;  // 0020F450 sub esp, 0x80
    Push(c, c.esi);  // 0020F456 push esi
    c.esi = c.eax;  // 0020F457 mov esi, eax
    c.eax = c.esp + 0x4u;  // 0020F459 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0020F45D push eax
    Push(c, c.ecx);  // 0020F45E push ecx
    Push(c, c.esi);  // 0020F45F push esi
    CallAt(c, 0x0020BE80, 0x0020F465);  // 0020F460 call 0x0020BE80
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x380u)))));  // 0020F465 movsx eax, word ptr [esi+0x380]
    c.xmm[0] = X86Xmm{};  // 0020F46C xorps xmm0, xmm0
    c.edx = c.eax - 0x2u;  // 0020F46F lea edx, [eax-0x02]
    c.ecx = c.edx + 0x1u;  // 0020F472 lea ecx, [edx+0x01]
    if (int32_t(c.ecx) < int32_t(0x4u)) goto loc_0020F4C9;  // 0020F478 jl 0x0020F4C9
    c.ecx = c.ecx >> 2u;  // 0020F47A shr ecx, 0x02
    c.esi = c.ecx;  // 0020F47D mov esi, ecx
    c.esi = 0u - c.esi;  // 0020F47F neg esi
    c.eax = c.esp + c.edx * 4 - 0x4u;  // 0020F481 lea eax, [esp+edx*4-0x04]
    c.edx = c.edx + c.esi * 4;  // 0020F485 lea edx, [edx+esi*4]
    goto loc_0020F490;  // 0020F488 jmp 0x0020F490
loc_0020F490:
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0020F490 movss xmm1, dword ptr [eax+0x08]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0020F498 jbe 0x0020F49D
        c.xmm[0] = c.xmm[1];  // 0020F49A movaps xmm0, xmm1
    }
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0020F49D movss xmm1, dword ptr [eax+0x04]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0020F4A5 jbe 0x0020F4AA
        c.xmm[0] = c.xmm[1];  // 0020F4A7 movaps xmm0, xmm1
    }
    LoadSS(c, 1, R32(c.eax));  // 0020F4AA movss xmm1, dword ptr [eax]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0020F4B1 jbe 0x0020F4B6
        c.xmm[0] = c.xmm[1];  // 0020F4B3 movaps xmm0, xmm1
    }
    LoadSS(c, 1, R32(c.eax - 0x4u));  // 0020F4B6 movss xmm1, dword ptr [eax-0x04]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0020F4BE jbe 0x0020F4C3
        c.xmm[0] = c.xmm[1];  // 0020F4C0 movaps xmm0, xmm1
    }
    c.eax = c.eax - 0x10u;  // 0020F4C3 sub eax, 0x10
    c.ecx = c.ecx - 1u;  // 0020F4C6 dec ecx
    if (c.ecx != 0) goto loc_0020F490;  // 0020F4C7 jnz 0x0020F490
loc_0020F4C9:
    ua = c.edx;
    c.esi = Pop(c);  // 0020F4CB pop esi
    if (int32_t(ua) < 0) goto loc_0020F4E0;  // 0020F4CC jl 0x0020F4E0
    c.edi = c.edi;  // 0020F4CE mov edi, edi
loc_0020F4D0:
    LoadSS(c, 1, R32(c.esp + c.edx * 4));  // 0020F4D0 movss xmm1, dword ptr [esp+edx*4]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0020F4D8 jbe 0x0020F4DD
        c.xmm[0] = c.xmm[1];  // 0020F4DA movaps xmm0, xmm1
    }
    c.edx = c.edx - 1u;  // 0020F4DD dec edx
    if (int32_t(c.edx) >= 0) goto loc_0020F4D0;  // 0020F4DE jns 0x0020F4D0
loc_0020F4E0:
    c.esp = c.esp + 0x80u;  // 0020F4E0 add esp, 0x80
    return Ret(c);  // 0020F4E6 ret
}

// Actor_UpdatePainState (0021AF00): (edi the actor) the pain or flinch handlers (0x1FFDB0, 0x201A10) by +0x1390 and
// +0x7C8
void Actor_UpdatePainState(X86Context& c) {
    goto loc_0021AF00;
loc_0021AECF:
    c.eax = R32(c.edi + 0x1390u);  // 0021AECF mov eax, [edi+0x1390]
    if (c.eax == 0) {  // 0021AED7 jnz 0x0021AEE3
        c.eax = R32(c.edi + 0x7C8u);  // 0021AED9 mov eax, [edi+0x7C8]
        if (c.eax == 0) goto loc_0021AF13;  // 0021AEE1 jz 0x0021AF13
    }
    CallAt(c, 0x001FFDB0, 0x0021AEE8);  // 0021AEE3 call 0x001FFDB0
    c.edi = Pop(c);  // 0021AEE8 pop edi
    c.eax = 0u;  // 0021AEE9 xor eax, eax
    c.esi = Pop(c);  // 0021AEEB pop esi
    return Ret(c);  // 0021AEEC ret
loc_0021AF00:
    c.eax = c.edi;  // 0021AF00 mov eax, edi
    CallAt(c, 0x00201A10, 0x0021AF07);  // 0021AF02 call 0x00201A10
    goto loc_0021AECF;  // 0021AF07 jmp 0x0021AECF
loc_0021AF13:
    c.edi = Pop(c);  // 0021AF13 pop edi
    c.eax = 0u;  // 0021AF14 xor eax, eax
    c.esi = Pop(c);  // 0021AF16 pop esi
    return Ret(c);  // 0021AF17 ret
}

// Phys_FreeBodyJoints (00225560): (the key) the joints (0xB56E0) of the matching body in the list at 0x8FEB70 freed
void Phys_FreeBodyJoints(X86Context& c) {
    c.ecx = R32(0x8FEB9Cu);  // 00225560 mov ecx, [0x008FEB9C]
    c.eax = 0x8FEB70u;  // 00225566 mov eax, 0x8FEB70
    c.ecx = c.ecx * 4 + 0x8FEB70u;  // 0022556B lea ecx, [ecx*4+0x8FEB70]
    if (c.ecx == c.eax) goto loc_00225592;  // 00225574 jz 0x00225592
    Push(c, c.esi);  // 00225576 push esi
    goto loc_00225580;  // 00225577 jmp 0x00225580
loc_00225580:
    c.esi = R32(c.eax);  // 00225580 mov esi, [eax]
    if (R32(c.esi + 0x154u) == c.edx) goto loc_00225593;  // 00225588 jz 0x00225593
    c.eax = c.eax + 0x4u;  // 0022558A add eax, 0x04
    if (c.ecx != c.eax) goto loc_00225580;  // 0022558F jnz 0x00225580
    c.esi = Pop(c);  // 00225591 pop esi
loc_00225592:
    return Ret(c);  // 00225592 ret
loc_00225593:
    c.esi = R32(c.eax);  // 00225593 mov esi, [eax]
    c.eax = R32(c.esi + 0x34u);  // 00225595 mov eax, [esi+0x34]
    if (c.eax != 0) {  // 0022559A jz 0x002255AC
        Push(c, c.eax);  // 0022559C push eax
        CallAt(c, 0x000B56E0, 0x002255A2);  // 0022559D call 0x000B56E0
        c.esp = c.esp + 0x4u;  // 002255A2 add esp, 0x04
        W32(c.esi + 0x34u, 0x0u);  // 002255A5 mov dword ptr [esi+0x34], 0x00
    }
    c.eax = R32(c.esi + 0x30u);  // 002255AC mov eax, [esi+0x30]
    if (c.eax != 0) {  // 002255B1 jz 0x002255C3
        Push(c, c.eax);  // 002255B3 push eax
        CallAt(c, 0x000B5710, 0x002255B9);  // 002255B4 call 0x000B5710
        c.esp = c.esp + 0x4u;  // 002255B9 add esp, 0x04
        W32(c.esi + 0x30u, 0x0u);  // 002255BC mov dword ptr [esi+0x30], 0x00
    }
    c.eax = c.esi;  // 002255C3 mov eax, esi
    c.ecx = 0x8FE0D0u;  // 002255C5 mov ecx, 0x8FE0D0
    c.esi = Pop(c);  // 002255CA pop esi
    return Jump(c, 0x0002B300);  // 002255CB jmp 0x0002B300
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(001FC260) { decomp::Actor_LinkListNode(ctx); }
DECOMP_FUNC(001FD8E0) { decomp::Actor_RunStateHandlers(ctx); }
DECOMP_FUNC(001FDE60) { decomp::Actor_AllocSettings(ctx); }
DECOMP_FUNC(001FEE40) { decomp::Actor_TraceWrapper(ctx); }
DECOMP_FUNC(0020F3B0) { decomp::Actor_FindPathPointAhead(ctx); }
DECOMP_FUNC(0020F450) { decomp::Actor_PathLengthToEnd(ctx); }
DECOMP_FUNC(0021AF00) { decomp::Actor_UpdatePainState(ctx); }
DECOMP_FUNC(00225560) { decomp::Phys_FreeBodyJoints(ctx); }
