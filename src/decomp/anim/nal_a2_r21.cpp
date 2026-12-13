// agent 2, round 21: anim skip-list inserts, drafted by tools/decomp/draft.py and reviewed against the game's
// listing, register for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r21.h) and
// autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// AnimManager_Insert (00083DA0): (item), this in ecx: the item put in the skip list at this+4 (+8 the head, made when
// null by nglSkipList_InitHead 0x66760; +0xc the top level; nodes: +0 the item, +4.. the links per level) ordered by
// the item's 32-byte key (+0x10, compared word by word); an item with an equal key already there is returned, else a
// node of a random level (0x64040, raising the top level by one at most) is allocated (0x93950) and linked in, and 0
// is returned (ret 4)
void AnimManager_Insert(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx + 0x4u;  // 00083DA0 add ecx, 0x04
    goto loc_00083DB0;  // 00083DA3 jmp 0x00083DB0
loc_00083DB0:
    c.esp = c.esp - 0x50u;  // 00083DB0 sub esp, 0x50
    Push(c, c.ebx);  // 00083DB3 push ebx
    Push(c, c.ebp);  // 00083DB4 push ebp
    Push(c, c.esi);  // 00083DB5 push esi
    Push(c, c.edi);  // 00083DB6 push edi
    c.edi = c.ecx;  // 00083DB7 mov edi, ecx
    c.eax = R32(c.edi + 0x8u);  // 00083DB9 mov eax, [edi+0x08]
    ua = c.eax;
    W32(c.esp + 0x10u, c.edi);  // 00083DBE mov [esp+0x10], edi
    if (ua == 0) {  // 00083DC2 jnz 0x00083DC9
        CallAt(c, 0x00066760, 0x00083DC9);  // 00083DC4 call 0x00066760
    }
    c.ebx = R32(c.esp + 0x64u);  // 00083DC9 mov ebx, [esp+0x64]
    c.ecx = R32(c.edi + 0x8u);  // 00083DCD mov ecx, [edi+0x08]
    c.eax = R32(c.edi + 0xCu);  // 00083DD0 mov eax, [edi+0x0C]
    c.ebx = c.ebx + 0x10u;  // 00083DD3 add ebx, 0x10
    W32(c.esp + 0x18u, c.ecx);  // 00083DD6 mov [esp+0x18], ecx
    W32(c.esp + 0x14u, c.eax);  // 00083DDA mov [esp+0x14], eax
    c.edi = c.edi;  // 00083DDE mov edi, edi
loc_00083DE0:
    c.esi = R32(c.ecx + c.eax * 4 + 0x4u);  // 00083DE0 mov esi, [ecx+eax*4+0x04]
    if (c.esi == 0) goto loc_00083E2F;  // 00083DE6 jz 0x00083E2F
loc_00083DE8:
    c.ecx = R32(c.esi);  // 00083DE8 mov ecx, [esi]
    c.ecx = c.ecx + 0x10u;  // 00083DEA add ecx, 0x10
    c.edi = c.ecx;  // 00083DED mov edi, ecx
    c.eax = 0u;  // 00083DEF xor eax, eax
    c.edx = c.ebx;  // 00083DF1 mov edx, ebx
    c.edi = c.edi - c.ebx;  // 00083DF3 sub edi, ebx
loc_00083DF5:
    c.ebp = R32(c.edi + c.edx * 1);  // 00083DF5 mov ebp, [edi+edx*1]
    if (c.ebp == R32(c.edx)) {  // 00083DFA jnz 0x00083E07
        c.eax = c.eax + 1u;  // 00083DFC inc eax
        c.edx = c.edx + 0x4u;  // 00083DFD add edx, 0x04
        if (int32_t(c.eax) < int32_t(0x8u)) goto loc_00083DF5;  // 00083E03 jl 0x00083DF5
        goto loc_00083E2B;  // 00083E05 jmp 0x00083E2B
    }
    c.edx = R32(c.ebx + c.eax * 4);  // 00083E07 mov edx, [ebx+eax*4]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00083E0A mov ecx, [ecx+eax*4]
    c.edx = (c.edx < c.ecx) ? 0xFFFFFFFFu : 0u;  // 00083E0F sbb edx, edx
    c.edx = c.edx & 0x2u;  // 00083E11 and edx, 0x02
    c.edx = c.edx - 1u;  // 00083E14 dec edx
    ua = c.edx;
    W32(c.esp + 0x1Cu, c.edx);  // 00083E15 mov [esp+0x1C], edx
    if (int32_t(ua) >= 0) goto loc_00083E2B;  // 00083E19 jns 0x00083E2B
    c.eax = R32(c.esp + 0x14u);  // 00083E1B mov eax, [esp+0x14]
    W32(c.esp + 0x18u, c.esi);  // 00083E1F mov [esp+0x18], esi
    c.esi = R32(c.esi + c.eax * 4 + 0x4u);  // 00083E23 mov esi, [esi+eax*4+0x04]
    if (c.esi != 0) goto loc_00083DE8;  // 00083E29 jnz 0x00083DE8
loc_00083E2B:
    c.edi = R32(c.esp + 0x10u);  // 00083E2B mov edi, [esp+0x10]
loc_00083E2F:
    c.eax = R32(c.esp + 0x14u);  // 00083E2F mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 00083E33 mov ecx, [esp+0x18]
    W32(c.esp + c.eax * 4 + 0x20u, c.ecx);  // 00083E37 mov [esp+eax*4+0x20], ecx
    c.eax = c.eax - 1u;  // 00083E3B dec eax
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 00083E3C mov [esp+0x14], eax
    if (int32_t(ua) >= 0) goto loc_00083DE0;  // 00083E40 jns 0x00083DE0
    if (c.esi == 0) goto loc_00083E6C;  // 00083E44 jz 0x00083E6C
    c.esi = R32(c.esi);  // 00083E46 mov esi, [esi]
    c.ecx = 0u;  // 00083E48 xor ecx, ecx
    c.edx = c.esi + 0x10u;  // 00083E4A lea edx, [esi+0x10]
    c.ecx = c.ecx;  // 00083E4D lea ecx, [ecx]
loc_00083E50:
    c.eax = R32(c.edx);  // 00083E50 mov eax, [edx]
    if (c.eax != R32(c.ebx + c.ecx * 4)) goto loc_00083E6C;  // 00083E55 jnz 0x00083E6C
    c.ecx = c.ecx + 1u;  // 00083E57 inc ecx
    c.edx = c.edx + 0x4u;  // 00083E58 add edx, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_00083E50;  // 00083E5E jl 0x00083E50
    c.edi = Pop(c);  // 00083E60 pop edi
    c.eax = c.esi;  // 00083E61 mov eax, esi
    c.esi = Pop(c);  // 00083E63 pop esi
    c.ebp = Pop(c);  // 00083E64 pop ebp
    c.ebx = Pop(c);  // 00083E65 pop ebx
    c.esp = c.esp + 0x50u;  // 00083E66 add esp, 0x50
    return Ret(c, 0x4);  // 00083E69 ret 0x04
loc_00083E6C:
    c.ecx = c.edi;  // 00083E6C mov ecx, edi
    CallAt(c, 0x00064040, 0x00083E73);  // 00083E6E call 0x00064040
    c.esi = c.eax;  // 00083E73 mov esi, eax
    c.eax = R32(c.edi + 0xCu);  // 00083E75 mov eax, [edi+0x0C]
    if (int32_t(c.esi) > int32_t(c.eax)) {  // 00083E7A jle 0x00083E89
        c.ecx = R32(c.edi + 0x8u);  // 00083E7C mov ecx, [edi+0x08]
        c.esi = c.eax + 0x1u;  // 00083E7F lea esi, [eax+0x01]
        W32(c.edi + 0xCu, c.esi);  // 00083E82 mov [edi+0x0C], esi
        W32(c.esp + c.esi * 4 + 0x20u, c.ecx);  // 00083E85 mov [esp+esi*4+0x20], ecx
    }
    Push(c, 0x0u);  // 00083E89 push 0x00
    c.edx = c.esi * 4 + 0x8u;  // 00083E8B lea edx, [esi*4+0x08]
    Push(c, 0x4u);  // 00083E92 push 0x04
    Push(c, c.edx);  // 00083E94 push edx
    CallAt(c, 0x00093950, 0x00083E9A);  // 00083E95 call 0x00093950
    c.ecx = R32(c.esp + 0x70u);  // 00083E9A mov ecx, [esp+0x70]
    c.esp = c.esp + 0xCu;  // 00083E9E add esp, 0x0C
    W32(c.eax, c.ecx);  // 00083EA1 mov [eax], ecx
    c.edx = c.eax + c.esi * 4 + 0x4u;  // 00083EA3 lea edx, [eax+esi*4+0x04]
    goto loc_00083EB0;  // 00083EA7 jmp 0x00083EB0
loc_00083EB0:
    c.ecx = R32(c.esp + c.esi * 4 + 0x20u);  // 00083EB0 mov ecx, [esp+esi*4+0x20]
    c.edi = R32(c.ecx + c.esi * 4 + 0x4u);  // 00083EB4 mov edi, [ecx+esi*4+0x04]
    W32(c.edx, c.edi);  // 00083EB8 mov [edx], edi
    W32(c.ecx + c.esi * 4 + 0x4u, c.eax);  // 00083EBA mov [ecx+esi*4+0x04], eax
    c.esi = c.esi - 1u;  // 00083EBE dec esi
    c.edx = c.edx - 0x4u;  // 00083EBF sub edx, 0x04
    if (int32_t(c.esi) >= 0) goto loc_00083EB0;  // 00083EC4 jnl 0x00083EB0
    c.edi = Pop(c);  // 00083EC6 pop edi
    c.esi = Pop(c);  // 00083EC7 pop esi
    c.ebp = Pop(c);  // 00083EC8 pop ebp
    c.eax = 0u;  // 00083EC9 xor eax, eax
    c.ebx = Pop(c);  // 00083ECB pop ebx
    c.esp = c.esp + 0x50u;  // 00083ECC add esp, 0x50
    return Ret(c, 0x4);  // 00083ECF ret 0x04
}

// AnimList2_Insert (00083F60): (item), this in ecx: the item put in the skip list at this+4 (+8 the head, made when
// null by nglSkipList_InitHead 0x66760; +0xc the top level; nodes: +0 the item, +4.. the links per level) ordered by
// the item's 32-byte key (+0x10, compared word by word); an item with an equal key already there is returned, else a
// node of a random level (0x64040, raising the top level by one at most) is allocated (0x93950) and linked in, and 0
// is returned (ret 4)
void AnimList2_Insert(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx + 0x4u;  // 00083F60 add ecx, 0x04
    goto loc_000841B0;  // 00083F63 jmp 0x000841B0
loc_000841B0:
    c.esp = c.esp - 0x50u;  // 000841B0 sub esp, 0x50
    Push(c, c.ebx);  // 000841B3 push ebx
    Push(c, c.ebp);  // 000841B4 push ebp
    Push(c, c.esi);  // 000841B5 push esi
    Push(c, c.edi);  // 000841B6 push edi
    c.edi = c.ecx;  // 000841B7 mov edi, ecx
    c.eax = R32(c.edi + 0x8u);  // 000841B9 mov eax, [edi+0x08]
    ua = c.eax;
    W32(c.esp + 0x10u, c.edi);  // 000841BE mov [esp+0x10], edi
    if (ua == 0) {  // 000841C2 jnz 0x000841C9
        CallAt(c, 0x00066760, 0x000841C9);  // 000841C4 call 0x00066760
    }
    c.ebx = R32(c.esp + 0x64u);  // 000841C9 mov ebx, [esp+0x64]
    c.ecx = R32(c.edi + 0x8u);  // 000841CD mov ecx, [edi+0x08]
    c.eax = R32(c.edi + 0xCu);  // 000841D0 mov eax, [edi+0x0C]
    c.ebx = c.ebx + 0x8u;  // 000841D3 add ebx, 0x08
    W32(c.esp + 0x18u, c.ecx);  // 000841D6 mov [esp+0x18], ecx
    W32(c.esp + 0x14u, c.eax);  // 000841DA mov [esp+0x14], eax
    c.edi = c.edi;  // 000841DE mov edi, edi
loc_000841E0:
    c.esi = R32(c.ecx + c.eax * 4 + 0x4u);  // 000841E0 mov esi, [ecx+eax*4+0x04]
    if (c.esi == 0) goto loc_0008422F;  // 000841E6 jz 0x0008422F
loc_000841E8:
    c.ecx = R32(c.esi);  // 000841E8 mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 000841EA add ecx, 0x08
    c.edi = c.ecx;  // 000841ED mov edi, ecx
    c.eax = 0u;  // 000841EF xor eax, eax
    c.edx = c.ebx;  // 000841F1 mov edx, ebx
    c.edi = c.edi - c.ebx;  // 000841F3 sub edi, ebx
loc_000841F5:
    c.ebp = R32(c.edi + c.edx * 1);  // 000841F5 mov ebp, [edi+edx*1]
    if (c.ebp == R32(c.edx)) {  // 000841FA jnz 0x00084207
        c.eax = c.eax + 1u;  // 000841FC inc eax
        c.edx = c.edx + 0x4u;  // 000841FD add edx, 0x04
        if (int32_t(c.eax) < int32_t(0x8u)) goto loc_000841F5;  // 00084203 jl 0x000841F5
        goto loc_0008422B;  // 00084205 jmp 0x0008422B
    }
    c.edx = R32(c.ebx + c.eax * 4);  // 00084207 mov edx, [ebx+eax*4]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0008420A mov ecx, [ecx+eax*4]
    c.edx = (c.edx < c.ecx) ? 0xFFFFFFFFu : 0u;  // 0008420F sbb edx, edx
    c.edx = c.edx & 0x2u;  // 00084211 and edx, 0x02
    c.edx = c.edx - 1u;  // 00084214 dec edx
    ua = c.edx;
    W32(c.esp + 0x1Cu, c.edx);  // 00084215 mov [esp+0x1C], edx
    if (int32_t(ua) >= 0) goto loc_0008422B;  // 00084219 jns 0x0008422B
    c.eax = R32(c.esp + 0x14u);  // 0008421B mov eax, [esp+0x14]
    W32(c.esp + 0x18u, c.esi);  // 0008421F mov [esp+0x18], esi
    c.esi = R32(c.esi + c.eax * 4 + 0x4u);  // 00084223 mov esi, [esi+eax*4+0x04]
    if (c.esi != 0) goto loc_000841E8;  // 00084229 jnz 0x000841E8
loc_0008422B:
    c.edi = R32(c.esp + 0x10u);  // 0008422B mov edi, [esp+0x10]
loc_0008422F:
    c.eax = R32(c.esp + 0x14u);  // 0008422F mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 00084233 mov ecx, [esp+0x18]
    W32(c.esp + c.eax * 4 + 0x20u, c.ecx);  // 00084237 mov [esp+eax*4+0x20], ecx
    c.eax = c.eax - 1u;  // 0008423B dec eax
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 0008423C mov [esp+0x14], eax
    if (int32_t(ua) >= 0) goto loc_000841E0;  // 00084240 jns 0x000841E0
    if (c.esi == 0) goto loc_0008426C;  // 00084244 jz 0x0008426C
    c.esi = R32(c.esi);  // 00084246 mov esi, [esi]
    c.ecx = 0u;  // 00084248 xor ecx, ecx
    c.edx = c.esi + 0x8u;  // 0008424A lea edx, [esi+0x08]
    c.ecx = c.ecx;  // 0008424D lea ecx, [ecx]
loc_00084250:
    c.eax = R32(c.edx);  // 00084250 mov eax, [edx]
    if (c.eax != R32(c.ebx + c.ecx * 4)) goto loc_0008426C;  // 00084255 jnz 0x0008426C
    c.ecx = c.ecx + 1u;  // 00084257 inc ecx
    c.edx = c.edx + 0x4u;  // 00084258 add edx, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_00084250;  // 0008425E jl 0x00084250
    c.edi = Pop(c);  // 00084260 pop edi
    c.eax = c.esi;  // 00084261 mov eax, esi
    c.esi = Pop(c);  // 00084263 pop esi
    c.ebp = Pop(c);  // 00084264 pop ebp
    c.ebx = Pop(c);  // 00084265 pop ebx
    c.esp = c.esp + 0x50u;  // 00084266 add esp, 0x50
    return Ret(c, 0x4);  // 00084269 ret 0x04
loc_0008426C:
    c.ecx = c.edi;  // 0008426C mov ecx, edi
    CallAt(c, 0x00064040, 0x00084273);  // 0008426E call 0x00064040
    c.esi = c.eax;  // 00084273 mov esi, eax
    c.eax = R32(c.edi + 0xCu);  // 00084275 mov eax, [edi+0x0C]
    if (int32_t(c.esi) > int32_t(c.eax)) {  // 0008427A jle 0x00084289
        c.ecx = R32(c.edi + 0x8u);  // 0008427C mov ecx, [edi+0x08]
        c.esi = c.eax + 0x1u;  // 0008427F lea esi, [eax+0x01]
        W32(c.edi + 0xCu, c.esi);  // 00084282 mov [edi+0x0C], esi
        W32(c.esp + c.esi * 4 + 0x20u, c.ecx);  // 00084285 mov [esp+esi*4+0x20], ecx
    }
    Push(c, 0x0u);  // 00084289 push 0x00
    c.edx = c.esi * 4 + 0x8u;  // 0008428B lea edx, [esi*4+0x08]
    Push(c, 0x4u);  // 00084292 push 0x04
    Push(c, c.edx);  // 00084294 push edx
    CallAt(c, 0x00093950, 0x0008429A);  // 00084295 call 0x00093950
    c.ecx = R32(c.esp + 0x70u);  // 0008429A mov ecx, [esp+0x70]
    c.esp = c.esp + 0xCu;  // 0008429E add esp, 0x0C
    W32(c.eax, c.ecx);  // 000842A1 mov [eax], ecx
    c.edx = c.eax + c.esi * 4 + 0x4u;  // 000842A3 lea edx, [eax+esi*4+0x04]
    goto loc_000842B0;  // 000842A7 jmp 0x000842B0
loc_000842B0:
    c.ecx = R32(c.esp + c.esi * 4 + 0x20u);  // 000842B0 mov ecx, [esp+esi*4+0x20]
    c.edi = R32(c.ecx + c.esi * 4 + 0x4u);  // 000842B4 mov edi, [ecx+esi*4+0x04]
    W32(c.edx, c.edi);  // 000842B8 mov [edx], edi
    W32(c.ecx + c.esi * 4 + 0x4u, c.eax);  // 000842BA mov [ecx+esi*4+0x04], eax
    c.esi = c.esi - 1u;  // 000842BE dec esi
    c.edx = c.edx - 0x4u;  // 000842BF sub edx, 0x04
    if (int32_t(c.esi) >= 0) goto loc_000842B0;  // 000842C4 jnl 0x000842B0
    c.edi = Pop(c);  // 000842C6 pop edi
    c.esi = Pop(c);  // 000842C7 pop esi
    c.ebp = Pop(c);  // 000842C8 pop ebp
    c.eax = 0u;  // 000842C9 xor eax, eax
    c.ebx = Pop(c);  // 000842CB pop ebx
    c.esp = c.esp + 0x50u;  // 000842CC add esp, 0x50
    return Ret(c, 0x4);  // 000842CF ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00083DA0) { decomp::AnimManager_Insert(ctx); }
DECOMP_FUNC(00083F60) { decomp::AnimList2_Insert(ctx); }
