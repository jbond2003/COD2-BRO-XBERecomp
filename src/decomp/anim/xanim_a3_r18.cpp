// anim / xanim, agent 3 round 18: small functions (0x250ED0, 0x2C3B60).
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

// XAnim_LoadEntityAnims (00250ED0): the entity's animations loaded
void XAnim_LoadEntityAnims(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x985420u);  // 00250ED0 mov ecx, [0x00985420]
    Push(c, c.esi);  // 00250ED6 push esi
    c.eax = 0u;  // 00250ED7 xor eax, eax
    ua = c.ecx;
    Push(c, c.edi);  // 00250EDB push edi
    if (int32_t(ua) <= 0) goto loc_00250EF2;  // 00250EDC jle 0x00250EF2
    c.edx = R32(0x9883A0u);  // 00250EDE mov edx, [0x009883A0]
loc_00250EE4:
    if (c.edx == R32(c.eax * 8 + 0x985424u)) goto loc_00250EF9;  // 00250EEB jz 0x00250EF9
    c.eax = c.eax + 1u;  // 00250EED inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_00250EE4;  // 00250EF0 jl 0x00250EE4
loc_00250EF2:
    c.eax = 0x82DFEBu;  // 00250EF2 mov eax, 0x82DFEB
    goto loc_00250F04;  // 00250EF7 jmp 0x00250F04
loc_00250EF9:
    c.eax = R32(c.eax * 8 + 0x985428u);  // 00250EF9 mov eax, [eax*8+0x985428]
    if (c.eax == 0) goto loc_00250F1B;  // 00250F02 jz 0x00250F1B
loc_00250F04:
    Push(c, 0x1869Fu);  // 00250F04 push 0x1869F
    Push(c, 0x83A984u);  // 00250F09 push 0x83A984
    Push(c, c.eax);  // 00250F0E push eax
    CallAt(c, 0x000441C0, 0x00250F14);  // 00250F0F call 0x000441C0
    c.esp = c.esp + 0xCu;  // 00250F14 add esp, 0x0C
    if (c.eax == 0) goto loc_00250F28;  // 00250F19 jz 0x00250F28
loc_00250F1B:
    Push(c, 0x839D40u);  // 00250F1B push 0x839D40
    CallAt(c, 0x00248AF0, 0x00250F25);  // 00250F20 call 0x00248AF0
    c.esp = c.esp + 0x4u;  // 00250F25 add esp, 0x04
loc_00250F28:
    Push(c, 0x83366Cu);  // 00250F28 push 0x83366C
    Push(c, 0x2u);  // 00250F2D push 0x02
    CallAt(c, 0x002BFD80, 0x00250F34);  // 00250F2F call 0x002BFD80
    SetLow8(c.eax, uint32_t(R8(0x98BD1Cu)));  // 00250F34 mov al, byte ptr [0x0098BD1C]
    c.esp = c.esp + 0x8u;  // 00250F39 add esp, 0x08
    if (((c.eax & 0xFF) & 0x1u) == 0) {  // 00250F3E jnz 0x00250F5E
        c.eax = R32(0x98BD1Cu);  // 00250F40 mov eax, [0x0098BD1C]
        c.eax = c.eax | 0x1u;  // 00250F45 or eax, 0x01
        c.edx = 0x839D30u;  // 00250F48 mov edx, 0x839D30
        W32(0x98BD1Cu, c.eax);  // 00250F4D mov [0x0098BD1C], eax
        CallAt(c, 0x00292FE0, 0x00250F57);  // 00250F52 call 0x00292FE0
        W32(0x98BD18u, c.eax);  // 00250F57 mov [0x0098BD18], eax
        goto loc_00250F63;  // 00250F5C jmp 0x00250F63
    }
    c.eax = R32(0x98BD18u);  // 00250F5E mov eax, [0x0098BD18]
loc_00250F63:
    c.edx = R32(0x985420u);  // 00250F63 mov edx, [0x00985420]
    c.ecx = 0u;  // 00250F69 xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_00250F7E;  // 00250F6D jle 0x00250F7E
loc_00250F70:
    if (c.eax == R32(c.ecx * 8 + 0x985424u)) goto loc_00250FB4;  // 00250F77 jz 0x00250FB4
    c.ecx = c.ecx + 1u;  // 00250F79 inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_00250F70;  // 00250F7C jl 0x00250F70
loc_00250F7E:
    Push(c, 0x82DFEBu);  // 00250F7E push 0x82DFEB
    Push(c, 0x3u);  // 00250F83 push 0x03
    CallAt(c, 0x002BFD80, 0x00250F8A);  // 00250F85 call 0x002BFD80
    c.esp = c.esp + 0x8u;  // 00250F8A add esp, 0x08
loc_00250F8D:
    if ((uint32_t(R8(0x98BD1Cu)) & 0x2u) != 0) goto loc_00250FD8;  // 00250F94 jnz 0x00250FD8
    c.eax = R32(0x98BD1Cu);  // 00250F96 mov eax, [0x0098BD1C]
    c.eax = c.eax | 0x2u;  // 00250F9B or eax, 0x02
    c.edx = 0x839D20u;  // 00250F9E mov edx, 0x839D20
    W32(0x98BD1Cu, c.eax);  // 00250FA3 mov [0x0098BD1C], eax
    CallAt(c, 0x00292FE0, 0x00250FAD);  // 00250FA8 call 0x00292FE0
    W32(0x98BD14u, c.eax);  // 00250FAD mov [0x0098BD14], eax
    goto loc_00250FDD;  // 00250FB2 jmp 0x00250FDD
loc_00250FB4:
    c.ecx = R32(c.ecx * 8 + 0x985428u);  // 00250FB4 mov ecx, [ecx*8+0x985428]
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_00250F7E;  // 00250FBE jz 0x00250F7E
    Push(c, c.ecx);  // 00250FC0 push ecx
    Push(c, 0x839D28u);  // 00250FC1 push 0x839D28
    CallAt(c, 0x002A93D0, 0x00250FCB);  // 00250FC6 call 0x002A93D0
    Push(c, c.eax);  // 00250FCB push eax
    Push(c, 0x3u);  // 00250FCC push 0x03
    CallAt(c, 0x002BFD80, 0x00250FD3);  // 00250FCE call 0x002BFD80
    c.esp = c.esp + 0x10u;  // 00250FD3 add esp, 0x10
    goto loc_00250F8D;  // 00250FD6 jmp 0x00250F8D
loc_00250FD8:
    c.eax = R32(0x98BD14u);  // 00250FD8 mov eax, [0x0098BD14]
loc_00250FDD:
    c.edx = R32(0x985420u);  // 00250FDD mov edx, [0x00985420]
    c.ecx = 0u;  // 00250FE3 xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_00250FFE;  // 00250FE7 jle 0x00250FFE
    c.esp = c.esp;  // 00250FE9 lea esp, [esp]
loc_00250FF0:
    if (c.eax == R32(c.ecx * 8 + 0x985424u)) goto loc_00251035;  // 00250FF7 jz 0x00251035
    c.ecx = c.ecx + 1u;  // 00250FF9 inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_00250FF0;  // 00250FFC jl 0x00250FF0
loc_00250FFE:
    c.ecx = 0x82DFEBu;  // 00250FFE mov ecx, 0x82DFEB
loc_00251003:
    Push(c, c.ecx);  // 00251003 push ecx
    Push(c, 0x4u);  // 00251004 push 0x04
    CallAt(c, 0x002BFD80, 0x0025100B);  // 00251006 call 0x002BFD80
    SetLow8(c.eax, uint32_t(R8(0x98BD1Cu)));  // 0025100B mov al, byte ptr [0x0098BD1C]
    c.esp = c.esp + 0x8u;  // 00251010 add esp, 0x08
    if (((c.eax & 0xFF) & 0x4u) != 0) goto loc_0025103E;  // 00251015 jnz 0x0025103E
    c.eax = R32(0x98BD1Cu);  // 00251017 mov eax, [0x0098BD1C]
    c.eax = c.eax | 0x4u;  // 0025101C or eax, 0x04
    c.edx = 0x83AD10u;  // 0025101F mov edx, 0x83AD10
    W32(0x98BD1Cu, c.eax);  // 00251024 mov [0x0098BD1C], eax
    CallAt(c, 0x00292FE0, 0x0025102E);  // 00251029 call 0x00292FE0
    W32(0x98BD10u, c.eax);  // 0025102E mov [0x0098BD10], eax
    goto loc_00251043;  // 00251033 jmp 0x00251043
loc_00251035:
    c.ecx = R32(c.ecx * 8 + 0x985428u);  // 00251035 mov ecx, [ecx*8+0x985428]
    goto loc_00251003;  // 0025103C jmp 0x00251003
loc_0025103E:
    c.eax = R32(0x98BD10u);  // 0025103E mov eax, [0x0098BD10]
loc_00251043:
    c.edx = R32(0x985420u);  // 00251043 mov edx, [0x00985420]
    c.ecx = 0u;  // 00251049 xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_0025105E;  // 0025104D jle 0x0025105E
loc_00251050:
    if (c.eax == R32(c.ecx * 8 + 0x985424u)) goto loc_002510A1;  // 00251057 jz 0x002510A1
    c.ecx = c.ecx + 1u;  // 00251059 inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_00251050;  // 0025105C jl 0x00251050
loc_0025105E:
    c.ecx = 0x833668u;  // 0025105E mov ecx, 0x833668
loc_00251063:
    Push(c, 0x1u);  // 00251063 push 0x01
    Push(c, c.ecx);  // 00251065 push ecx
    Push(c, 0x83365Cu);  // 00251066 push 0x83365C
    CallAt(c, 0x0029C030, 0x00251070);  // 0025106B call 0x0029C030
    SetLow8(c.ecx, uint32_t(R8(0x98BD1Cu)));  // 00251070 mov cl, byte ptr [0x0098BD1C]
    c.eax = 0x8u;  // 00251076 mov eax, 0x08
    c.esp = c.esp + 0xCu;  // 0025107B add esp, 0x0C
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) != 0) goto loc_002510AA;  // 00251080 jnz 0x002510AA
    c.ecx = R32(0x98BD1Cu);  // 00251082 mov ecx, [0x0098BD1C]
    c.ecx = c.ecx | c.eax;  // 00251088 or ecx, eax
    c.edx = 0x839D14u;  // 0025108A mov edx, 0x839D14
    W32(0x98BD1Cu, c.ecx);  // 0025108F mov [0x0098BD1C], ecx
    CallAt(c, 0x00292FE0, 0x0025109A);  // 00251095 call 0x00292FE0
    W32(0x98BD0Cu, c.eax);  // 0025109A mov [0x0098BD0C], eax
    goto loc_002510AF;  // 0025109F jmp 0x002510AF
loc_002510A1:
    c.ecx = R32(c.ecx * 8 + 0x985428u);  // 002510A1 mov ecx, [ecx*8+0x985428]
    goto loc_00251063;  // 002510A8 jmp 0x00251063
loc_002510AA:
    c.eax = R32(0x98BD0Cu);  // 002510AA mov eax, [0x0098BD0C]
loc_002510AF:
    c.edx = R32(0x985420u);  // 002510AF mov edx, [0x00985420]
    c.ecx = 0u;  // 002510B5 xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_002510CE;  // 002510B9 jle 0x002510CE
    goto loc_002510C0;  // 002510BB jmp 0x002510C0
loc_002510C0:
    if (c.eax == R32(c.ecx * 8 + 0x985424u)) goto loc_00251113;  // 002510C7 jz 0x00251113
    c.ecx = c.ecx + 1u;  // 002510C9 inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_002510C0;  // 002510CC jl 0x002510C0
loc_002510CE:
    Push(c, 0x82E098u);  // 002510CE push 0x82E098
loc_002510D3:
    Push(c, 0xBu);  // 002510D3 push 0x0B
    CallAt(c, 0x002BFD80, 0x002510DA);  // 002510D5 call 0x002BFD80
    c.eax = R32(0x95F534u);  // 002510DA mov eax, [0x0095F534]
    c.esi = R32(c.eax + 0x8u);  // 002510DF mov esi, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 002510E2 add esp, 0x08
    c.edi = c.esi + 0x25Cu;  // 002510E5 lea edi, [esi+0x25C]
    Push(c, 0x984C88u);  // 002510EB push 0x984C88
    c.ecx = c.edi;  // 002510F0 mov ecx, edi
    CallAt(c, 0x0011D600, 0x002510F7);  // 002510F2 call 0x0011D600
    c.edi = R32(c.edi);  // 002510F7 mov edi, [edi]
    if (c.edi == 0) goto loc_00251122;  // 002510FB jz 0x00251122
    c.edx = c.edi + 0x6u;  // 002510FD lea edx, [edi+0x06]
    CallAt(c, 0x00292FE0, 0x00251105);  // 00251100 call 0x00292FE0
    W32(c.esi + 0x260u, c.eax);  // 00251105 mov [esi+0x260], eax
    CallAt(c, 0x002FB310, 0x00251110);  // 0025110B call 0x002FB310
    c.edi = Pop(c);  // 00251110 pop edi
    c.esi = Pop(c);  // 00251111 pop esi
    return Ret(c);  // 00251112 ret
loc_00251113:
    c.ecx = R32(c.ecx * 8 + 0x985428u);  // 00251113 mov ecx, [ecx*8+0x985428]
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_002510CE;  // 0025111D jz 0x002510CE
    Push(c, c.ecx);  // 0025111F push ecx
    goto loc_002510D3;  // 00251120 jmp 0x002510D3
loc_00251122:
    c.edx = 0u;  // 00251122 xor edx, edx
    CallAt(c, 0x00292FE0, 0x00251129);  // 00251124 call 0x00292FE0
    W32(c.esi + 0x260u, c.eax);  // 00251129 mov [esi+0x260], eax
    CallAt(c, 0x002FB310, 0x00251134);  // 0025112F call 0x002FB310
    c.edi = Pop(c);  // 00251134 pop edi
    c.esi = Pop(c);  // 00251135 pop esi
    return Ret(c);  // 00251136 ret
}

// XAnim_SetBlendTime (002C3B60): (the anim and time) the blend time set
void XAnim_SetBlendTime(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB4Cu));  // 002C3B60 movss xmm0, dword ptr [0x0083EB4C]
    if (c.xmm[0].f[0] > F(c.esp + 0x8u)) {  // 002C3B6D jbe 0x002C3B78
        c.xmm[0] = X86Xmm{};  // 002C3B6F xorps xmm0, xmm0
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002C3B72 movss [esp+0x08], xmm0
    }
    c.ecx = R32(c.esp + 0x4u);  // 002C3B78 mov ecx, [esp+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 002C3B7C mov ecx, [ecx+0x08]
    c.edx = R32(c.ecx + 0x4u);  // 002C3B7F mov edx, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 002C3B82 add ecx, 0x04
    if (c.eax >= c.edx) {  // 002C3B87 jb 0x002C3B8B
        c.eax = 0u;  // 002C3B89 xor eax, eax
    }
    c.edx = R32(c.ecx + 0x4u);  // 002C3B8B mov edx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002C3B8E imul eax, eax, 0x38
    Push(c, c.ebp);  // 002C3B91 push ebp
    Push(c, c.esi);  // 002C3B92 push esi
    c.eax = c.eax + c.edx;  // 002C3B93 add eax, edx
    Push(c, c.edi);  // 002C3B95 push edi
    c.edi = c.eax;  // 002C3B96 mov edi, eax
    c.ebp = uint32_t(R16(c.edi + 0x20u));  // 002C3B98 movzx ebp, word ptr [edi+0x20]
    c.esi = 0u;  // 002C3B9C xor esi, esi
    if (int32_t(c.ebp) <= 0) goto loc_002C3BC0;  // 002C3BA0 jle 0x002C3BC0
    Push(c, c.ebx);  // 002C3BA2 push ebx
loc_002C3BA3:
    c.ebx = uint32_t(R16(c.edi + 0x36u));  // 002C3BA3 movzx ebx, word ptr [edi+0x36]
    c.edx = R32(c.esp + 0x18u);  // 002C3BA7 mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x14u);  // 002C3BAB mov eax, [esp+0x14]
    Push(c, c.edx);  // 002C3BAF push edx
    c.ebx = c.ebx + c.esi;  // 002C3BB0 add ebx, esi
    CallAt(c, 0x002BE720, 0x002C3BB7);  // 002C3BB2 call 0x002BE720
    c.esp = c.esp + 0x4u;  // 002C3BB7 add esp, 0x04
    c.esi = c.esi + 1u;  // 002C3BBA inc esi
    if (int32_t(c.esi) < int32_t(c.ebp)) goto loc_002C3BA3;  // 002C3BBD jl 0x002C3BA3
    c.ebx = Pop(c);  // 002C3BBF pop ebx
loc_002C3BC0:
    c.edi = Pop(c);  // 002C3BC0 pop edi
    c.esi = Pop(c);  // 002C3BC1 pop esi
    c.ebp = Pop(c);  // 002C3BC2 pop ebp
    return Ret(c);  // 002C3BC3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00250ED0) { decomp::XAnim_LoadEntityAnims(ctx); }
DECOMP_FUNC(002C3B60) { decomp::XAnim_SetBlendTime(ctx); }
