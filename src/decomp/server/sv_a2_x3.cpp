// server/sv: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// SV_SightClipToEntity (002E7770)
// SV_SightClipToEntity: a sight trace (clip: start +0, end +0x10, mins +0x10 as the game passes it, the pass
// entities +0x20/+0x24 and their owners +0x28/+0x2c, the contents mask +0x30) against the entity whose record
// (+0xd0 into it) is given: 0 when its contents (+0x64 of the record) miss the mask or it is passed through, else
// -1 when CM_TransformedSightTrace hits it
void SV_SightClipToEntity(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002E7770 push ebp
    c.ebp = c.esp;  // 002E7771 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E7773 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x38u;  // 002E7776 sub esp, 0x38
    c.ecx = R32(c.edi + 0x30u);  // 002E7779 mov ecx, [edi+0x30]
    Push(c, c.ebx);  // 002E777C push ebx
    Push(c, c.esi);  // 002E777D push esi
    c.esi = c.eax;  // 002E777E mov esi, eax
    c.eax = R32(c.esi + 0x64u);  // 002E7780 mov eax, [esi+0x64]
    c.esi = c.esi + 0xFFFFFF30u;  // 002E7783 add esi, 0xFFFFFF30
    if ((c.ecx & c.eax) != 0) goto loc_002E7795;  // 002E778B jnz 0x002E7795
loc_002E778D:
    c.eax = 0u;  // 002E778D xor eax, eax
    c.esi = Pop(c);  // 002E778F pop esi
    c.ebx = Pop(c);  // 002E7790 pop ebx
    c.esp = c.ebp;  // 002E7791 mov esp, ebp
    c.ebp = Pop(c);  // 002E7793 pop ebp
    return Ret(c);  // 002E7794 ret
loc_002E7795:
    c.eax = R32(c.edi + 0x20u);  // 002E7795 mov eax, [edi+0x20]
    if (c.eax == 0) goto loc_002E77B9;  // 002E779A jz 0x002E77B9
    if (R32(c.esi + 0x224u) == c.eax) goto loc_002E778D;  // 002E77A2 jz 0x002E778D
    c.ecx = R32(c.esi + 0x1A0u);  // 002E77A4 mov ecx, [esi+0x1A0]
    if (c.ecx == c.eax) goto loc_002E778D;  // 002E77AC jz 0x002E778D
    c.eax = R32(c.edi + 0x28u);  // 002E77AE mov eax, [edi+0x28]
    if (c.ecx != c.eax) goto loc_002E77B9;  // 002E77B3 jnz 0x002E77B9
    if (c.eax != 0) goto loc_002E778D;  // 002E77B7 jnz 0x002E778D
loc_002E77B9:
    c.eax = R32(c.edi + 0x24u);  // 002E77B9 mov eax, [edi+0x24]
    if (c.eax == 0) goto loc_002E77DD;  // 002E77BE jz 0x002E77DD
    if (R32(c.esi + 0x224u) == c.eax) goto loc_002E778D;  // 002E77C6 jz 0x002E778D
    c.ecx = R32(c.esi + 0x1A0u);  // 002E77C8 mov ecx, [esi+0x1A0]
    if (c.ecx == c.eax) goto loc_002E778D;  // 002E77D0 jz 0x002E778D
    c.eax = R32(c.edi + 0x2Cu);  // 002E77D2 mov eax, [edi+0x2C]
    if (c.ecx != c.eax) goto loc_002E77DD;  // 002E77D7 jnz 0x002E77DD
    if (c.eax != 0) goto loc_002E778D;  // 002E77DB jnz 0x002E778D
loc_002E77DD:
    c.ecx = c.esi;  // 002E77DD mov ecx, esi
    CallAt(c, 0x002CF830, 0x002E77E4);  // 002E77DF call 0x002CF830
    c.ecx = R32(0x82E29Cu);  // 002E77E4 mov ecx, [0x0082E29C]
    c.edx = R32(0x82E298u);  // 002E77EA mov edx, [0x0082E298]
    W32(c.esp + 0xCu, c.eax);  // 002E77F0 mov [esp+0x0C], eax
    c.eax = R32(c.esi + 0xDCu);  // 002E77F4 mov eax, [esi+0xDC]
    if (c.eax != 0) {  // 002E77FC jz 0x002E7806
        c.eax = c.esi + 0x150u;  // 002E77FE lea eax, [esi+0x150]
        goto loc_002E7824;  // 002E7804 jmp 0x002E7824
    }
    c.eax = R32(0x82E290u);  // 002E7806 mov eax, [0x0082E290]
    W32(c.esp + 0x10u, c.eax);  // 002E780B mov [esp+0x10], eax
    c.eax = R32(0x82E294u);  // 002E780F mov eax, [0x0082E294]
    W32(c.esp + 0x14u, c.eax);  // 002E7814 mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.edx);  // 002E7818 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 002E781C mov [esp+0x1C], ecx
    c.eax = c.esp + 0x10u;  // 002E7820 lea eax, [esp+0x10]
loc_002E7824:
    c.ebx = R32(c.eax);  // 002E7824 mov ebx, [eax]
    W32(c.esp + 0x20u, c.ebx);  // 002E7826 mov [esp+0x20], ebx
    c.ebx = R32(c.eax + 0x4u);  // 002E782A mov ebx, [eax+0x04]
    W32(c.esp + 0x24u, c.ebx);  // 002E782D mov [esp+0x24], ebx
    c.ebx = R32(c.eax + 0x8u);  // 002E7831 mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002E7834 mov eax, [eax+0x0C]
    Push(c, 0x0u);  // 002E7837 push 0x00
    W32(c.esp + 0x20u, c.ecx);  // 002E7839 mov [esp+0x20], ecx
    W32(c.esp + 0x40u, c.ecx);  // 002E783D mov [esp+0x40], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 002E7841 mov [esp+0x1C], edx
    W32(c.esp + 0x3Cu, c.edx);  // 002E7845 mov [esp+0x3C], edx
    c.edx = R32(c.edi + 0x30u);  // 002E7849 mov edx, [edi+0x30]
    c.ecx = c.esp + 0x24u;  // 002E784C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 002E7850 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 002E7851 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 002E7855 push edx
    Push(c, c.ecx);  // 002E7856 push ecx
    c.edx = c.esp + 0x20u;  // 002E7857 lea edx, [esp+0x20]
    Push(c, c.edx);  // 002E785B push edx
    c.ecx = c.esp + 0x44u;  // 002E785C lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 002E7860 push ecx
    W32(c.esp + 0x44u, c.eax);  // 002E7861 mov [esp+0x44], eax
    c.eax = R32(0x82E294u);  // 002E7865 mov eax, [0x0082E294]
    W32(c.esp + 0x40u, c.ebx);  // 002E786A mov [esp+0x40], ebx
    c.ebx = R32(0x82E290u);  // 002E786E mov ebx, [0x0082E290]
    W32(c.esp + 0x2Cu, c.eax);  // 002E7874 mov [esp+0x2C], eax
    W32(c.esp + 0x4Cu, c.eax);  // 002E7878 mov [esp+0x4C], eax
    Push(c, c.edi);  // 002E787C push edi
    c.eax = c.esi + 0x140u;  // 002E787D lea eax, [esi+0x140]
    c.ecx = c.edi + 0x10u;  // 002E7883 lea ecx, [edi+0x10]
    Push(c, 0x0u);  // 002E7886 push 0x00
    W32(c.esp + 0x30u, c.ebx);  // 002E7888 mov [esp+0x30], ebx
    W32(c.esp + 0x50u, c.ebx);  // 002E788C mov [esp+0x50], ebx
    CallAt(c, 0x002E6DC0, 0x002E7895);  // 002E7890 call 0x002E6DC0
    c.esp = c.esp + 0x20u;  // 002E7895 add esp, 0x20
    c.eax = 0u - c.eax;  // 002E7898 neg eax
    ua = c.eax;
    c.esi = Pop(c);  // 002E789A pop esi
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 002E789B sbb eax, eax
    c.ebx = Pop(c);  // 002E789D pop ebx
    c.esp = c.ebp;  // 002E789E mov esp, ebp
    c.ebp = Pop(c);  // 002E78A0 pop ebp
    return Ret(c);  // 002E78A1 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002E7770) { decomp::exact::SV_SightClipToEntity(ctx); }
