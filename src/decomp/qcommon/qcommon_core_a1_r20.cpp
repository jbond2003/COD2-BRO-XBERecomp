// qcommon / core, agent 1 round 20: the file close and read wrappers, the string split at a character and the memory pools' small methods, drafted by tools/decomp/draft.py and reviewed line by line against the
// game's listing (each line keeps the instruction it comes from): the same registers, pushes and return addresses
// as the game. Named from their callees and data.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// EmptyStub_44100 (00044100): returns at once
void EmptyStub_44100(X86Context& c) {
    return Ret(c);  // 00044100 ret
}

// FS_FClose (00044120): (the file) closed (fclose, jumped to) when it is not 0; else 0
void FS_FClose(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00044120 mov ecx, [esp+0x04]
    c.eax = 0u;  // 00044124 xor eax, eax
    if (c.ecx != 0) {  // 00044128 jz 0x00044133
        W32(c.esp + 0x4u, c.ecx);  // 0004412A mov [esp+0x04], ecx
        return Jump(c, 0x001F0790);  // 0004412E jmp 0x001F0790
    }
    return Ret(c);  // 00044133 ret
}

// FS_FRead (00044140): (the buffer, the size, the file) fread of size bytes (one item of that size: buffer, 1, size, file); returns what fread returns
void FS_FRead(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00044140 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 00044144 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00044148 mov edx, [esp+0x04]
    Push(c, c.eax);  // 0004414C push eax
    Push(c, 0x1u);  // 0004414D push 0x01
    Push(c, c.ecx);  // 0004414F push ecx
    Push(c, c.edx);  // 00044150 push edx
    CallAt(c, 0x001F047D, 0x00044156);  // 00044151 call 0x001F047D
    c.esp = c.esp + 0x10u;  // 00044156 add esp, 0x10
    return Ret(c);  // 00044159 ret
}

// Q_SplitAtChar (00044430): (head, head length out, text, text length in/out, separator, the cut's limit) the text searched for the separator within its length: found, the part before it goes to head and the part after it back into the text (Q_strncpySubLen twice, through a 512-byte copy); not found, the whole text goes to head with its length, and the text is emptied with length 0
void Q_SplitAtChar(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x200u;  // 00044430 sub esp, 0x200
    Push(c, c.ebp);  // 00044436 push ebp
    c.ebp = R32(c.esp + 0x214u);  // 00044437 mov ebp, [esp+0x214]
    c.eax = R32(c.ebp);  // 0004443E mov eax, [ebp]
    Push(c, c.esi);  // 00044441 push esi
    c.esi = 0u;  // 00044442 xor esi, esi
    ua = c.eax;
    Push(c, c.edi);  // 00044446 push edi
    c.edi = R32(c.esp + 0x218u);  // 00044447 mov edi, [esp+0x218]
    if (int32_t(ua) <= 0) goto loc_00044464;  // 0004444E jle 0x00044464
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x220u)));  // 00044450 mov cl, byte ptr [esp+0x220]
loc_00044457:
    if (uint32_t(R8(c.esi + c.edi * 1)) == (c.ecx & 0xFF)) goto loc_00044464;  // 0004445A jz 0x00044464
    c.edx = R32(c.ebp);  // 0004445C mov edx, [ebp]
    c.esi = c.esi + 1u;  // 0004445F inc esi
    if (int32_t(c.esi) < int32_t(c.edx)) goto loc_00044457;  // 00044462 jl 0x00044457
loc_00044464:
    ua = c.esi; ub = c.eax;
    c.eax = c.edi;  // 00044466 mov eax, edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_000444C5;  // 00044468 jnl 0x000444C5
    c.edx = c.esp + 0xCu;  // 0004446A lea edx, [esp+0x0C]
    c.edx = c.edx - c.edi;  // 0004446E sub edx, edi
loc_00044470:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00044470 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 00044472 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 00044475 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00044470;  // 00044478 jnz 0x00044470
    c.ecx = R32(c.esp + 0x214u);  // 0004447A mov ecx, [esp+0x214]
    c.edx = R32(c.esp + 0x210u);  // 00044481 mov edx, [esp+0x210]
    Push(c, c.ebx);  // 00044488 push ebx
    c.ebx = R32(c.esp + 0x228u);  // 00044489 mov ebx, [esp+0x228]
    Push(c, c.ebx);  // 00044490 push ebx
    Push(c, c.esi);  // 00044491 push esi
    Push(c, 0x0u);  // 00044492 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00044494 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00044498 push eax
    Push(c, c.ecx);  // 00044499 push ecx
    Push(c, c.edx);  // 0004449A push edx
    CallAt(c, 0x000443E0, 0x000444A0);  // 0004449B call 0x000443E0
    c.ecx = R32(c.ebp);  // 000444A0 mov ecx, [ebp]
    c.eax = c.esi + 0x1u;  // 000444A3 lea eax, [esi+0x01]
    Push(c, c.ebx);  // 000444A6 push ebx
    c.ecx = c.ecx - c.eax;  // 000444A7 sub ecx, eax
    Push(c, c.ecx);  // 000444A9 push ecx
    Push(c, c.eax);  // 000444AA push eax
    c.edx = c.esp + 0x34u;  // 000444AB lea edx, [esp+0x34]
    Push(c, c.edx);  // 000444AF push edx
    Push(c, c.ebp);  // 000444B0 push ebp
    Push(c, c.edi);  // 000444B1 push edi
    CallAt(c, 0x000443E0, 0x000444B7);  // 000444B2 call 0x000443E0
    c.esp = c.esp + 0x30u;  // 000444B7 add esp, 0x30
    c.ebx = Pop(c);  // 000444BA pop ebx
    c.edi = Pop(c);  // 000444BB pop edi
    c.esi = Pop(c);  // 000444BC pop esi
    c.ebp = Pop(c);  // 000444BD pop ebp
    c.esp = c.esp + 0x200u;  // 000444BE add esp, 0x200
    return Ret(c);  // 000444C4 ret
loc_000444C5:
    c.edx = R32(c.esp + 0x210u);  // 000444C5 mov edx, [esp+0x210]
    c.edx = c.edx - c.edi;  // 000444CC sub edx, edi
    c.edi = c.edi;  // 000444CE mov edi, edi
loc_000444D0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 000444D0 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 000444D2 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 000444D5 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_000444D0;  // 000444D8 jnz 0x000444D0
    c.eax = R32(c.ebp);  // 000444DA mov eax, [ebp]
    c.ecx = R32(c.esp + 0x214u);  // 000444DD mov ecx, [esp+0x214]
    W32(c.ecx, c.eax);  // 000444E4 mov [ecx], eax
    W8(c.edi, uint8_t(0x0u));  // 000444E6 mov byte ptr [edi], 0x00
    c.edi = Pop(c);  // 000444E9 pop edi
    c.esi = Pop(c);  // 000444EA pop esi
    W32(c.ebp, 0x0u);  // 000444EB mov dword ptr [ebp], 0x00
    c.ebp = Pop(c);  // 000444F2 pop ebp
    c.esp = c.esp + 0x200u;  // 000444F3 add esp, 0x200
    return Ret(c);  // 000444F9 ret
}

// MemBlock_FreeData (000445B0): (ecx the block) its data (+0x18) freed (Z_Free)
void MemBlock_FreeData(X86Context& c) {
    c.eax = R32(c.ecx + 0x18u);  // 000445B0 mov eax, [ecx+0x18]
    Push(c, c.eax);  // 000445B3 push eax
    CallAt(c, 0x000428D0, 0x000445B9);  // 000445B4 call 0x000428D0
    c.ecx = Pop(c);  // 000445B9 pop ecx
    return Ret(c);  // 000445BA ret
}

// EmptyStub_445C0 (000445C0): returns at once
void EmptyStub_445C0(X86Context& c) {
    return Ret(c);  // 000445C0 ret
}

// MemTag_Init (00044600): (ecx the tag; a short, ret 4) the short at +0 and 0 at +2; returns the tag
void MemTag_Init(X86Context& c) {
    c.eax = c.ecx;  // 00044600 mov eax, ecx
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0x4u)));  // 00044602 mov cx, word ptr [esp+0x04]
    W16(c.eax, uint16_t((c.ecx & 0xFFFF)));  // 00044607 mov word ptr [eax], cx
    W16(c.eax + 0x2u, uint16_t(0x0u));  // 0004460A mov word ptr [eax+0x02], 0x00
    return Ret(c, 0x4);  // 00044610 ret 0x04
}

// MemPoolSet_TotalCapacity (000446B0): (ecx the set: count +0, pool pointers from +4) the sum of each pool's +0 times +4
void MemPoolSet_TotalCapacity(X86Context& c) {
    Push(c, c.esi);  // 000446B0 push esi
    c.esi = R32(c.ecx);  // 000446B1 mov esi, [ecx]
    c.edx = c.ecx + 0x4u;  // 000446B3 lea edx, [ecx+0x04]
    c.esi = c.ecx + c.esi * 4 + 0x4u;  // 000446B6 lea esi, [ecx+esi*4+0x04]
    c.eax = 0u;  // 000446BA xor eax, eax
    if (c.edx == c.esi) goto loc_000446D3;  // 000446BE jz 0x000446D3
    Push(c, c.edi);  // 000446C0 push edi
loc_000446C1:
    c.ecx = R32(c.edx);  // 000446C1 mov ecx, [edx]
    c.edi = R32(c.ecx + 0x4u);  // 000446C3 mov edi, [ecx+0x04]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(R32(c.ecx)));  // 000446C6 imul edi, [ecx]
    c.edx = c.edx + 0x4u;  // 000446C9 add edx, 0x04
    c.eax = c.eax + c.edi;  // 000446CC add eax, edi
    if (c.edx != c.esi) goto loc_000446C1;  // 000446D0 jnz 0x000446C1
    c.edi = Pop(c);  // 000446D2 pop edi
loc_000446D3:
    c.esi = Pop(c);  // 000446D3 pop esi
    return Ret(c);  // 000446D4 ret
}

// MemPoolSet_TotalUsed (000446E0): (ecx the set: count +0, pool pointers from +4) the sum of each pool's +0 times +8
void MemPoolSet_TotalUsed(X86Context& c) {
    Push(c, c.esi);  // 000446E0 push esi
    c.esi = R32(c.ecx);  // 000446E1 mov esi, [ecx]
    c.edx = c.ecx + 0x4u;  // 000446E3 lea edx, [ecx+0x04]
    c.esi = c.ecx + c.esi * 4 + 0x4u;  // 000446E6 lea esi, [ecx+esi*4+0x04]
    c.eax = 0u;  // 000446EA xor eax, eax
    if (c.edx == c.esi) goto loc_00044703;  // 000446EE jz 0x00044703
    Push(c, c.edi);  // 000446F0 push edi
loc_000446F1:
    c.ecx = R32(c.edx);  // 000446F1 mov ecx, [edx]
    c.edi = R32(c.ecx + 0x8u);  // 000446F3 mov edi, [ecx+0x08]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(R32(c.ecx)));  // 000446F6 imul edi, [ecx]
    c.edx = c.edx + 0x4u;  // 000446F9 add edx, 0x04
    c.eax = c.eax + c.edi;  // 000446FC add eax, edi
    if (c.edx != c.esi) goto loc_000446F1;  // 00044700 jnz 0x000446F1
    c.edi = Pop(c);  // 00044702 pop edi
loc_00044703:
    c.esi = Pop(c);  // 00044703 pop esi
    return Ret(c);  // 00044704 ret
}

// MemPool_PushFree (00044750): (ecx the pool; a block, ret 4) the free count (+8) raised and the block's link word (+4) pushed on the free list (+0x24)
void MemPool_PushFree(X86Context& c) {
    W32(c.ecx + 0x8u, R32(c.ecx + 0x8u) + 1u);  // 00044750 inc [ecx+0x08]
    c.eax = R32(c.esp + 0x4u);  // 00044753 mov eax, [esp+0x04]
    c.edx = R32(c.ecx + 0x24u);  // 00044757 mov edx, [ecx+0x24]
    c.eax = c.eax + 0x4u;  // 0004475A add eax, 0x04
    W32(c.eax, c.edx);  // 0004475D mov [eax], edx
    W32(c.ecx + 0x24u, c.eax);  // 0004475F mov [ecx+0x24], eax
    return Ret(c, 0x4);  // 00044762 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00044100) { decomp::EmptyStub_44100(ctx); }
DECOMP_FUNC(00044120) { decomp::FS_FClose(ctx); }
DECOMP_FUNC(00044140) { decomp::FS_FRead(ctx); }
DECOMP_FUNC(00044430) { decomp::Q_SplitAtChar(ctx); }
DECOMP_FUNC(000445B0) { decomp::MemBlock_FreeData(ctx); }
DECOMP_FUNC(000445C0) { decomp::EmptyStub_445C0(ctx); }
DECOMP_FUNC(00044600) { decomp::MemTag_Init(ctx); }
DECOMP_FUNC(000446B0) { decomp::MemPoolSet_TotalCapacity(ctx); }
DECOMP_FUNC(000446E0) { decomp::MemPoolSet_TotalUsed(ctx); }
DECOMP_FUNC(00044750) { decomp::MemPool_PushFree(ctx); }
