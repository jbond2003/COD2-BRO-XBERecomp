// Skip list searches of the engine's caches (textures, animations, shaders): 32-byte keys compared word by word.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// nglTextureList_Find: the texture skip list (this+4) searched for the 32-byte key given (ret 4): from the top level down, each node's item compared word by word with its key at +0x54; the item when equal, else 0
void nglTextureList_Find(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx + 0x4u;  // 00063DA0 add ecx, 0x04
    goto loc_00063DB0;  // 00063DA3 jmp 0x00063DB0
loc_00063DB0:
    c.eax = R32(c.ecx + 0x8u);  // 00063DB0 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x8u;  // 00063DB3 sub esp, 0x08
    if (c.eax == 0) {  // 00063DB8 jnz 0x00063DC0
        c.esp = c.esp + 0x8u;  // 00063DBA add esp, 0x08
        return Ret(c, 0x4);  // 00063DBD ret 0x04
    }
    c.ecx = R32(c.ecx + 0xCu);  // 00063DC0 mov ecx, [ecx+0x0C]
    Push(c, c.ebx);  // 00063DC3 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00063DC4 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 00063DC8 push ebp
    Push(c, c.esi);  // 00063DC9 push esi
    W32(c.esp + 0x10u, c.eax);  // 00063DCA mov [esp+0x10], eax
    W32(c.esp + 0xCu, c.ecx);  // 00063DCE mov [esp+0x0C], ecx
    Push(c, c.edi);  // 00063DD2 push edi
loc_00063DD3:
    c.eax = R32(c.esp + 0x14u);  // 00063DD3 mov eax, [esp+0x14]
    c.esi = R32(c.eax + c.ecx * 4 + 0x4u);  // 00063DD7 mov esi, [eax+ecx*4+0x04]
    if (c.esi == 0) goto loc_00063E2E;  // 00063DDD jz 0x00063E2E
loc_00063DE0:
    c.ecx = R32(c.esi);  // 00063DE0 mov ecx, [esi]
    c.ecx = c.ecx + 0x54u;  // 00063DE2 add ecx, 0x54
    c.edi = c.ecx;  // 00063DE5 mov edi, ecx
    c.eax = 0u;  // 00063DE7 xor eax, eax
    c.edx = c.ebx;  // 00063DE9 mov edx, ebx
    c.edi = c.edi - c.ebx;  // 00063DEB sub edi, ebx
    c.ecx = c.ecx;  // 00063DED lea ecx, [ecx]
loc_00063DF0:
    c.ebp = R32(c.edi + c.edx * 1);  // 00063DF0 mov ebp, [edi+edx*1]
    if (c.ebp != R32(c.edx)) goto loc_00063E0C;  // 00063DF5 jnz 0x00063E0C
    c.eax = c.eax + 1u;  // 00063DF7 inc eax
    c.edx = c.edx + 0x4u;  // 00063DF8 add edx, 0x04
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_00063DF0;  // 00063DFE jl 0x00063DF0
loc_00063E00:
    c.eax = R32(c.esi);  // 00063E00 mov eax, [esi]
    c.edi = Pop(c);  // 00063E02 pop edi
    c.esi = Pop(c);  // 00063E03 pop esi
    c.ebp = Pop(c);  // 00063E04 pop ebp
    c.ebx = Pop(c);  // 00063E05 pop ebx
    c.esp = c.esp + 0x8u;  // 00063E06 add esp, 0x08
    return Ret(c, 0x4);  // 00063E09 ret 0x04
loc_00063E0C:
    c.ecx = R32(c.ecx + c.eax * 4);  // 00063E0C mov ecx, [ecx+eax*4]
    c.eax = (R32(c.ebx+c.eax*4) < c.ecx) ? 0xFFFFFFFFu : 0u;  // 00063E0F cmp [ebx+eax*4], ecx / 00063E12 sbb eax, eax
    c.eax = c.eax & 0x2u;  // 00063E14 and eax, 0x02
    c.eax = c.eax - 1u;  // 00063E17 dec eax
    if (c.eax == 0) goto loc_00063E00;  // 00063E18 jz 0x00063E00
    if (int32_t(c.eax) > 0) goto loc_00063E2E;  // 00063E1C jnle 0x00063E2E
    c.edx = R32(c.esp + 0x10u);  // 00063E1E mov edx, [esp+0x10]
    W32(c.esp + 0x14u, c.esi);  // 00063E22 mov [esp+0x14], esi
    c.esi = R32(c.esi + c.edx * 4 + 0x4u);  // 00063E26 mov esi, [esi+edx*4+0x04]
    if (c.esi != 0) goto loc_00063DE0;  // 00063E2C jnz 0x00063DE0
loc_00063E2E:
    c.ecx = R32(c.esp + 0x10u);  // 00063E2E mov ecx, [esp+0x10]
    c.ecx = c.ecx - 1u;  // 00063E32 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 00063E33 mov [esp+0x10], ecx
    if (int32_t(ua) >= 0) goto loc_00063DD3;  // 00063E37 jns 0x00063DD3
    if (c.esi == 0) goto loc_00063E60;  // 00063E3B jz 0x00063E60
    c.esi = R32(c.esi);  // 00063E3D mov esi, [esi]
    c.ecx = 0u;  // 00063E3F xor ecx, ecx
    c.edx = c.esi + 0x54u;  // 00063E41 lea edx, [esi+0x54]
loc_00063E44:
    c.eax = R32(c.edx);  // 00063E44 mov eax, [edx]
    if (c.eax != R32(c.ebx + c.ecx * 4)) goto loc_00063E60;  // 00063E49 jnz 0x00063E60
    c.ecx = c.ecx + 1u;  // 00063E4B inc ecx
    c.edx = c.edx + 0x4u;  // 00063E4C add edx, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_00063E44;  // 00063E52 jl 0x00063E44
    c.edi = Pop(c);  // 00063E54 pop edi
    c.eax = c.esi;  // 00063E55 mov eax, esi
    c.esi = Pop(c);  // 00063E57 pop esi
    c.ebp = Pop(c);  // 00063E58 pop ebp
    c.ebx = Pop(c);  // 00063E59 pop ebx
    c.esp = c.esp + 0x8u;  // 00063E5A add esp, 0x08
    return Ret(c, 0x4);  // 00063E5D ret 0x04
loc_00063E60:
    c.edi = Pop(c);  // 00063E60 pop edi
    c.esi = Pop(c);  // 00063E61 pop esi
    c.ebp = Pop(c);  // 00063E62 pop ebp
    c.eax = 0u;  // 00063E63 xor eax, eax
    c.ebx = Pop(c);  // 00063E65 pop ebx
    c.esp = c.esp + 0x8u;  // 00063E66 add esp, 0x08
    return Ret(c, 0x4);  // 00063E69 ret 0x04
}

// nglSkipList_FindFrom: the rest of a skip list search entered with the head in eax and the list in ecx (ret 4, the caller's 8-byte frame): the item whose 32-byte key at +0x54 equals the key given, else 0
void nglSkipList_FindFrom(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.ecx + 0xCu);  // 00064090 mov ecx, [ecx+0x0C]
    Push(c, c.ebx);  // 00064093 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00064094 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 00064098 push ebp
    Push(c, c.esi);  // 00064099 push esi
    W32(c.esp + 0x10u, c.eax);  // 0006409A mov [esp+0x10], eax
    W32(c.esp + 0xCu, c.ecx);  // 0006409E mov [esp+0x0C], ecx
    Push(c, c.edi);  // 000640A2 push edi
loc_000640A3:
    c.eax = R32(c.esp + 0x14u);  // 000640A3 mov eax, [esp+0x14]
    c.edx = R32(c.eax + c.ecx * 4 + 0x4u);  // 000640A7 mov edx, [eax+ecx*4+0x04]
    if (c.edx == 0) goto loc_000640FE;  // 000640AD jz 0x000640FE
loc_000640B0:
    c.edi = R32(c.edx);  // 000640B0 mov edi, [edx]
    c.esi = c.edi;  // 000640B2 mov esi, edi
    c.eax = 0u;  // 000640B4 xor eax, eax
    c.ecx = c.ebx;  // 000640B6 mov ecx, ebx
    c.esi = c.esi - c.ebx;  // 000640B8 sub esi, ebx
    c.ebx = c.ebx;  // 000640BA lea ebx, [ebx]
loc_000640C0:
    c.ebp = R32(c.esi + c.ecx * 1);  // 000640C0 mov ebp, [esi+ecx*1]
    if (c.ebp != R32(c.ecx)) goto loc_000640DC;  // 000640C5 jnz 0x000640DC
    c.eax = c.eax + 1u;  // 000640C7 inc eax
    c.ecx = c.ecx + 0x4u;  // 000640C8 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_000640C0;  // 000640CE jl 0x000640C0
loc_000640D0:
    c.eax = R32(c.edx);  // 000640D0 mov eax, [edx]
    c.edi = Pop(c);  // 000640D2 pop edi
    c.esi = Pop(c);  // 000640D3 pop esi
    c.ebp = Pop(c);  // 000640D4 pop ebp
    c.ebx = Pop(c);  // 000640D5 pop ebx
    c.esp = c.esp + 0x8u;  // 000640D6 add esp, 0x08
    return Ret(c, 0x4);  // 000640D9 ret 0x04
loc_000640DC:
    c.ecx = R32(c.edi + c.eax * 4);  // 000640DC mov ecx, [edi+eax*4]
    c.eax = (R32(c.ebx+c.eax*4) < c.ecx) ? 0xFFFFFFFFu : 0u;  // 000640DF cmp [ebx+eax*4], ecx / 000640E2 sbb eax, eax
    c.eax = c.eax & 0x2u;  // 000640E4 and eax, 0x02
    c.eax = c.eax - 1u;  // 000640E7 dec eax
    if (c.eax == 0) goto loc_000640D0;  // 000640E8 jz 0x000640D0
    if (int32_t(c.eax) > 0) goto loc_000640FE;  // 000640EC jnle 0x000640FE
    c.eax = R32(c.esp + 0x10u);  // 000640EE mov eax, [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 000640F2 mov [esp+0x14], edx
    c.edx = R32(c.edx + c.eax * 4 + 0x4u);  // 000640F6 mov edx, [edx+eax*4+0x04]
    if (c.edx != 0) goto loc_000640B0;  // 000640FC jnz 0x000640B0
loc_000640FE:
    c.ecx = R32(c.esp + 0x10u);  // 000640FE mov ecx, [esp+0x10]
    c.ecx = c.ecx - 1u;  // 00064102 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 00064103 mov [esp+0x10], ecx
    if (int32_t(ua) >= 0) goto loc_000640A3;  // 00064107 jns 0x000640A3
    if (c.edx == 0) goto loc_00064131;  // 0006410B jz 0x00064131
    c.edx = R32(c.edx);  // 0006410D mov edx, [edx]
    c.esi = c.edx;  // 0006410F mov esi, edx
    c.ecx = 0u;  // 00064111 xor ecx, ecx
    c.esi = c.esi - c.ebx;  // 00064113 sub esi, ebx
loc_00064115:
    c.eax = R32(c.esi + c.ebx * 1);  // 00064115 mov eax, [esi+ebx*1]
    if (c.eax != R32(c.ebx)) goto loc_00064131;  // 0006411A jnz 0x00064131
    c.ecx = c.ecx + 1u;  // 0006411C inc ecx
    c.ebx = c.ebx + 0x4u;  // 0006411D add ebx, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_00064115;  // 00064123 jl 0x00064115
    c.edi = Pop(c);  // 00064125 pop edi
    c.esi = Pop(c);  // 00064126 pop esi
    c.ebp = Pop(c);  // 00064127 pop ebp
    c.eax = c.edx;  // 00064128 mov eax, edx
    c.ebx = Pop(c);  // 0006412A pop ebx
    c.esp = c.esp + 0x8u;  // 0006412B add esp, 0x08
    return Ret(c, 0x4);  // 0006412E ret 0x04
loc_00064131:
    c.edi = Pop(c);  // 00064131 pop edi
    c.esi = Pop(c);  // 00064132 pop esi
    c.ebp = Pop(c);  // 00064133 pop ebp
    c.eax = 0u;  // 00064134 xor eax, eax
    c.ebx = Pop(c);  // 00064136 pop ebx
    c.esp = c.esp + 0x8u;  // 00064137 add esp, 0x08
    return Ret(c, 0x4);  // 0006413A ret 0x04
}

// nglSkipList_FindKeyed: a skip list (this+4) searched for the 32-byte key given (ret 4), each node's item's first word pointing at its key; the bottom candidate confirmed with 0x1b8f0; the item or 0
void nglSkipList_FindKeyed(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx + 0x4u;  // 00069F20 add ecx, 0x04
    goto loc_00069F30;  // 00069F23 jmp 0x00069F30
loc_00069F30:
    c.eax = R32(c.ecx + 0x8u);  // 00069F30 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x8u;  // 00069F33 sub esp, 0x08
    if (c.eax == 0) {  // 00069F38 jnz 0x00069F40
        c.esp = c.esp + 0x8u;  // 00069F3A add esp, 0x08
        return Ret(c, 0x4);  // 00069F3D ret 0x04
    }
    c.ecx = R32(c.ecx + 0xCu);  // 00069F40 mov ecx, [ecx+0x0C]
    Push(c, c.ebx);  // 00069F43 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00069F44 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 00069F48 push ebp
    Push(c, c.esi);  // 00069F49 push esi
    W32(c.esp + 0x10u, c.eax);  // 00069F4A mov [esp+0x10], eax
    W32(c.esp + 0xCu, c.ecx);  // 00069F4E mov [esp+0x0C], ecx
    Push(c, c.edi);  // 00069F52 push edi
loc_00069F53:
    c.eax = R32(c.esp + 0x14u);  // 00069F53 mov eax, [esp+0x14]
    c.edx = R32(c.eax + c.ecx * 4 + 0x4u);  // 00069F57 mov edx, [eax+ecx*4+0x04]
    if (c.edx == 0) goto loc_00069FAE;  // 00069F5D jz 0x00069FAE
loc_00069F60:
    c.ecx = R32(c.edx);  // 00069F60 mov ecx, [edx]
    c.edi = R32(c.ecx);  // 00069F62 mov edi, [ecx]
    c.esi = c.edi;  // 00069F64 mov esi, edi
    c.eax = 0u;  // 00069F66 xor eax, eax
    c.ecx = c.ebx;  // 00069F68 mov ecx, ebx
    c.esi = c.esi - c.ebx;  // 00069F6A sub esi, ebx
    c.esp = c.esp;  // 00069F6C lea esp, [esp]
loc_00069F70:
    c.ebp = R32(c.esi + c.ecx * 1);  // 00069F70 mov ebp, [esi+ecx*1]
    if (c.ebp != R32(c.ecx)) goto loc_00069F8C;  // 00069F75 jnz 0x00069F8C
    c.eax = c.eax + 1u;  // 00069F77 inc eax
    c.ecx = c.ecx + 0x4u;  // 00069F78 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_00069F70;  // 00069F7E jl 0x00069F70
loc_00069F80:
    c.eax = R32(c.edx);  // 00069F80 mov eax, [edx]
    c.edi = Pop(c);  // 00069F82 pop edi
    c.esi = Pop(c);  // 00069F83 pop esi
    c.ebp = Pop(c);  // 00069F84 pop ebp
    c.ebx = Pop(c);  // 00069F85 pop ebx
    c.esp = c.esp + 0x8u;  // 00069F86 add esp, 0x08
    return Ret(c, 0x4);  // 00069F89 ret 0x04
loc_00069F8C:
    c.ecx = R32(c.edi + c.eax * 4);  // 00069F8C mov ecx, [edi+eax*4]
    c.eax = (R32(c.ebx+c.eax*4) < c.ecx) ? 0xFFFFFFFFu : 0u;  // 00069F8F cmp [ebx+eax*4], ecx / 00069F92 sbb eax, eax
    c.eax = c.eax & 0x2u;  // 00069F94 and eax, 0x02
    c.eax = c.eax - 1u;  // 00069F97 dec eax
    if (c.eax == 0) goto loc_00069F80;  // 00069F98 jz 0x00069F80
    if (int32_t(c.eax) > 0) goto loc_00069FAE;  // 00069F9C jnle 0x00069FAE
    c.eax = R32(c.esp + 0x10u);  // 00069F9E mov eax, [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 00069FA2 mov [esp+0x14], edx
    c.edx = R32(c.edx + c.eax * 4 + 0x4u);  // 00069FA6 mov edx, [edx+eax*4+0x04]
    if (c.edx != 0) goto loc_00069F60;  // 00069FAC jnz 0x00069F60
loc_00069FAE:
    c.ecx = R32(c.esp + 0x10u);  // 00069FAE mov ecx, [esp+0x10]
    c.ecx = c.ecx - 1u;  // 00069FB2 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 00069FB3 mov [esp+0x10], ecx
    if (int32_t(ua) >= 0) goto loc_00069F53;  // 00069FB7 jns 0x00069F53
    if (c.edx == 0) goto loc_00069FD7;  // 00069FBB jz 0x00069FD7
    c.esi = R32(c.edx);  // 00069FBD mov esi, [edx]
    c.ecx = R32(c.esi);  // 00069FBF mov ecx, [esi]
    Push(c, c.ebx);  // 00069FC1 push ebx
    CallAt(c, 0x0001B8F0, 0x00069FC7);  // 00069FC2 call 0x0001B8F0
    if ((c.eax & 0xFF) == 0) goto loc_00069FD7;  // 00069FC9 jz 0x00069FD7
    c.edi = Pop(c);  // 00069FCB pop edi
    c.eax = c.esi;  // 00069FCC mov eax, esi
    c.esi = Pop(c);  // 00069FCE pop esi
    c.ebp = Pop(c);  // 00069FCF pop ebp
    c.ebx = Pop(c);  // 00069FD0 pop ebx
    c.esp = c.esp + 0x8u;  // 00069FD1 add esp, 0x08
    return Ret(c, 0x4);  // 00069FD4 ret 0x04
loc_00069FD7:
    c.edi = Pop(c);  // 00069FD7 pop edi
    c.esi = Pop(c);  // 00069FD8 pop esi
    c.ebp = Pop(c);  // 00069FD9 pop ebp
    c.eax = 0u;  // 00069FDA xor eax, eax
    c.ebx = Pop(c);  // 00069FDC pop ebx
    c.esp = c.esp + 0x8u;  // 00069FDD add esp, 0x08
    return Ret(c, 0x4);  // 00069FE0 ret 0x04
}

// AnimManager_SkipListFind10: a skip list (this+4) searched for the 32-byte key given (ret 4), each item's key at +0x10; the item when equal, else 0
void AnimManager_SkipListFind10(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx + 0x4u;  // 00083D10 add ecx, 0x04
    goto loc_00083F70;  // 00083D13 jmp 0x00083F70
loc_00083F70:
    c.eax = R32(c.ecx + 0x8u);  // 00083F70 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x8u;  // 00083F73 sub esp, 0x08
    if (c.eax == 0) {  // 00083F78 jnz 0x00083F80
        c.esp = c.esp + 0x8u;  // 00083F7A add esp, 0x08
        return Ret(c, 0x4);  // 00083F7D ret 0x04
    }
    c.ecx = R32(c.ecx + 0xCu);  // 00083F80 mov ecx, [ecx+0x0C]
    Push(c, c.ebx);  // 00083F83 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00083F84 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 00083F88 push ebp
    Push(c, c.esi);  // 00083F89 push esi
    W32(c.esp + 0x10u, c.eax);  // 00083F8A mov [esp+0x10], eax
    W32(c.esp + 0xCu, c.ecx);  // 00083F8E mov [esp+0x0C], ecx
    Push(c, c.edi);  // 00083F92 push edi
loc_00083F93:
    c.eax = R32(c.esp + 0x14u);  // 00083F93 mov eax, [esp+0x14]
    c.esi = R32(c.eax + c.ecx * 4 + 0x4u);  // 00083F97 mov esi, [eax+ecx*4+0x04]
    if (c.esi == 0) goto loc_00083FEE;  // 00083F9D jz 0x00083FEE
loc_00083FA0:
    c.ecx = R32(c.esi);  // 00083FA0 mov ecx, [esi]
    c.ecx = c.ecx + 0x10u;  // 00083FA2 add ecx, 0x10
    c.edi = c.ecx;  // 00083FA5 mov edi, ecx
    c.eax = 0u;  // 00083FA7 xor eax, eax
    c.edx = c.ebx;  // 00083FA9 mov edx, ebx
    c.edi = c.edi - c.ebx;  // 00083FAB sub edi, ebx
    c.ecx = c.ecx;  // 00083FAD lea ecx, [ecx]
loc_00083FB0:
    c.ebp = R32(c.edi + c.edx * 1);  // 00083FB0 mov ebp, [edi+edx*1]
    if (c.ebp != R32(c.edx)) goto loc_00083FCC;  // 00083FB5 jnz 0x00083FCC
    c.eax = c.eax + 1u;  // 00083FB7 inc eax
    c.edx = c.edx + 0x4u;  // 00083FB8 add edx, 0x04
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_00083FB0;  // 00083FBE jl 0x00083FB0
loc_00083FC0:
    c.eax = R32(c.esi);  // 00083FC0 mov eax, [esi]
    c.edi = Pop(c);  // 00083FC2 pop edi
    c.esi = Pop(c);  // 00083FC3 pop esi
    c.ebp = Pop(c);  // 00083FC4 pop ebp
    c.ebx = Pop(c);  // 00083FC5 pop ebx
    c.esp = c.esp + 0x8u;  // 00083FC6 add esp, 0x08
    return Ret(c, 0x4);  // 00083FC9 ret 0x04
loc_00083FCC:
    c.ecx = R32(c.ecx + c.eax * 4);  // 00083FCC mov ecx, [ecx+eax*4]
    c.eax = (R32(c.ebx+c.eax*4) < c.ecx) ? 0xFFFFFFFFu : 0u;  // 00083FCF cmp [ebx+eax*4], ecx / 00083FD2 sbb eax, eax
    c.eax = c.eax & 0x2u;  // 00083FD4 and eax, 0x02
    c.eax = c.eax - 1u;  // 00083FD7 dec eax
    if (c.eax == 0) goto loc_00083FC0;  // 00083FD8 jz 0x00083FC0
    if (int32_t(c.eax) > 0) goto loc_00083FEE;  // 00083FDC jnle 0x00083FEE
    c.edx = R32(c.esp + 0x10u);  // 00083FDE mov edx, [esp+0x10]
    W32(c.esp + 0x14u, c.esi);  // 00083FE2 mov [esp+0x14], esi
    c.esi = R32(c.esi + c.edx * 4 + 0x4u);  // 00083FE6 mov esi, [esi+edx*4+0x04]
    if (c.esi != 0) goto loc_00083FA0;  // 00083FEC jnz 0x00083FA0
loc_00083FEE:
    c.ecx = R32(c.esp + 0x10u);  // 00083FEE mov ecx, [esp+0x10]
    c.ecx = c.ecx - 1u;  // 00083FF2 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 00083FF3 mov [esp+0x10], ecx
    if (int32_t(ua) >= 0) goto loc_00083F93;  // 00083FF7 jns 0x00083F93
    if (c.esi == 0) goto loc_00084020;  // 00083FFB jz 0x00084020
    c.esi = R32(c.esi);  // 00083FFD mov esi, [esi]
    c.ecx = 0u;  // 00083FFF xor ecx, ecx
    c.edx = c.esi + 0x10u;  // 00084001 lea edx, [esi+0x10]
loc_00084004:
    c.eax = R32(c.edx);  // 00084004 mov eax, [edx]
    if (c.eax != R32(c.ebx + c.ecx * 4)) goto loc_00084020;  // 00084009 jnz 0x00084020
    c.ecx = c.ecx + 1u;  // 0008400B inc ecx
    c.edx = c.edx + 0x4u;  // 0008400C add edx, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_00084004;  // 00084012 jl 0x00084004
    c.edi = Pop(c);  // 00084014 pop edi
    c.eax = c.esi;  // 00084015 mov eax, esi
    c.esi = Pop(c);  // 00084017 pop esi
    c.ebp = Pop(c);  // 00084018 pop ebp
    c.ebx = Pop(c);  // 00084019 pop ebx
    c.esp = c.esp + 0x8u;  // 0008401A add esp, 0x08
    return Ret(c, 0x4);  // 0008401D ret 0x04
loc_00084020:
    c.edi = Pop(c);  // 00084020 pop edi
    c.esi = Pop(c);  // 00084021 pop esi
    c.ebp = Pop(c);  // 00084022 pop ebp
    c.eax = 0u;  // 00084023 xor eax, eax
    c.ebx = Pop(c);  // 00084025 pop ebx
    c.esp = c.esp + 0x8u;  // 00084026 add esp, 0x08
    return Ret(c, 0x4);  // 00084029 ret 0x04
}

// AnimManager_SkipListFind8: a skip list (this+4) searched for the 32-byte key given (ret 4), each item's key at +0x08; the item when equal, else 0
void AnimManager_SkipListFind8(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx + 0x4u;  // 00083EE0 add ecx, 0x04
    goto loc_00084090;  // 00083EE3 jmp 0x00084090
loc_00084090:
    c.eax = R32(c.ecx + 0x8u);  // 00084090 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x8u;  // 00084093 sub esp, 0x08
    if (c.eax == 0) {  // 00084098 jnz 0x000840A0
        c.esp = c.esp + 0x8u;  // 0008409A add esp, 0x08
        return Ret(c, 0x4);  // 0008409D ret 0x04
    }
    c.ecx = R32(c.ecx + 0xCu);  // 000840A0 mov ecx, [ecx+0x0C]
    Push(c, c.ebx);  // 000840A3 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 000840A4 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 000840A8 push ebp
    Push(c, c.esi);  // 000840A9 push esi
    W32(c.esp + 0x10u, c.eax);  // 000840AA mov [esp+0x10], eax
    W32(c.esp + 0xCu, c.ecx);  // 000840AE mov [esp+0x0C], ecx
    Push(c, c.edi);  // 000840B2 push edi
loc_000840B3:
    c.eax = R32(c.esp + 0x14u);  // 000840B3 mov eax, [esp+0x14]
    c.esi = R32(c.eax + c.ecx * 4 + 0x4u);  // 000840B7 mov esi, [eax+ecx*4+0x04]
    if (c.esi == 0) goto loc_0008410E;  // 000840BD jz 0x0008410E
loc_000840C0:
    c.ecx = R32(c.esi);  // 000840C0 mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 000840C2 add ecx, 0x08
    c.edi = c.ecx;  // 000840C5 mov edi, ecx
    c.eax = 0u;  // 000840C7 xor eax, eax
    c.edx = c.ebx;  // 000840C9 mov edx, ebx
    c.edi = c.edi - c.ebx;  // 000840CB sub edi, ebx
    c.ecx = c.ecx;  // 000840CD lea ecx, [ecx]
loc_000840D0:
    c.ebp = R32(c.edi + c.edx * 1);  // 000840D0 mov ebp, [edi+edx*1]
    if (c.ebp != R32(c.edx)) goto loc_000840EC;  // 000840D5 jnz 0x000840EC
    c.eax = c.eax + 1u;  // 000840D7 inc eax
    c.edx = c.edx + 0x4u;  // 000840D8 add edx, 0x04
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_000840D0;  // 000840DE jl 0x000840D0
loc_000840E0:
    c.eax = R32(c.esi);  // 000840E0 mov eax, [esi]
    c.edi = Pop(c);  // 000840E2 pop edi
    c.esi = Pop(c);  // 000840E3 pop esi
    c.ebp = Pop(c);  // 000840E4 pop ebp
    c.ebx = Pop(c);  // 000840E5 pop ebx
    c.esp = c.esp + 0x8u;  // 000840E6 add esp, 0x08
    return Ret(c, 0x4);  // 000840E9 ret 0x04
loc_000840EC:
    c.ecx = R32(c.ecx + c.eax * 4);  // 000840EC mov ecx, [ecx+eax*4]
    c.eax = (R32(c.ebx+c.eax*4) < c.ecx) ? 0xFFFFFFFFu : 0u;  // 000840EF cmp [ebx+eax*4], ecx / 000840F2 sbb eax, eax
    c.eax = c.eax & 0x2u;  // 000840F4 and eax, 0x02
    c.eax = c.eax - 1u;  // 000840F7 dec eax
    if (c.eax == 0) goto loc_000840E0;  // 000840F8 jz 0x000840E0
    if (int32_t(c.eax) > 0) goto loc_0008410E;  // 000840FC jnle 0x0008410E
    c.edx = R32(c.esp + 0x10u);  // 000840FE mov edx, [esp+0x10]
    W32(c.esp + 0x14u, c.esi);  // 00084102 mov [esp+0x14], esi
    c.esi = R32(c.esi + c.edx * 4 + 0x4u);  // 00084106 mov esi, [esi+edx*4+0x04]
    if (c.esi != 0) goto loc_000840C0;  // 0008410C jnz 0x000840C0
loc_0008410E:
    c.ecx = R32(c.esp + 0x10u);  // 0008410E mov ecx, [esp+0x10]
    c.ecx = c.ecx - 1u;  // 00084112 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 00084113 mov [esp+0x10], ecx
    if (int32_t(ua) >= 0) goto loc_000840B3;  // 00084117 jns 0x000840B3
    if (c.esi == 0) goto loc_00084140;  // 0008411B jz 0x00084140
    c.esi = R32(c.esi);  // 0008411D mov esi, [esi]
    c.ecx = 0u;  // 0008411F xor ecx, ecx
    c.edx = c.esi + 0x8u;  // 00084121 lea edx, [esi+0x08]
loc_00084124:
    c.eax = R32(c.edx);  // 00084124 mov eax, [edx]
    if (c.eax != R32(c.ebx + c.ecx * 4)) goto loc_00084140;  // 00084129 jnz 0x00084140
    c.ecx = c.ecx + 1u;  // 0008412B inc ecx
    c.edx = c.edx + 0x4u;  // 0008412C add edx, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_00084124;  // 00084132 jl 0x00084124
    c.edi = Pop(c);  // 00084134 pop edi
    c.eax = c.esi;  // 00084135 mov eax, esi
    c.esi = Pop(c);  // 00084137 pop esi
    c.ebp = Pop(c);  // 00084138 pop ebp
    c.ebx = Pop(c);  // 00084139 pop ebx
    c.esp = c.esp + 0x8u;  // 0008413A add esp, 0x08
    return Ret(c, 0x4);  // 0008413D ret 0x04
loc_00084140:
    c.edi = Pop(c);  // 00084140 pop edi
    c.esi = Pop(c);  // 00084141 pop esi
    c.ebp = Pop(c);  // 00084142 pop ebp
    c.eax = 0u;  // 00084143 xor eax, eax
    c.ebx = Pop(c);  // 00084145 pop ebx
    c.esp = c.esp + 0x8u;  // 00084146 add esp, 0x08
    return Ret(c, 0x4);  // 00084149 ret 0x04
}

// ShaderCache_Find: the shader cache's skip list (head this+4, top level this+0x10) searched for the 32-byte key given (ret 4), each node's key at its start; the node when equal, else 0
void ShaderCache_Find(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 00093F10 sub esp, 0x08
    c.eax = R32(c.ecx + 0x4u);  // 00093F13 mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x10u);  // 00093F16 mov ecx, [ecx+0x10]
    Push(c, c.ebx);  // 00093F19 push ebx
    Push(c, c.ebp);  // 00093F1A push ebp
    Push(c, c.esi);  // 00093F1B push esi
    Push(c, c.edi);  // 00093F1C push edi
    c.edi = R32(c.esp + 0x1Cu);  // 00093F1D mov edi, [esp+0x1C]
    W32(c.esp + 0x10u, c.ecx);  // 00093F21 mov [esp+0x10], ecx
    c.ebx = c.ecx * 4 + 0x28u;  // 00093F25 lea ebx, [ecx*4+0x28]
loc_00093F2C:
    W32(c.esp + 0x14u, c.eax);  // 00093F2C mov [esp+0x14], eax
loc_00093F30:
    c.eax = R32(c.ebx + c.eax * 1);  // 00093F30 mov eax, [ebx+eax*1]
    c.esi = c.eax;  // 00093F33 mov esi, eax
    c.ecx = 0u;  // 00093F35 xor ecx, ecx
    c.edx = c.edi;  // 00093F37 mov edx, edi
    c.esi = c.esi - c.edi;  // 00093F39 sub esi, edi
    goto loc_00093F40;  // 00093F3B jmp 0x00093F40
loc_00093F40:
    c.ebp = R32(c.esi + c.edx * 1);  // 00093F40 mov ebp, [esi+edx*1]
    if (c.ebp == R32(c.edx)) {  // 00093F45 jnz 0x00093F5A
        c.ecx = c.ecx + 1u;  // 00093F47 inc ecx
        c.edx = c.edx + 0x4u;  // 00093F48 add edx, 0x04
        if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_00093F40;  // 00093F4E jl 0x00093F40
        c.edi = Pop(c);  // 00093F50 pop edi
        c.esi = Pop(c);  // 00093F51 pop esi
        c.ebp = Pop(c);  // 00093F52 pop ebp
        c.ebx = Pop(c);  // 00093F53 pop ebx
        c.esp = c.esp + 0x8u;  // 00093F54 add esp, 0x08
        return Ret(c, 0x4);  // 00093F57 ret 0x04
    }
    c.edx = R32(c.eax + c.ecx * 4);  // 00093F5A mov edx, [eax+ecx*4]
    c.ecx = (R32(c.edi+c.ecx*4) < c.edx) ? 0xFFFFFFFFu : 0u;  // 00093F5D cmp [edi+ecx*4], edx / 00093F60 sbb ecx, ecx
    c.ecx = c.ecx & 0x2u;  // 00093F62 and ecx, 0x02
    c.ecx = c.ecx - 1u;  // 00093F65 dec ecx
    if (c.ecx == 0) goto loc_00093FAC;  // 00093F66 jz 0x00093FAC
    if (int32_t(c.ecx) <= 0) goto loc_00093F2C;  // 00093F6A jle 0x00093F2C
    c.ecx = R32(c.esp + 0x10u);  // 00093F6C mov ecx, [esp+0x10]
    c.ecx = c.ecx - 1u;  // 00093F70 dec ecx
    c.ebx = c.ebx - 0x4u;  // 00093F71 sub ebx, 0x04
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 00093F76 mov [esp+0x10], ecx
    if (int32_t(ua) >= 0) {  // 00093F7A jl 0x00093F82
        c.eax = R32(c.esp + 0x14u);  // 00093F7C mov eax, [esp+0x14]
        goto loc_00093F30;  // 00093F80 jmp 0x00093F30
    }
    c.esi = c.eax;  // 00093F82 mov esi, eax
    c.edx = 0u;  // 00093F84 xor edx, edx
    c.ecx = c.edi;  // 00093F86 mov ecx, edi
    c.esi = c.esi - c.edi;  // 00093F88 sub esi, edi
    c.ebx = c.ebx;  // 00093F8A lea ebx, [ebx]
loc_00093F90:
    c.edi = R32(c.ecx + c.esi * 1);  // 00093F90 mov edi, [ecx+esi*1]
    if (c.edi == R32(c.ecx)) {  // 00093F95 jnz 0x00093FAA
        c.edx = c.edx + 1u;  // 00093F97 inc edx
        c.ecx = c.ecx + 0x4u;  // 00093F98 add ecx, 0x04
        if (int32_t(c.edx) < int32_t(0x8u)) goto loc_00093F90;  // 00093F9E jl 0x00093F90
        c.edi = Pop(c);  // 00093FA0 pop edi
        c.esi = Pop(c);  // 00093FA1 pop esi
        c.ebp = Pop(c);  // 00093FA2 pop ebp
        c.ebx = Pop(c);  // 00093FA3 pop ebx
        c.esp = c.esp + 0x8u;  // 00093FA4 add esp, 0x08
        return Ret(c, 0x4);  // 00093FA7 ret 0x04
    }
    c.eax = 0u;  // 00093FAA xor eax, eax
loc_00093FAC:
    c.edi = Pop(c);  // 00093FAC pop edi
    c.esi = Pop(c);  // 00093FAD pop esi
    c.ebp = Pop(c);  // 00093FAE pop ebp
    c.ebx = Pop(c);  // 00093FAF pop ebx
    c.esp = c.esp + 0x8u;  // 00093FB0 add esp, 0x08
    return Ret(c, 0x4);  // 00093FB3 ret 0x04
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(00063DA0) { nglTextureList_Find(ctx); }
DECOMP_FUNC(00064090) { nglSkipList_FindFrom(ctx); }
DECOMP_FUNC(00069F20) { nglSkipList_FindKeyed(ctx); }
DECOMP_FUNC(00083D10) { AnimManager_SkipListFind10(ctx); }
DECOMP_FUNC(00083EE0) { AnimManager_SkipListFind8(ctx); }
DECOMP_FUNC(00093F10) { ShaderCache_Find(ctx); }
