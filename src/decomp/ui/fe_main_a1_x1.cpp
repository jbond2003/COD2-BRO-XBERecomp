// ui/fe_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// UITextBase_MoveBy (000114C0)
// a text moved by (dx, dy): its position (vtable +0xc8 x, +0xcc y, on the x87 stack) plus the move, at the game's
// precision, set through +0x7c (x, y); y is computed and pushed first. eax the set's
void UITextBase_MoveBy(X86Context& c) {
    Push(c, c.esi);  // 000114C0 push esi
    c.esi = c.ecx;  // 000114C1 mov esi, ecx
    Push(c, c.edi);  // 000114C3 push edi
    c.edi = R32(c.esi);  // 000114C4 mov edi, [esi]
    CallAt(c, R32(c.edi + 0xCCu), 0x000114CC);  // 000114C6 call [edi+0xCC]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000114CC fadd [esp+0x10]
    c.eax = R32(c.esi);  // 000114D0 mov eax, [esi]
    Push(c, c.ecx);  // 000114D2 push ecx
    c.ecx = c.esi;  // 000114D3 mov ecx, esi
    FstpF(c, c.esp);  // 000114D5 fstp [esp]
    CallAt(c, R32(c.eax + 0xC8u), 0x000114DE);  // 000114D8 call [eax+0xC8]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000114DE fadd [esp+0x10]
    Push(c, c.ecx);  // 000114E2 push ecx
    c.ecx = c.esi;  // 000114E3 mov ecx, esi
    FstpF(c, c.esp);  // 000114E5 fstp [esp]
    CallAt(c, R32(c.edi + 0x7Cu), 0x000114EB);  // 000114E8 call [edi+0x7C]
    c.edi = Pop(c);  // 000114EB pop edi
    c.esi = Pop(c);  // 000114EC pop esi
    return Ret(c, 0x8);  // 000114ED ret 0x08
}

// UIText_SetAlign (000117A0)
// a text's horizontal (mask 0x30: bits 0x10, 0x20) or vertical (mask 0xc0: bits 0x40, 0x80) alignment: the mask's
// flags cleared through vtable +0xdc (flags, 0), the given one set (flags, 1) when it is one of the two, then the
// lines laid out (UITextBase's, then the layout); eax the layout's
void UIText_SetAlign(X86Context& c) {
    Push(c, c.esi);  // 000117A0 push esi
    c.esi = c.ecx;  // 000117A1 mov esi, ecx
    c.eax = R32(c.esi);  // 000117A3 mov eax, [esi]
    Push(c, 0x0u);  // 000117A5 push 0x00
    Push(c, 0x30u);  // 000117A7 push 0x30
    CallAt(c, R32(c.eax + 0xDCu), 0x000117AF);  // 000117A9 call [eax+0xDC]
    c.eax = R32(c.esp + 0x8u);  // 000117AF mov eax, [esp+0x08]
    if (c.eax != 0x10u) {  // 000117B6 jz 0x000117BD
        if (c.eax != 0x20u) goto loc_000117CA;  // 000117BB jnz 0x000117CA
    }
    c.edx = R32(c.esi);  // 000117BD mov edx, [esi]
    Push(c, 0x1u);  // 000117BF push 0x01
    Push(c, c.eax);  // 000117C1 push eax
    c.ecx = c.esi;  // 000117C2 mov ecx, esi
    CallAt(c, R32(c.edx + 0xDCu), 0x000117CA);  // 000117C4 call [edx+0xDC]
loc_000117CA:
    CallAt(c, 0x003202E0, 0x000117CF);  // 000117CA call 0x003202E0
    c.esi = Pop(c);  // 000117CF pop esi
    return Ret(c, 0x4);  // 000117D0 ret 0x04
}

// UIElement_DeletingDtor (00011B60)
// UIElement_DeletingDtor (ecx the element; flags, popped): destroyed (0x316ec0) and, with bit 0, freed (0x428d0)
void UIElement_DeletingDtor(X86Context& c) {
    Push(c, c.edi);  // 00011B60 push edi
    c.edi = c.ecx;  // 00011B61 mov edi, ecx
    CallAt(c, 0x00316EC0, 0x00011B68);  // 00011B63 call 0x00316EC0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00011B6D jz 0x00011B78
        Push(c, c.edi);  // 00011B6F push edi
        CallAt(c, 0x000428D0, 0x00011B75);  // 00011B70 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00011B75 add esp, 0x04
    }
    c.eax = c.edi;  // 00011B78 mov eax, edi
    c.edi = Pop(c);  // 00011B7A pop edi
    return Ret(c, 0x4);  // 00011B7B ret 0x04
}

// UITextLine_VecDeletingDtor (00012480)
// the text lines' vector deleting destructor (the lines in eax): with flags bit 1 every line of the array (the count
// in the word before it) destroyed from the last, and the array (from its count) freed with bit 0; without it one
// line destroyed and freed with bit 0. Returns what was freed or would be
void UITextLine_VecDeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00012480 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 00012481 mov bl, byte ptr [esp+0x08]
    ua = (c.ebx & 0xFF); ub = 0x2u;
    Push(c, c.esi);  // 00012488 push esi
    c.esi = c.eax;  // 00012489 mov esi, eax
    if ((ua & ub) == 0) goto loc_000124E0;  // 0001248B jz 0x000124E0
    c.ecx = R32(c.esi - 0x4u);  // 0001248D mov ecx, [esi-0x04]
    Push(c, c.ebp);  // 00012490 push ebp
    c.ebp = c.esi - 0x4u;  // 00012491 lea ebp, [esi-0x04]
    c.eax = c.ecx;  // 00012494 mov eax, ecx
    c.eax = c.eax << 5u;  // 00012496 shl eax, 0x05
    c.eax = c.eax + c.esi;  // 00012499 add eax, esi
    c.ecx = c.ecx - 1u;  // 0001249B dec ecx
    if (int32_t(c.ecx) < 0) goto loc_000124CA;  // 0001249C js 0x000124CA
    Push(c, c.edi);  // 0001249E push edi
    c.esi = c.eax + 0x18u;  // 0001249F lea esi, [eax+0x18]
    c.edi = c.ecx + 0x1u;  // 000124A2 lea edi, [ecx+0x01]
loc_000124A5:
    c.eax = R32(c.esi - 0x20u);  // 000124A5 mov eax, [esi-0x20]
    c.esi = c.esi - 0x20u;  // 000124A8 sub esi, 0x20
    if (c.eax != 0) {  // 000124AD jz 0x000124BE
        Push(c, c.eax);  // 000124AF push eax
        CallAt(c, 0x000428D0, 0x000124B5);  // 000124B0 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000124B5 add esp, 0x04
        W32(c.esi, 0x0u);  // 000124B8 mov dword ptr [esi], 0x00
    }
    c.ecx = c.esi - 0x4u;  // 000124BE lea ecx, [esi-0x04]
    CallAt(c, 0x0011D640, 0x000124C6);  // 000124C1 call 0x0011D640
    c.edi = c.edi - 1u;  // 000124C6 dec edi
    if (c.edi != 0) goto loc_000124A5;  // 000124C7 jnz 0x000124A5
    c.edi = Pop(c);  // 000124C9 pop edi
loc_000124CA:
    if (((c.ebx & 0xFF) & 0x1u) != 0) {  // 000124CD jz 0x000124D8
        Push(c, c.ebp);  // 000124CF push ebp
        CallAt(c, 0x000428D0, 0x000124D5);  // 000124D0 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000124D5 add esp, 0x04
    }
    c.eax = c.ebp;  // 000124D8 mov eax, ebp
    c.ebp = Pop(c);  // 000124DA pop ebp
    c.esi = Pop(c);  // 000124DB pop esi
    c.ebx = Pop(c);  // 000124DC pop ebx
    return Ret(c, 0x4);  // 000124DD ret 0x04
loc_000124E0:
    c.eax = R32(c.esi + 0x18u);  // 000124E0 mov eax, [esi+0x18]
    if (c.eax != 0) {  // 000124E5 jz 0x000124F7
        Push(c, c.eax);  // 000124E7 push eax
        CallAt(c, 0x000428D0, 0x000124ED);  // 000124E8 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000124ED add esp, 0x04
        W32(c.esi + 0x18u, 0x0u);  // 000124F0 mov dword ptr [esi+0x18], 0x00
    }
    c.ecx = c.esi + 0x14u;  // 000124F7 lea ecx, [esi+0x14]
    CallAt(c, 0x0011D640, 0x000124FF);  // 000124FA call 0x0011D640
    if (((c.ebx & 0xFF) & 0x1u) != 0) {  // 00012502 jz 0x0001250D
        Push(c, c.esi);  // 00012504 push esi
        CallAt(c, 0x000428D0, 0x0001250A);  // 00012505 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001250A add esp, 0x04
    }
    c.eax = c.esi;  // 0001250D mov eax, esi
    c.esi = Pop(c);  // 0001250F pop esi
    c.ebx = Pop(c);  // 00012510 pop ebx
    return Ret(c, 0x4);  // 00012511 ret 0x04
}

// Save_FirstPort (000D13C0)
// Save_FirstPort
void Save_FirstPort(X86Context& c) {
    c.eax = 0u;  // 000D13C0 xor eax, eax
    return Ret(c);  // 000D13C2 ret
}

// FE_AspectOptionLabel (0030DFD0)
// the aspect option's text (widescreen +0x50: 0x82bd44, else 0x82bd34) on +0x3c, then item 0's value (its +0x84 into
// a word on the stack) shown there (+0x90); the menu in esi
void FE_AspectOptionLabel(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0030DFD0 push ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x50u)));  // 0030DFD1 mov al, byte ptr [esi+0x50]
    ua = (c.eax & 0xFF);
    c.eax = 0x82BD44u;  // 0030DFD6 mov eax, 0x82BD44
    if (ua == 0) {  // 0030DFDB jnz 0x0030DFE2
        c.eax = 0x82BD34u;  // 0030DFDD mov eax, 0x82BD34
    }
    c.ecx = R32(c.esi + 0x3Cu);  // 0030DFE2 mov ecx, [esi+0x3C]
    c.edx = R32(c.ecx);  // 0030DFE5 mov edx, [ecx]
    Push(c, c.eax);  // 0030DFE7 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0030DFEB);  // 0030DFE8 call [edx+0x6C]
    c.eax = R32(c.esi + 0x4u);  // 0030DFEB mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 0030DFEE mov ecx, [eax]
    c.edx = R32(c.ecx);  // 0030DFF0 mov edx, [ecx]
    c.eax = c.esp;  // 0030DFF2 lea eax, [esp]
    Push(c, c.eax);  // 0030DFF5 push eax
    CallAt(c, R32(c.edx + 0x84u), 0x0030DFFC);  // 0030DFF6 call [edx+0x84]
    c.ecx = R32(c.esi + 0x3Cu);  // 0030DFFC mov ecx, [esi+0x3C]
    c.eax = R32(c.eax);  // 0030DFFF mov eax, [eax]
    c.edx = R32(c.ecx);  // 0030E001 mov edx, [ecx]
    Push(c, c.eax);  // 0030E003 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0030E00A);  // 0030E004 call [edx+0x90]
    c.ecx = Pop(c);  // 0030E00A pop ecx
    return Ret(c);  // 0030E00B ret
}

// UIPicture_CopyFrom (00316F40)
// UIPicture_CopyFrom (thiscall: the picture; the source, ret 4): the element's fields (+4..+0x10) copied, the name
// (+0x3c, assigned by 0x11d600), +0x30..+0x38, the block +0x2c (0x34 bytes) copied anew, each quad (0xa8 bytes) copied
// anew and added to the quads (+0x20, 0x138c0; the game keeps each copy in its argument's slot), the scale (+0x14,
// +0x18) copied and +0x1c 0
void UIPicture_CopyFrom(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 00316F40 sub esp, 0x10
    Push(c, c.ebx);  // 00316F43 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00316F44 mov ebx, [esp+0x18]
    c.eax = R32(c.ebx + 0x4u);  // 00316F48 mov eax, [ebx+0x04]
    Push(c, c.ebp);  // 00316F4B push ebp
    c.ebp = c.ecx;  // 00316F4C mov ebp, ecx
    W32(c.ebp + 0x4u, c.eax);  // 00316F4E mov [ebp+0x04], eax
    c.ecx = R32(c.ebx + 0x8u);  // 00316F51 mov ecx, [ebx+0x08]
    W32(c.ebp + 0x8u, c.ecx);  // 00316F54 mov [ebp+0x08], ecx
    c.edx = R32(c.ebx + 0xCu);  // 00316F57 mov edx, [ebx+0x0C]
    Push(c, c.esi);  // 00316F5A push esi
    Push(c, c.edi);  // 00316F5B push edi
    c.ecx = c.ebx + 0x3Cu;  // 00316F5C lea ecx, [ebx+0x3C]
    W32(c.ebp + 0xCu, c.edx);  // 00316F5F mov [ebp+0x0C], edx
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x10u)));  // 00316F62 mov al, byte ptr [ebx+0x10]
    Push(c, c.ecx);  // 00316F65 push ecx
    c.ecx = c.ebp + 0x3Cu;  // 00316F66 lea ecx, [ebp+0x3C]
    W8(c.ebp + 0x10u, uint8_t((c.eax & 0xFF)));  // 00316F69 mov byte ptr [ebp+0x10], al
    CallAt(c, 0x0011D600, 0x00316F71);  // 00316F6C call 0x0011D600
    c.edx = R32(c.ebx + 0x30u);  // 00316F71 mov edx, [ebx+0x30]
    W32(c.ebp + 0x30u, c.edx);  // 00316F74 mov [ebp+0x30], edx
    c.eax = R32(c.ebx + 0x34u);  // 00316F77 mov eax, [ebx+0x34]
    W32(c.ebp + 0x34u, c.eax);  // 00316F7A mov [ebp+0x34], eax
    c.ecx = R32(c.ebx + 0x38u);  // 00316F7D mov ecx, [ebx+0x38]
    W32(c.ebp + 0x38u, c.ecx);  // 00316F80 mov [ebp+0x38], ecx
    c.eax = R32(c.ebx + 0x2Cu);  // 00316F83 mov eax, [ebx+0x2C]
    if (c.eax != 0) {  // 00316F88 jz 0x00316FB0
        Push(c, 0x34u);  // 00316F8A push 0x34
        CallAt(c, 0x00042C10, 0x00316F91);  // 00316F8C call 0x00042C10
        c.esp = c.esp + 0x4u;  // 00316F91 add esp, 0x04
        if (c.eax != 0) {  // 00316F96 jz 0x00316FA9
            c.esi = R32(c.ebx + 0x2Cu);  // 00316F98 mov esi, [ebx+0x2C]
            c.ecx = 0xDu;  // 00316F9B mov ecx, 0x0D
            c.edi = c.eax;  // 00316FA0 mov edi, eax
            x86_rep_movs(c, kernel::g_base, 4);  // 00316FA2 rep movsd
            W32(c.ebp + 0x2Cu, c.eax);  // 00316FA4 mov [ebp+0x2C], eax
            goto loc_00316FB7;  // 00316FA7 jmp 0x00316FB7
        }
        c.eax = 0u;  // 00316FA9 xor eax, eax
        W32(c.ebp + 0x2Cu, c.eax);  // 00316FAB mov [ebp+0x2C], eax
        goto loc_00316FB7;  // 00316FAE jmp 0x00316FB7
    }
    W32(c.ebp + 0x2Cu, 0x0u);  // 00316FB0 mov dword ptr [ebp+0x2C], 0x00
loc_00316FB7:
    c.eax = R32(c.ebx + 0x28u);  // 00316FB7 mov eax, [ebx+0x28]
    c.edi = 0u;  // 00316FBA xor edi, edi
    ua = c.eax;
    W32(c.esp + 0x10u, c.edi);  // 00316FBE mov [esp+0x10], edi
    if (int32_t(ua) <= 0) goto loc_0031700F;  // 00316FC2 jle 0x0031700F
loc_00316FC4:
    Push(c, 0xA8u);  // 00316FC4 push 0xA8
    CallAt(c, 0x00042C10, 0x00316FCE);  // 00316FC9 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00316FCE add esp, 0x04
    if (c.eax != 0) {  // 00316FD3 jz 0x00316FEE
        c.edx = R32(c.ebx + 0x20u);  // 00316FD5 mov edx, [ebx+0x20]
        c.esi = R32(c.edx + c.edi * 4);  // 00316FD8 mov esi, [edx+edi*4]
        c.ecx = 0x2Au;  // 00316FDB mov ecx, 0x2A
        c.edi = c.eax;  // 00316FE0 mov edi, eax
        x86_rep_movs(c, kernel::g_base, 4);  // 00316FE2 rep movsd
        c.edi = R32(c.esp + 0x10u);  // 00316FE4 mov edi, [esp+0x10]
        W32(c.esp + 0x24u, c.eax);  // 00316FE8 mov [esp+0x24], eax
        goto loc_00316FF6;  // 00316FEC jmp 0x00316FF6
    }
    W32(c.esp + 0x24u, 0x0u);  // 00316FEE mov dword ptr [esp+0x24], 0x00
loc_00316FF6:
    c.eax = c.esp + 0x24u;  // 00316FF6 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00316FFA push eax
    c.esi = c.ebp + 0x20u;  // 00316FFB lea esi, [ebp+0x20]
    CallAt(c, 0x000138C0, 0x00317003);  // 00316FFE call 0x000138C0
    c.eax = R32(c.ebx + 0x28u);  // 00317003 mov eax, [ebx+0x28]
    c.edi = c.edi + 1u;  // 00317006 inc edi
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x10u, c.edi);  // 00317009 mov [esp+0x10], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_00316FC4;  // 0031700D jl 0x00316FC4
loc_0031700F:
    LoadSS(c, 0, R32(c.ebx + 0x14u));  // 0031700F movss xmm0, dword ptr [ebx+0x14]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00317014 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x18u));  // 0031701A movss xmm0, dword ptr [ebx+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 0031701F mov ecx, [esp+0x14]
    c.ebp = c.ebp + 0x14u;  // 00317023 add ebp, 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00317026 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 0031702C xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x18u);  // 0031702F mov edx, [esp+0x18]
    W32(c.ebp, c.ecx);  // 00317033 mov [ebp], ecx
    c.edi = Pop(c);  // 00317036 pop edi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00317037 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 0031703D mov eax, [esp+0x18]
    W32(c.ebp + 0x4u, c.edx);  // 00317041 mov [ebp+0x04], edx
    c.esi = Pop(c);  // 00317044 pop esi
    W32(c.ebp + 0x8u, c.eax);  // 00317045 mov [ebp+0x08], eax
    c.ebp = Pop(c);  // 00317048 pop ebp
    c.ebx = Pop(c);  // 00317049 pop ebx
    c.esp = c.esp + 0x10u;  // 0031704A add esp, 0x10
    return Ret(c, 0x4);  // 0031704D ret 0x04
}

// UIQuad_GetMaxUV (00317240)
// a quad's largest u and v of its 4 vertices (+0x48, +0x4c, 0x14 a vertex), the first taken, each next one when
// greater (a NaN never is), z 0, into out. xmm0 left with the last vertex's v
void UIQuad_GetMaxUV(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0xCu;  // 00317240 sub esp, 0x0C
    c.xmm[2] = X86Xmm{};  // 00317243 xorps xmm2, xmm2
    LoadSS(c, 0, R32(c.ecx + 0x48u));  // 00317246 movss xmm0, dword ptr [ecx+0x48]
    LoadSS(c, 1, R32(c.ecx + 0x4Cu));  // 0031724B movss xmm1, dword ptr [ecx+0x4C]
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00317250 movss [esp+0x08], xmm2
    LoadSS(c, 2, R32(c.ecx + 0x5Cu));  // 00317256 movss xmm2, dword ptr [ecx+0x5C]
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp, c.xmm[0].u[0]);  // 0031725E movss [esp], xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 00317263 movss [esp+0x04], xmm1
    if (fa > fb) {  // 00317269 jbe 0x00317273
        c.xmm[0] = c.xmm[2];  // 0031726B movaps xmm0, xmm2
        W32(c.esp, c.xmm[0].u[0]);  // 0031726E movss [esp], xmm0
    }
    LoadSS(c, 2, R32(c.ecx + 0x60u));  // 00317273 movss xmm2, dword ptr [ecx+0x60]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {  // 0031727B jbe 0x00317286
        c.xmm[1] = c.xmm[2];  // 0031727D movaps xmm1, xmm2
        W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 00317280 movss [esp+0x04], xmm1
    }
    LoadSS(c, 2, R32(c.ecx + 0x70u));  // 00317286 movss xmm2, dword ptr [ecx+0x70]
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 0031728E jbe 0x00317298
        c.xmm[0] = c.xmm[2];  // 00317290 movaps xmm0, xmm2
        W32(c.esp, c.xmm[0].u[0]);  // 00317293 movss [esp], xmm0
    }
    LoadSS(c, 2, R32(c.ecx + 0x74u));  // 00317298 movss xmm2, dword ptr [ecx+0x74]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {  // 003172A0 jbe 0x003172AB
        c.xmm[1] = c.xmm[2];  // 003172A2 movaps xmm1, xmm2
        W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 003172A5 movss [esp+0x04], xmm1
    }
    LoadSS(c, 2, R32(c.ecx + 0x84u));  // 003172AB movss xmm2, dword ptr [ecx+0x84]
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 003172B6 jbe 0x003172C0
        c.xmm[0] = c.xmm[2];  // 003172B8 movaps xmm0, xmm2
        W32(c.esp, c.xmm[0].u[0]);  // 003172BB movss [esp], xmm0
    }
    LoadSS(c, 0, R32(c.ecx + 0x88u));  // 003172C0 movss xmm0, dword ptr [ecx+0x88]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 003172CB jbe 0x003172D3
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003172CD movss [esp+0x04], xmm0
    }
    c.edx = R32(c.esp);  // 003172D3 mov edx, [esp]
    c.ecx = c.eax;  // 003172D6 mov ecx, eax
    W32(c.ecx, c.edx);  // 003172D8 mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 003172DA mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 003172DE mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 003172E1 mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 003172E5 mov [ecx+0x08], edx
    c.esp = c.esp + 0xCu;  // 003172E8 add esp, 0x0C
    return Ret(c);  // 003172EB ret
}

// UIQuad_SetVertexAlpha (003172F0)
// a vertex's alpha set (the quad in eax, the vertex in esi): alpha times 255 (0x83eb8c) at the game's precision,
// truncated by _ftol, over the vertex's own color; eax the set's
void UIQuad_SetVertexAlpha(X86Context& c) {
    Push(c, c.ecx);  // 003172F0 push ecx
    x87_push(c, double(F(c.esp + 0x8u)));  // 003172F1 fld [esp+0x08]
    Push(c, c.ebx);  // 003172F5 push ebx
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 003172F6 fmul [0x0083EB8C]
    Push(c, c.edi);  // 003172FC push edi
    c.edi = c.eax;  // 003172FD mov edi, eax
    c.eax = c.esi + c.esi * 4 + 0x14u;  // 003172FF lea eax, [esi+esi*4+0x14]
    c.ebx = R32(c.edi + c.eax * 4);  // 00317303 mov ebx, [edi+eax*4]
    c.eax = c.ebx;  // 00317306 mov eax, ebx
    c.eax = c.eax >> 8u;  // 00317308 shr eax, 0x08
    W8(c.esp + 0x9u, uint8_t((c.eax & 0xFF)));  // 0031730B mov byte ptr [esp+0x09], al
    c.eax = c.ebx;  // 0031730F mov eax, ebx
    c.eax = c.eax >> 16u;  // 00317311 shr eax, 0x10
    W8(c.esp + 0xAu, uint8_t((c.eax & 0xFF)));  // 00317314 mov byte ptr [esp+0x0A], al
    CallAt(c, 0x001F0BF4, 0x0031731D);  // 00317318 call 0x001F0BF4
    c.edx = uint32_t(R8(c.esp + 0xAu));  // 0031731D movzx edx, byte ptr [esp+0x0A]
    c.ecx = 0u;  // 00317322 xor ecx, ecx
    SetHigh8(c.ecx, (c.eax & 0xFF));  // 00317324 mov ch, al
    c.eax = uint32_t(R8(c.esp + 0x9u));  // 00317326 movzx eax, byte ptr [esp+0x09]
    c.edi = c.edi + 0x40u;  // 0031732B add edi, 0x40
    c.ecx = c.ecx | c.edx;  // 0031732E or ecx, edx
    c.ecx = c.ecx << 8u;  // 00317330 shl ecx, 0x08
    c.ecx = c.ecx | c.eax;  // 00317333 or ecx, eax
    c.edx = (c.ebx & 0xFF);  // 00317335 movzx edx, bl
    c.ecx = c.ecx << 8u;  // 00317338 shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 0031733B or ecx, edx
    Push(c, c.ecx);  // 0031733D push ecx
    Push(c, c.esi);  // 0031733E push esi
    Push(c, c.edi);  // 0031733F push edi
    CallAt(c, 0x0005DF90, 0x00317345);  // 00317340 call 0x0005DF90
    c.esp = c.esp + 0xCu;  // 00317345 add esp, 0x0C
    c.edi = Pop(c);  // 00317348 pop edi
    c.ebx = Pop(c);  // 00317349 pop ebx
    c.ecx = Pop(c);  // 0031734A pop ecx
    return Ret(c, 0x4);  // 0031734B ret 0x04
}

// UIQuad_SetVertexColor (00317350)
// a vertex's color set (the quad in ecx, the vertex in eax): the color's red, green and blue with the vertex's own
// alpha (the top byte of its color, +0x50 + 0x14 a vertex); eax the set's
void UIQuad_SetVertexColor(X86Context& c) {
    Push(c, c.esi);  // 00317350 push esi
    c.esi = c.ecx;  // 00317351 mov esi, ecx
    c.edx = 0u;  // 00317353 xor edx, edx
    c.ecx = c.eax + c.eax * 4 + 0x14u;  // 00317355 lea ecx, [eax+eax*4+0x14]
    SetHigh8(c.edx, uint32_t(R8(c.esi + c.ecx * 4 + 0x3u)));  // 00317359 mov dh, byte ptr [esi+ecx*4+0x03]
    c.ecx = R32(c.esp + 0x8u);  // 0031735D mov ecx, [esp+0x08]
    c.ecx = c.ecx >> 16u;  // 00317361 shr ecx, 0x10
    c.ecx = (c.ecx & 0xFF);  // 00317364 movzx ecx, cl
    Push(c, c.edi);  // 00317367 push edi
    c.edx = c.edx | c.ecx;  // 00317368 or edx, ecx
    c.ecx = R32(c.esp + 0xCu);  // 0031736A mov ecx, [esp+0x0C]
    c.edi = ((c.ecx >> 8) & 0xFF);  // 0031736E movzx edi, ch
    c.edx = c.edx << 8u;  // 00317371 shl edx, 0x08
    c.edx = c.edx | c.edi;  // 00317374 or edx, edi
    c.ecx = (c.ecx & 0xFF);  // 00317376 movzx ecx, cl
    c.edx = c.edx << 8u;  // 00317379 shl edx, 0x08
    c.edx = c.edx | c.ecx;  // 0031737C or edx, ecx
    Push(c, c.edx);  // 0031737E push edx
    Push(c, c.eax);  // 0031737F push eax
    c.esi = c.esi + 0x40u;  // 00317380 add esi, 0x40
    Push(c, c.esi);  // 00317383 push esi
    CallAt(c, 0x0005DF90, 0x00317389);  // 00317384 call 0x0005DF90
    c.esp = c.esp + 0xCu;  // 00317389 add esp, 0x0C
    c.edi = Pop(c);  // 0031738C pop edi
    c.esi = Pop(c);  // 0031738D pop esi
    return Ret(c, 0x4);  // 0031738E ret 0x04
}

// SpecialConceptMenu_StepPage (0031A390)
// the special concept art's page of the selected category (+0x130, one per category) stepped: forward (dir 1, up to
// each category's last page, the six categories only), back (dir 2, not below 1), else set to 1 when 0; a changed
// page refreshes the menu (a jmp to its +0x10). eax the call's, the page's address or value, or the category
void SpecialConceptMenu_StepPage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.eax != 0x1u) goto loc_0031A43F;  // 0031A393 jnz 0x0031A43F
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x22u)))));  // 0031A399 movsx eax, word ptr [ecx+0x22]
    if (c.eax > 0x5u) goto loc_0031A469;  // 0031A3A0 jnbe 0x0031A469
    switch (R32(c.eax * 4 + 0x31A46Cu)) {  // 0031A3A6 jmp [eax*4+0x31A46C]
    case 0x31A3ADu: goto loc_0031A3AD;
    case 0x31A3C8u: goto loc_0031A3C8;
    case 0x31A3E3u: goto loc_0031A3E3;
    case 0x31A3FAu: goto loc_0031A3FA;
    case 0x31A411u: goto loc_0031A411;
    case 0x31A428u: goto loc_0031A428;
    default: return Jump(c, R32(c.eax * 4 + 0x31A46Cu));
    }
loc_0031A3AD:
    c.eax = R32(c.ecx + 0x130u);  // 0031A3AD mov eax, [ecx+0x130]
    if (int32_t(c.eax) >= int32_t(0x26u)) goto loc_0031A469;  // 0031A3B6 jnl 0x0031A469
    c.eax = c.eax + 1u;  // 0031A3BC inc eax
    W32(c.ecx + 0x130u, c.eax);  // 0031A3BD mov [ecx+0x130], eax
    c.eax = R32(c.ecx);  // 0031A3C3 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0x10u));  // 0031A3C5 jmp [eax+0x10]
loc_0031A3C8:
    c.eax = R32(c.ecx + 0x134u);  // 0031A3C8 mov eax, [ecx+0x134]
    if (int32_t(c.eax) >= int32_t(0xFu)) goto loc_0031A469;  // 0031A3D1 jnl 0x0031A469
    c.edx = R32(c.ecx);  // 0031A3D7 mov edx, [ecx]
    c.eax = c.eax + 1u;  // 0031A3D9 inc eax
    W32(c.ecx + 0x134u, c.eax);  // 0031A3DA mov [ecx+0x134], eax
    return Jump(c, R32(c.edx + 0x10u));  // 0031A3E0 jmp [edx+0x10]
loc_0031A3E3:
    c.eax = R32(c.ecx + 0x138u);  // 0031A3E3 mov eax, [ecx+0x138]
    if (int32_t(c.eax) >= int32_t(0xFu)) goto loc_0031A469;  // 0031A3EC jnl 0x0031A469
    c.eax = c.eax + 1u;  // 0031A3EE inc eax
    W32(c.ecx + 0x138u, c.eax);  // 0031A3EF mov [ecx+0x138], eax
    c.eax = R32(c.ecx);  // 0031A3F5 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0x10u));  // 0031A3F7 jmp [eax+0x10]
loc_0031A3FA:
    c.eax = R32(c.ecx + 0x13Cu);  // 0031A3FA mov eax, [ecx+0x13C]
    if (int32_t(c.eax) >= int32_t(0x3u)) goto loc_0031A469;  // 0031A403 jnl 0x0031A469
    c.edx = R32(c.ecx);  // 0031A405 mov edx, [ecx]
    c.eax = c.eax + 1u;  // 0031A407 inc eax
    W32(c.ecx + 0x13Cu, c.eax);  // 0031A408 mov [ecx+0x13C], eax
    return Jump(c, R32(c.edx + 0x10u));  // 0031A40E jmp [edx+0x10]
loc_0031A411:
    c.eax = R32(c.ecx + 0x140u);  // 0031A411 mov eax, [ecx+0x140]
    if (int32_t(c.eax) >= int32_t(0x9u)) goto loc_0031A469;  // 0031A41A jnl 0x0031A469
    c.eax = c.eax + 1u;  // 0031A41C inc eax
    W32(c.ecx + 0x140u, c.eax);  // 0031A41D mov [ecx+0x140], eax
    c.eax = R32(c.ecx);  // 0031A423 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0x10u));  // 0031A425 jmp [eax+0x10]
loc_0031A428:
    c.eax = R32(c.ecx + 0x144u);  // 0031A428 mov eax, [ecx+0x144]
    if (int32_t(c.eax) >= int32_t(0xBu)) goto loc_0031A469;  // 0031A431 jnl 0x0031A469
    c.edx = R32(c.ecx);  // 0031A433 mov edx, [ecx]
    c.eax = c.eax + 1u;  // 0031A435 inc eax
    W32(c.ecx + 0x144u, c.eax);  // 0031A436 mov [ecx+0x144], eax
    return Jump(c, R32(c.edx + 0x10u));  // 0031A43C jmp [edx+0x10]
loc_0031A43F:
    ua = c.eax; ub = 0x2u;
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x22u)))));  // 0031A442 movsx eax, word ptr [ecx+0x22]
    c.eax = c.ecx + c.eax * 4 + 0x130u;  // 0031A446 lea eax, [ecx+eax*4+0x130]
    if (ua == ub) {  // 0031A44D jnz 0x0031A45E
        c.edx = R32(c.eax);  // 0031A44F mov edx, [eax]
        if (int32_t(c.edx) <= int32_t(0x1u)) goto loc_0031A469;  // 0031A454 jle 0x0031A469
        c.edx = c.edx - 1u;  // 0031A456 dec edx
        W32(c.eax, c.edx);  // 0031A457 mov [eax], edx
        c.edx = R32(c.ecx);  // 0031A459 mov edx, [ecx]
        return Jump(c, R32(c.edx + 0x10u));  // 0031A45B jmp [edx+0x10]
    }
    if (R32(c.eax) != 0x0u) goto loc_0031A469;  // 0031A461 jnz 0x0031A469
    W32(c.eax, 0x1u);  // 0031A463 mov dword ptr [eax], 0x01
loc_0031A469:
    return Ret(c);  // 0031A469 ret
}

// UIPicture_SetTransform (00337460)
// UIPicture_SetTransform: every quad placed by the parent's matrix (0x332b90: ecx the matrix, the quad and the
// relative flag on the stack, xmm2 the picture's depth +8), then the alpha (vtable +0x7c) its own (+4) times the
// parent's when relative (flag bit 0 of +0x10), else the parent's; the flag's bit 0 set afterwards. eax the alpha
// call's with its low byte the new flags
void UIPicture_SetTransform(X86Context& c) {
    Push(c, c.esi);  // 00337460 push esi
    c.esi = c.ecx;  // 00337461 mov esi, ecx
    c.eax = R32(c.esi + 0x28u);  // 00337463 mov eax, [esi+0x28]
    Push(c, c.edi);  // 00337466 push edi
    c.edi = 0u;  // 00337467 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_00337499;  // 0033746B jbe 0x00337499
    Push(c, c.ebp);  // 0033746D push ebp
    c.ebp = R32(c.esp + 0x10u);  // 0033746E mov ebp, [esp+0x10]
loc_00337472:
    c.ecx = R32(c.esi + 0x20u);  // 00337472 mov ecx, [esi+0x20]
    c.edx = R32(c.ecx + c.edi * 4);  // 00337475 mov edx, [ecx+edi*4]
    LoadSS(c, 2, R32(c.esi + 0x8u));  // 00337478 movss xmm2, dword ptr [esi+0x08]
    c.eax = 0u;  // 0033747D xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x10u)));  // 0033747F mov al, byte ptr [esi+0x10]
    c.ecx = c.ebp;  // 00337482 mov ecx, ebp
    c.eax = c.eax & 0xFFFFFF01u;  // 00337484 and eax, 0xFFFFFF01
    Push(c, c.eax);  // 00337489 push eax
    Push(c, c.edx);  // 0033748A push edx
    CallAt(c, 0x00332B90, 0x00337490);  // 0033748B call 0x00332B90
    c.eax = R32(c.esi + 0x28u);  // 00337490 mov eax, [esi+0x28]
    c.edi = c.edi + 1u;  // 00337493 inc edi
    if (c.edi < c.eax) goto loc_00337472;  // 00337496 jb 0x00337472
    c.ebp = Pop(c);  // 00337498 pop ebp
loc_00337499:
    if ((uint32_t(R8(c.esi + 0x10u)) & 0x1u) != 0) {  // 0033749D jz 0x003374C4
        LoadSS(c, 0, R32(c.esi + 0x4u));  // 0033749F movss xmm0, dword ptr [esi+0x04]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 003374A4 mulss xmm0, [esp+0x10]
        c.eax = R32(c.esi);  // 003374AA mov eax, [esi]
        Push(c, c.ecx);  // 003374AC push ecx
        c.ecx = c.esi;  // 003374AD mov ecx, esi
        W32(c.esp, c.xmm[0].u[0]);  // 003374AF movss [esp], xmm0
        CallAt(c, R32(c.eax + 0x7Cu), 0x003374B7);  // 003374B4 call [eax+0x7C]
        SetLow8(c.eax, uint32_t(R8(c.esi + 0x10u)));  // 003374B7 mov al, byte ptr [esi+0x10]
        SetLow8(c.eax, (c.eax & 0xFF) | 0x1u);  // 003374BA or al, 0x01
        c.edi = Pop(c);  // 003374BC pop edi
        W8(c.esi + 0x10u, uint8_t((c.eax & 0xFF)));  // 003374BD mov byte ptr [esi+0x10], al
        c.esi = Pop(c);  // 003374C0 pop esi
        return Ret(c, 0x8);  // 003374C1 ret 0x08
    }
    c.eax = R32(c.esp + 0x10u);  // 003374C4 mov eax, [esp+0x10]
    c.edx = R32(c.esi);  // 003374C8 mov edx, [esi]
    Push(c, c.eax);  // 003374CA push eax
    c.ecx = c.esi;  // 003374CB mov ecx, esi
    CallAt(c, R32(c.edx + 0x7Cu), 0x003374D0);  // 003374CD call [edx+0x7C]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x10u)));  // 003374D0 mov al, byte ptr [esi+0x10]
    SetLow8(c.eax, (c.eax & 0xFF) | 0x1u);  // 003374D3 or al, 0x01
    c.edi = Pop(c);  // 003374D5 pop edi
    W8(c.esi + 0x10u, uint8_t((c.eax & 0xFF)));  // 003374D6 mov byte ptr [esi+0x10], al
    c.esi = Pop(c);  // 003374D9 pop esi
    return Ret(c, 0x8);  // 003374DA ret 0x08
}

// FE_ProfileSelect (00338710)
// FE_ProfileSelect (eax the save slot; the profile menu, ret 4): the menu's +0x34 cleared; with room
// (MemDlg_CheckFreeSpace2) the slot made current (g_saves +0x11ec); a used slot (the menu's +0x6c + 12 slot) asks
// first: the overwrite question (0x82ae6c) with its yes (0x82c8b8: 0x334c70) and no (0x82c8a8: 0x30d2f0) buttons, the
// second selected (+0x22 1, +0x5a 1) and laid out (0x31f4b0); an empty one is taken at once: +0x54 cleared, for a new
// profile (+0x4c 3) a default profile made in the frame (0x32cf50, its +0 0 and +0xe8 -1), copied into the profile
// 0x8dce30 (0x311f90) and applied (0x332e20), then the menu's save started (0x334b70)
void FE_ProfileSelect(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x3A4u;  // 00338710 sub esp, 0x3A4
    Push(c, c.ebp);  // 00338716 push ebp
    c.ebp = R32(c.esp + 0x3ACu);  // 00338717 mov ebp, [esp+0x3AC]
    Push(c, c.esi);  // 0033871E push esi
    c.esi = c.eax;  // 0033871F mov esi, eax
    W8(c.ebp + 0x34u, uint8_t(0x0u));  // 00338721 mov byte ptr [ebp+0x34], 0x00
    CallAt(c, 0x00335460, 0x0033872A);  // 00338725 call 0x00335460
    if ((c.eax & 0xFF) != 0) {  // 0033872C jz 0x00338814
        c.eax = R32(0x95F480u);  // 00338732 mov eax, [0x0095F480]
        c.ecx = c.esi + c.esi * 2 + 0x1Bu;  // 00338737 lea ecx, [esi+esi*2+0x1B]
        W32(c.eax + 0x11ECu, c.esi);  // 0033873B mov [eax+0x11EC], esi
        ua = uint32_t(R8(c.ebp + c.ecx * 4)); ub = 0x0u;
        Push(c, c.edi);  // 00338746 push edi
        if (ua != ub) {  // 00338747 jz 0x00338794
            ua = R32(c.ebp + 0x4Cu); ub = 0x3u;
            W8(c.ebp + 0x54u, uint8_t(0x0u));  // 0033874D mov byte ptr [ebp+0x54], 0x00
            if (ua == ub) {  // 00338751 jnz 0x00338781
                c.esi = c.esp + 0xCu;  // 00338753 lea esi, [esp+0x0C]
                W8(c.esp + 0xCu, uint8_t(0x0u));  // 00338757 mov byte ptr [esp+0x0C], 0x00
                W32(c.esp + 0xF4u, 0xFFFFFFFFu);  // 0033875C mov dword ptr [esp+0xF4], 0xFFFFFFFF
                CallAt(c, 0x0032CF50, 0x0033876C);  // 00338767 call 0x0032CF50
                c.ecx = c.esp + 0xCu;  // 0033876C lea ecx, [esp+0x0C]
                c.eax = 0x8DCE30u;  // 00338770 mov eax, 0x8DCE30
                CallAt(c, 0x00311F90, 0x0033877A);  // 00338775 call 0x00311F90
                c.edi = c.eax;  // 0033877A mov edi, eax
                CallAt(c, 0x00332E20, 0x00338781);  // 0033877C call 0x00332E20
            }
            c.esi = c.ebp;  // 00338781 mov esi, ebp
            CallAt(c, 0x00334B70, 0x00338788);  // 00338783 call 0x00334B70
            c.edi = Pop(c);  // 00338788 pop edi
            c.esi = Pop(c);  // 00338789 pop esi
            c.ebp = Pop(c);  // 0033878A pop ebp
            c.esp = c.esp + 0x3A4u;  // 0033878B add esp, 0x3A4
            return Ret(c, 0x4);  // 00338791 ret 0x04
        }
        c.edx = R32(0x95F900u);  // 00338794 mov edx, [0x0095F900]
        Push(c, 0x1u);  // 0033879A push 0x01
        Push(c, 0x82DFEBu);  // 0033879C push 0x82DFEB
        Push(c, 0x0u);  // 003387A1 push 0x00
        Push(c, 0x0u);  // 003387A3 push 0x00
        Push(c, c.edx);  // 003387A5 push edx
        c.eax = 0x82AE6Cu;  // 003387A6 mov eax, 0x82AE6C
        CallAt(c, 0x003319E0, 0x003387B0);  // 003387AB call 0x003319E0
        c.eax = R32(0x95F900u);  // 003387B0 mov eax, [0x0095F900]
        Push(c, 0x334C70u);  // 003387B5 push 0x334C70
        Push(c, 0x82C8B8u);  // 003387BA push 0x82C8B8
        CallAt(c, 0x00012320, 0x003387C4);  // 003387BF call 0x00012320
        c.eax = R32(0x95F900u);  // 003387C4 mov eax, [0x0095F900]
        Push(c, 0x30D2F0u);  // 003387C9 push 0x30D2F0
        Push(c, 0x82C8A8u);  // 003387CE push 0x82C8A8
        CallAt(c, 0x00012320, 0x003387D8);  // 003387D3 call 0x00012320
        c.eax = R32(0x95F900u);  // 003387D8 mov eax, [0x0095F900]
        c.esi = R32(c.eax + 0xCu);  // 003387DD mov esi, [eax+0x0C]
        c.edx = R32(c.eax + 0x4u);  // 003387E0 mov edx, [eax+0x04]
        c.ecx = 0u;  // 003387E3 xor ecx, ecx
        SetLow8(c.ecx, (c.esi != 0) ? 1u : 0u);  // 003387E7 setnz cl
        c.eax = R32(c.edx + c.ecx * 4);  // 003387EA mov eax, [edx+ecx*4]
        W16(c.eax + 0x22u, uint16_t(0x1u));  // 003387ED mov word ptr [eax+0x22], 0x01
        W8(c.eax + 0x5Au, uint8_t(0x1u));  // 003387F3 mov byte ptr [eax+0x5A], 0x01
        c.eax = R32(0x95F900u);  // 003387F7 mov eax, [0x0095F900]
        c.edx = R32(c.eax + 0xCu);  // 003387FC mov edx, [eax+0x0C]
        c.ecx = 0u;  // 003387FF xor ecx, ecx
        ua = c.edx;
        c.edx = R32(c.eax + 0x4u);  // 00338803 mov edx, [eax+0x04]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00338806 setnz cl
        SetLow8(c.eax, 0x1u);  // 00338809 mov al, 0x01
        c.edi = R32(c.edx + c.ecx * 4);  // 0033880B mov edi, [edx+ecx*4]
        CallAt(c, 0x0031F4B0, 0x00338813);  // 0033880E call 0x0031F4B0
        c.edi = Pop(c);  // 00338813 pop edi
    }
    c.esi = Pop(c);  // 00338814 pop esi
    c.ebp = Pop(c);  // 00338815 pop ebp
    c.esp = c.esp + 0x3A4u;  // 00338816 add esp, 0x3A4
    return Ret(c, 0x4);  // 0033881C ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000114C0) { decomp::exact::UITextBase_MoveBy(ctx); }
DECOMP_FUNC(000117A0) { decomp::exact::UIText_SetAlign(ctx); }
DECOMP_FUNC(00011B60) { decomp::exact::UIElement_DeletingDtor(ctx); }
DECOMP_FUNC(00012480) { decomp::exact::UITextLine_VecDeletingDtor(ctx); }
DECOMP_FUNC(000D13C0) { decomp::exact::Save_FirstPort(ctx); }
DECOMP_FUNC(0030DFD0) { decomp::exact::FE_AspectOptionLabel(ctx); }
DECOMP_FUNC(00316F40) { decomp::exact::UIPicture_CopyFrom(ctx); }
DECOMP_FUNC(00317240) { decomp::exact::UIQuad_GetMaxUV(ctx); }
DECOMP_FUNC(003172F0) { decomp::exact::UIQuad_SetVertexAlpha(ctx); }
DECOMP_FUNC(00317350) { decomp::exact::UIQuad_SetVertexColor(ctx); }
DECOMP_FUNC(0031A390) { decomp::exact::SpecialConceptMenu_StepPage(ctx); }
DECOMP_FUNC(00337460) { decomp::exact::UIPicture_SetTransform(ctx); }
DECOMP_FUNC(00338710) { decomp::exact::FE_ProfileSelect(ctx); }
