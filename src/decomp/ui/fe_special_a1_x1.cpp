// ui/fe_special: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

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

// SinglePlayerMenu_Dtor (000125B0)
// panel +0x38, child +0x34
void SinglePlayerMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 000125B0 push esi
    c.esi = c.eax;  // 000125B1 mov esi, eax
    Push(c, c.edi);  // 000125B3 push edi
    c.edi = R32(c.esi + 0x38u);  // 000125B4 mov edi, [esi+0x38]
    ua = c.edi;
    W32(c.esi, 0x829410u);  // 000125B9 mov dword ptr [esi], 0x829410
    if (ua != 0) {  // 000125BF jz 0x000125FD
        c.eax = c.edi;  // 000125C1 mov eax, edi
        CallAt(c, 0x00316620, 0x000125C8);  // 000125C3 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 000125C8 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 000125CD jz 0x000125DF
            Push(c, c.eax);  // 000125CF push eax
            CallAt(c, 0x000939B0, 0x000125D5);  // 000125D0 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 000125D5 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 000125D8 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 000125DF mov eax, [edi]
        if (c.eax != 0) {  // 000125E3 jz 0x000125F4
            Push(c, c.eax);  // 000125E5 push eax
            CallAt(c, 0x000939B0, 0x000125EB);  // 000125E6 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 000125EB add esp, 0x04
            W32(c.edi, 0x0u);  // 000125EE mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 000125F4 push edi
        CallAt(c, 0x000428D0, 0x000125FA);  // 000125F5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000125FA add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x34u);  // 000125FD mov ecx, [esi+0x34]
    if (c.ecx != 0) {  // 00012602 jz 0x0001260A
        c.eax = R32(c.ecx);  // 00012604 mov eax, [ecx]
        Push(c, 0x1u);  // 00012606 push 0x01
        CallAt(c, R32(c.eax), 0x0001260A);  // 00012608 call [eax]
    }
    W32(c.esi, 0x82A628u);  // 0001260A mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00012615);  // 00012610 call 0x0032EA00
    c.edi = Pop(c);  // 00012615 pop edi
    c.esi = Pop(c);  // 00012616 pop esi
    return Ret(c);  // 00012617 ret
}

// SinglePlayerMenu_Dtor_00012620 (00012620)
// panel +0x38, child +0x34
void SinglePlayerMenu_Dtor_00012620(X86Context& c) {
    Push(c, c.esi);  // 00012620 push esi
    c.esi = c.ecx;  // 00012621 mov esi, ecx
    c.eax = c.esi;  // 00012623 mov eax, esi
    CallAt(c, 0x000125B0, 0x0001262A);  // 00012625 call 0x000125B0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001262F jz 0x0001263A
        Push(c, c.esi);  // 00012631 push esi
        CallAt(c, 0x000428D0, 0x00012637);  // 00012632 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012637 add esp, 0x04
    }
    c.eax = c.esi;  // 0001263A mov eax, esi
    c.esi = Pop(c);  // 0001263C pop esi
    return Ret(c, 0x4);  // 0001263D ret 0x04
}

// DifficultyMenu_Dtor (00012EA0)
// panel +0x34, child +0x38
void DifficultyMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00012EA0 push esi
    c.esi = c.eax;  // 00012EA1 mov esi, eax
    Push(c, c.edi);  // 00012EA3 push edi
    c.edi = R32(c.esi + 0x34u);  // 00012EA4 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x828C50u);  // 00012EA9 mov dword ptr [esi], 0x828C50
    if (ua != 0) {  // 00012EAF jz 0x00012EED
        c.eax = c.edi;  // 00012EB1 mov eax, edi
        CallAt(c, 0x00316620, 0x00012EB8);  // 00012EB3 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00012EB8 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 00012EBD jz 0x00012ECF
            Push(c, c.eax);  // 00012EBF push eax
            CallAt(c, 0x000939B0, 0x00012EC5);  // 00012EC0 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012EC5 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00012EC8 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 00012ECF mov eax, [edi]
        if (c.eax != 0) {  // 00012ED3 jz 0x00012EE4
            Push(c, c.eax);  // 00012ED5 push eax
            CallAt(c, 0x000939B0, 0x00012EDB);  // 00012ED6 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012EDB add esp, 0x04
            W32(c.edi, 0x0u);  // 00012EDE mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00012EE4 push edi
        CallAt(c, 0x000428D0, 0x00012EEA);  // 00012EE5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012EEA add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x38u);  // 00012EED mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 00012EF2 jz 0x00012EFA
        c.eax = R32(c.ecx);  // 00012EF4 mov eax, [ecx]
        Push(c, 0x1u);  // 00012EF6 push 0x01
        CallAt(c, R32(c.eax), 0x00012EFA);  // 00012EF8 call [eax]
    }
    W32(c.esi, 0x82A628u);  // 00012EFA mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00012F05);  // 00012F00 call 0x0032EA00
    c.edi = Pop(c);  // 00012F05 pop edi
    c.esi = Pop(c);  // 00012F06 pop esi
    return Ret(c);  // 00012F07 ret
}

// SpecialConceptMenu_RestoreSelection (0031A8C0)
// the special concept art shown again: the first item selected at page 1, no picture, the category texts
// (FE_BonusArtCategoryLabel, the menu in esi) and the picture loaded, the selection restored
void SpecialConceptMenu_RestoreSelection(X86Context& c) {
    Push(c, c.esi);  // 0031A8C0 push esi
    c.esi = c.ecx;  // 0031A8C1 mov esi, ecx
    c.eax = R32(c.esi);  // 0031A8C3 mov eax, [esi]
    Push(c, 0x1u);  // 0031A8C5 push 0x01
    Push(c, 0x0u);  // 0031A8C7 push 0x00
    W16(c.esi + 0x22u, uint16_t(0x0u));  // 0031A8C9 mov word ptr [esi+0x22], 0x00
    W32(c.esi + 0x130u, 0x1u);  // 0031A8CF mov dword ptr [esi+0x130], 0x01
    CallAt(c, R32(c.eax + 0x88u), 0x0031A8DF);  // 0031A8D9 call [eax+0x88]
    W8(c.esi + 0x40u, uint8_t(0x0u));  // 0031A8DF mov byte ptr [esi+0x40], 0x00
    CallAt(c, 0x0030C070, 0x0031A8E8);  // 0031A8E3 call 0x0030C070
    c.eax = c.esi;  // 0031A8E8 mov eax, esi
    CallAt(c, 0x0031A490, 0x0031A8EF);  // 0031A8EA call 0x0031A490
    c.ecx = c.esi;  // 0031A8EF mov ecx, esi
    c.esi = Pop(c);  // 0031A8F1 pop esi
    return Jump(c, 0x00314B20);  // 0031A8F2 jmp 0x00314B20
}

// ChapterMenu_OnRight (0031AE10)
// right: the intro steps 6, 7, 9 and 11 advance, the last item 13 (UIGridMenu_MoveRight)
void ChapterMenu_OnRight(X86Context& c) {
    Push(c, c.esi);  // 0031AE10 push esi
    c.esi = c.ecx;  // 0031AE11 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1B0u)));  // 0031AE13 mov al, byte ptr [esi+0x1B0]
    if ((c.eax & 0xFF) == 0) goto loc_0031AE3E;  // 0031AE1B jz 0x0031AE3E
    c.eax = R32(c.esi + 0x1B4u);  // 0031AE1D mov eax, [esi+0x1B4]
    if (c.eax == 0x6u) goto loc_0031AE37;  // 0031AE26 jz 0x0031AE37
    if (c.eax == 0x7u) goto loc_0031AE37;  // 0031AE2B jz 0x0031AE37
    if (c.eax == 0x9u) goto loc_0031AE37;  // 0031AE30 jz 0x0031AE37
    if (c.eax != 0xBu) goto loc_0031AE3E;  // 0031AE35 jnz 0x0031AE3E
loc_0031AE37:
    c.eax = c.eax + 1u;  // 0031AE37 inc eax
    W32(c.esi + 0x1B4u, c.eax);  // 0031AE38 mov [esi+0x1B4], eax
loc_0031AE3E:
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x22u)));  // 0031AE3E mov ax, word ptr [esi+0x22]
    if ((c.eax & 0xFFFF) != 0xDu) {  // 0031AE46 jz 0x0031AE8A
        Push(c, c.edi);  // 0031AE48 push edi
        c.ecx = c.esi;  // 0031AE49 mov ecx, esi
        c.edi = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0031AE4B movsx edi, ax
        CallAt(c, 0x003148B0, 0x0031AE53);  // 0031AE4E call 0x003148B0
        c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031AE53 movsx eax, word ptr [esi+0x22]
        if (c.eax != c.edi) {  // 0031AE59 jz 0x0031AE89
            W32(c.esi + 0x190u, c.eax);  // 0031AE5B mov [esi+0x190], eax
            W32(c.esi + 0x194u, c.edi);  // 0031AE61 mov [esi+0x194], edi
            W8(c.esi + 0x1A8u, uint8_t(0x1u));  // 0031AE67 mov byte ptr [esi+0x1A8], 0x01
            c.eax = R32(c.esi + c.eax * 4 + 0x74u);  // 0031AE6E mov eax, [esi+eax*4+0x74]
            c.edx = R32(c.eax);  // 0031AE72 mov edx, [eax]
            c.ecx = c.eax;  // 0031AE74 mov ecx, eax
            CallAt(c, R32(c.edx + 0x9Cu), 0x0031AE7C);  // 0031AE76 call [edx+0x9C]
            FstpF(c, c.esi + 0x198u);  // 0031AE7C fstp [esi+0x198]
            c.eax = R32(c.esi);  // 0031AE82 mov eax, [esi]
            c.ecx = c.esi;  // 0031AE84 mov ecx, esi
            CallAt(c, R32(c.eax + 0x10u), 0x0031AE89);  // 0031AE86 call [eax+0x10]
        }
        c.edi = Pop(c);  // 0031AE89 pop edi
    }
    c.esi = Pop(c);  // 0031AE8A pop esi
    return Ret(c, 0x4);  // 0031AE8B ret 0x04
}

// ChapterMenu_OnLeft (0031AE90)
// left: the intro steps 4 and 5 advance, the first item 0 (UIGridMenu_MoveLeft)
void ChapterMenu_OnLeft(X86Context& c) {
    Push(c, c.esi);  // 0031AE90 push esi
    c.esi = c.ecx;  // 0031AE91 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1B0u)));  // 0031AE93 mov al, byte ptr [esi+0x1B0]
    if ((c.eax & 0xFF) == 0) goto loc_0031AEB4;  // 0031AE9B jz 0x0031AEB4
    c.eax = R32(c.esi + 0x1B4u);  // 0031AE9D mov eax, [esi+0x1B4]
    if (c.eax != 0x4u) {  // 0031AEA6 jz 0x0031AEAD
        if (c.eax != 0x5u) goto loc_0031AEB4;  // 0031AEAB jnz 0x0031AEB4
    }
    c.eax = c.eax + 1u;  // 0031AEAD inc eax
    W32(c.esi + 0x1B4u, c.eax);  // 0031AEAE mov [esi+0x1B4], eax
loc_0031AEB4:
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x22u)));  // 0031AEB4 mov ax, word ptr [esi+0x22]
    if ((c.eax & 0xFFFF) != 0) {  // 0031AEBB jz 0x0031AEFF
        Push(c, c.edi);  // 0031AEBD push edi
        c.ecx = c.esi;  // 0031AEBE mov ecx, esi
        c.edi = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0031AEC0 movsx edi, ax
        CallAt(c, 0x00314920, 0x0031AEC8);  // 0031AEC3 call 0x00314920
        c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031AEC8 movsx eax, word ptr [esi+0x22]
        if (c.eax != c.edi) {  // 0031AECE jz 0x0031AEFE
            W32(c.esi + 0x190u, c.eax);  // 0031AED0 mov [esi+0x190], eax
            W32(c.esi + 0x194u, c.edi);  // 0031AED6 mov [esi+0x194], edi
            W8(c.esi + 0x1A8u, uint8_t(0x1u));  // 0031AEDC mov byte ptr [esi+0x1A8], 0x01
            c.eax = R32(c.esi + c.eax * 4 + 0x74u);  // 0031AEE3 mov eax, [esi+eax*4+0x74]
            c.edx = R32(c.eax);  // 0031AEE7 mov edx, [eax]
            c.ecx = c.eax;  // 0031AEE9 mov ecx, eax
            CallAt(c, R32(c.edx + 0x9Cu), 0x0031AEF1);  // 0031AEEB call [edx+0x9C]
            FstpF(c, c.esi + 0x198u);  // 0031AEF1 fstp [esi+0x198]
            c.eax = R32(c.esi);  // 0031AEF7 mov eax, [esi]
            c.ecx = c.esi;  // 0031AEF9 mov ecx, esi
            CallAt(c, R32(c.eax + 0x10u), 0x0031AEFE);  // 0031AEFB call [eax+0x10]
        }
        c.edi = Pop(c);  // 0031AEFE pop edi
    }
    c.esi = Pop(c);  // 0031AEFF pop esi
    return Ret(c, 0x4);  // 0031AF00 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000125B0) { decomp::exact::SinglePlayerMenu_Dtor(ctx); }
DECOMP_FUNC(00012620) { decomp::exact::SinglePlayerMenu_Dtor_00012620(ctx); }
DECOMP_FUNC(00012EA0) { decomp::exact::DifficultyMenu_Dtor(ctx); }
DECOMP_FUNC(0031A8C0) { decomp::exact::SpecialConceptMenu_RestoreSelection(ctx); }
DECOMP_FUNC(0031AE10) { decomp::exact::ChapterMenu_OnRight(ctx); }
DECOMP_FUNC(0031AE90) { decomp::exact::ChapterMenu_OnLeft(ctx); }
