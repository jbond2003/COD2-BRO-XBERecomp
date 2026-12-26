// qcommon/qcommon_core: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// ProfileSave_Dtor (00013840)
// ProfileSave_Dtor: the profile save's vtable, then its four buffers at +0x11c0 and the one at +0x11bc freed
void ProfileSave_Dtor(X86Context& c) {
    Push(c, c.esi);  // 00013840 push esi
    c.esi = c.ecx;  // 00013841 mov esi, ecx
    CallAt(c, 0x003124F0, 0x00013848);  // 00013843 call 0x003124F0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001384D jz 0x00013858
        Push(c, c.esi);  // 0001384F push esi
        CallAt(c, 0x000428D0, 0x00013855);  // 00013850 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00013855 add esp, 0x04
    }
    c.eax = c.esi;  // 00013858 mov eax, esi
    c.esi = Pop(c);  // 0001385A pop esi
    return Ret(c, 0x4);  // 0001385B ret 0x04
}

// AnimScriptNames_Clear (0001DAF0)
// empties the two short strings of the object (esi; at +4 and +0x20, freed when they were on the heap)
void AnimScriptNames_Clear(X86Context& c) {
    if (R32(c.esi + 0x34u) >= 0x10u) {  // 0001DAF4 jb 0x0001DB02
        c.eax = R32(c.esi + 0x20u);  // 0001DAF6 mov eax, [esi+0x20]
        Push(c, c.eax);  // 0001DAF9 push eax
        CallAt(c, 0x000428D0, 0x0001DAFF);  // 0001DAFA call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001DAFF add esp, 0x04
    }
    Push(c, c.ebx);  // 0001DB02 push ebx
    c.ebx = 0u;  // 0001DB03 xor ebx, ebx
    W32(c.esi + 0x34u, 0xFu);  // 0001DB05 mov dword ptr [esi+0x34], 0x0F
    W32(c.esi + 0x30u, c.ebx);  // 0001DB0C mov [esi+0x30], ebx
    W8(c.esi + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0001DB0F mov byte ptr [esi+0x20], bl
    if (R32(c.esi + 0x18u) >= 0x10u) {  // 0001DB16 jb 0x0001DB24
        c.ecx = R32(c.esi + 0x4u);  // 0001DB18 mov ecx, [esi+0x04]
        Push(c, c.ecx);  // 0001DB1B push ecx
        CallAt(c, 0x000428D0, 0x0001DB21);  // 0001DB1C call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001DB21 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.ebx);  // 0001DB24 mov [esi+0x14], ebx
    W32(c.esi + 0x18u, 0xFu);  // 0001DB27 mov dword ptr [esi+0x18], 0x0F
    W8(c.esi + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0001DB2E mov byte ptr [esi+0x04], bl
    c.ebx = Pop(c);  // 0001DB31 pop ebx
    return Ret(c);  // 0001DB32 ret
}

// AnimScriptNode_DeletingDtor_0001EBD0 (0001EBD0)
// deleting destructors that only put the base back (vtable 0x00832634 and 0x0083261c); this in eax
void AnimScriptNode_DeletingDtor_0001EBD0(X86Context& c) {
    Push(c, c.esi);  // 0001EBD0 push esi
    c.esi = c.ecx;  // 0001EBD1 mov esi, ecx
    W32(c.esi, 0x83261Cu);  // 0001EBD3 mov dword ptr [esi], 0x83261C
    CallAt(c, 0x0028D7D0, 0x0001EBDE);  // 0001EBD9 call 0x0028D7D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001EBE3 jz 0x0001EBEE
        Push(c, c.esi);  // 0001EBE5 push esi
        CallAt(c, 0x000428D0, 0x0001EBEB);  // 0001EBE6 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001EBEB add esp, 0x04
    }
    c.eax = c.esi;  // 0001EBEE mov eax, esi
    c.esi = Pop(c);  // 0001EBF0 pop esi
    return Ret(c, 0x4);  // 0001EBF1 ret 0x04
}

// MapStringDestroyValue (0001F810)
// std_map_string_DestroyValue: a map node's three strings (+0x3c, +0x20, +4) destroyed in that order
void MapStringDestroyValue(X86Context& c) {
    if (R32(c.esi + 0x50u) >= 0x10u) {  // 0001F814 jb 0x0001F822
        c.eax = R32(c.esi + 0x3Cu);  // 0001F816 mov eax, [esi+0x3C]
        Push(c, c.eax);  // 0001F819 push eax
        CallAt(c, 0x000428D0, 0x0001F81F);  // 0001F81A call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001F81F add esp, 0x04
    }
    Push(c, c.ebx);  // 0001F822 push ebx
    c.ebx = 0u;  // 0001F823 xor ebx, ebx
    W32(c.esi + 0x50u, 0xFu);  // 0001F825 mov dword ptr [esi+0x50], 0x0F
    W32(c.esi + 0x4Cu, c.ebx);  // 0001F82C mov [esi+0x4C], ebx
    W8(c.esi + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0001F82F mov byte ptr [esi+0x3C], bl
    if (R32(c.esi + 0x34u) >= 0x10u) {  // 0001F836 jb 0x0001F844
        c.ecx = R32(c.esi + 0x20u);  // 0001F838 mov ecx, [esi+0x20]
        Push(c, c.ecx);  // 0001F83B push ecx
        CallAt(c, 0x000428D0, 0x0001F841);  // 0001F83C call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001F841 add esp, 0x04
    }
    W32(c.esi + 0x34u, 0xFu);  // 0001F844 mov dword ptr [esi+0x34], 0x0F
    W32(c.esi + 0x30u, c.ebx);  // 0001F84B mov [esi+0x30], ebx
    W8(c.esi + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0001F84E mov byte ptr [esi+0x20], bl
    if (R32(c.esi + 0x18u) >= 0x10u) {  // 0001F855 jb 0x0001F863
        c.edx = R32(c.esi + 0x4u);  // 0001F857 mov edx, [esi+0x04]
        Push(c, c.edx);  // 0001F85A push edx
        CallAt(c, 0x000428D0, 0x0001F860);  // 0001F85B call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001F860 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.ebx);  // 0001F863 mov [esi+0x14], ebx
    W32(c.esi + 0x18u, 0xFu);  // 0001F866 mov dword ptr [esi+0x18], 0x0F
    W8(c.esi + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0001F86D mov byte ptr [esi+0x04], bl
    c.ebx = Pop(c);  // 0001F870 pop ebx
    return Ret(c);  // 0001F871 ret
}

// AllocAlignedZeroed (0001FF10)
// a run of 12-byte (or 4-byte) slots from Mem_AlignedAlloc for `capacity`, the first `count` set to 0
void AllocAlignedZeroed(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 0001FF10 push edi
    c.edi = 0u;  // 0001FF11 xor edi, edi
    Push(c, c.edi);  // 0001FF13 push edi
    c.eax = c.eax + c.eax * 2;  // 0001FF14 lea eax, [eax+eax*2]
    c.eax = c.eax << 2u;  // 0001FF17 shl eax, 0x02
    Push(c, 0x4u);  // 0001FF1A push 0x04
    Push(c, c.eax);  // 0001FF1C push eax
    CallAt(c, 0x00093950, 0x0001FF22);  // 0001FF1D call 0x00093950
    c.edx = c.esi + c.esi * 2;  // 0001FF22 lea edx, [esi+esi*2]
    c.edx = c.eax + c.edx * 4;  // 0001FF25 lea edx, [eax+edx*4]
    c.esp = c.esp + 0xCu;  // 0001FF28 add esp, 0x0C
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 0001FF2D mov ecx, eax
    if (ua == ub) goto loc_0001FF44;  // 0001FF2F jz 0x0001FF44
loc_0001FF31:
    if (c.ecx != c.edi) {  // 0001FF33 jz 0x0001FF3D
        W32(c.ecx, c.edi);  // 0001FF35 mov [ecx], edi
        W32(c.ecx + 0x4u, c.edi);  // 0001FF37 mov [ecx+0x04], edi
        W32(c.ecx + 0x8u, c.edi);  // 0001FF3A mov [ecx+0x08], edi
    }
    c.ecx = c.ecx + 0xCu;  // 0001FF3D add ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001FF31;  // 0001FF42 jnz 0x0001FF31
loc_0001FF44:
    c.edi = Pop(c);  // 0001FF44 pop edi
    return Ret(c);  // 0001FF45 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00013840) { decomp::exact::ProfileSave_Dtor(ctx); }
DECOMP_FUNC(0001DAF0) { decomp::exact::AnimScriptNames_Clear(ctx); }
DECOMP_FUNC(0001EBD0) { decomp::exact::AnimScriptNode_DeletingDtor_0001EBD0(ctx); }
DECOMP_FUNC(0001F810) { decomp::exact::MapStringDestroyValue(ctx); }
DECOMP_FUNC(0001FF10) { decomp::exact::AllocAlignedZeroed(ctx); }
