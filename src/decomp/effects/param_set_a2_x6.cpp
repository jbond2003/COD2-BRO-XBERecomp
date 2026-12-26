// effects/param_set: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// ParamSet_CompareValue (002994F0)
// a parameter's value (eax: the set's list, edx: the id) compared with a value (ecx: its address) by the node's type
// (its jump table 0x2995c0/0x2995b0): integers and floats -1, 0 or 1 (the node's less than the value: -1 for
// floats, the value's less: -1 for integers), strings by strcmp negated (stricmp, 0x1f1443, for subtype 9); any
// other type a debug break (0x42460) and 0
void ParamSet_CompareValue(X86Context& c) {
    bool below = false;
    uint32_t ua = 0, ub = 0;
    c.edx = uint32_t(R8(c.eax + c.edx * 1 + 0x110u));  // 002994F0 movzx edx, byte ptr [eax+edx*1+0x110]
    c.eax = R32(c.eax + c.edx * 4 + 0x10u);  // 002994F8 mov eax, [eax+edx*4+0x10]
    c.edx = uint32_t(R8(c.eax));  // 002994FC movzx edx, byte ptr [eax]
    ua = c.edx; ub = 0xBu;
    Push(c, c.esi);  // 00299502 push esi
    c.esi = uint32_t(R8(c.eax + 0x1u));  // 00299503 movzx esi, byte ptr [eax+0x01]
    if (ua > ub) goto loc_002995A5;  // 00299507 jnbe 0x002995A5
    c.edx = uint32_t(R8(c.edx + 0x2995C0u));  // 0029950D movzx edx, byte ptr [edx+0x2995C0]
    switch (R32(c.edx * 4 + 0x2995B0u)) {  // 00299514 jmp [edx*4+0x2995B0]
    case 0x299535u: goto loc_00299535;
    case 0x29951Bu: goto loc_0029951B;
    case 0x29954Eu: goto loc_0029954E;
    case 0x2995A5u: goto loc_002995A5;
    default: return Jump(c, R32(c.edx * 4 + 0x2995B0u));
    }
loc_0029951B:
    LoadSS(c, 0, R32(c.ecx));  // 0029951B movss xmm0, dword ptr [ecx]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0029951F movss xmm1, dword ptr [eax+0x04]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_0029953E;  // 00299527 jnbe 0x0029953E
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002995AA;  // 0029952C jbe 0x002995AA
    c.eax = 0x1u;  // 0029952E mov eax, 0x01
    c.esi = Pop(c);  // 00299533 pop esi
    return Ret(c);  // 00299534 ret
loc_00299535:
    c.ecx = R32(c.ecx);  // 00299535 mov ecx, [ecx]
    c.eax = R32(c.eax + 0x4u);  // 00299537 mov eax, [eax+0x04]
    if (int32_t(c.ecx) >= int32_t(c.eax)) goto loc_00299543;  // 0029953C jnl 0x00299543
loc_0029953E:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029953E or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 00299541 pop esi
    return Ret(c);  // 00299542 ret
loc_00299543:
    c.edx = 0u;  // 00299543 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.eax)) ? 1u : 0u);  // 00299547 setnle dl
    c.esi = Pop(c);  // 0029954A pop esi
    c.eax = c.edx;  // 0029954B mov eax, edx
    return Ret(c);  // 0029954D ret
loc_0029954E:
    c.eax = c.eax + 0x4u;  // 0029954E add eax, 0x04
    if (c.esi == 0x9u) {  // 00299554 jnz 0x00299566
        c.ecx = R32(c.ecx);  // 00299556 mov ecx, [ecx]
        Push(c, c.ecx);  // 00299558 push ecx
        Push(c, c.eax);  // 00299559 push eax
        CallAt(c, 0x001F1443, 0x0029955F);  // 0029955A call 0x001F1443
        c.esp = c.esp + 0x8u;  // 0029955F add esp, 0x08
        c.eax = 0u - c.eax;  // 00299562 neg eax
        c.esi = Pop(c);  // 00299564 pop esi
        return Ret(c);  // 00299565 ret
    }
    c.esi = R32(c.ecx);  // 00299566 mov esi, [ecx]
    Push(c, c.ebx);  // 00299568 push ebx
    // 00299569 lea esp, [esp] (filler)
loc_00299570:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 00299570 mov dl, byte ptr [eax]
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 00299572 mov bl, byte ptr [esi]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00299574 mov cl, dl
    below = (c.edx & 0xFF) < (c.ebx & 0xFF);
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_0029959B;  // 00299578 jnz 0x0029959B
    if ((c.ecx & 0xFF) != 0) {  // 0029957C jz 0x00299594
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0029957E mov dl, byte ptr [eax+0x01]
        SetLow8(c.ebx, uint32_t(R8(c.esi + 0x1u)));  // 00299581 mov bl, byte ptr [esi+0x01]
        SetLow8(c.ecx, (c.edx & 0xFF));  // 00299584 mov cl, dl
        below = (c.edx & 0xFF) < (c.ebx & 0xFF);
        if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_0029959B;  // 00299588 jnz 0x0029959B
        c.eax = c.eax + 0x2u;  // 0029958A add eax, 0x02
        c.esi = c.esi + 0x2u;  // 0029958D add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_00299570;  // 00299592 jnz 0x00299570
    }
    c.eax = 0u;  // 00299594 xor eax, eax
    c.ebx = Pop(c);  // 00299596 pop ebx
    c.eax = 0u - c.eax;  // 00299597 neg eax
    c.esi = Pop(c);  // 00299599 pop esi
    return Ret(c);  // 0029959A ret
loc_0029959B:
    c.eax = below ? 0xFFFFFFFFu : 1u;  // sbb eax, eax; sbb eax, -1
    c.ebx = Pop(c);  // 002995A0 pop ebx
    c.eax = 0u - c.eax;  // 002995A1 neg eax
    c.esi = Pop(c);  // 002995A3 pop esi
    return Ret(c);  // 002995A4 ret
loc_002995A5:
    CallAt(c, 0x00042460, 0x002995AA);  // 002995A5 call 0x00042460
loc_002995AA:
    c.eax = 0u;  // 002995AA xor eax, eax
    c.esi = Pop(c);  // 002995AC pop esi
    return Ret(c);  // 002995AD ret
}

// ParamSet_Resolve (0029B9F0)
// a parameter set (ecx) resolved against its definition's decision tree (+4, root +0x2c) into a choice (`out`): a
// stack of up to 0x80 nodes (locals of the game's frame) walked from the root; a leaf (its +0xc short with bit 15)
// has its choices gathered (ParamNode_CollectChoices); a branch on a parameter (the short's low 15 bits) the set does
// not hold takes all its children; otherwise each child (+4 children at +0, their value indexes at +8) is tested:
// for a parameter of kind 0 or 9 (the definition's +0x30 table +8) by a binary search with ParamSet_CompareValue (the
// one equal taken), else each by ParamSet_TestCondition (taken when it holds, a child with no value taken when the
// set's +0x238 bit for the parameter is clear). The child states are the game's own frame locals, kept from earlier
// calls where the search leaves them. eax as the code leaves it
void ParamSet_Resolve(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x628u;  // 0029B9F0 sub esp, 0x628
    Push(c, c.ebx);  // 0029B9F6 push ebx
    c.ebx = c.ecx;  // 0029B9F7 mov ebx, ecx
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x258u)));  // 0029B9F9 mov al, byte ptr [ebx+0x258]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0xCu, c.ebx);  // 0029BA01 mov [esp+0x0C], ebx
    if (ua != 0) goto loc_0029BA6A;  // 0029BA05 jnz 0x0029BA6A
    c.eax = R32(c.ebx + 0x4u);  // 0029BA07 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x2Cu);  // 0029BA0A mov ecx, [eax+0x2C]
    Push(c, c.ebp);  // 0029BA0D push ebp
    Push(c, c.esi);  // 0029BA0E push esi
    c.esi = 0x1u;  // 0029BA0F mov esi, 0x01
    Push(c, c.edi);  // 0029BA14 push edi
    W32(c.esp + 0x38u, c.ecx);  // 0029BA15 mov [esp+0x38], ecx
    W32(c.esp + 0x34u, c.esi);  // 0029BA19 mov [esp+0x34], esi
    // 0029BA1D lea ecx, [ecx] (filler)
loc_0029BA20:
    c.ecx = 0u;  // 0029BA20 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0029BA22 lea eax, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0029BA27 setle cl
    c.ecx = c.ecx - 1u;  // 0029BA2A dec ecx
    c.ecx = c.ecx & c.eax;  // 0029BA2B and ecx, eax
    ua = c.esi;
    c.ebp = R32(c.esp + c.ecx * 4 + 0x38u);  // 0029BA2F mov ebp, [esp+ecx*4+0x38]
    W32(c.esp + 0x1Cu, c.ebp);  // 0029BA33 mov [esp+0x1C], ebp
    if (ua != 0) {  // 0029BA37 jz 0x0029BA3D
        W32(c.esp + 0x34u, c.eax);  // 0029BA39 mov [esp+0x34], eax
    }
    c.esi = 0u;  // 0029BA3D xor esi, esi
    SetLow16(c.esi, uint32_t(R16(c.ebp + 0xCu)));  // 0029BA3F mov si, word ptr [ebp+0x0C]
    c.edx = c.esi;  // 0029BA43 mov edx, esi
    c.edx = c.edx >> 15u;  // 0029BA45 shr edx, 0x0F
    ua = (c.edx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x30u, c.esi);  // 0029BA4B mov [esp+0x30], esi
    if ((ua & ub) == 0) goto loc_0029BA74;  // 0029BA4F jz 0x0029BA74
    c.eax = R32(c.esp + 0x63Cu);  // 0029BA51 mov eax, [esp+0x63C]
    c.ecx = c.ebp;  // 0029BA58 mov ecx, ebp
    CallAt(c, 0x00296E50, 0x0029BA5F);  // 0029BA5A call 0x00296E50
loc_0029BA5F:
    c.esi = R32(c.esp + 0x34u);  // 0029BA5F mov esi, [esp+0x34]
loc_0029BA63:
    if (c.esi != 0) goto loc_0029BA20;  // 0029BA65 jnz 0x0029BA20
    c.edi = Pop(c);  // 0029BA67 pop edi
    c.esi = Pop(c);  // 0029BA68 pop esi
    c.ebp = Pop(c);  // 0029BA69 pop ebp
loc_0029BA6A:
    c.ebx = Pop(c);  // 0029BA6A pop ebx
    c.esp = c.esp + 0x628u;  // 0029BA6B add esp, 0x628
    return Ret(c, 0x4);  // 0029BA71 ret 0x04
loc_0029BA74:
    c.esi = c.esi & 0x7FFFu;  // 0029BA74 and esi, 0x7FFF
    c.ecx = c.esi;  // 0029BA7A mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 0029BA7C and ecx, 0x1F
    c.eax = 0x1u;  // 0029BA7F mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 0029BA84 shl eax, cl
    c.ecx = c.esi;  // 0029BA86 mov ecx, esi
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0029BA88 sar ecx, 0x05
    ua = R32(c.ebx + c.ecx * 4 + 0x210u); ub = c.eax;
    W8(c.esp + 0x17u, uint8_t(0x0u));  // 0029BA92 mov byte ptr [esp+0x17], 0x00
    if ((ua & ub) == 0) {  // 0029BA97 jnz 0x0029BAA3
        W8(c.esp + 0x17u, uint8_t(0x1u));  // 0029BA99 mov byte ptr [esp+0x17], 0x01
        goto loc_0029BC6A;  // 0029BA9E jmp 0x0029BC6A
    }
    c.ecx = uint32_t(R16(c.ebp + 0x4u));  // 0029BAA3 movzx ecx, word ptr [ebp+0x04]
    c.eax = 0u;  // 0029BAA7 xor eax, eax
    ua = c.ecx;
    W32(c.esp + 0x20u, c.eax);  // 0029BAAB mov [esp+0x20], eax
    W32(c.esp + 0x28u, c.ecx);  // 0029BAAF mov [esp+0x28], ecx
    if (int32_t(ua) <= 0) goto loc_0029BB87;  // 0029BAB3 jle 0x0029BB87
    c.ebx = R32(c.ebx + 0x4u);  // 0029BAB9 mov ebx, [ebx+0x04]
    c.edx = R32(c.ebp + 0x8u);  // 0029BABC mov edx, [ebp+0x08]
    W32(c.esp + 0x10u, c.ebx);  // 0029BABF mov [esp+0x10], ebx
    W32(c.esp + 0x2Cu, c.edx);  // 0029BAC3 mov [esp+0x2C], edx
    c.edi = 0u;  // 0029BAC7 xor edi, edi
    // 0029BAC9 lea esp, [esp] (filler)
loc_0029BAD0:
    c.ecx = R32(c.esp + 0x2Cu);  // 0029BAD0 mov ecx, [esp+0x2C]
    c.eax = (c.eax & 0xFFFF);  // 0029BAD4 movzx eax, ax
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 0029BAD7 movsx eax, word ptr [ecx+eax*2]
    ua = (c.eax & 0xFFFF); ub = 0xFFFFu;
    W32(c.esp + 0x24u, c.eax);  // 0029BADF mov [esp+0x24], eax
    if (ua == ub) goto loc_0029BB2C;  // 0029BAE3 jz 0x0029BB2C
    c.edx = uint32_t(R16(c.ebx + 0x1Eu));  // 0029BAE5 movzx edx, word ptr [ebx+0x1E]
    c.eax = 0u;  // 0029BAE9 xor eax, eax
    if (int32_t(c.edx) == 0) goto loc_0029BB0E;  // 0029BAED jbe 0x0029BB0E
    c.ecx = R32(c.ebx + 0x20u);  // 0029BAEF mov ecx, [ebx+0x20]
loc_0029BAF2:
    c.ebx = R32(c.ecx);  // 0029BAF2 mov ebx, [ecx]
    SetLow16(c.ebp, uint32_t(R16(c.esp + 0x30u)));  // 0029BAF4 mov bp, word ptr [esp+0x30]
    if (uint32_t(R16(c.ebx)) == (c.ebp & 0xFFFF)) goto loc_0029BB56;  // 0029BAFC jz 0x0029BB56
    c.eax = c.eax + 1u;  // 0029BAFE inc eax
    c.ecx = c.ecx + 0x4u;  // 0029BAFF add ecx, 0x04
    if (c.eax < c.edx) goto loc_0029BAF2;  // 0029BB04 jb 0x0029BAF2
    c.ebx = R32(c.esp + 0x10u);  // 0029BB06 mov ebx, [esp+0x10]
    c.ebp = R32(c.esp + 0x1Cu);  // 0029BB0A mov ebp, [esp+0x1C]
loc_0029BB0E:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029BB0E or eax, 0xFFFFFFFF
loc_0029BB11:
    c.ecx = uint32_t(R16(c.esp + 0x24u));  // 0029BB11 movzx ecx, word ptr [esp+0x24]
    c.edx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0029BB16 movsx edx, ax
    c.eax = R32(c.ebx + 0x20u);  // 0029BB19 mov eax, [ebx+0x20]
    c.eax = R32(c.eax + c.edx * 4);  // 0029BB1C mov eax, [eax+edx*4]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(R32(c.eax + 0x4u)));  // 0029BB1F imul ecx, [eax+0x04]
    c.ecx = c.ecx + R32(c.eax + 0x8u);  // 0029BB23 add ecx, [eax+0x08]
    ua = c.ecx;
    W32(c.esp + 0x24u, c.ecx);  // 0029BB26 mov [esp+0x24], ecx
    if (ua != 0) goto loc_0029BB60;  // 0029BB2A jnz 0x0029BB60
loc_0029BB2C:
    c.ecx = c.esi;  // 0029BB2C mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 0029BB2E and ecx, 0x1F
    c.edx = 0x1u;  // 0029BB31 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0029BB36 shl edx, cl
    c.ecx = R32(c.esp + 0x18u);  // 0029BB38 mov ecx, [esp+0x18]
    c.eax = c.esi;  // 0029BB3C mov eax, esi
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0029BB3E sar eax, 0x05
    c.edx = c.edx & R32(c.ecx + c.eax * 4 + 0x238u);  // 0029BB41 and edx, [ecx+eax*4+0x238]
    c.edx = 0u - c.edx;  // 0029BB48 neg edx
    c.edx = (c.edx != 0) ? 0xFFFFFFFFu : 0u;  // 0029BB4A sbb edx, edx
    c.edx = c.edx + 1u;  // 0029BB4C inc edx
    W32(c.esp + c.edi * 4 + 0x238u, c.edx);  // 0029BB4D mov [esp+edi*4+0x238], edx
    goto loc_0029BB6B;  // 0029BB54 jmp 0x0029BB6B
loc_0029BB56:
    c.ebx = R32(c.esp + 0x10u);  // 0029BB56 mov ebx, [esp+0x10]
    c.ebp = R32(c.esp + 0x1Cu);  // 0029BB5A mov ebp, [esp+0x1C]
    goto loc_0029BB11;  // 0029BB5E jmp 0x0029BB11
loc_0029BB60:
    W32(c.esp + c.edi * 4 + 0x238u, 0x2u);  // 0029BB60 mov dword ptr [esp+edi*4+0x238], 0x02
loc_0029BB6B:
    c.eax = R32(c.esp + 0x20u);  // 0029BB6B mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x28u);  // 0029BB6F mov ecx, [esp+0x28]
    c.eax = c.eax + 1u;  // 0029BB73 inc eax
    c.edi = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0029BB74 movsx edi, ax
    ua = c.edi; ub = c.ecx;
    W32(c.esp + 0x20u, c.eax);  // 0029BB79 mov [esp+0x20], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0029BAD0;  // 0029BB7D jl 0x0029BAD0
    c.ebx = R32(c.esp + 0x18u);  // 0029BB83 mov ebx, [esp+0x18]
loc_0029BB87:
    c.edx = R32(c.ebx + 0x4u);  // 0029BB87 mov edx, [ebx+0x04]
    c.eax = R32(c.edx + 0x30u);  // 0029BB8A mov eax, [edx+0x30]
    c.edx = R32(c.eax + 0x8u);  // 0029BB8D mov edx, [eax+0x08]
    c.eax = uint32_t(R8(c.edx + c.esi * 1));  // 0029BB90 movzx eax, byte ptr [edx+esi*1]
    if (c.eax == 0) goto loc_0029BCC8;  // 0029BB96 jz 0x0029BCC8
    if (c.eax == 0x9u) goto loc_0029BCC8;  // 0029BB9F jz 0x0029BCC8
    c.ebx = 0u;  // 0029BBA5 xor ebx, ebx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ebx);  // 0029BBA9 mov [esp+0x10], ebx
    if (int32_t(ua) == 0) goto loc_0029BC66;  // 0029BBAD jbe 0x0029BC66
    goto loc_0029BBC0;  // 0029BBB3 jmp 0x0029BBC0
loc_0029BBC0:
    if (R32(c.esp + c.ebx * 4 + 0x238u) != 0x2u) goto loc_0029BC55;  // 0029BBC8 jnz 0x0029BC55
    c.edx = R32(c.ebp + 0x8u);  // 0029BBCE mov edx, [ebp+0x08]
    c.eax = R32(c.esp + 0x18u);  // 0029BBD1 mov eax, [esp+0x18]
    c.esi = R32(c.eax + 0x4u);  // 0029BBD5 mov esi, [eax+0x04]
    c.ecx = (c.ebx & 0xFFFF);  // 0029BBD8 movzx ecx, bx
    SetLow16(c.edi, uint32_t(R16(c.edx + c.ecx * 2)));  // 0029BBDB mov di, word ptr [edx+ecx*2]
    if ((c.edi & 0xFFFF) == 0xFFFFu) {  // 0029BBE3 jnz 0x0029BBE9
        c.ecx = 0u;  // 0029BBE5 xor ecx, ecx
        goto loc_0029BC34;  // 0029BBE7 jmp 0x0029BC34
    }
    c.edx = uint32_t(R16(c.esi + 0x1Eu));  // 0029BBE9 movzx edx, word ptr [esi+0x1E]
    c.eax = 0u;  // 0029BBED xor eax, eax
    if (int32_t(c.edx) == 0) goto loc_0029BC1C;  // 0029BBF1 jbe 0x0029BC1C
    SetLow16(c.ebx, uint32_t(R16(c.ebp + 0xCu)));  // 0029BBF3 mov bx, word ptr [ebp+0x0C]
    c.ecx = R32(c.esi + 0x20u);  // 0029BBF7 mov ecx, [esi+0x20]
    // 0029BBFA lea ebx, [ebx] (filler)
loc_0029BC00:
    c.ebp = R32(c.ecx);  // 0029BC00 mov ebp, [ecx]
    if (uint32_t(R16(c.ebp)) == (c.ebx & 0xFFFF)) goto loc_0029BCBB;  // 0029BC06 jz 0x0029BCBB
    c.eax = c.eax + 1u;  // 0029BC0C inc eax
    c.ecx = c.ecx + 0x4u;  // 0029BC0D add ecx, 0x04
    if (c.eax < c.edx) goto loc_0029BC00;  // 0029BC12 jb 0x0029BC00
    c.ebp = R32(c.esp + 0x1Cu);  // 0029BC14 mov ebp, [esp+0x1C]
    c.ebx = R32(c.esp + 0x10u);  // 0029BC18 mov ebx, [esp+0x10]
loc_0029BC1C:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029BC1C or eax, 0xFFFFFFFF
loc_0029BC1F:
    c.ecx = R32(c.esi + 0x20u);  // 0029BC1F mov ecx, [esi+0x20]
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0029BC22 movsx eax, ax
    c.eax = R32(c.ecx + c.eax * 4);  // 0029BC25 mov eax, [ecx+eax*4]
    c.edx = R32(c.eax + 0x8u);  // 0029BC28 mov edx, [eax+0x08]
    c.ecx = (c.edi & 0xFFFF);  // 0029BC2B movzx ecx, di
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(R32(c.eax + 0x4u)));  // 0029BC2E imul ecx, [eax+0x04]
    c.ecx = c.ecx + c.edx;  // 0029BC32 add ecx, edx
loc_0029BC34:
    c.eax = R32(c.esp + 0x18u);  // 0029BC34 mov eax, [esp+0x18]
    c.edx = 0u;  // 0029BC38 xor edx, edx
    SetLow16(c.edx, uint32_t(R16(c.ebp + 0xCu)));  // 0029BC3A mov dx, word ptr [ebp+0x0C]
    c.edx = c.edx & 0x7FFFu;  // 0029BC3E and edx, 0x7FFF
    CallAt(c, 0x00299310, 0x0029BC49);  // 0029BC44 call 0x00299310
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 0029BC49 neg al
    c.eax = ((c.eax & 0xFF) != 0) ? 0xFFFFFFFFu : 0u;  // 0029BC4B sbb eax, eax
    c.eax = c.eax + 1u;  // 0029BC4D inc eax
    W32(c.esp + c.ebx * 4 + 0x238u, c.eax);  // 0029BC4E mov [esp+ebx*4+0x238], eax
loc_0029BC55:
    c.edx = uint32_t(R16(c.ebp + 0x4u));  // 0029BC55 movzx edx, word ptr [ebp+0x04]
    c.ebx = c.ebx + 1u;  // 0029BC59 inc ebx
    ua = c.ebx; ub = c.edx;
    W32(c.esp + 0x10u, c.ebx);  // 0029BC5C mov [esp+0x10], ebx
    if (ua < ub) goto loc_0029BBC0;  // 0029BC60 jb 0x0029BBC0
loc_0029BC66:
    c.ebx = R32(c.esp + 0x18u);  // 0029BC66 mov ebx, [esp+0x18]
loc_0029BC6A:
    c.ecx = uint32_t(R16(c.ebp + 0x4u));  // 0029BC6A movzx ecx, word ptr [ebp+0x04]
    c.eax = 0u;  // 0029BC6E xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0029BA5F;  // 0029BC72 jbe 0x0029BA5F
    c.esi = R32(c.esp + 0x34u);  // 0029BC78 mov esi, [esp+0x34]
    // 0029BC7C lea esp, [esp] (filler)
loc_0029BC80:
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x17u)));  // 0029BC80 mov dl, byte ptr [esp+0x17]
    if ((c.edx & 0xFF) == 0) {  // 0029BC86 jnz 0x0029BC93
        c.edx = R32(c.esp + c.eax * 4 + 0x238u);  // 0029BC88 mov edx, [esp+eax*4+0x238]
        if (c.edx != 0) goto loc_0029BCB1;  // 0029BC91 jnz 0x0029BCB1
    }
    if (int32_t(c.esi) >= int32_t(0x80u)) goto loc_0029BCB1;  // 0029BC99 jnl 0x0029BCB1
    c.edi = R32(c.ebp);  // 0029BC9B mov edi, [ebp]
    c.edx = (c.eax & 0xFFFF);  // 0029BC9E movzx edx, ax
    c.edx = R32(c.edi + c.edx * 4);  // 0029BCA1 mov edx, [edi+edx*4]
    W32(c.esp + c.esi * 4 + 0x38u, c.edx);  // 0029BCA4 mov [esp+esi*4+0x38], edx
    c.esi = R32(c.esp + 0x34u);  // 0029BCA8 mov esi, [esp+0x34]
    c.esi = c.esi + 1u;  // 0029BCAC inc esi
    W32(c.esp + 0x34u, c.esi);  // 0029BCAD mov [esp+0x34], esi
loc_0029BCB1:
    c.eax = c.eax + 1u;  // 0029BCB1 inc eax
    if (c.eax < c.ecx) goto loc_0029BC80;  // 0029BCB4 jb 0x0029BC80
    goto loc_0029BA63;  // 0029BCB6 jmp 0x0029BA63
loc_0029BCBB:
    c.ebp = R32(c.esp + 0x1Cu);  // 0029BCBB mov ebp, [esp+0x1C]
    c.ebx = R32(c.esp + 0x10u);  // 0029BCBF mov ebx, [esp+0x10]
    goto loc_0029BC1F;  // 0029BCC3 jmp 0x0029BC1F
loc_0029BCC8:
    c.eax = c.ecx;  // 0029BCC8 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0029BCCA cdq
    c.eax = c.eax - c.edx;  // 0029BCCB sub eax, edx
    c.esi = c.eax;  // 0029BCCD mov esi, eax
    c.esi = uint32_t(int32_t(c.esi) >> 1u);  // 0029BCCF sar esi, 0x01
    ua = c.esi; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, 0x0u);  // 0029BCD4 mov dword ptr [esp+0x20], 0x00
    W32(c.esp + 0x10u, c.ecx);  // 0029BCDC mov [esp+0x10], ecx
    if (ua == ub) goto loc_0029BC6A;  // 0029BCE0 jz 0x0029BC6A
loc_0029BCE2:
    c.ecx = R32(c.ebp + 0x8u);  // 0029BCE2 mov ecx, [ebp+0x08]
    c.edi = R32(c.ebx + 0x4u);  // 0029BCE5 mov edi, [ebx+0x04]
    c.eax = (c.esi & 0xFFFF);  // 0029BCE8 movzx eax, si
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 0029BCEB movsx eax, word ptr [ecx+eax*2]
    ua = (c.eax & 0xFFFF); ub = 0xFFFFu;
    W32(c.esp + 0x24u, c.esi);  // 0029BCF3 mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.eax);  // 0029BCF7 mov [esp+0x28], eax
    if (ua == ub) goto loc_0029BD42;  // 0029BCFB jz 0x0029BD42
    c.edx = uint32_t(R16(c.edi + 0x1Eu));  // 0029BCFD movzx edx, word ptr [edi+0x1E]
    c.eax = 0u;  // 0029BD01 xor eax, eax
    if (int32_t(c.edx) == 0) goto loc_0029BD28;  // 0029BD05 jbe 0x0029BD28
    SetLow16(c.ebx, uint32_t(R16(c.ebp + 0xCu)));  // 0029BD07 mov bx, word ptr [ebp+0x0C]
    c.ecx = R32(c.edi + 0x20u);  // 0029BD0B mov ecx, [edi+0x20]
    // 0029BD0E mov edi, edi (filler)
loc_0029BD10:
    c.ebp = R32(c.ecx);  // 0029BD10 mov ebp, [ecx]
    if (uint32_t(R16(c.ebp)) == (c.ebx & 0xFFFF)) goto loc_0029BD48;  // 0029BD16 jz 0x0029BD48
    c.eax = c.eax + 1u;  // 0029BD18 inc eax
    c.ecx = c.ecx + 0x4u;  // 0029BD19 add ecx, 0x04
    if (c.eax < c.edx) goto loc_0029BD10;  // 0029BD1E jb 0x0029BD10
    c.ebp = R32(c.esp + 0x1Cu);  // 0029BD20 mov ebp, [esp+0x1C]
    c.ebx = R32(c.esp + 0x18u);  // 0029BD24 mov ebx, [esp+0x18]
loc_0029BD28:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029BD28 or eax, 0xFFFFFFFF
loc_0029BD2B:
    c.ecx = uint32_t(R16(c.esp + 0x28u));  // 0029BD2B movzx ecx, word ptr [esp+0x28]
    c.edx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0029BD30 movsx edx, ax
    c.eax = R32(c.edi + 0x20u);  // 0029BD33 mov eax, [edi+0x20]
    c.eax = R32(c.eax + c.edx * 4);  // 0029BD36 mov eax, [eax+edx*4]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(R32(c.eax + 0x4u)));  // 0029BD39 imul ecx, [eax+0x04]
    c.ecx = c.ecx + R32(c.eax + 0x8u);  // 0029BD3D add ecx, [eax+0x08]
    if (c.ecx != 0) goto loc_0029BD52;  // 0029BD40 jnz 0x0029BD52
loc_0029BD42:
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) - 1u);  // 0029BD42 dec [esp+0x10]
    goto loc_0029BD75;  // 0029BD46 jmp 0x0029BD75
loc_0029BD48:
    c.ebp = R32(c.esp + 0x1Cu);  // 0029BD48 mov ebp, [esp+0x1C]
    c.ebx = R32(c.esp + 0x18u);  // 0029BD4C mov ebx, [esp+0x18]
    goto loc_0029BD2B;  // 0029BD50 jmp 0x0029BD2B
loc_0029BD52:
    c.edx = 0u;  // 0029BD52 xor edx, edx
    SetLow16(c.edx, uint32_t(R16(c.ebp + 0xCu)));  // 0029BD54 mov dx, word ptr [ebp+0x0C]
    c.eax = c.ebx;  // 0029BD58 mov eax, ebx
    c.edx = c.edx & 0x7FFFu;  // 0029BD5A and edx, 0x7FFF
    CallAt(c, 0x002994F0, 0x0029BD65);  // 0029BD60 call 0x002994F0
    if (c.eax == 0) goto loc_0029BD98;  // 0029BD67 jz 0x0029BD98
    if (int32_t(c.eax) > 0) {  // 0029BD69 jle 0x0029BD71
        W32(c.esp + 0x10u, c.esi);  // 0029BD6B mov [esp+0x10], esi
        goto loc_0029BD75;  // 0029BD6F jmp 0x0029BD75
    }
    W32(c.esp + 0x20u, c.esi);  // 0029BD71 mov [esp+0x20], esi
loc_0029BD75:
    c.edx = R32(c.esp + 0x20u);  // 0029BD75 mov edx, [esp+0x20]
    c.ecx = R32(c.esp + 0x10u);  // 0029BD79 mov ecx, [esp+0x10]
    c.eax = c.ecx + c.edx * 1;  // 0029BD7D lea eax, [ecx+edx*1]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0029BD80 cdq
    c.eax = c.eax - c.edx;  // 0029BD81 sub eax, edx
    c.esi = c.eax;  // 0029BD83 mov esi, eax
    c.eax = R32(c.esp + 0x24u);  // 0029BD85 mov eax, [esp+0x24]
    c.esi = uint32_t(int32_t(c.esi) >> 1u);  // 0029BD89 sar esi, 0x01
    if (c.eax != c.esi) goto loc_0029BCE2;  // 0029BD8D jnz 0x0029BCE2
    goto loc_0029BC6A;  // 0029BD93 jmp 0x0029BC6A
loc_0029BD98:
    W32(c.esp + c.esi * 4 + 0x238u, 0x0u);  // 0029BD98 mov dword ptr [esp+esi*4+0x238], 0x00
    goto loc_0029BC6A;  // 0029BDA3 jmp 0x0029BC6A
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002994F0) { decomp::exact::ParamSet_CompareValue(ctx); }
DECOMP_FUNC(0029B9F0) { decomp::exact::ParamSet_Resolve(ctx); }
