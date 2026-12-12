// qcommon / qcommon_core, agent 1 round 16: the string trees' unique inserts and dlmalloc's sys_alloc, memalign and ialloc, drafted by tools/decomp/draft.py and reviewed line by
// line against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra; names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later,
// used here under GPL-3.0), the heap after dlmalloc (public domain); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// std_tree_InsertUnique29 (0001F560): insert of a unique key into the tree whose nodes keep their colour at +0x29 and their key string at +0x0C (ret 0xC; out pair, tree, key): down from the root comparing the key with each node's (memcmp of the shorter length, then by length), then the new node linked in (0x206E0) unless the key is already there (its predecessor 0x22500, then std_string_CompareSubstr); the pair (node, inserted) given back
void std_tree_InsertUnique29(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 0001F560 sub esp, 0x10
    Push(c, c.ebx);  // 0001F563 push ebx
    Push(c, c.ebp);  // 0001F564 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 0001F565 mov ebp, [esp+0x1C]
    c.eax = R32(c.ebp + 0x4u);  // 0001F569 mov eax, [ebp+0x04]
    c.edx = R32(c.eax + 0x4u);  // 0001F56C mov edx, [eax+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x29u)));  // 0001F56F mov cl, byte ptr [edx+0x29]
    ua = (c.ecx & 0xFF);
    Push(c, c.esi);  // 0001F574 push esi
    c.ebx = c.eax;  // 0001F575 mov ebx, eax
    SetLow8(c.eax, 0x1u);  // 0001F577 mov al, 0x01
    Push(c, c.edi);  // 0001F579 push edi
    c.edi = R32(c.esp + 0x2Cu);  // 0001F57A mov edi, [esp+0x2C]
    W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 0001F57E mov byte ptr [esp+0x10], al
    if (ua != 0) goto loc_0001F628;  // 0001F582 jnz 0x0001F628
    c.eax = R32(c.edi + 0x14u);  // 0001F588 mov eax, [edi+0x14]
    c.ecx = c.eax;  // 0001F58B mov ecx, eax
    W32(c.esp + 0x18u, c.eax);  // 0001F58D mov [esp+0x18], eax
    W32(c.esp + 0x14u, c.ecx);  // 0001F591 mov [esp+0x14], ecx
    goto loc_0001F5A0;  // 0001F595 jmp 0x0001F5A0
loc_0001F597:
    c.ecx = R32(c.esp + 0x14u);  // 0001F597 mov ecx, [esp+0x14]
    goto loc_0001F5A0;  // 0001F59B jmp 0x0001F5A0
loc_0001F5A0:
    c.eax = R32(c.edx + 0x24u);  // 0001F5A0 mov eax, [edx+0x24]
    c.ebx = R32(c.edx + 0x20u);  // 0001F5A3 mov ebx, [edx+0x20]
    c.esi = 0x10u;  // 0001F5A6 mov esi, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x1Cu, c.edx);  // 0001F5AD mov [esp+0x1C], edx
    if (ua >= ub) {  // 0001F5B1 jb 0x0001F5B8
        c.eax = R32(c.edx + 0x10u);  // 0001F5B3 mov eax, [edx+0x10]
        goto loc_0001F5BB;  // 0001F5B6 jmp 0x0001F5BB
    }
    c.eax = c.edx + 0x10u;  // 0001F5B8 lea eax, [edx+0x10]
loc_0001F5BB:
    c.ebp = R32(c.esp + 0x18u);  // 0001F5BB mov ebp, [esp+0x18]
    if (c.ecx < c.ebp) c.ebp = c.ecx;  // 0001F5BF cmp ecx, ebp; 0001F5C1 cmovb ebp, ecx
    if (c.ebp == 0) goto loc_0001F5F1;  // 0001F5C6 jz 0x0001F5F1
    c.ecx = c.ebp;  // 0001F5CA mov ecx, ebp
    if (c.ebp >= c.ebx) c.ecx = c.ebx;  // 0001F5C8 cmp ebp, ebx; 0001F5CC cmovnb ecx, ebx
    if (R32(c.edi + 0x18u) >= c.esi) {  // 0001F5D2 jb 0x0001F5D9
        c.esi = R32(c.edi + 0x4u);  // 0001F5D4 mov esi, [edi+0x04]
        goto loc_0001F5DC;  // 0001F5D7 jmp 0x0001F5DC
    }
    c.esi = c.edi + 0x4u;  // 0001F5D9 lea esi, [edi+0x04]
loc_0001F5DC:
    c.edi = c.eax;  // 0001F5DC mov edi, eax
    c.eax = 0u;  // 0001F5DE xor eax, eax
    {
        bool eq = true, below = false;  // the flags of xor eax, eax when the count is 0
        while (c.ecx != 0) {  // 0001F5E0 repe cmpsb
            const uint8_t x = R8(c.esi), y = R8(c.edi);
            c.esi = c.esi + 1u, c.edi = c.edi + 1u, c.ecx = c.ecx - 1u;
            eq = x == y, below = x < y;
            if (!eq) break;
        }
        if (!eq) {  // 0001F5E2 jz
            c.eax = below ? 0xFFFFFFFFu : 0u;  // 0001F5E4 sbb eax, eax
            c.eax = c.eax + 1u - (below ? 1u : 0u);  // 0001F5E6 sbb eax, 0xFFFFFFFF
        }
    }
    ua = c.eax;  // 0001F5E9 test eax, eax
    c.edi = R32(c.esp + 0x2Cu);  // 0001F5EB mov edi, [esp+0x2C]
    if (ua != 0) goto loc_0001F603;  // 0001F5EF jnz 0x0001F603
loc_0001F5F1:
    if (c.ebp < c.ebx) {  // 0001F5F3 jnb 0x0001F5FA
        c.eax = c.eax | 0xFFFFFFFFu;  // 0001F5F5 or eax, 0xFFFFFFFF
        goto loc_0001F601;  // 0001F5F8 jmp 0x0001F601
    }
    c.eax = 0u;  // 0001F5FA xor eax, eax
    SetLow8(c.eax, (c.ebp != c.ebx) ? 1u : 0u);  // 0001F5FE setnz al
loc_0001F601:
loc_0001F603:
    SetLow8(c.eax, int32_t(c.eax) < 0 ? 1u : 0u);  // 0001F601 test eax, eax (or the test at 0001F5E9); 0001F603 setl al
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 0001F608 mov byte ptr [esp+0x10], al
    if (ua != 0) {  // 0001F60C jz 0x0001F612
        c.edx = R32(c.edx);  // 0001F60E mov edx, [edx]
        goto loc_0001F615;  // 0001F610 jmp 0x0001F615
    }
    c.edx = R32(c.edx + 0x8u);  // 0001F612 mov edx, [edx+0x08]
loc_0001F615:
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x29u)));  // 0001F615 mov cl, byte ptr [edx+0x29]
    if ((c.ecx & 0xFF) == 0) goto loc_0001F597;  // 0001F61A jz 0x0001F597
    c.ebx = R32(c.esp + 0x1Cu);  // 0001F620 mov ebx, [esp+0x1C]
    c.ebp = R32(c.esp + 0x24u);  // 0001F624 mov ebp, [esp+0x24]
loc_0001F628:
    ua = (c.eax & 0xFF);
    c.esi = c.ebx;  // 0001F62A mov esi, ebx
    W32(c.esp + 0x2Cu, c.esi);  // 0001F62C mov [esp+0x2C], esi
    if (ua != 0) {  // 0001F630 jz 0x0001F669
        c.ecx = R32(c.ebp + 0x4u);  // 0001F632 mov ecx, [ebp+0x04]
        ua = c.ebx; ub = R32(c.ecx);
        c.edx = c.esp + 0x2Cu;  // 0001F637 lea edx, [esp+0x2C]
        if (ua == ub) {  // 0001F63B jnz 0x0001F660
            Push(c, c.edi);  // 0001F63D push edi
            Push(c, 0x1u);  // 0001F63E push 0x01
            Push(c, c.edx);  // 0001F640 push edx
            c.eax = c.ebx;  // 0001F641 mov eax, ebx
            c.ecx = c.ebp;  // 0001F643 mov ecx, ebp
            CallAt(c, 0x000206E0, 0x0001F64A);  // 0001F645 call 0x000206E0
            c.ecx = R32(c.eax);  // 0001F64A mov ecx, [eax]
            c.eax = R32(c.esp + 0x28u);  // 0001F64C mov eax, [esp+0x28]
            c.edi = Pop(c);  // 0001F650 pop edi
            c.esi = Pop(c);  // 0001F651 pop esi
            c.ebp = Pop(c);  // 0001F652 pop ebp
            W32(c.eax, c.ecx);  // 0001F653 mov [eax], ecx
            W8(c.eax + 0x4u, uint8_t(0x1u));  // 0001F655 mov byte ptr [eax+0x04], 0x01
            c.ebx = Pop(c);  // 0001F659 pop ebx
            c.esp = c.esp + 0x10u;  // 0001F65A add esp, 0x10
            return Ret(c, 0xC);  // 0001F65D ret 0x0C
        }
        CallAt(c, 0x00022500, 0x0001F665);  // 0001F660 call 0x00022500
        c.esi = R32(c.esp + 0x2Cu);  // 0001F665 mov esi, [esp+0x2C]
    }
    ua = R32(c.edi + 0x18u); ub = 0x10u;
    c.edx = R32(c.edi + 0x14u);  // 0001F66D mov edx, [edi+0x14]
    c.ecx = c.esi + 0xCu;  // 0001F670 lea ecx, [esi+0x0C]
    if (ua >= ub) {  // 0001F673 jb 0x0001F67A
        c.eax = R32(c.edi + 0x4u);  // 0001F675 mov eax, [edi+0x04]
        goto loc_0001F67D;  // 0001F678 jmp 0x0001F67D
    }
    c.eax = c.edi + 0x4u;  // 0001F67A lea eax, [edi+0x04]
loc_0001F67D:
    Push(c, c.edx);  // 0001F67D push edx
    Push(c, c.eax);  // 0001F67E push eax
    c.eax = R32(c.ecx + 0x14u);  // 0001F67F mov eax, [ecx+0x14]
    Push(c, 0x0u);  // 0001F682 push 0x00
    CallAt(c, 0x00023320, 0x0001F689);  // 0001F684 call 0x00023320
    if (int32_t(c.eax) < 0) {  // 0001F68B jnl 0x0001F6B7
        c.edx = R32(c.esp + 0x10u);  // 0001F68D mov edx, [esp+0x10]
        Push(c, c.edi);  // 0001F691 push edi
        Push(c, c.edx);  // 0001F692 push edx
        c.eax = c.esp + 0x34u;  // 0001F693 lea eax, [esp+0x34]
        Push(c, c.eax);  // 0001F697 push eax
        c.eax = c.ebx;  // 0001F698 mov eax, ebx
        c.ecx = c.ebp;  // 0001F69A mov ecx, ebp
        CallAt(c, 0x000206E0, 0x0001F6A1);  // 0001F69C call 0x000206E0
        c.ecx = R32(c.eax);  // 0001F6A1 mov ecx, [eax]
        c.eax = R32(c.esp + 0x28u);  // 0001F6A3 mov eax, [esp+0x28]
        c.edi = Pop(c);  // 0001F6A7 pop edi
        c.esi = Pop(c);  // 0001F6A8 pop esi
        c.ebp = Pop(c);  // 0001F6A9 pop ebp
        W32(c.eax, c.ecx);  // 0001F6AA mov [eax], ecx
        W8(c.eax + 0x4u, uint8_t(0x1u));  // 0001F6AC mov byte ptr [eax+0x04], 0x01
        c.ebx = Pop(c);  // 0001F6B0 pop ebx
        c.esp = c.esp + 0x10u;  // 0001F6B1 add esp, 0x10
        return Ret(c, 0xC);  // 0001F6B4 ret 0x0C
    }
    c.eax = R32(c.esp + 0x28u);  // 0001F6B7 mov eax, [esp+0x28]
    c.edi = Pop(c);  // 0001F6BB pop edi
    W32(c.eax, c.esi);  // 0001F6BC mov [eax], esi
    c.esi = Pop(c);  // 0001F6BE pop esi
    c.ebp = Pop(c);  // 0001F6BF pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 0001F6C0 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0001F6C4 pop ebx
    c.esp = c.esp + 0x10u;  // 0001F6C5 add esp, 0x10
    return Ret(c, 0xC);  // 0001F6C8 ret 0x0C
}

// std_map_string_InsertUnique (00020A10): map<string,T>::insert of a unique key: as std_tree_InsertUnique29, the colour at +0x65
void std_map_string_InsertUnique(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 00020A10 sub esp, 0x10
    Push(c, c.ebx);  // 00020A13 push ebx
    Push(c, c.ebp);  // 00020A14 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 00020A15 mov ebp, [esp+0x1C]
    c.eax = R32(c.ebp + 0x4u);  // 00020A19 mov eax, [ebp+0x04]
    c.edx = R32(c.eax + 0x4u);  // 00020A1C mov edx, [eax+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x65u)));  // 00020A1F mov cl, byte ptr [edx+0x65]
    ua = (c.ecx & 0xFF);
    Push(c, c.esi);  // 00020A24 push esi
    c.ebx = c.eax;  // 00020A25 mov ebx, eax
    SetLow8(c.eax, 0x1u);  // 00020A27 mov al, 0x01
    Push(c, c.edi);  // 00020A29 push edi
    c.edi = R32(c.esp + 0x2Cu);  // 00020A2A mov edi, [esp+0x2C]
    W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 00020A2E mov byte ptr [esp+0x10], al
    if (ua != 0) goto loc_00020AD8;  // 00020A32 jnz 0x00020AD8
    c.eax = R32(c.edi + 0x14u);  // 00020A38 mov eax, [edi+0x14]
    c.ecx = c.eax;  // 00020A3B mov ecx, eax
    W32(c.esp + 0x18u, c.eax);  // 00020A3D mov [esp+0x18], eax
    W32(c.esp + 0x14u, c.ecx);  // 00020A41 mov [esp+0x14], ecx
    goto loc_00020A50;  // 00020A45 jmp 0x00020A50
loc_00020A47:
    c.ecx = R32(c.esp + 0x14u);  // 00020A47 mov ecx, [esp+0x14]
    goto loc_00020A50;  // 00020A4B jmp 0x00020A50
loc_00020A50:
    c.eax = R32(c.edx + 0x24u);  // 00020A50 mov eax, [edx+0x24]
    c.ebx = R32(c.edx + 0x20u);  // 00020A53 mov ebx, [edx+0x20]
    c.esi = 0x10u;  // 00020A56 mov esi, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x1Cu, c.edx);  // 00020A5D mov [esp+0x1C], edx
    if (ua >= ub) {  // 00020A61 jb 0x00020A68
        c.eax = R32(c.edx + 0x10u);  // 00020A63 mov eax, [edx+0x10]
        goto loc_00020A6B;  // 00020A66 jmp 0x00020A6B
    }
    c.eax = c.edx + 0x10u;  // 00020A68 lea eax, [edx+0x10]
loc_00020A6B:
    c.ebp = R32(c.esp + 0x18u);  // 00020A6B mov ebp, [esp+0x18]
    if (c.ecx < c.ebp) c.ebp = c.ecx;  // 00020A6F cmp ecx, ebp; 00020A71 cmovb ebp, ecx
    if (c.ebp == 0) goto loc_00020AA1;  // 00020A76 jz 0x00020AA1
    c.ecx = c.ebp;  // 00020A7A mov ecx, ebp
    if (c.ebp >= c.ebx) c.ecx = c.ebx;  // 00020A78 cmp ebp, ebx; 00020A7C cmovnb ecx, ebx
    if (R32(c.edi + 0x18u) >= c.esi) {  // 00020A82 jb 0x00020A89
        c.esi = R32(c.edi + 0x4u);  // 00020A84 mov esi, [edi+0x04]
        goto loc_00020A8C;  // 00020A87 jmp 0x00020A8C
    }
    c.esi = c.edi + 0x4u;  // 00020A89 lea esi, [edi+0x04]
loc_00020A8C:
    c.edi = c.eax;  // 00020A8C mov edi, eax
    c.eax = 0u;  // 00020A8E xor eax, eax
    {
        bool eq = true, below = false;  // the flags of xor eax, eax when the count is 0
        while (c.ecx != 0) {  // 00020A90 repe cmpsb
            const uint8_t x = R8(c.esi), y = R8(c.edi);
            c.esi = c.esi + 1u, c.edi = c.edi + 1u, c.ecx = c.ecx - 1u;
            eq = x == y, below = x < y;
            if (!eq) break;
        }
        if (!eq) {  // 00020A92 jz
            c.eax = below ? 0xFFFFFFFFu : 0u;  // 00020A94 sbb eax, eax
            c.eax = c.eax + 1u - (below ? 1u : 0u);  // 00020A96 sbb eax, 0xFFFFFFFF
        }
    }
    ua = c.eax;  // 00020A99 test eax, eax
    c.edi = R32(c.esp + 0x2Cu);  // 00020A9B mov edi, [esp+0x2C]
    if (ua != 0) goto loc_00020AB3;  // 00020A9F jnz 0x00020AB3
loc_00020AA1:
    if (c.ebp < c.ebx) {  // 00020AA3 jnb 0x00020AAA
        c.eax = c.eax | 0xFFFFFFFFu;  // 00020AA5 or eax, 0xFFFFFFFF
        goto loc_00020AB1;  // 00020AA8 jmp 0x00020AB1
    }
    c.eax = 0u;  // 00020AAA xor eax, eax
    SetLow8(c.eax, (c.ebp != c.ebx) ? 1u : 0u);  // 00020AAE setnz al
loc_00020AB1:
loc_00020AB3:
    SetLow8(c.eax, int32_t(c.eax) < 0 ? 1u : 0u);  // 00020AB1 test eax, eax (or the test at 00020A99); 00020AB3 setl al
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 00020AB8 mov byte ptr [esp+0x10], al
    if (ua != 0) {  // 00020ABC jz 0x00020AC2
        c.edx = R32(c.edx);  // 00020ABE mov edx, [edx]
        goto loc_00020AC5;  // 00020AC0 jmp 0x00020AC5
    }
    c.edx = R32(c.edx + 0x8u);  // 00020AC2 mov edx, [edx+0x08]
loc_00020AC5:
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x65u)));  // 00020AC5 mov cl, byte ptr [edx+0x65]
    if ((c.ecx & 0xFF) == 0) goto loc_00020A47;  // 00020ACA jz 0x00020A47
    c.ebx = R32(c.esp + 0x1Cu);  // 00020AD0 mov ebx, [esp+0x1C]
    c.ebp = R32(c.esp + 0x24u);  // 00020AD4 mov ebp, [esp+0x24]
loc_00020AD8:
    ua = (c.eax & 0xFF);
    c.esi = c.ebx;  // 00020ADA mov esi, ebx
    W32(c.esp + 0x2Cu, c.esi);  // 00020ADC mov [esp+0x2C], esi
    if (ua != 0) {  // 00020AE0 jz 0x00020B19
        c.ecx = R32(c.ebp + 0x4u);  // 00020AE2 mov ecx, [ebp+0x04]
        ua = c.ebx; ub = R32(c.ecx);
        c.edx = c.esp + 0x2Cu;  // 00020AE7 lea edx, [esp+0x2C]
        if (ua == ub) {  // 00020AEB jnz 0x00020B10
            Push(c, c.edi);  // 00020AED push edi
            Push(c, 0x1u);  // 00020AEE push 0x01
            Push(c, c.edx);  // 00020AF0 push edx
            c.eax = c.ebx;  // 00020AF1 mov eax, ebx
            c.ecx = c.ebp;  // 00020AF3 mov ecx, ebp
            CallAt(c, 0x00020C00, 0x00020AFA);  // 00020AF5 call 0x00020C00
            c.ecx = R32(c.eax);  // 00020AFA mov ecx, [eax]
            c.eax = R32(c.esp + 0x28u);  // 00020AFC mov eax, [esp+0x28]
            c.edi = Pop(c);  // 00020B00 pop edi
            c.esi = Pop(c);  // 00020B01 pop esi
            c.ebp = Pop(c);  // 00020B02 pop ebp
            W32(c.eax, c.ecx);  // 00020B03 mov [eax], ecx
            W8(c.eax + 0x4u, uint8_t(0x1u));  // 00020B05 mov byte ptr [eax+0x04], 0x01
            c.ebx = Pop(c);  // 00020B09 pop ebx
            c.esp = c.esp + 0x10u;  // 00020B0A add esp, 0x10
            return Ret(c, 0xC);  // 00020B0D ret 0x0C
        }
        CallAt(c, 0x00022720, 0x00020B15);  // 00020B10 call 0x00022720
        c.esi = R32(c.esp + 0x2Cu);  // 00020B15 mov esi, [esp+0x2C]
    }
    ua = R32(c.edi + 0x18u); ub = 0x10u;
    c.edx = R32(c.edi + 0x14u);  // 00020B1D mov edx, [edi+0x14]
    c.ecx = c.esi + 0xCu;  // 00020B20 lea ecx, [esi+0x0C]
    if (ua >= ub) {  // 00020B23 jb 0x00020B2A
        c.eax = R32(c.edi + 0x4u);  // 00020B25 mov eax, [edi+0x04]
        goto loc_00020B2D;  // 00020B28 jmp 0x00020B2D
    }
    c.eax = c.edi + 0x4u;  // 00020B2A lea eax, [edi+0x04]
loc_00020B2D:
    Push(c, c.edx);  // 00020B2D push edx
    Push(c, c.eax);  // 00020B2E push eax
    c.eax = R32(c.ecx + 0x14u);  // 00020B2F mov eax, [ecx+0x14]
    Push(c, 0x0u);  // 00020B32 push 0x00
    CallAt(c, 0x00023320, 0x00020B39);  // 00020B34 call 0x00023320
    if (int32_t(c.eax) < 0) {  // 00020B3B jnl 0x00020B67
        c.edx = R32(c.esp + 0x10u);  // 00020B3D mov edx, [esp+0x10]
        Push(c, c.edi);  // 00020B41 push edi
        Push(c, c.edx);  // 00020B42 push edx
        c.eax = c.esp + 0x34u;  // 00020B43 lea eax, [esp+0x34]
        Push(c, c.eax);  // 00020B47 push eax
        c.eax = c.ebx;  // 00020B48 mov eax, ebx
        c.ecx = c.ebp;  // 00020B4A mov ecx, ebp
        CallAt(c, 0x00020C00, 0x00020B51);  // 00020B4C call 0x00020C00
        c.ecx = R32(c.eax);  // 00020B51 mov ecx, [eax]
        c.eax = R32(c.esp + 0x28u);  // 00020B53 mov eax, [esp+0x28]
        c.edi = Pop(c);  // 00020B57 pop edi
        c.esi = Pop(c);  // 00020B58 pop esi
        c.ebp = Pop(c);  // 00020B59 pop ebp
        W32(c.eax, c.ecx);  // 00020B5A mov [eax], ecx
        W8(c.eax + 0x4u, uint8_t(0x1u));  // 00020B5C mov byte ptr [eax+0x04], 0x01
        c.ebx = Pop(c);  // 00020B60 pop ebx
        c.esp = c.esp + 0x10u;  // 00020B61 add esp, 0x10
        return Ret(c, 0xC);  // 00020B64 ret 0x0C
    }
    c.eax = R32(c.esp + 0x28u);  // 00020B67 mov eax, [esp+0x28]
    c.edi = Pop(c);  // 00020B6B pop edi
    W32(c.eax, c.esi);  // 00020B6C mov [eax], esi
    c.esi = Pop(c);  // 00020B6E pop esi
    c.ebp = Pop(c);  // 00020B6F pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 00020B70 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 00020B74 pop ebx
    c.esp = c.esp + 0x10u;  // 00020B75 add esp, 0x10
    return Ret(c, 0xC);  // 00020B78 ret 0x0C
}

// std_set_string_InsertUnique (00020E60): set<string>::insert of a unique key: as std_tree_InsertUnique29, the colour at +0x2D
void std_set_string_InsertUnique(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 00020E60 sub esp, 0x10
    Push(c, c.ebx);  // 00020E63 push ebx
    Push(c, c.ebp);  // 00020E64 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 00020E65 mov ebp, [esp+0x1C]
    c.eax = R32(c.ebp + 0x4u);  // 00020E69 mov eax, [ebp+0x04]
    c.edx = R32(c.eax + 0x4u);  // 00020E6C mov edx, [eax+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x2Du)));  // 00020E6F mov cl, byte ptr [edx+0x2D]
    ua = (c.ecx & 0xFF);
    Push(c, c.esi);  // 00020E74 push esi
    c.ebx = c.eax;  // 00020E75 mov ebx, eax
    SetLow8(c.eax, 0x1u);  // 00020E77 mov al, 0x01
    Push(c, c.edi);  // 00020E79 push edi
    c.edi = R32(c.esp + 0x2Cu);  // 00020E7A mov edi, [esp+0x2C]
    W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 00020E7E mov byte ptr [esp+0x10], al
    if (ua != 0) goto loc_00020F28;  // 00020E82 jnz 0x00020F28
    c.eax = R32(c.edi + 0x14u);  // 00020E88 mov eax, [edi+0x14]
    c.ecx = c.eax;  // 00020E8B mov ecx, eax
    W32(c.esp + 0x18u, c.eax);  // 00020E8D mov [esp+0x18], eax
    W32(c.esp + 0x14u, c.ecx);  // 00020E91 mov [esp+0x14], ecx
    goto loc_00020EA0;  // 00020E95 jmp 0x00020EA0
loc_00020E97:
    c.ecx = R32(c.esp + 0x14u);  // 00020E97 mov ecx, [esp+0x14]
    goto loc_00020EA0;  // 00020E9B jmp 0x00020EA0
loc_00020EA0:
    c.eax = R32(c.edx + 0x24u);  // 00020EA0 mov eax, [edx+0x24]
    c.ebx = R32(c.edx + 0x20u);  // 00020EA3 mov ebx, [edx+0x20]
    c.esi = 0x10u;  // 00020EA6 mov esi, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x1Cu, c.edx);  // 00020EAD mov [esp+0x1C], edx
    if (ua >= ub) {  // 00020EB1 jb 0x00020EB8
        c.eax = R32(c.edx + 0x10u);  // 00020EB3 mov eax, [edx+0x10]
        goto loc_00020EBB;  // 00020EB6 jmp 0x00020EBB
    }
    c.eax = c.edx + 0x10u;  // 00020EB8 lea eax, [edx+0x10]
loc_00020EBB:
    c.ebp = R32(c.esp + 0x18u);  // 00020EBB mov ebp, [esp+0x18]
    if (c.ecx < c.ebp) c.ebp = c.ecx;  // 00020EBF cmp ecx, ebp; 00020EC1 cmovb ebp, ecx
    if (c.ebp == 0) goto loc_00020EF1;  // 00020EC6 jz 0x00020EF1
    c.ecx = c.ebp;  // 00020ECA mov ecx, ebp
    if (c.ebp >= c.ebx) c.ecx = c.ebx;  // 00020EC8 cmp ebp, ebx; 00020ECC cmovnb ecx, ebx
    if (R32(c.edi + 0x18u) >= c.esi) {  // 00020ED2 jb 0x00020ED9
        c.esi = R32(c.edi + 0x4u);  // 00020ED4 mov esi, [edi+0x04]
        goto loc_00020EDC;  // 00020ED7 jmp 0x00020EDC
    }
    c.esi = c.edi + 0x4u;  // 00020ED9 lea esi, [edi+0x04]
loc_00020EDC:
    c.edi = c.eax;  // 00020EDC mov edi, eax
    c.eax = 0u;  // 00020EDE xor eax, eax
    {
        bool eq = true, below = false;  // the flags of xor eax, eax when the count is 0
        while (c.ecx != 0) {  // 00020EE0 repe cmpsb
            const uint8_t x = R8(c.esi), y = R8(c.edi);
            c.esi = c.esi + 1u, c.edi = c.edi + 1u, c.ecx = c.ecx - 1u;
            eq = x == y, below = x < y;
            if (!eq) break;
        }
        if (!eq) {  // 00020EE2 jz
            c.eax = below ? 0xFFFFFFFFu : 0u;  // 00020EE4 sbb eax, eax
            c.eax = c.eax + 1u - (below ? 1u : 0u);  // 00020EE6 sbb eax, 0xFFFFFFFF
        }
    }
    ua = c.eax;  // 00020EE9 test eax, eax
    c.edi = R32(c.esp + 0x2Cu);  // 00020EEB mov edi, [esp+0x2C]
    if (ua != 0) goto loc_00020F03;  // 00020EEF jnz 0x00020F03
loc_00020EF1:
    if (c.ebp < c.ebx) {  // 00020EF3 jnb 0x00020EFA
        c.eax = c.eax | 0xFFFFFFFFu;  // 00020EF5 or eax, 0xFFFFFFFF
        goto loc_00020F01;  // 00020EF8 jmp 0x00020F01
    }
    c.eax = 0u;  // 00020EFA xor eax, eax
    SetLow8(c.eax, (c.ebp != c.ebx) ? 1u : 0u);  // 00020EFE setnz al
loc_00020F01:
loc_00020F03:
    SetLow8(c.eax, int32_t(c.eax) < 0 ? 1u : 0u);  // 00020F01 test eax, eax (or the test at 00020EE9); 00020F03 setl al
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 00020F08 mov byte ptr [esp+0x10], al
    if (ua != 0) {  // 00020F0C jz 0x00020F12
        c.edx = R32(c.edx);  // 00020F0E mov edx, [edx]
        goto loc_00020F15;  // 00020F10 jmp 0x00020F15
    }
    c.edx = R32(c.edx + 0x8u);  // 00020F12 mov edx, [edx+0x08]
loc_00020F15:
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x2Du)));  // 00020F15 mov cl, byte ptr [edx+0x2D]
    if ((c.ecx & 0xFF) == 0) goto loc_00020E97;  // 00020F1A jz 0x00020E97
    c.ebx = R32(c.esp + 0x1Cu);  // 00020F20 mov ebx, [esp+0x1C]
    c.ebp = R32(c.esp + 0x24u);  // 00020F24 mov ebp, [esp+0x24]
loc_00020F28:
    ua = (c.eax & 0xFF);
    c.esi = c.ebx;  // 00020F2A mov esi, ebx
    W32(c.esp + 0x2Cu, c.esi);  // 00020F2C mov [esp+0x2C], esi
    if (ua != 0) {  // 00020F30 jz 0x00020F69
        c.ecx = R32(c.ebp + 0x4u);  // 00020F32 mov ecx, [ebp+0x04]
        ua = c.ebx; ub = R32(c.ecx);
        c.edx = c.esp + 0x2Cu;  // 00020F37 lea edx, [esp+0x2C]
        if (ua == ub) {  // 00020F3B jnz 0x00020F60
            Push(c, c.edi);  // 00020F3D push edi
            Push(c, 0x1u);  // 00020F3E push 0x01
            Push(c, c.edx);  // 00020F40 push edx
            c.eax = c.ebx;  // 00020F41 mov eax, ebx
            c.ecx = c.ebp;  // 00020F43 mov ecx, ebp
            CallAt(c, 0x00021050, 0x00020F4A);  // 00020F45 call 0x00021050
            c.ecx = R32(c.eax);  // 00020F4A mov ecx, [eax]
            c.eax = R32(c.esp + 0x28u);  // 00020F4C mov eax, [esp+0x28]
            c.edi = Pop(c);  // 00020F50 pop edi
            c.esi = Pop(c);  // 00020F51 pop esi
            c.ebp = Pop(c);  // 00020F52 pop ebp
            W32(c.eax, c.ecx);  // 00020F53 mov [eax], ecx
            W8(c.eax + 0x4u, uint8_t(0x1u));  // 00020F55 mov byte ptr [eax+0x04], 0x01
            c.ebx = Pop(c);  // 00020F59 pop ebx
            c.esp = c.esp + 0x10u;  // 00020F5A add esp, 0x10
            return Ret(c, 0xC);  // 00020F5D ret 0x0C
        }
        CallAt(c, 0x00022660, 0x00020F65);  // 00020F60 call 0x00022660
        c.esi = R32(c.esp + 0x2Cu);  // 00020F65 mov esi, [esp+0x2C]
    }
    ua = R32(c.edi + 0x18u); ub = 0x10u;
    c.edx = R32(c.edi + 0x14u);  // 00020F6D mov edx, [edi+0x14]
    c.ecx = c.esi + 0xCu;  // 00020F70 lea ecx, [esi+0x0C]
    if (ua >= ub) {  // 00020F73 jb 0x00020F7A
        c.eax = R32(c.edi + 0x4u);  // 00020F75 mov eax, [edi+0x04]
        goto loc_00020F7D;  // 00020F78 jmp 0x00020F7D
    }
    c.eax = c.edi + 0x4u;  // 00020F7A lea eax, [edi+0x04]
loc_00020F7D:
    Push(c, c.edx);  // 00020F7D push edx
    Push(c, c.eax);  // 00020F7E push eax
    c.eax = R32(c.ecx + 0x14u);  // 00020F7F mov eax, [ecx+0x14]
    Push(c, 0x0u);  // 00020F82 push 0x00
    CallAt(c, 0x00023320, 0x00020F89);  // 00020F84 call 0x00023320
    if (int32_t(c.eax) < 0) {  // 00020F8B jnl 0x00020FB7
        c.edx = R32(c.esp + 0x10u);  // 00020F8D mov edx, [esp+0x10]
        Push(c, c.edi);  // 00020F91 push edi
        Push(c, c.edx);  // 00020F92 push edx
        c.eax = c.esp + 0x34u;  // 00020F93 lea eax, [esp+0x34]
        Push(c, c.eax);  // 00020F97 push eax
        c.eax = c.ebx;  // 00020F98 mov eax, ebx
        c.ecx = c.ebp;  // 00020F9A mov ecx, ebp
        CallAt(c, 0x00021050, 0x00020FA1);  // 00020F9C call 0x00021050
        c.ecx = R32(c.eax);  // 00020FA1 mov ecx, [eax]
        c.eax = R32(c.esp + 0x28u);  // 00020FA3 mov eax, [esp+0x28]
        c.edi = Pop(c);  // 00020FA7 pop edi
        c.esi = Pop(c);  // 00020FA8 pop esi
        c.ebp = Pop(c);  // 00020FA9 pop ebp
        W32(c.eax, c.ecx);  // 00020FAA mov [eax], ecx
        W8(c.eax + 0x4u, uint8_t(0x1u));  // 00020FAC mov byte ptr [eax+0x04], 0x01
        c.ebx = Pop(c);  // 00020FB0 pop ebx
        c.esp = c.esp + 0x10u;  // 00020FB1 add esp, 0x10
        return Ret(c, 0xC);  // 00020FB4 ret 0x0C
    }
    c.eax = R32(c.esp + 0x28u);  // 00020FB7 mov eax, [esp+0x28]
    c.edi = Pop(c);  // 00020FBB pop edi
    W32(c.eax, c.esi);  // 00020FBC mov [eax], esi
    c.esi = Pop(c);  // 00020FBE pop esi
    c.ebp = Pop(c);  // 00020FBF pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 00020FC0 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 00020FC4 pop ebx
    c.esp = c.esp + 0x10u;  // 00020FC5 add esp, 0x10
    return Ret(c, 0xC);  // 00020FC8 ret 0x0C
}

// Heap_SysAlloc (00043350): dlmalloc's sys_alloc on a game heap: the top chunk grown through the heap's sbrk (MORECORE, the heap's own limit) by the size asked plus the top pad, rounded to the page; contiguous growth merged into top, else the old top fenced and freed; the chunk split from the new top, or 0 when no memory
void Heap_SysAlloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 00043350 sub esp, 0x10
    c.ecx = R32(c.esp + 0x14u);  // 00043353 mov ecx, [esp+0x14]
    Push(c, c.ebx);  // 00043357 push ebx
    Push(c, c.ebp);  // 00043358 push ebp
    Push(c, c.esi);  // 00043359 push esi
    c.esi = c.eax;  // 0004335A mov esi, eax
    c.eax = R32(c.esi + 0x2Cu);  // 0004335C mov eax, [esi+0x2C]
    c.ebx = R32(c.eax + 0x4u);  // 0004335F mov ebx, [eax+0x04]
    c.ebp = R32(c.esi + 0x45Cu);  // 00043362 mov ebp, [esi+0x45C]
    W32(c.esp + 0xCu, c.eax);  // 00043368 mov [esp+0x0C], eax
    c.eax = R32(c.esi + 0x448u);  // 0004336C mov eax, [esi+0x448]
    c.eax = c.eax + c.ecx * 1 + 0x10u;  // 00043372 lea eax, [eax+ecx*1+0x10]
    SetLow8(c.ecx, uint32_t(R8(c.esi)));  // 00043376 mov cl, byte ptr [esi]
    c.ebp = c.ebp - 1u;  // 00043378 dec ebp
    c.ebx = c.ebx & 0xFFFFFFFCu;  // 00043379 and ebx, 0xFFFFFFFC
    ua = (c.ecx & 0xFF); ub = 0x2u;
    Push(c, c.edi);  // 0004337F push edi
    if ((ua & ub) == 0) {  // 00043380 jnz 0x00043384
        c.eax = c.eax - c.ebx;  // 00043382 sub eax, ebx
    }
    c.ecx = c.ebp;  // 00043384 mov ecx, ebp
    c.ecx = ~c.ecx;  // 00043386 not ecx
    c.edi = c.eax + c.ebp * 1;  // 00043388 lea edi, [eax+ebp*1]
    c.edi = c.edi & c.ecx;  // 0004338B and edi, ecx
    ua = c.edi;
    W32(c.esp + 0x1Cu, c.ecx);  // 0004338D mov [esp+0x1C], ecx
    W32(c.esp + 0x18u, c.edi);  // 00043391 mov [esp+0x18], edi
    if (int32_t(ua) <= 0) goto loc_000434E2;  // 00043395 jle 0x000434E2
    Push(c, c.edi);  // 0004339B push edi
    CallAt(c, 0x00042830, 0x000433A1);  // 0004339C call 0x00042830
    c.esp = c.esp + 0x4u;  // 000433A1 add esp, 0x04
    if (c.eax == 0xFFFFFFFFu) goto loc_000434E2;  // 000433A7 jz 0x000434E2
    c.ecx = R32(c.esi + 0x464u);  // 000433AD mov ecx, [esi+0x464]
    c.edx = R32(c.esp + 0x10u);  // 000433B3 mov edx, [esp+0x10]
    c.ecx = c.ecx + c.edi;  // 000433B7 add ecx, edi
    W32(c.esi + 0x464u, c.ecx);  // 000433B9 mov [esi+0x464], ecx
    c.ecx = c.ebx + c.edx * 1;  // 000433BF lea ecx, [ebx+edx*1]
    if (c.eax == c.ecx) {  // 000433C4 jnz 0x000433D5
        c.edi = c.edi + c.ebx;  // 000433C6 add edi, ebx
        c.edi = c.edi | 0x1u;  // 000433C8 or edi, 0x01
        c.eax = c.edx;  // 000433CB mov eax, edx
        W32(c.eax + 0x4u, c.edi);  // 000433CD mov [eax+0x04], edi
        goto loc_00043481;  // 000433D0 jmp 0x00043481
    }
    SetLow8(c.ecx, uint32_t(R8(c.esi)));  // 000433D5 mov cl, byte ptr [esi]
    c.edi = 0u;  // 000433D7 xor edi, edi
    ua = (c.ecx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x14u, c.eax);  // 000433DC mov [esp+0x14], eax
    if ((ua & ub) == 0) {  // 000433E0 jnz 0x0004341D
        c.ecx = c.eax;  // 000433E2 mov ecx, eax
        c.ecx = c.ecx & 0x7u;  // 000433E4 and ecx, 0x07
        if (int32_t(c.ecx) != 0) {  // 000433E7 jbe 0x000433F7
            c.edi = 0x8u;  // 000433E9 mov edi, 0x08
            c.edi = c.edi - c.ecx;  // 000433EE sub edi, ecx
            c.ecx = c.edi + c.eax * 1;  // 000433F0 lea ecx, [edi+eax*1]
            W32(c.esp + 0x14u, c.ecx);  // 000433F3 mov [esp+0x14], ecx
        }
        c.edx = R32(c.esp + 0x18u);  // 000433F7 mov edx, [esp+0x18]
        c.edi = c.edi + c.ebx;  // 000433FB add edi, ebx
        c.ecx = c.edi + c.edx * 1;  // 000433FD lea ecx, [edi+edx*1]
        c.ecx = c.ecx + c.eax;  // 00043400 add ecx, eax
        c.eax = c.ecx + c.ebp * 1;  // 00043402 lea eax, [ecx+ebp*1]
        c.eax = c.eax & R32(c.esp + 0x1Cu);  // 00043405 and eax, [esp+0x1C]
        c.eax = c.eax - c.ecx;  // 00043409 sub eax, ecx
        c.edi = c.edi + c.eax;  // 0004340B add edi, eax
        Push(c, c.edi);  // 0004340D push edi
        CallAt(c, 0x00042830, 0x00043413);  // 0004340E call 0x00042830
        c.esp = c.esp + 0x4u;  // 00043413 add esp, 0x04
        if (c.eax != 0xFFFFFFFFu) goto loc_0004342C;  // 00043419 jnz 0x0004342C
        c.edi = 0u;  // 0004341B xor edi, edi
    }
    Push(c, 0x0u);  // 0004341D push 0x00
    CallAt(c, 0x00042830, 0x00043424);  // 0004341F call 0x00042830
    c.esp = c.esp + 0x4u;  // 00043424 add esp, 0x04
    if (c.eax == 0xFFFFFFFFu) goto loc_00043481;  // 0004342A jz 0x00043481
loc_0004342C:
    c.ecx = R32(c.esp + 0x14u);  // 0004342C mov ecx, [esp+0x14]
    c.edx = c.edi;  // 00043430 mov edx, edi
    c.edx = c.edx - c.ecx;  // 00043432 sub edx, ecx
    c.edx = c.edx + c.eax;  // 00043434 add edx, eax
    W32(c.esi + 0x2Cu, c.ecx);  // 00043436 mov [esi+0x2C], ecx
    c.edx = c.edx | 0x1u;  // 00043439 or edx, 0x01
    W32(c.ecx + 0x4u, c.edx);  // 0004343C mov [ecx+0x04], edx
    c.ecx = R32(c.esi + 0x464u);  // 0004343F mov ecx, [esi+0x464]
    c.ecx = c.ecx + c.edi;  // 00043445 add ecx, edi
    ua = c.ebx;
    W32(c.esi + 0x464u, c.ecx);  // 00043449 mov [esi+0x464], ecx
    if (ua == 0) goto loc_00043481;  // 0004344F jz 0x00043481
    c.ecx = R32(c.esp + 0x10u);  // 00043451 mov ecx, [esp+0x10]
    c.eax = c.ebx - 0xCu;  // 00043455 lea eax, [ebx-0x0C]
    c.eax = c.eax & 0xFFFFFFF8u;  // 00043458 and eax, 0xFFFFFFF8
    c.edx = c.eax;  // 0004345B mov edx, eax
    c.edx = c.edx | 0x1u;  // 0004345D or edx, 0x01
    ua = c.eax; ub = 0x10u;
    W32(c.ecx + 0x4u, c.edx);  // 00043463 mov [ecx+0x04], edx
    c.edx = 0x5u;  // 00043466 mov edx, 0x05
    W32(c.eax + c.ecx * 1 + 0x4u, c.edx);  // 0004346B mov [eax+ecx*1+0x04], edx
    W32(c.eax + c.ecx * 1 + 0x8u, c.edx);  // 0004346F mov [eax+ecx*1+0x08], edx
    if (ua < ub) goto loc_00043481;  // 00043473 jb 0x00043481
    c.ecx = c.ecx + 0x8u;  // 00043475 add ecx, 0x08
    Push(c, c.ecx);  // 00043478 push ecx
    CallAt(c, 0x00043260, 0x0004347E);  // 00043479 call 0x00043260
    c.esp = c.esp + 0x4u;  // 0004347E add esp, 0x04
loc_00043481:
    c.eax = R32(c.esi + 0x464u);  // 00043481 mov eax, [esi+0x464]
    if (c.eax > R32(c.esi + 0x468u)) {  // 0004348D jbe 0x00043495
        W32(c.esi + 0x468u, c.eax);  // 0004348F mov [esi+0x468], eax
    }
    c.edx = R32(c.esi + 0x460u);  // 00043495 mov edx, [esi+0x460]
    c.ecx = R32(c.esi + 0x470u);  // 0004349B mov ecx, [esi+0x470]
    c.eax = c.eax + c.edx;  // 000434A1 add eax, edx
    if (c.eax > c.ecx) {  // 000434A5 jbe 0x000434AD
        W32(c.esi + 0x470u, c.eax);  // 000434A7 mov [esi+0x470], eax
    }
    c.ecx = R32(c.esi + 0x2Cu);  // 000434AD mov ecx, [esi+0x2C]
    c.eax = R32(c.ecx + 0x4u);  // 000434B0 mov eax, [ecx+0x04]
    c.edx = R32(c.esp + 0x24u);  // 000434B3 mov edx, [esp+0x24]
    c.eax = c.eax & 0xFFFFFFFCu;  // 000434B7 and eax, 0xFFFFFFFC
    c.edi = c.edx + 0x10u;  // 000434BA lea edi, [edx+0x10]
    if (c.eax < c.edi) goto loc_000434E2;  // 000434BF jb 0x000434E2
    c.edi = c.ecx + c.edx * 1;  // 000434C1 lea edi, [ecx+edx*1]
    W32(c.esi + 0x2Cu, c.edi);  // 000434C4 mov [esi+0x2C], edi
    c.esi = c.edx;  // 000434C7 mov esi, edx
    c.esi = c.esi | 0x1u;  // 000434C9 or esi, 0x01
    c.eax = c.eax - c.edx;  // 000434CC sub eax, edx
    c.eax = c.eax | 0x1u;  // 000434CE or eax, 0x01
    W32(c.ecx + 0x4u, c.esi);  // 000434D1 mov [ecx+0x04], esi
    W32(c.edi + 0x4u, c.eax);  // 000434D4 mov [edi+0x04], eax
    c.edi = Pop(c);  // 000434D7 pop edi
    c.esi = Pop(c);  // 000434D8 pop esi
    c.ebp = Pop(c);  // 000434D9 pop ebp
    c.eax = c.ecx + 0x8u;  // 000434DA lea eax, [ecx+0x08]
    c.ebx = Pop(c);  // 000434DD pop ebx
    c.esp = c.esp + 0x10u;  // 000434DE add esp, 0x10
    return Ret(c);  // 000434E1 ret
loc_000434E2:
    CallAt(c, 0x001F0AC5, 0x000434E7);  // 000434E2 call 0x001F0AC5
    c.edi = Pop(c);  // 000434E7 pop edi
    c.esi = Pop(c);  // 000434E8 pop esi
    c.ebp = Pop(c);  // 000434E9 pop ebp
    W32(c.eax, 0xCu);  // 000434EA mov dword ptr [eax], 0x0C
    c.eax = 0u;  // 000434F0 xor eax, eax
    c.ebx = Pop(c);  // 000434F2 pop ebx
    c.esp = c.esp + 0x10u;  // 000434F3 add esp, 0x10
    return Ret(c);  // 000434F6 ret
}

// Heap_MallocAligned (00043B70): dlmalloc's memalign on the current heap: a block of size + alignment + the minimum chunk from Heap_Malloc and, when it is not aligned, the leading part split off and freed (and the trailing part beyond what is needed); alignments below 16 use plain malloc, others rounded up to a power of two
void Heap_MallocAligned(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    uint32_t nz = 0;  // ZF clear at 00043C04, from either test before it
    Push(c, c.ebx);  // 00043B70 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00043B71 mov ebx, [esp+0x08]
    if (c.ebx <= 0x8u) {  // 00043B78 jnbe 0x00043B89
        c.eax = R32(c.esp + 0xCu);  // 00043B7A mov eax, [esp+0x0C]
        Push(c, c.eax);  // 00043B7E push eax
        CallAt(c, 0x00043500, 0x00043B84);  // 00043B7F call 0x00043500
        c.esp = c.esp + 0x4u;  // 00043B84 add esp, 0x04
        c.ebx = Pop(c);  // 00043B87 pop ebx
        return Ret(c);  // 00043B88 ret
    }
    if (c.ebx < 0x10u) {  // 00043B8C jnb 0x00043B93
        c.ebx = 0x10u;  // 00043B8E mov ebx, 0x10
    }
    c.ecx = c.ebx - 0x1u;  // 00043B93 lea ecx, [ebx-0x01]
    if ((c.ebx & c.ecx) == 0) goto loc_00043BAB;  // 00043B98 jz 0x00043BAB
    c.eax = 0x10u;  // 00043B9A mov eax, 0x10
    if (c.ebx <= c.eax) goto loc_00043BA9;  // 00043BA1 jbe 0x00043BA9
loc_00043BA3:
    c.eax = c.eax << 1u;  // 00043BA3 shl eax, 0x01
    if (c.eax < c.ebx) goto loc_00043BA3;  // 00043BA7 jb 0x00043BA3
loc_00043BA9:
    c.ebx = c.eax;  // 00043BA9 mov ebx, eax
loc_00043BAB:
    c.eax = R32(c.esp + 0xCu);  // 00043BAB mov eax, [esp+0x0C]
    if (c.eax >= 0xFFFFFFE0u) {  // 00043BB2 jb 0x00043BC3
        CallAt(c, 0x001F0AC5, 0x00043BB9);  // 00043BB4 call 0x001F0AC5
        W32(c.eax, 0xCu);  // 00043BB9 mov dword ptr [eax], 0x0C
        c.eax = 0u;  // 00043BBF xor eax, eax
        c.ebx = Pop(c);  // 00043BC1 pop ebx
        return Ret(c);  // 00043BC2 ret
    }
    c.eax = c.eax + 0xBu;  // 00043BC3 add eax, 0x0B
    ua = c.eax; ub = 0x10u;
    Push(c, c.ebp);  // 00043BC9 push ebp
    if (ua < ub) {  // 00043BCA jnb 0x00043BD3
        c.ebp = 0x10u;  // 00043BCC mov ebp, 0x10
        goto loc_00043BD8;  // 00043BD1 jmp 0x00043BD8
    }
    c.eax = c.eax & 0xFFFFFFF8u;  // 00043BD3 and eax, 0xFFFFFFF8
    c.ebp = c.eax;  // 00043BD6 mov ebp, eax
loc_00043BD8:
    c.edx = c.ebx + c.ebp * 1 + 0x10u;  // 00043BD8 lea edx, [ebx+ebp*1+0x10]
    Push(c, c.edx);  // 00043BDC push edx
    CallAt(c, 0x00043500, 0x00043BE2);  // 00043BDD call 0x00043500
    c.ecx = c.eax;  // 00043BE2 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00043BE4 add esp, 0x04
    if (c.ecx == 0) {  // 00043BE9 jnz 0x00043BEE
        c.ebp = Pop(c);  // 00043BEB pop ebp
        c.ebx = Pop(c);  // 00043BEC pop ebx
        return Ret(c);  // 00043BED ret
    }
    ua = c.ebx; ub = 0x10u;
    Push(c, c.edi);  // 00043BF1 push edi
    c.edi = c.ecx - 0x8u;  // 00043BF2 lea edi, [ecx-0x08]
    if (ua == ub) {  // 00043BF5 jnz 0x00043BFC
        nz = (c.ecx & 0xFu) != 0;  // 00043BF7 test cl, 0x0F
        goto loc_00043C04;  // 00043BFA jmp 0x00043C04
    }
    c.edx = 0u;  // 00043BFC xor edx, edx
    c.eax = c.ecx;  // 00043BFE mov eax, ecx
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.ebx; if (!d) x86_trap(c, 0x43C00, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x43C00, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00043C00 div ebx
    nz = c.edx != 0;  // 00043C02 test edx, edx
loc_00043C04:
    SetLow8(c.eax, nz);  // 00043C04 setnz al
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 00043C09 push esi
    if (ua != 0) {  // 00043C0A jz 0x00043C71
        c.esi = c.ecx + c.ebx * 1 - 0x1u;  // 00043C0C lea esi, [ecx+ebx*1-0x01]
        c.eax = c.ebx;  // 00043C10 mov eax, ebx
        c.eax = 0u - c.eax;  // 00043C12 neg eax
        c.esi = c.esi & c.eax;  // 00043C14 and esi, eax
        c.esi = c.esi - 0x8u;  // 00043C16 sub esi, 0x08
        c.ecx = c.esi;  // 00043C19 mov ecx, esi
        c.ecx = c.ecx - c.edi;  // 00043C1B sub ecx, edi
        if (c.ecx < 0x10u) {  // 00043C20 jnb 0x00043C24
            c.esi = c.esi + c.ebx;  // 00043C22 add esi, ebx
        }
        c.edx = R32(c.edi + 0x4u);  // 00043C24 mov edx, [edi+0x04]
        c.ecx = c.esi;  // 00043C27 mov ecx, esi
        c.eax = c.edx;  // 00043C29 mov eax, edx
        c.ecx = c.ecx - c.edi;  // 00043C2B sub ecx, edi
        c.eax = c.eax & 0xFFFFFFFCu;  // 00043C2D and eax, 0xFFFFFFFC
        c.eax = c.eax - c.ecx;  // 00043C30 sub eax, ecx
        if (((c.edx & 0xFF) & 0x2u) != 0) {  // 00043C35 jz 0x00043C4B
            c.edx = R32(c.edi);  // 00043C37 mov edx, [edi]
            c.edx = c.edx + c.ecx;  // 00043C39 add edx, ecx
            c.eax = c.eax | 0x2u;  // 00043C3B or eax, 0x02
            W32(c.esi + 0x4u, c.eax);  // 00043C3E mov [esi+0x04], eax
            W32(c.esi, c.edx);  // 00043C41 mov [esi], edx
            c.eax = c.esi + 0x8u;  // 00043C43 lea eax, [esi+0x08]
            c.esi = Pop(c);  // 00043C46 pop esi
            c.edi = Pop(c);  // 00043C47 pop edi
            c.ebp = Pop(c);  // 00043C48 pop ebp
            c.ebx = Pop(c);  // 00043C49 pop ebx
            return Ret(c);  // 00043C4A ret
        }
        c.edx = c.eax;  // 00043C4B mov edx, eax
        c.edx = c.edx | 0x1u;  // 00043C4D or edx, 0x01
        W32(c.esi + 0x4u, c.edx);  // 00043C50 mov [esi+0x04], edx
        W32(c.eax + c.esi * 1 + 0x4u, R32(c.eax + c.esi * 1 + 0x4u) | 0x1u);  // 00043C53 or dword ptr [eax+esi*1+0x04], 0x01
        c.eax = R32(c.edi + 0x4u);  // 00043C58 mov eax, [edi+0x04]
        c.eax = c.eax & 0x1u;  // 00043C5B and eax, 0x01
        c.eax = c.eax | c.ecx;  // 00043C5E or eax, ecx
        W32(c.edi + 0x4u, c.eax);  // 00043C60 mov [edi+0x04], eax
        c.edi = c.edi + 0x8u;  // 00043C63 add edi, 0x08
        Push(c, c.edi);  // 00043C66 push edi
        CallAt(c, 0x00043260, 0x00043C6C);  // 00043C67 call 0x00043260
        c.esp = c.esp + 0x4u;  // 00043C6C add esp, 0x04
        c.edi = c.esi;  // 00043C6F mov edi, esi
    }
    c.eax = R32(c.edi + 0x4u);  // 00043C71 mov eax, [edi+0x04]
    if (((c.eax & 0xFF) & 0x2u) != 0) goto loc_00043CA3;  // 00043C76 jnz 0x00043CA3
    c.eax = c.eax & 0xFFFFFFFCu;  // 00043C78 and eax, 0xFFFFFFFC
    c.ecx = c.ebp + 0x10u;  // 00043C7B lea ecx, [ebp+0x10]
    if (c.eax <= c.ecx) goto loc_00043CA3;  // 00043C80 jbe 0x00043CA3
    c.eax = c.eax - c.ebp;  // 00043C82 sub eax, ebp
    c.eax = c.eax | 0x1u;  // 00043C84 or eax, 0x01
    W32(c.edi + c.ebp * 1 + 0x4u, c.eax);  // 00043C87 mov [edi+ebp*1+0x04], eax
    c.edx = R32(c.edi + 0x4u);  // 00043C8B mov edx, [edi+0x04]
    c.edx = c.edx & 0x1u;  // 00043C8E and edx, 0x01
    c.eax = c.edi + c.ebp * 1 + 0x8u;  // 00043C91 lea eax, [edi+ebp*1+0x08]
    c.edx = c.edx | c.ebp;  // 00043C95 or edx, ebp
    Push(c, c.eax);  // 00043C97 push eax
    W32(c.edi + 0x4u, c.edx);  // 00043C98 mov [edi+0x04], edx
    CallAt(c, 0x00043260, 0x00043CA0);  // 00043C9B call 0x00043260
    c.esp = c.esp + 0x4u;  // 00043CA0 add esp, 0x04
loc_00043CA3:
    c.esi = Pop(c);  // 00043CA3 pop esi
    c.eax = c.edi + 0x8u;  // 00043CA4 lea eax, [edi+0x08]
    c.edi = Pop(c);  // 00043CA7 pop edi
    c.ebp = Pop(c);  // 00043CA8 pop ebp
    c.ebx = Pop(c);  // 00043CA9 pop ebx
    return Ret(c);  // 00043CAA ret
}

// Heap_IndependentAlloc (00043D30): dlmalloc's ialloc (independent_calloc / independent_comalloc) on the current heap: one chunk for n elements of the given sizes (cleared when asked), carved into separate chunks whose pointers go into the array given or a new one
void Heap_IndependentAlloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 00043D30 sub esp, 0x10
    Push(c, c.ebx);  // 00043D33 push ebx
    Push(c, c.ebp);  // 00043D34 push ebp
    Push(c, c.esi);  // 00043D35 push esi
    Push(c, c.edi);  // 00043D36 push edi
    c.esi = c.eax;  // 00043D37 mov esi, eax
    CallAt(c, 0x00042860, 0x00043D3E);  // 00043D39 call 0x00042860
    c.edi = c.eax;  // 00043D3E mov edi, eax
    ua = uint32_t(R8(c.edi)); ub = 0x1u;
    W32(c.esp + 0x1Cu, c.edi);  // 00043D43 mov [esp+0x1C], edi
    if ((ua & ub) == 0) {  // 00043D47 jnz 0x00043D52
        Push(c, c.edi);  // 00043D49 push edi
        CallAt(c, 0x00042F00, 0x00043D4F);  // 00043D4A call 0x00042F00
        c.esp = c.esp + 0x4u;  // 00043D4F add esp, 0x04
    }
    c.ebp = 0u;  // 00043D52 xor ebp, ebp
    if (c.esi != c.ebp) {  // 00043D56 jz 0x00043D76
        c.edx = R32(c.esp + 0x24u);  // 00043D58 mov edx, [esp+0x24]
        if (c.edx == c.ebp) {  // 00043D5E jnz 0x00043D6A
            c.edi = Pop(c);  // 00043D60 pop edi
            c.eax = c.esi;  // 00043D61 mov eax, esi
            c.esi = Pop(c);  // 00043D63 pop esi
            c.ebp = Pop(c);  // 00043D64 pop ebp
            c.ebx = Pop(c);  // 00043D65 pop ebx
            c.esp = c.esp + 0x10u;  // 00043D66 add esp, 0x10
            return Ret(c);  // 00043D69 ret
        }
        c.ebx = c.esi;  // 00043D6A mov ebx, esi
        W32(c.esp + 0x18u, c.ebx);  // 00043D6C mov [esp+0x18], ebx
        W32(c.esp + 0x10u, c.ebp);  // 00043D70 mov [esp+0x10], ebp
        goto loc_00043DB6;  // 00043D74 jmp 0x00043DB6
    }
    c.eax = R32(c.esp + 0x24u);  // 00043D76 mov eax, [esp+0x24]
    if (c.eax == c.ebp) {  // 00043D7C jnz 0x00043D8F
        Push(c, c.ebp);  // 00043D7E push ebp
        CallAt(c, 0x00043500, 0x00043D84);  // 00043D7F call 0x00043500
        c.esp = c.esp + 0x4u;  // 00043D84 add esp, 0x04
        c.edi = Pop(c);  // 00043D87 pop edi
        c.esi = Pop(c);  // 00043D88 pop esi
        c.ebp = Pop(c);  // 00043D89 pop ebp
        c.ebx = Pop(c);  // 00043D8A pop ebx
        c.esp = c.esp + 0x10u;  // 00043D8B add esp, 0x10
        return Ret(c);  // 00043D8E ret
    }
    c.edx = R32(c.esp + 0x24u);  // 00043D8F mov edx, [esp+0x24]
    c.ebx = 0u;  // 00043D93 xor ebx, ebx
    c.eax = c.eax * 4 + 0xBu;  // 00043D95 lea eax, [eax*4+0x0B]
    ua = c.eax; ub = 0x10u;
    W32(c.esp + 0x18u, c.ebx);  // 00043D9F mov [esp+0x18], ebx
    if (ua < ub) {  // 00043DA3 jnb 0x00043DAF
        W32(c.esp + 0x10u, 0x10u);  // 00043DA5 mov dword ptr [esp+0x10], 0x10
        goto loc_00043DB6;  // 00043DAD jmp 0x00043DB6
    }
    c.eax = c.eax & 0xFFFFFFF8u;  // 00043DAF and eax, 0xFFFFFFF8
    W32(c.esp + 0x10u, c.eax);  // 00043DB2 mov [esp+0x10], eax
loc_00043DB6:
    if ((uint32_t(R8(c.esp + 0x2Cu)) & 0x1u) != 0) {  // 00043DBB jz 0x00043DEA
        c.eax = R32(c.esp + 0x28u);  // 00043DBD mov eax, [esp+0x28]
        c.eax = R32(c.eax);  // 00043DC1 mov eax, [eax]
        c.eax = c.eax + 0xBu;  // 00043DC3 add eax, 0x0B
        if (c.eax < 0x10u) {  // 00043DC9 jnb 0x00043DDC
            W32(c.esp + 0x14u, 0x10u);  // 00043DCB mov dword ptr [esp+0x14], 0x10
            c.ebp = R32(c.esp + 0x14u);  // 00043DD3 mov ebp, [esp+0x14]
            c.ebp = c.ebp * c.edx;  // 00043DD7 imul ebp, edx
            goto loc_00043E10;  // 00043DDA jmp 0x00043E10
        }
        c.eax = c.eax & 0xFFFFFFF8u;  // 00043DDC and eax, 0xFFFFFFF8
        c.ebp = c.eax;  // 00043DDF mov ebp, eax
        W32(c.esp + 0x14u, c.eax);  // 00043DE1 mov [esp+0x14], eax
        c.ebp = c.ebp * c.edx;  // 00043DE5 imul ebp, edx
        goto loc_00043E10;  // 00043DE8 jmp 0x00043E10
    }
    W32(c.esp + 0x14u, c.ebp);  // 00043DEA mov [esp+0x14], ebp
    c.ecx = 0u;  // 00043DEE xor ecx, ecx
loc_00043DF0:
    c.eax = R32(c.esp + 0x28u);  // 00043DF0 mov eax, [esp+0x28]
    c.eax = R32(c.eax + c.ecx * 4);  // 00043DF4 mov eax, [eax+ecx*4]
    c.eax = c.eax + 0xBu;  // 00043DF7 add eax, 0x0B
    if (c.eax < 0x10u) {  // 00043DFD jnb 0x00043E06
        c.eax = 0x10u;  // 00043DFF mov eax, 0x10
        goto loc_00043E09;  // 00043E04 jmp 0x00043E09
    }
    c.eax = c.eax & 0xFFFFFFF8u;  // 00043E06 and eax, 0xFFFFFFF8
loc_00043E09:
    c.ebp = c.ebp + c.eax;  // 00043E09 add ebp, eax
    c.ecx = c.ecx + 1u;  // 00043E0B inc ecx
    if (c.ecx != c.edx) goto loc_00043DF0;  // 00043E0E jnz 0x00043DF0
loc_00043E10:
    c.ecx = R32(c.esp + 0x10u);  // 00043E10 mov ecx, [esp+0x10]
    c.esi = R32(c.edi + 0x454u);  // 00043E14 mov esi, [edi+0x454]
    c.edx = c.ecx + c.ebp * 1 - 0x7u;  // 00043E1A lea edx, [ecx+ebp*1-0x07]
    Push(c, c.edx);  // 00043E1E push edx
    W32(c.edi + 0x454u, 0x0u);  // 00043E1F mov dword ptr [edi+0x454], 0x00
    CallAt(c, 0x00043500, 0x00043E2E);  // 00043E29 call 0x00043500
    c.edi = c.eax;  // 00043E2E mov edi, eax
    c.eax = R32(c.esp + 0x20u);  // 00043E30 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00043E34 add esp, 0x04
    ua = c.edi;
    W32(c.eax + 0x454u, c.esi);  // 00043E39 mov [eax+0x454], esi
    if (ua == 0) {  // 00043E3F jnz 0x00043E4B
        c.edi = Pop(c);  // 00043E41 pop edi
        c.esi = Pop(c);  // 00043E42 pop esi
        c.ebp = Pop(c);  // 00043E43 pop ebp
        c.eax = 0u;  // 00043E44 xor eax, eax
        c.ebx = Pop(c);  // 00043E46 pop ebx
        c.esp = c.esp + 0x10u;  // 00043E47 add esp, 0x10
        return Ret(c);  // 00043E4A ret
    }
    c.esi = R32(c.edi - 0x4u);  // 00043E4B mov esi, [edi-0x04]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x2Cu)));  // 00043E4E mov al, byte ptr [esp+0x2C]
    c.edx = c.edi - 0x8u;  // 00043E52 lea edx, [edi-0x08]
    c.esi = c.esi & 0xFFFFFFFCu;  // 00043E55 and esi, 0xFFFFFFFC
    if (((c.eax & 0xFF) & 0x2u) != 0) {  // 00043E5A jz 0x00043E7B
        c.ebx = R32(c.esp + 0x10u);  // 00043E5C mov ebx, [esp+0x10]
        c.ecx = c.esi;  // 00043E60 mov ecx, esi
        c.ecx = c.ecx - c.ebx;  // 00043E62 sub ecx, ebx
        c.ecx = c.ecx - 0x4u;  // 00043E64 sub ecx, 0x04
        c.ebx = c.ecx;  // 00043E67 mov ebx, ecx
        c.ecx = c.ecx >> 2u;  // 00043E69 shr ecx, 0x02
        c.eax = 0u;  // 00043E6C xor eax, eax
        x86_rep_stos(c, kernel::g_base, 4);  // 00043E6E rep stosd
        c.ecx = c.ebx;  // 00043E70 mov ecx, ebx
        c.ebx = R32(c.esp + 0x18u);  // 00043E72 mov ebx, [esp+0x18]
        c.ecx = c.ecx & 0x3u;  // 00043E76 and ecx, 0x03
        x86_rep_stos(c, kernel::g_base, 1);  // 00043E79 rep stosb
    }
    if (c.ebx == 0) {  // 00043E7D jnz 0x00043E92
        c.esi = c.esi - c.ebp;  // 00043E7F sub esi, ebp
        c.esi = c.esi | 0x1u;  // 00043E81 or esi, 0x01
        c.ebx = c.edx + c.ebp * 1 + 0x8u;  // 00043E84 lea ebx, [edx+ebp*1+0x08]
        W32(c.edx + c.ebp * 1 + 0x4u, c.esi);  // 00043E88 mov [edx+ebp*1+0x04], esi
        W32(c.esp + 0x18u, c.ebx);  // 00043E8C mov [esp+0x18], ebx
        c.esi = c.ebp;  // 00043E90 mov esi, ebp
    }
    c.eax = R32(c.esp + 0x24u);  // 00043E92 mov eax, [esp+0x24]
    c.eax = c.eax - 1u;  // 00043E96 dec eax
    ua = c.eax;
    c.ecx = c.edx + 0x8u;  // 00043E97 lea ecx, [edx+0x08]
    W32(c.ebx, c.ecx);  // 00043E9A mov [ebx], ecx
    if (ua == 0) goto loc_00043EE0;  // 00043E9C jz 0x00043EE0
    c.ecx = R32(c.esp + 0x28u);  // 00043E9E mov ecx, [esp+0x28]
    c.edi = c.ebx;  // 00043EA2 mov edi, ebx
    c.edi = c.edi - c.ecx;  // 00043EA4 sub edi, ecx
    c.ebp = c.eax;  // 00043EA6 mov ebp, eax
loc_00043EA8:
    c.eax = R32(c.esp + 0x14u);  // 00043EA8 mov eax, [esp+0x14]
    if (c.eax != 0) goto loc_00043EC4;  // 00043EAE jnz 0x00043EC4
    c.eax = R32(c.ecx);  // 00043EB0 mov eax, [ecx]
    c.eax = c.eax + 0xBu;  // 00043EB2 add eax, 0x0B
    if (c.eax < 0x10u) {  // 00043EB8 jnb 0x00043EC1
        c.eax = 0x10u;  // 00043EBA mov eax, 0x10
        goto loc_00043EC4;  // 00043EBF jmp 0x00043EC4
    }
    c.eax = c.eax & 0xFFFFFFF8u;  // 00043EC1 and eax, 0xFFFFFFF8
loc_00043EC4:
    c.ebx = c.eax;  // 00043EC4 mov ebx, eax
    c.ebx = c.ebx | 0x1u;  // 00043EC6 or ebx, 0x01
    W32(c.edx + 0x4u, c.ebx);  // 00043EC9 mov [edx+0x04], ebx
    c.edx = c.edx + c.eax;  // 00043ECC add edx, eax
    c.esi = c.esi - c.eax;  // 00043ECE sub esi, eax
    c.ecx = c.ecx + 0x4u;  // 00043ED0 add ecx, 0x04
    c.ebp = c.ebp - 1u;  // 00043ED3 dec ebp
    ua = c.ebp;
    c.eax = c.edx + 0x8u;  // 00043ED4 lea eax, [edx+0x08]
    W32(c.edi + c.ecx * 1, c.eax);  // 00043ED7 mov [edi+ecx*1], eax
    if (ua != 0) goto loc_00043EA8;  // 00043EDA jnz 0x00043EA8
    c.ebx = R32(c.esp + 0x18u);  // 00043EDC mov ebx, [esp+0x18]
loc_00043EE0:
    c.esi = c.esi | 0x1u;  // 00043EE0 or esi, 0x01
    c.edi = Pop(c);  // 00043EE3 pop edi
    W32(c.edx + 0x4u, c.esi);  // 00043EE4 mov [edx+0x04], esi
    c.esi = Pop(c);  // 00043EE7 pop esi
    c.ebp = Pop(c);  // 00043EE8 pop ebp
    c.eax = c.ebx;  // 00043EE9 mov eax, ebx
    c.ebx = Pop(c);  // 00043EEB pop ebx
    c.esp = c.esp + 0x10u;  // 00043EEC add esp, 0x10
    return Ret(c);  // 00043EEF ret
}

// HashMap_Insert_10 (00028780): insert into a linear-hashing map of unsigned keys (esi the map; out, key pointer): when the map is a quarter full a bucket is split (the bucket vector grown, 0x28A50, and the split bucket's nodes moved to the new one); then the key's bucket ((key ^ 0xDEADBEEF) & mask, folded below the bucket count) walked back from its end to the key's place: the node there given back if the key is found, else a new node made (0x15850) and linked into the list there, the bucket starts before it moved to it and the count raised (0x28B40); the pair (node, inserted) given back
void HashMap_Insert_10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00028780 push ecx
    c.eax = R32(c.esi + 0xCu);  // 00028781 mov eax, [esi+0x0C]
    c.ecx = R32(c.esi + 0x24u);  // 00028784 mov ecx, [esi+0x24]
    Push(c, c.ebx);  // 00028787 push ebx
    c.eax = c.eax >> 2u;  // 00028788 shr eax, 0x02
    ua = c.ecx; ub = c.eax;
    Push(c, c.ebp);  // 0002878D push ebp
    Push(c, c.edi);  // 0002878E push edi
    if (ua > ub) goto loc_000288E9;  // 0002878F jnbe 0x000288E9
    c.edi = R32(c.esi + 0x14u);  // 00028795 mov edi, [esi+0x14]
    ua = c.edi;
    c.edx = c.esi + 0x10u;  // 0002879A lea edx, [esi+0x10]
    if (ua == 0) {  // 0002879D jnz 0x000287A3
        c.eax = 0u;  // 0002879F xor eax, eax
        goto loc_000287AB;  // 000287A1 jmp 0x000287AB
    }
    c.eax = R32(c.edx + 0x8u);  // 000287A3 mov eax, [edx+0x08]
    c.eax = c.eax - c.edi;  // 000287A6 sub eax, edi
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 000287A8 sar eax, 0x02
loc_000287AB:
    c.eax = c.eax - 1u;  // 000287AB dec eax
    if (c.eax > c.ecx) goto loc_000287D8;  // 000287AE jnbe 0x000287D8
    c.ecx = R32(c.edx + 0x4u);  // 000287B0 mov ecx, [edx+0x04]
    if (c.ecx == 0) {  // 000287B5 jnz 0x000287BB
        c.eax = 0u;  // 000287B7 xor eax, eax
        goto loc_000287C3;  // 000287B9 jmp 0x000287C3
    }
    c.eax = R32(c.edx + 0x8u);  // 000287BB mov eax, [edx+0x08]
    c.eax = c.eax - c.ecx;  // 000287BE sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 000287C0 sar eax, 0x02
loc_000287C3:
    c.ecx = R32(c.esi + 0x8u);  // 000287C3 mov ecx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 000287C6 lea eax, [eax+eax*1-0x03]
    Push(c, c.ecx);  // 000287CA push ecx
    c.ecx = c.eax + 0x2u;  // 000287CB lea ecx, [eax+0x02]
    W32(c.esi + 0x20u, c.eax);  // 000287CE mov [esi+0x20], eax
    CallAt(c, 0x00028A50, 0x000287D6);  // 000287D1 call 0x00028A50
    goto loc_000287E6;  // 000287D6 jmp 0x000287E6
loc_000287D8:
    c.eax = R32(c.esi + 0x20u);  // 000287D8 mov eax, [esi+0x20]
    if (c.eax >= c.ecx) goto loc_000287E6;  // 000287DD jnb 0x000287E6
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 000287DF lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 000287E3 mov [esi+0x20], ecx
loc_000287E6:
    c.eax = R32(c.esi + 0x20u);  // 000287E6 mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 000287E9 mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 000287EC mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 000287EF shr eax, 0x01
    c.edx = c.edx - c.eax;  // 000287F1 sub edx, eax
    c.edx = c.edx - 1u;  // 000287F3 dec edx
    c.ebx = c.edx * 4;  // 000287F4 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 000287FB mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 000287FE lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0xCu, c.edx);  // 00028804 mov [esp+0x0C], edx
    if (ua == ub) goto loc_000288E6;  // 00028808 jz 0x000288E6
    c.edi = c.edi;  // 0002880E mov edi, edi
loc_00028810:
    c.eax = R32(c.edi + 0x8u);  // 00028810 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00028813 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00028816 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0002881B and eax, ebp
    if (c.eax == c.edx) {  // 0002881F jnz 0x00028828
        c.edi = R32(c.edi);  // 00028821 mov edi, [edi]
        goto loc_000288CC;  // 00028823 jmp 0x000288CC
    }
    c.ebp = R32(c.edi);  // 00028828 mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_000288A4;  // 0002882D jz 0x000288A4
    c.ecx = R32(c.esi + 0x14u);  // 0002882F mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00028832 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00028836 mov eax, edx
    if (ua != ub) goto loc_0002885A;  // 00028838 jnz 0x0002885A
    c.ebx = c.ebx;  // 0002883A lea ebx, [ebx]
loc_00028840:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00028842 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00028845 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00028848 mov [ecx], ebp
    if (ua == 0) goto loc_0002885A;  // 0002884A jz 0x0002885A
    c.ecx = R32(c.esi + 0x14u);  // 0002884C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0002884F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 00028850 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 00028855 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00028840;  // 00028858 jz 0x00028840
loc_0002885A:
    c.ebx = R32(c.esi + 0x8u);  // 0002885A mov ebx, [esi+0x08]
    c.eax = c.esi + 0x4u;  // 0002885D lea eax, [esi+0x04]
    if (c.eax != c.eax) {  // 00028862 jz 0x00028871
        c.ecx = 0u;  // 00028864 xor ecx, ecx
        c.edx = c.eax;  // 00028866 mov edx, eax
        CallAt(c, 0x00028B40, 0x0002886D);  // 00028868 call 0x00028B40
        c.edx = R32(c.esp + 0xCu);  // 0002886D mov edx, [esp+0x0C]
    }
    c.eax = R32(c.edi + 0x4u);  // 00028871 mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 00028874 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 00028876 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 00028879 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 0002887B mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0002887E mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 00028880 mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 00028883 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 00028886 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 00028889 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0002888C mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0002888F mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 00028892 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 00028895 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 00028898 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 0002889B mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0002889E lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 000288A2 mov [ecx], eax
loc_000288A4:
    c.eax = R32(c.esi + 0x24u);  // 000288A4 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_000288C5;  // 000288A9 jnb 0x000288C5
    goto loc_000288B0;  // 000288AB jmp 0x000288B0
loc_000288B0:
    c.ecx = R32(c.esi + 0x14u);  // 000288B0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 000288B3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 000288B9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_000288C5;  // 000288BC jnz 0x000288C5
    c.eax = c.eax - 1u;  // 000288BE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 000288C1 mov [ecx], edi
    if (ua < ub) goto loc_000288B0;  // 000288C3 jb 0x000288B0
loc_000288C5:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_000288E6;  // 000288C8 jz 0x000288E6
    c.edi = c.ebp;  // 000288CA mov edi, ebp
loc_000288CC:
    c.eax = R32(c.esi + 0x14u);  // 000288CC mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 000288CF lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 000288D6 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 000288DC lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00028810;  // 000288E0 jnz 0x00028810
loc_000288E6:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 000288E6 inc [esi+0x24]
loc_000288E9:
    c.ecx = R32(c.esp + 0x18u);  // 000288E9 mov ecx, [esp+0x18]
    c.ebp = R32(c.ecx);  // 000288ED mov ebp, [ecx]
    c.edx = R32(c.esi + 0x20u);  // 000288EF mov edx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 000288F2 mov edi, [esi+0x24]
    c.eax = c.ebp;  // 000288F5 mov eax, ebp
    c.eax = c.eax ^ 0xDEADBEEFu;  // 000288F7 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.edx;  // 000288FC and eax, edx
    if (c.edi <= c.eax) {  // 00028900 jnbe 0x0002890B
        c.edx = c.edx >> 1u;  // 00028902 shr edx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 00028904 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.edx;  // 00028907 sub edi, edx
        c.eax = c.eax + c.edi;  // 00028909 add eax, edi
    }
    c.edx = R32(c.esi + 0x14u);  // 0002890B mov edx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0002890E lea ebx, [eax*4]
    c.edi = R32(c.edx + c.ebx * 1 + 0x4u);  // 00028915 mov edi, [edx+ebx*1+0x04]
    W32(c.esp + 0x18u, c.eax);  // 00028919 mov [esp+0x18], eax
    c.eax = c.edx + c.ebx * 1;  // 0002891D lea eax, [edx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00028938;  // 00028922 jz 0x00028938
loc_00028924:
    c.edi = R32(c.edi + 0x4u);  // 00028924 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.ebp) goto loc_000289A0;  // 0002892A jbe 0x000289A0
    c.eax = R32(c.esi + 0x14u);  // 0002892C mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0002892F mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00028932 add eax, ebx
    if (c.edi != c.edx) goto loc_00028924;  // 00028936 jnz 0x00028924
loc_00028938:
    c.eax = R32(c.edi + 0x4u);  // 00028938 mov eax, [edi+0x04]
    Push(c, c.eax);  // 0002893B push eax
    Push(c, c.edi);  // 0002893C push edi
    CallAt(c, 0x00015850, 0x00028942);  // 0002893D call 0x00015850
    c.ecx = 0x1u;  // 00028942 mov ecx, 0x01
    c.edx = c.esi + 0x4u;  // 00028947 lea edx, [esi+0x04]
    c.ebp = c.eax;  // 0002894A mov ebp, eax
    CallAt(c, 0x00028B40, 0x00028951);  // 0002894C call 0x00028B40
    W32(c.edi + 0x4u, c.ebp);  // 00028951 mov [edi+0x04], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 00028954 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebp);  // 00028957 mov [ecx], ebp
    c.eax = R32(c.esi + 0x14u);  // 00028959 mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0002895C mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 0002895F mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 00028962 add eax, ebx
    if (c.edi != c.edx) goto loc_0002898F;  // 00028966 jnz 0x0002898F
loc_00028968:
    c.eax = R32(c.esi + 0x14u);  // 00028968 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 0002896B add eax, ebx
    W32(c.eax, c.ecx);  // 0002896D mov [eax], ecx
    c.eax = R32(c.esp + 0x18u);  // 0002896F mov eax, [esp+0x18]
    if (c.eax == 0) goto loc_0002898F;  // 00028975 jz 0x0002898F
    c.eax = c.eax - 1u;  // 00028977 dec eax
    W32(c.esp + 0x18u, c.eax);  // 00028978 mov [esp+0x18], eax
    c.ebx = c.eax * 4;  // 0002897C lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 00028983 mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 00028986 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00028989 add eax, ebx
    if (c.edi == c.edx) goto loc_00028968;  // 0002898D jz 0x00028968
loc_0002898F:
    c.eax = R32(c.esp + 0x14u);  // 0002898F mov eax, [esp+0x14]
    c.edi = Pop(c);  // 00028993 pop edi
    c.ebp = Pop(c);  // 00028994 pop ebp
    W32(c.eax, c.ecx);  // 00028995 mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00028997 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 0002899B pop ebx
    c.ecx = Pop(c);  // 0002899C pop ecx
    return Ret(c, 0x8);  // 0002899D ret 0x08
loc_000289A0:
    if (R32(c.edi + 0x8u) == c.ebp) goto loc_000289A6;  // 000289A0 jnb 0x000289A6 (reached only from the jbe at 0002892A: equal)
    c.edi = R32(c.edi);  // 000289A2 mov edi, [edi]
    goto loc_00028938;  // 000289A4 jmp 0x00028938
loc_000289A6:
    c.eax = R32(c.esp + 0x14u);  // 000289A6 mov eax, [esp+0x14]
    W32(c.eax, c.edi);  // 000289AA mov [eax], edi
    c.edi = Pop(c);  // 000289AC pop edi
    c.ebp = Pop(c);  // 000289AD pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 000289AE mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 000289B2 pop ebx
    c.ecx = Pop(c);  // 000289B3 pop ecx
    return Ret(c, 0x8);  // 000289B4 ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0001F560) { decomp::std_tree_InsertUnique29(ctx); }
DECOMP_FUNC(00020A10) { decomp::std_map_string_InsertUnique(ctx); }
DECOMP_FUNC(00020E60) { decomp::std_set_string_InsertUnique(ctx); }
DECOMP_FUNC(00043350) { decomp::Heap_SysAlloc(ctx); }
DECOMP_FUNC(00043B70) { decomp::Heap_MallocAligned(ctx); }
DECOMP_FUNC(00043D30) { decomp::Heap_IndependentAlloc(ctx); }
DECOMP_FUNC(00028780) { decomp::HashMap_Insert_10(ctx); }
