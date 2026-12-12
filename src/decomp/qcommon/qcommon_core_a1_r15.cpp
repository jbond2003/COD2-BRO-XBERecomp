// qcommon / qcommon_core, agent 1 round 15: small functions of this module, drafted by tools/decomp/draft.py and
// reviewed line by line against the game's listing (each line keeps the instruction it comes from): the same
// registers, pushes and return addresses as the game. Named by Ghidra where it names them, else from what the code
// does. Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under
// GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// ScrThread_HandlesExhausted (00014DD0): (esi the 256-handle table) when the table has a report callback (+0x820), every free handle (the complement of the used bits, 0x15190, walked by 0x152B0) passed to it with its entry (+0x20 + 8 * handle); then Sys_DebugBreak
void ScrThread_HandlesExhausted(X86Context& c) {
    c.eax = R32(c.esi + 0x820u);  // 00014DD0 mov eax, [esi+0x820]
    c.esp = c.esp - 0x30u;  // 00014DD6 sub esp, 0x30
    if (c.eax == 0) goto loc_00014E32;  // 00014DDB jz 0x00014E32
    c.eax = c.esp + 0x10u;  // 00014DDD lea eax, [esp+0x10]
    c.ecx = c.esi;  // 00014DE1 mov ecx, esi
    CallAt(c, 0x00015190, 0x00014DE8);  // 00014DE3 call 0x00015190
    c.ecx = R32(c.esp + 0x10u);  // 00014DE8 mov ecx, [esp+0x10]
    c.eax = c.esp + 0x10u;  // 00014DEC lea eax, [esp+0x10]
    W32(c.esp, c.eax);  // 00014DF0 mov [esp], eax
    W32(c.esp + 0x4u, c.ecx);  // 00014DF3 mov [esp+0x04], ecx
    W32(c.esp + 0x8u, 0x0u);  // 00014DF7 mov dword ptr [esp+0x08], 0x00
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00014DFF mov dword ptr [esp+0x0C], 0xFFFFFFFF
    c.edx = c.esp;  // 00014E07 lea edx, [esp]
loc_00014E0A:
    CallAt(c, 0x000152B0, 0x00014E0F);  // 00014E0A call 0x000152B0
    c.eax = R32(c.esp + 0xCu);  // 00014E0F mov eax, [esp+0x0C]
    if (c.eax == 0xFFFFFFFFu) {  // 00014E16 jnz 0x00014E1E
        if (R32(c.esp + 0x8u) == c.eax) goto loc_00014E32;  // 00014E1C jz 0x00014E32
    }
    c.edx = R32(c.esi + c.eax * 8 + 0x20u);  // 00014E1E mov edx, [esi+eax*8+0x20]
    Push(c, c.edx);  // 00014E22 push edx
    Push(c, c.eax);  // 00014E23 push eax
    CallAt(c, R32(c.esi + 0x820u), 0x00014E2A);  // 00014E24 call [esi+0x820]
    c.esp = c.esp + 0x8u;  // 00014E2A add esp, 0x08
    c.edx = c.esp;  // 00014E2D lea edx, [esp]
    goto loc_00014E0A;  // 00014E30 jmp 0x00014E0A
loc_00014E32:
    CallAt(c, 0x00042460, 0x00014E37);  // 00014E32 call 0x00042460
    c.esp = c.esp + 0x30u;  // 00014E37 add esp, 0x30
    return Ret(c);  // 00014E3A ret
}

// ScrStringArray_AllocData (0001B740): (count, unused; ret 8) a block of count script string slots: from the small-block heap (0x44850) when it fits the largest pool size, else from the script heap (0x42DE0, 4-aligned); each slot built empty (ScriptString_FromRep with 0); the block returned
void ScrStringArray_AllocData(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F4A4u);  // 0001B740 mov ecx, [0x0095F4A4]
    c.eax = R32(c.ecx + 0x24u);  // 0001B746 mov eax, [ecx+0x24]
    Push(c, c.ebx);  // 0001B749 push ebx
    Push(c, c.esi);  // 0001B74A push esi
    Push(c, c.edi);  // 0001B74B push edi
    c.edi = R32(c.esp + 0x10u);  // 0001B74C mov edi, [esp+0x10]
    c.edi = c.edi << 2u;  // 0001B750 shl edi, 0x02
    c.eax = c.eax - 1u;  // 0001B753 dec eax
    c.edx = 0u;  // 0001B754 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0001B758 setle dl
    c.edx = c.edx - 1u;  // 0001B75B dec edx
    c.eax = c.eax & c.edx;  // 0001B75C and eax, edx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2 + 0x28u)))));  // 0001B75E movsx eax, word ptr [ecx+eax*2+0x28]
    if (c.edi <= c.eax) {  // 0001B765 jnbe 0x0001B773
        Push(c, 0x0u);  // 0001B767 push 0x00
        Push(c, c.edi);  // 0001B769 push edi
        CallAt(c, 0x00044850, 0x0001B76F);  // 0001B76A call 0x00044850
        if (c.eax != 0) goto loc_0001B786;  // 0001B771 jnz 0x0001B786
    }
    c.ecx = R32(0x95F4A0u);  // 0001B773 mov ecx, [0x0095F4A0]
    Push(c, 0x4u);  // 0001B779 push 0x04
    Push(c, c.edi);  // 0001B77B push edi
    CallAt(c, 0x00042DE0, 0x0001B781);  // 0001B77C call 0x00042DE0
    if (c.eax != 0) goto loc_0001B786;  // 0001B783 jnz 0x0001B786
    x86_trap(c, 0x1B785, "int3");  // 0001B785 int3
loc_0001B786:
    c.ebx = c.eax;  // 0001B786 mov ebx, eax
    c.edi = c.edi + c.ebx;  // 0001B788 add edi, ebx
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 0001B78C mov esi, ebx
    if (ua == ub) goto loc_0001B7A4;  // 0001B78E jz 0x0001B7A4
loc_0001B790:
    if (c.esi != 0) {  // 0001B792 jz 0x0001B79D
        Push(c, 0x0u);  // 0001B794 push 0x00
        c.ecx = c.esi;  // 0001B796 mov ecx, esi
        CallAt(c, 0x0011D5D0, 0x0001B79D);  // 0001B798 call 0x0011D5D0
    }
    c.esi = c.esi + 0x4u;  // 0001B79D add esi, 0x04
    if (c.esi != c.edi) goto loc_0001B790;  // 0001B7A2 jnz 0x0001B790
loc_0001B7A4:
    c.edi = Pop(c);  // 0001B7A4 pop edi
    c.esi = Pop(c);  // 0001B7A5 pop esi
    c.eax = c.ebx;  // 0001B7A6 mov eax, ebx
    c.ebx = Pop(c);  // 0001B7A8 pop ebx
    return Ret(c, 0x8);  // 0001B7A9 ret 0x08
}

// HandleTable512_ReportFull (0001FA20): (esi the 512-handle table) when the table has a report callback (+0x1040), every free handle (complement of the used bits, 0x20990, walked by 0x21480) passed to it with its entry (+0x40 + 8 * handle); then Sys_DebugBreak
void HandleTable512_ReportFull(X86Context& c) {
    c.eax = R32(c.esi + 0x1040u);  // 0001FA20 mov eax, [esi+0x1040]
    c.esp = c.esp - 0x50u;  // 0001FA26 sub esp, 0x50
    if (c.eax == 0) goto loc_0001FA82;  // 0001FA2B jz 0x0001FA82
    c.eax = c.esp + 0x10u;  // 0001FA2D lea eax, [esp+0x10]
    c.edx = c.esi;  // 0001FA31 mov edx, esi
    CallAt(c, 0x00020990, 0x0001FA38);  // 0001FA33 call 0x00020990
    c.ecx = R32(c.esp + 0x10u);  // 0001FA38 mov ecx, [esp+0x10]
    c.eax = c.esp + 0x10u;  // 0001FA3C lea eax, [esp+0x10]
    W32(c.esp, c.eax);  // 0001FA40 mov [esp], eax
    W32(c.esp + 0x4u, c.ecx);  // 0001FA43 mov [esp+0x04], ecx
    W32(c.esp + 0x8u, 0x0u);  // 0001FA47 mov dword ptr [esp+0x08], 0x00
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0001FA4F mov dword ptr [esp+0x0C], 0xFFFFFFFF
    c.edx = c.esp;  // 0001FA57 lea edx, [esp]
loc_0001FA5A:
    CallAt(c, 0x00021480, 0x0001FA5F);  // 0001FA5A call 0x00021480
    c.eax = R32(c.esp + 0xCu);  // 0001FA5F mov eax, [esp+0x0C]
    if (c.eax == 0xFFFFFFFFu) {  // 0001FA66 jnz 0x0001FA6E
        if (R32(c.esp + 0x8u) == c.eax) goto loc_0001FA82;  // 0001FA6C jz 0x0001FA82
    }
    c.edx = R32(c.esi + c.eax * 8 + 0x40u);  // 0001FA6E mov edx, [esi+eax*8+0x40]
    Push(c, c.edx);  // 0001FA72 push edx
    Push(c, c.eax);  // 0001FA73 push eax
    CallAt(c, R32(c.esi + 0x1040u), 0x0001FA7A);  // 0001FA74 call [esi+0x1040]
    c.esp = c.esp + 0x8u;  // 0001FA7A add esp, 0x08
    c.edx = c.esp;  // 0001FA7D lea edx, [esp]
    goto loc_0001FA5A;  // 0001FA80 jmp 0x0001FA5A
loc_0001FA82:
    CallAt(c, 0x00042460, 0x0001FA87);  // 0001FA82 call 0x00042460
    c.esp = c.esp + 0x50u;  // 0001FA87 add esp, 0x50
    return Ret(c);  // 0001FA8A ret
}

// std_map_string_EraseRange (00020B80): map<string,T>::erase(first, last) (esi the map; out, first, last; ret 0xC): the whole map (begin to end) cleared through the subtree erase (0x200D0) and the head relinked to itself, else each node from first to last erased (0x21670) after stepping (0x22780); *out = last (or the new begin)
void std_map_string_EraseRange(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esi + 0x4u);  // 00020B80 mov ecx, [esi+0x04]
    c.eax = R32(c.esp + 0x8u);  // 00020B83 mov eax, [esp+0x08]
    ua = c.eax; ub = R32(c.ecx);
    Push(c, c.ebx);  // 00020B89 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00020B8A mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 00020B8E push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00020B8F mov ebp, [esp+0x0C]
    if (ua != ub) goto loc_00020BCB;  // 00020B93 jnz 0x00020BCB
    if (c.ebx != c.ecx) goto loc_00020BCB;  // 00020B97 jnz 0x00020BCB
    c.eax = R32(c.ecx + 0x4u);  // 00020B99 mov eax, [ecx+0x04]
    Push(c, c.eax);  // 00020B9C push eax
    c.ecx = c.esi;  // 00020B9D mov ecx, esi
    CallAt(c, 0x000200D0, 0x00020BA4);  // 00020B9F call 0x000200D0
    c.eax = R32(c.esi + 0x4u);  // 00020BA4 mov eax, [esi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 00020BA7 mov [eax+0x04], eax
    c.eax = R32(c.esi + 0x4u);  // 00020BAA mov eax, [esi+0x04]
    W32(c.esi + 0x8u, 0x0u);  // 00020BAD mov dword ptr [esi+0x08], 0x00
    W32(c.eax, c.eax);  // 00020BB4 mov [eax], eax
    c.eax = R32(c.esi + 0x4u);  // 00020BB6 mov eax, [esi+0x04]
    W32(c.eax + 0x8u, c.eax);  // 00020BB9 mov [eax+0x08], eax
    c.ecx = R32(c.esi + 0x4u);  // 00020BBC mov ecx, [esi+0x04]
    c.edx = R32(c.ecx);  // 00020BBF mov edx, [ecx]
    W32(c.ebp, c.edx);  // 00020BC1 mov [ebp], edx
    c.eax = c.ebp;  // 00020BC4 mov eax, ebp
    c.ebp = Pop(c);  // 00020BC6 pop ebp
    c.ebx = Pop(c);  // 00020BC7 pop ebx
    return Ret(c, 0xC);  // 00020BC8 ret 0x0C
loc_00020BCB:
    if (c.eax == c.ebx) goto loc_00020BF0;  // 00020BCD jz 0x00020BF0
    Push(c, c.edi);  // 00020BCF push edi
loc_00020BD0:
    c.edx = c.esp + 0x14u;  // 00020BD0 lea edx, [esp+0x14]
    c.edi = c.eax;  // 00020BD4 mov edi, eax
    CallAt(c, 0x00022780, 0x00020BDB);  // 00020BD6 call 0x00022780
    Push(c, c.edi);  // 00020BDB push edi
    c.eax = c.esp + 0x14u;  // 00020BDC lea eax, [esp+0x14]
    Push(c, c.eax);  // 00020BE0 push eax
    Push(c, c.esi);  // 00020BE1 push esi
    CallAt(c, 0x00021670, 0x00020BE7);  // 00020BE2 call 0x00021670
    c.eax = R32(c.esp + 0x14u);  // 00020BE7 mov eax, [esp+0x14]
    if (c.eax != c.ebx) goto loc_00020BD0;  // 00020BED jnz 0x00020BD0
    c.edi = Pop(c);  // 00020BEF pop edi
loc_00020BF0:
    W32(c.ebp, c.eax);  // 00020BF0 mov [ebp], eax
    c.eax = c.ebp;  // 00020BF3 mov eax, ebp
    c.ebp = Pop(c);  // 00020BF5 pop ebp
    c.ebx = Pop(c);  // 00020BF6 pop ebx
    return Ret(c, 0xC);  // 00020BF7 ret 0x0C
}

// std_set_string_EraseRange (00020FD0): set<string>::erase(first, last) (esi the set; out, first, last; ret 0xC): as the map's, with the set's subtree erase (0x20610), step (0x226C0) and erase (0x21B30)
void std_set_string_EraseRange(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esi + 0x4u);  // 00020FD0 mov ecx, [esi+0x04]
    c.eax = R32(c.esp + 0x8u);  // 00020FD3 mov eax, [esp+0x08]
    ua = c.eax; ub = R32(c.ecx);
    Push(c, c.ebx);  // 00020FD9 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00020FDA mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 00020FDE push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00020FDF mov ebp, [esp+0x0C]
    if (ua != ub) goto loc_0002101B;  // 00020FE3 jnz 0x0002101B
    if (c.ebx != c.ecx) goto loc_0002101B;  // 00020FE7 jnz 0x0002101B
    c.eax = R32(c.ecx + 0x4u);  // 00020FE9 mov eax, [ecx+0x04]
    Push(c, c.eax);  // 00020FEC push eax
    c.ecx = c.esi;  // 00020FED mov ecx, esi
    CallAt(c, 0x00020610, 0x00020FF4);  // 00020FEF call 0x00020610
    c.eax = R32(c.esi + 0x4u);  // 00020FF4 mov eax, [esi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 00020FF7 mov [eax+0x04], eax
    c.eax = R32(c.esi + 0x4u);  // 00020FFA mov eax, [esi+0x04]
    W32(c.esi + 0x8u, 0x0u);  // 00020FFD mov dword ptr [esi+0x08], 0x00
    W32(c.eax, c.eax);  // 00021004 mov [eax], eax
    c.eax = R32(c.esi + 0x4u);  // 00021006 mov eax, [esi+0x04]
    W32(c.eax + 0x8u, c.eax);  // 00021009 mov [eax+0x08], eax
    c.ecx = R32(c.esi + 0x4u);  // 0002100C mov ecx, [esi+0x04]
    c.edx = R32(c.ecx);  // 0002100F mov edx, [ecx]
    W32(c.ebp, c.edx);  // 00021011 mov [ebp], edx
    c.eax = c.ebp;  // 00021014 mov eax, ebp
    c.ebp = Pop(c);  // 00021016 pop ebp
    c.ebx = Pop(c);  // 00021017 pop ebx
    return Ret(c, 0xC);  // 00021018 ret 0x0C
loc_0002101B:
    if (c.eax == c.ebx) goto loc_00021040;  // 0002101D jz 0x00021040
    Push(c, c.edi);  // 0002101F push edi
loc_00021020:
    c.edx = c.esp + 0x14u;  // 00021020 lea edx, [esp+0x14]
    c.edi = c.eax;  // 00021024 mov edi, eax
    CallAt(c, 0x000226C0, 0x0002102B);  // 00021026 call 0x000226C0
    Push(c, c.edi);  // 0002102B push edi
    c.eax = c.esp + 0x14u;  // 0002102C lea eax, [esp+0x14]
    Push(c, c.eax);  // 00021030 push eax
    Push(c, c.esi);  // 00021031 push esi
    CallAt(c, 0x00021B30, 0x00021037);  // 00021032 call 0x00021B30
    c.eax = R32(c.esp + 0x14u);  // 00021037 mov eax, [esp+0x14]
    if (c.eax != c.ebx) goto loc_00021020;  // 0002103D jnz 0x00021020
    c.edi = Pop(c);  // 0002103F pop edi
loc_00021040:
    W32(c.ebp, c.eax);  // 00021040 mov [ebp], eax
    c.eax = c.ebp;  // 00021043 mov eax, ebp
    c.ebp = Pop(c);  // 00021045 pop ebp
    c.ebx = Pop(c);  // 00021046 pop ebx
    return Ret(c, 0xC);  // 00021047 ret 0x0C
}

// std_tree_EraseRange29 (000212B0): erase(first, last) of the tree whose nodes keep their colour at +0x29 (esi the tree; out, first, last; ret 0xC): as the map's, with its subtree erase (0x227E0), step (0x22970) and erase (0x22010)
void std_tree_EraseRange29(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esi + 0x4u);  // 000212B0 mov ecx, [esi+0x04]
    c.eax = R32(c.esp + 0x8u);  // 000212B3 mov eax, [esp+0x08]
    ua = c.eax; ub = R32(c.ecx);
    Push(c, c.ebx);  // 000212B9 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 000212BA mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 000212BE push ebp
    c.ebp = R32(c.esp + 0xCu);  // 000212BF mov ebp, [esp+0x0C]
    if (ua != ub) goto loc_000212FB;  // 000212C3 jnz 0x000212FB
    if (c.ebx != c.ecx) goto loc_000212FB;  // 000212C7 jnz 0x000212FB
    c.eax = R32(c.ecx + 0x4u);  // 000212C9 mov eax, [ecx+0x04]
    Push(c, c.eax);  // 000212CC push eax
    c.ecx = c.esi;  // 000212CD mov ecx, esi
    CallAt(c, 0x000227E0, 0x000212D4);  // 000212CF call 0x000227E0
    c.eax = R32(c.esi + 0x4u);  // 000212D4 mov eax, [esi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 000212D7 mov [eax+0x04], eax
    c.eax = R32(c.esi + 0x4u);  // 000212DA mov eax, [esi+0x04]
    W32(c.esi + 0x8u, 0x0u);  // 000212DD mov dword ptr [esi+0x08], 0x00
    W32(c.eax, c.eax);  // 000212E4 mov [eax], eax
    c.eax = R32(c.esi + 0x4u);  // 000212E6 mov eax, [esi+0x04]
    W32(c.eax + 0x8u, c.eax);  // 000212E9 mov [eax+0x08], eax
    c.ecx = R32(c.esi + 0x4u);  // 000212EC mov ecx, [esi+0x04]
    c.edx = R32(c.ecx);  // 000212EF mov edx, [ecx]
    W32(c.ebp, c.edx);  // 000212F1 mov [ebp], edx
    c.eax = c.ebp;  // 000212F4 mov eax, ebp
    c.ebp = Pop(c);  // 000212F6 pop ebp
    c.ebx = Pop(c);  // 000212F7 pop ebx
    return Ret(c, 0xC);  // 000212F8 ret 0x0C
loc_000212FB:
    if (c.eax == c.ebx) goto loc_00021320;  // 000212FD jz 0x00021320
    Push(c, c.edi);  // 000212FF push edi
loc_00021300:
    c.edx = c.esp + 0x14u;  // 00021300 lea edx, [esp+0x14]
    c.edi = c.eax;  // 00021304 mov edi, eax
    CallAt(c, 0x00022970, 0x0002130B);  // 00021306 call 0x00022970
    Push(c, c.edi);  // 0002130B push edi
    c.eax = c.esp + 0x14u;  // 0002130C lea eax, [esp+0x14]
    Push(c, c.eax);  // 00021310 push eax
    Push(c, c.esi);  // 00021311 push esi
    CallAt(c, 0x00022010, 0x00021317);  // 00021312 call 0x00022010
    c.eax = R32(c.esp + 0x14u);  // 00021317 mov eax, [esp+0x14]
    if (c.eax != c.ebx) goto loc_00021300;  // 0002131D jnz 0x00021300
    c.edi = Pop(c);  // 0002131F pop edi
loc_00021320:
    W32(c.ebp, c.eax);  // 00021320 mov [ebp], eax
    c.eax = c.ebp;  // 00021323 mov eax, ebp
    c.ebp = Pop(c);  // 00021325 pop ebp
    c.ebx = Pop(c);  // 00021326 pop ebx
    return Ret(c, 0xC);  // 00021327 ret 0x0C
}

// std_map_string_EraseSubtree_2 (000227E0): (ecx the tree; node; ret 4) a subtree freed: for each node down the left spine, its right subtree erased (recursively), its key string's heap buffer freed when not inline (capacity 16 or more) and the string reset, and the node freed (Z_Free)
void std_map_string_EraseSubtree_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 000227E0 push ebx
    Push(c, c.ebp);  // 000227E1 push ebp
    Push(c, c.esi);  // 000227E2 push esi
    c.esi = R32(c.esp + 0x10u);  // 000227E3 mov esi, [esp+0x10]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x29u)));  // 000227E7 mov al, byte ptr [esi+0x29]
    c.ebx = 0u;  // 000227EA xor ebx, ebx
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, c.edi);  // 000227EE push edi
    c.ebp = c.ecx;  // 000227EF mov ebp, ecx
    c.edi = c.esi;  // 000227F1 mov edi, esi
    if (ua != ub) goto loc_00022833;  // 000227F3 jnz 0x00022833
loc_000227F5:
    c.eax = R32(c.edi + 0x8u);  // 000227F5 mov eax, [edi+0x08]
    Push(c, c.eax);  // 000227F8 push eax
    c.ecx = c.ebp;  // 000227F9 mov ecx, ebp
    CallAt(c, 0x000227E0, 0x00022800);  // 000227FB call 0x000227E0
    ua = R32(c.esi + 0x24u); ub = 0x10u;
    c.edi = R32(c.edi);  // 00022804 mov edi, [edi]
    if (ua >= ub) {  // 00022806 jb 0x00022814
        c.ecx = R32(c.esi + 0x10u);  // 00022808 mov ecx, [esi+0x10]
        Push(c, c.ecx);  // 0002280B push ecx
        CallAt(c, 0x000428D0, 0x00022811);  // 0002280C call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00022811 add esp, 0x04
    }
    W32(c.esi + 0x24u, 0xFu);  // 00022814 mov dword ptr [esi+0x24], 0x0F
    W32(c.esi + 0x20u, c.ebx);  // 0002281B mov [esi+0x20], ebx
    Push(c, c.esi);  // 0002281E push esi
    W8(c.esi + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0002281F mov byte ptr [esi+0x10], bl
    CallAt(c, 0x000428D0, 0x00022827);  // 00022822 call 0x000428D0
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x29u)));  // 00022827 mov al, byte ptr [edi+0x29]
    c.esp = c.esp + 0x4u;  // 0002282A add esp, 0x04
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    c.esi = c.edi;  // 0002282F mov esi, edi
    if (ua == ub) goto loc_000227F5;  // 00022831 jz 0x000227F5
loc_00022833:
    c.edi = Pop(c);  // 00022833 pop edi
    c.esi = Pop(c);  // 00022834 pop esi
    c.ebp = Pop(c);  // 00022835 pop ebp
    c.ebx = Pop(c);  // 00022836 pop ebx
    return Ret(c, 0x4);  // 00022837 ret 0x04
}

// FontObject_Release (0002BB20): (this; ret 4) the font object's Release (vtable 0x83C720 slot 0): its vtable set again, its shared font data (+4) dropped: when the data's count is 1 its close callback (+0x58) runs and its buffer (+0x68) is freed (XMemFree), else the count is lowered; the object freed (Z_Free); returns 0
void FontObject_Release(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0002BB20 push edi
    c.edi = R32(c.esp + 0x8u);  // 0002BB21 mov edi, [esp+0x08]
    if (c.edi == 0) goto loc_0002BB71;  // 0002BB27 jz 0x0002BB71
    c.eax = R32(c.edi + 0x4u);  // 0002BB29 mov eax, [edi+0x04]
    ua = c.eax;
    Push(c, c.esi);  // 0002BB2E push esi
    W32(c.edi, 0x83C720u);  // 0002BB2F mov dword ptr [edi], 0x83C720
    if (ua == 0) goto loc_0002BB67;  // 0002BB35 jz 0x0002BB67
    c.ecx = R32(c.eax);  // 0002BB37 mov ecx, [eax]
    if (c.ecx == 0x1u) {  // 0002BB3C jnz 0x0002BB64
        c.esi = R32(c.eax + 0x68u);  // 0002BB3E mov esi, [eax+0x68]
        Push(c, c.eax);  // 0002BB41 push eax
        CallAt(c, R32(c.eax + 0x58u), 0x0002BB45);  // 0002BB42 call [eax+0x58]
        if (c.esi == 0) goto loc_0002BB67;  // 0002BB47 jz 0x0002BB67
        Push(c, 0x24870000u);  // 0002BB49 push 0x24870000
        Push(c, c.esi);  // 0002BB4E push esi
        CallAt(c, 0x001EA1BF, 0x0002BB54);  // 0002BB4F call 0x001EA1BF
        Push(c, c.edi);  // 0002BB54 push edi
        CallAt(c, 0x000428D0, 0x0002BB5A);  // 0002BB55 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0002BB5A add esp, 0x04
        c.esi = Pop(c);  // 0002BB5D pop esi
        c.eax = 0u;  // 0002BB5E xor eax, eax
        c.edi = Pop(c);  // 0002BB60 pop edi
        return Ret(c, 0x4);  // 0002BB61 ret 0x04
    }
    c.ecx = c.ecx - 1u;  // 0002BB64 dec ecx
    W32(c.eax, c.ecx);  // 0002BB65 mov [eax], ecx
loc_0002BB67:
    Push(c, c.edi);  // 0002BB67 push edi
    CallAt(c, 0x000428D0, 0x0002BB6D);  // 0002BB68 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0002BB6D add esp, 0x04
    c.esi = Pop(c);  // 0002BB70 pop esi
loc_0002BB71:
    c.eax = 0u;  // 0002BB71 xor eax, eax
    c.edi = Pop(c);  // 0002BB73 pop edi
    return Ret(c, 0x4);  // 0002BB74 ret 0x04
}

// Heap_InitDefaultHeaps (00042740): once (0x901AD8 still 0): the heap state (0x8FF638, 0x928 words) cleared, the main heap made from the main pool's range (0x44060/0x44040, 32-aligned), the second heap (0x8FFF60) from the second pool (0x440E0/0x440C0), and when the third pool exists (0x440A0) its heap (0x8FFACC) made and reported (0x44160) and linked; the current heap set to the main one; returns 1
void Heap_InitDefaultHeaps(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x901AD8u);  // 00042740 mov eax, [0x00901AD8]
    if (c.eax == 0) {  // 00042747 jnz 0x0004282A
        Push(c, c.edi);  // 0004274D push edi
        c.eax = 0u;  // 0004274E xor eax, eax
        c.ecx = 0x928u;  // 00042750 mov ecx, 0x928
        c.edi = 0x8FF638u;  // 00042755 mov edi, 0x8FF638
        x86_rep_stos(c, kernel::g_base, 4);  // 0004275A rep stosd
        CallAt(c, 0x00044060, 0x00042761);  // 0004275C call 0x00044060
        c.eax = c.eax + 0x1Fu;  // 00042761 add eax, 0x1F
        c.eax = c.eax & 0xFFFFFFE0u;  // 00042764 and eax, 0xFFFFFFE0
        W32(0x901AD8u, c.eax);  // 00042767 mov [0x00901AD8], eax
        CallAt(c, 0x00044040, 0x00042771);  // 0004276C call 0x00044040
        c.ecx = R32(0x901AD8u);  // 00042771 mov ecx, [0x00901AD8]
        c.eax = c.eax & 0xFFFFFFE0u;  // 00042777 and eax, 0xFFFFFFE0
        ua = c.ecx; ub = c.eax;
        W32(0x901ADCu, c.eax);  // 0004277C mov [0x00901ADC], eax
        c.edi = Pop(c);  // 00042781 pop edi
        if (ua < ub) {  // 00042782 jnb 0x00042795
            Push(c, 0x0u);  // 00042784 push 0x00
            Push(c, c.eax);  // 00042786 push eax
            Push(c, c.ecx);  // 00042787 push ecx
            Push(c, 0x8FF638u);  // 00042788 push 0x8FF638
            CallAt(c, 0x00042470, 0x00042792);  // 0004278D call 0x00042470
            c.esp = c.esp + 0x10u;  // 00042792 add esp, 0x10
        }
        Push(c, c.esi);  // 00042795 push esi
        CallAt(c, 0x000440E0, 0x0004279B);  // 00042796 call 0x000440E0
        c.esi = c.eax;  // 0004279B mov esi, eax
        CallAt(c, 0x000440C0, 0x000427A2);  // 0004279D call 0x000440C0
        ua = c.esi; ub = c.eax;
        c.esi = Pop(c);  // 000427A4 pop esi
        if (ua < ub) {  // 000427A5 jnb 0x000427C2
            Push(c, 0x0u);  // 000427A7 push 0x00
            CallAt(c, 0x000440C0, 0x000427AE);  // 000427A9 call 0x000440C0
            Push(c, c.eax);  // 000427AE push eax
            CallAt(c, 0x000440E0, 0x000427B4);  // 000427AF call 0x000440E0
            Push(c, c.eax);  // 000427B4 push eax
            Push(c, 0x8FFF60u);  // 000427B5 push 0x8FFF60
            CallAt(c, 0x00042470, 0x000427BF);  // 000427BA call 0x00042470
            c.esp = c.esp + 0x10u;  // 000427BF add esp, 0x10
        }
        CallAt(c, 0x000440A0, 0x000427C7);  // 000427C2 call 0x000440A0
        if (c.eax != 0xFFFFFFFFu) {  // 000427CA jz 0x00042820
            CallAt(c, 0x000440A0, 0x000427D1);  // 000427CC call 0x000440A0
            c.eax = c.eax + 0x1Fu;  // 000427D1 add eax, 0x1F
            c.eax = c.eax & 0xFFFFFFE0u;  // 000427D4 and eax, 0xFFFFFFE0
            W32(0x901AE0u, c.eax);  // 000427D7 mov [0x00901AE0], eax
            CallAt(c, 0x00044080, 0x000427E1);  // 000427DC call 0x00044080
            c.ecx = R32(0x901AE0u);  // 000427E1 mov ecx, [0x00901AE0]
            c.eax = c.eax & 0xFFFFFFE0u;  // 000427E7 and eax, 0xFFFFFFE0
            ua = c.ecx; ub = c.eax;
            W32(0x901AE4u, c.eax);  // 000427EC mov [0x00901AE4], eax
            if (ua < ub) {  // 000427F1 jnb 0x00042816
                Push(c, 0x0u);  // 000427F3 push 0x00
                Push(c, c.eax);  // 000427F5 push eax
                Push(c, c.ecx);  // 000427F6 push ecx
                Push(c, 0x8FFACCu);  // 000427F7 push 0x8FFACC
                CallAt(c, 0x00042470, 0x00042801);  // 000427FC call 0x00042470
                c.eax = R32(0x8FFF50u);  // 00042801 mov eax, [0x008FFF50]
                Push(c, c.eax);  // 00042806 push eax
                Push(c, 0x7B324Cu);  // 00042807 push 0x7B324C
                Push(c, 0x0u);  // 0004280C push 0x00
                CallAt(c, 0x00044160, 0x00042813);  // 0004280E call 0x00044160
                c.esp = c.esp + 0x1Cu;  // 00042813 add esp, 0x1C
            }
            W32(0x8FFAC8u, 0x8FFACCu);  // 00042816 mov dword ptr [0x008FFAC8], 0x8FFACC
        }
        W32(0x901AE8u, 0x8FF638u);  // 00042820 mov dword ptr [0x00901AE8], 0x8FF638
    }
    c.eax = 0x1u;  // 0004282A mov eax, 0x01
    return Ret(c);  // 0004282F ret
}

// Z_Malloc (00042CB0): (size) a block from the current heap (Heap_Malloc), its size added to the heap's in-use count and the peak raised; when it fails, the heap's fallback heap tried, then (for the main heap only) each extra heap in turn; a debug break when all fail and the break flag is set; 0 for size 0
void Z_Malloc(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00042CB0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00042CB1 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 00042CB5 push esi
    c.eax = 0u;  // 00042CB6 xor eax, eax
    ua = c.ebx;
    Push(c, c.edi);  // 00042CBA push edi
    if (ua == 0) goto loc_00042D99;  // 00042CBB jz 0x00042D99
    c.eax = R32(0x901AD8u);  // 00042CC1 mov eax, [0x00901AD8]
    if (c.eax == 0) {  // 00042CC8 jnz 0x00042CCF
        CallAt(c, 0x00042740, 0x00042CCF);  // 00042CCA call 0x00042740
    }
    Push(c, c.ebx);  // 00042CCF push ebx
    CallAt(c, 0x00043500, 0x00042CD5);  // 00042CD0 call 0x00043500
    c.ecx = R32(0x901AE8u);  // 00042CD5 mov ecx, [0x00901AE8]
    c.esp = c.esp + 0x4u;  // 00042CDB add esp, 0x04
    if (c.eax != 0) {  // 00042CE0 jz 0x00042D18
        c.edx = R32(c.eax - 0x4u);  // 00042CE2 mov edx, [eax-0x04]
        c.edi = R32(c.ecx + 0x488u);  // 00042CE5 mov edi, [ecx+0x488]
        c.edx = c.edx & 0xFFFFFFFCu;  // 00042CEB and edx, 0xFFFFFFFC
        c.edi = c.edi + c.edx;  // 00042CEE add edi, edx
        W32(c.ecx + 0x488u, c.edi);  // 00042CF0 mov [ecx+0x488], edi
        c.ecx = R32(0x901AE8u);  // 00042CF6 mov ecx, [0x00901AE8]
        c.edx = R32(c.ecx + 0x488u);  // 00042CFC mov edx, [ecx+0x488]
        if (R32(c.ecx + 0x48Cu) >= c.edx) goto loc_00042D99;  // 00042D08 jnb 0x00042D99
        c.edi = Pop(c);  // 00042D0E pop edi
        c.esi = Pop(c);  // 00042D0F pop esi
        W32(c.ecx + 0x48Cu, c.edx);  // 00042D10 mov [ecx+0x48C], edx
        c.ebx = Pop(c);  // 00042D16 pop ebx
        return Ret(c);  // 00042D17 ret
    }
    c.edx = R32(c.ecx + 0x490u);  // 00042D18 mov edx, [ecx+0x490]
    if (c.edx != 0) {  // 00042D20 jz 0x00042D3B
        Push(c, c.ebx);  // 00042D22 push ebx
        c.esi = c.ecx;  // 00042D23 mov esi, ecx
        W32(0x901AE8u, c.edx);  // 00042D25 mov [0x00901AE8], edx
        CallAt(c, 0x00042CB0, 0x00042D30);  // 00042D2B call 0x00042CB0
        c.ecx = c.esi;  // 00042D30 mov ecx, esi
        c.esp = c.esp + 0x4u;  // 00042D32 add esp, 0x04
        W32(0x901AE8u, c.ecx);  // 00042D35 mov [0x00901AE8], ecx
    }
    if (c.eax != 0) goto loc_00042D99;  // 00042D3D jnz 0x00042D99
    c.edx = R32(0x8FFABCu);  // 00042D3F mov edx, [0x008FFABC]
    c.edx = (c.edx != 0) ? 0xFFFFFFFFu : 0u;  // 00042D45 neg edx; 00042D47 sbb edx, edx
    c.edx = c.edx & 0x8FF638u;  // 00042D49 and edx, 0x8FF638
    if (c.ecx != c.edx) goto loc_00042D99;  // 00042D51 jnz 0x00042D99
    c.edx = R32(0x8FF5A8u);  // 00042D53 mov edx, [0x008FF5A8]
    c.edi = 0u;  // 00042D59 xor edi, edi
    if (int32_t(c.edx) <= 0) goto loc_00042D8E;  // 00042D5D jle 0x00042D8E
loc_00042D60:
    c.eax = R32(c.edi * 4 + 0x8FF4A8u);  // 00042D60 mov eax, [edi*4+0x8FF4A8]
    Push(c, c.ebx);  // 00042D67 push ebx
    c.esi = c.ecx;  // 00042D68 mov esi, ecx
    W32(0x901AE8u, c.eax);  // 00042D6A mov [0x00901AE8], eax
    CallAt(c, 0x00042CB0, 0x00042D74);  // 00042D6F call 0x00042CB0
    c.esp = c.esp + 0x4u;  // 00042D74 add esp, 0x04
    ua = c.eax;
    c.ecx = c.esi;  // 00042D79 mov ecx, esi
    W32(0x901AE8u, c.ecx);  // 00042D7B mov [0x00901AE8], ecx
    if (ua != 0) goto loc_00042D99;  // 00042D81 jnz 0x00042D99
    c.edx = R32(0x8FF5A8u);  // 00042D83 mov edx, [0x008FF5A8]
    c.edi = c.edi + 1u;  // 00042D89 inc edi
    if (int32_t(c.edi) < int32_t(c.edx)) goto loc_00042D60;  // 00042D8C jl 0x00042D60
loc_00042D8E:
    SetLow8(c.ecx, uint32_t(R8(0x901AECu)));  // 00042D8E mov cl, byte ptr [0x00901AEC]
    if ((c.ecx & 0xFF) == 0) goto loc_00042D99;  // 00042D96 jz 0x00042D99
    x86_trap(c, 0x42D98, "int3");  // 00042D98 int3
loc_00042D99:
    c.edi = Pop(c);  // 00042D99 pop edi
    c.esi = Pop(c);  // 00042D9A pop esi
    c.ebx = Pop(c);  // 00042D9B pop ebx
    return Ret(c);  // 00042D9C ret
}

// Heap_Mallopt (00043160): (param, value) dlmalloc's mallopt on the current heap (after its first-use setup, 0x42F00): M_MXFAST (1) sets the fast-bin limit from value (0 to 80), M_TRIM_THRESHOLD (-1), M_TOP_PAD (-2) and M_MMAP_THRESHOLD (-3) set their words (+0x444, +0x448, +0x44C), M_MMAP_MAX (-4) only to 0 (+0x454); returns 1, or 0 for an unknown parameter or a bad value
void Heap_Mallopt(X86Context& c) {
    Push(c, c.esi);  // 00043160 push esi
    CallAt(c, 0x00042860, 0x00043166);  // 00043161 call 0x00042860
    c.esi = c.eax;  // 00043166 mov esi, eax
    Push(c, c.esi);  // 00043168 push esi
    CallAt(c, 0x00042F00, 0x0004316E);  // 00043169 call 0x00042F00
    c.eax = R32(c.esp + 0xCu);  // 0004316E mov eax, [esp+0x0C]
    c.eax = c.eax + 0x4u;  // 00043172 add eax, 0x04
    c.esp = c.esp + 0x4u;  // 00043175 add esp, 0x04
    if (c.eax > 0x5u) goto loc_0004323B;  // 0004317B jnbe 0x0004323B
    switch (R32(c.eax * 4 + 0x43240u)) {  // 00043181 jmp [eax*4+0x43240]
    case 0x43222u: goto loc_00043222;
    case 0x43211u: goto loc_00043211;
    case 0x43200u: goto loc_00043200;
    case 0x431EFu: goto loc_000431EF;
    case 0x4323Bu: goto loc_0004323B;
    case 0x43188u: goto loc_00043188;
    default: return Jump(c, R32(c.eax * 4 + 0x43240u));
    }
loc_00043188:
    c.eax = R32(c.esp + 0xCu);  // 00043188 mov eax, [esp+0x0C]
    if (int32_t(c.eax) < 0) goto loc_0004323B;  // 0004318E jl 0x0004323B
    if (int32_t(c.eax) > int32_t(0x50u)) goto loc_0004323B;  // 00043197 jnle 0x0004323B
    if (c.eax == 0) {  // 0004319F jnz 0x000431B9
        c.ecx = R32(c.esi);  // 000431A1 mov ecx, [esi]
        c.eax = 0x8u;  // 000431A3 mov eax, 0x08
        c.ecx = c.ecx & 0x2u;  // 000431A8 and ecx, 0x02
        c.ecx = c.ecx | c.eax;  // 000431AB or ecx, eax
        c.ecx = c.ecx | 0x1u;  // 000431AD or ecx, 0x01
        W32(c.esi, c.ecx);  // 000431B0 mov [esi], ecx
        c.eax = 0x1u;  // 000431B2 mov eax, 0x01
        c.esi = Pop(c);  // 000431B7 pop esi
        return Ret(c);  // 000431B8 ret
    }
    c.eax = c.eax + 0xBu;  // 000431B9 add eax, 0x0B
    if (c.eax < 0x10u) {  // 000431BF jnb 0x000431D9
        c.ecx = R32(c.esi);  // 000431C1 mov ecx, [esi]
        c.eax = 0x10u;  // 000431C3 mov eax, 0x10
        c.ecx = c.ecx & 0x2u;  // 000431C8 and ecx, 0x02
        c.ecx = c.ecx | c.eax;  // 000431CB or ecx, eax
        c.ecx = c.ecx | 0x1u;  // 000431CD or ecx, 0x01
        W32(c.esi, c.ecx);  // 000431D0 mov [esi], ecx
        c.eax = 0x1u;  // 000431D2 mov eax, 0x01
        c.esi = Pop(c);  // 000431D7 pop esi
        return Ret(c);  // 000431D8 ret
    }
    c.ecx = R32(c.esi);  // 000431D9 mov ecx, [esi]
    c.eax = c.eax & 0xFFFFFFF8u;  // 000431DB and eax, 0xFFFFFFF8
    c.ecx = c.ecx & 0x2u;  // 000431DE and ecx, 0x02
    c.ecx = c.ecx | c.eax;  // 000431E1 or ecx, eax
    c.ecx = c.ecx | 0x1u;  // 000431E3 or ecx, 0x01
    W32(c.esi, c.ecx);  // 000431E6 mov [esi], ecx
    c.eax = 0x1u;  // 000431E8 mov eax, 0x01
    c.esi = Pop(c);  // 000431ED pop esi
    return Ret(c);  // 000431EE ret
loc_000431EF:
    c.edx = R32(c.esp + 0xCu);  // 000431EF mov edx, [esp+0x0C]
    W32(c.esi + 0x444u, c.edx);  // 000431F3 mov [esi+0x444], edx
    c.eax = 0x1u;  // 000431F9 mov eax, 0x01
    c.esi = Pop(c);  // 000431FE pop esi
    return Ret(c);  // 000431FF ret
loc_00043200:
    c.eax = R32(c.esp + 0xCu);  // 00043200 mov eax, [esp+0x0C]
    W32(c.esi + 0x448u, c.eax);  // 00043204 mov [esi+0x448], eax
    c.eax = 0x1u;  // 0004320A mov eax, 0x01
    c.esi = Pop(c);  // 0004320F pop esi
    return Ret(c);  // 00043210 ret
loc_00043211:
    c.ecx = R32(c.esp + 0xCu);  // 00043211 mov ecx, [esp+0x0C]
    W32(c.esi + 0x44Cu, c.ecx);  // 00043215 mov [esi+0x44C], ecx
    c.eax = 0x1u;  // 0004321B mov eax, 0x01
    c.esi = Pop(c);  // 00043220 pop esi
    return Ret(c);  // 00043221 ret
loc_00043222:
    c.eax = R32(c.esp + 0xCu);  // 00043222 mov eax, [esp+0x0C]
    if (c.eax != 0) goto loc_0004323B;  // 00043228 jnz 0x0004323B
    W32(c.esi + 0x454u, 0x0u);  // 0004322A mov dword ptr [esi+0x454], 0x00
    c.eax = 0x1u;  // 00043234 mov eax, 0x01
    c.esi = Pop(c);  // 00043239 pop esi
    return Ret(c);  // 0004323A ret
loc_0004323B:
    c.eax = 0u;  // 0004323B xor eax, eax
    c.esi = Pop(c);  // 0004323D pop esi
    return Ret(c);  // 0004323E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00014DD0) { decomp::ScrThread_HandlesExhausted(ctx); }
DECOMP_FUNC(0001B740) { decomp::ScrStringArray_AllocData(ctx); }
DECOMP_FUNC(0001FA20) { decomp::HandleTable512_ReportFull(ctx); }
DECOMP_FUNC(00020B80) { decomp::std_map_string_EraseRange(ctx); }
DECOMP_FUNC(00020FD0) { decomp::std_set_string_EraseRange(ctx); }
DECOMP_FUNC(000212B0) { decomp::std_tree_EraseRange29(ctx); }
DECOMP_FUNC(000227E0) { decomp::std_map_string_EraseSubtree_2(ctx); }
DECOMP_FUNC(0002BB20) { decomp::FontObject_Release(ctx); }
DECOMP_FUNC(00042740) { decomp::Heap_InitDefaultHeaps(ctx); }
DECOMP_FUNC(00042CB0) { decomp::Z_Malloc(ctx); }
DECOMP_FUNC(00043160) { decomp::Heap_Mallopt(ctx); }
