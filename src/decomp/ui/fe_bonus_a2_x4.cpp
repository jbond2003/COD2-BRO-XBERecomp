// ui/fe_bonus: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// BonusVehiclesMenu_RestoreSelection (0031C830)
// the bonus vehicles shown again: the first item selected, the page (+0x70) 1, no picture, the category label
// (FE_BonusVehicleCategoryLabel, the menu in esi) and the picture loaded, the selection restored
void BonusVehiclesMenu_RestoreSelection(X86Context& c) {
    Push(c, c.esi);  // 0031C830 push esi
    c.esi = c.ecx;  // 0031C831 mov esi, ecx
    c.eax = R32(c.esi);  // 0031C833 mov eax, [esi]
    Push(c, 0x1u);  // 0031C835 push 0x01
    Push(c, 0x0u);  // 0031C837 push 0x00
    W16(c.esi + 0x22u, uint16_t(0x0u));  // 0031C839 mov word ptr [esi+0x22], 0x00
    CallAt(c, R32(c.eax + 0x88u), 0x0031C845);  // 0031C83F call [eax+0x88]
    W32(c.esi + 0x70u, 0x1u);  // 0031C845 mov dword ptr [esi+0x70], 0x01
    W8(c.esi + 0x88u, uint8_t(0x0u));  // 0031C84C mov byte ptr [esi+0x88], 0x00
    CallAt(c, 0x0031C5D0, 0x0031C858);  // 0031C853 call 0x0031C5D0
    c.eax = c.esi;  // 0031C858 mov eax, esi
    CallAt(c, 0x0031BF70, 0x0031C85F);  // 0031C85A call 0x0031BF70
    c.ecx = c.esi;  // 0031C85F mov ecx, esi
    c.esi = Pop(c);  // 0031C861 pop esi
    return Jump(c, 0x00314B20);  // 0031C862 jmp 0x00314B20
}

// BonusWeaponsMenu_RestoreSelection (0031D570)
// the bonus weapons shown again: the first item selected, the page (+0x84) 1, no picture, the category labels
// (FE_BonusWeaponCategoryLabel) and the picture loaded, the selection restored
void BonusWeaponsMenu_RestoreSelection(X86Context& c) {
    Push(c, c.esi);  // 0031D570 push esi
    c.esi = c.ecx;  // 0031D571 mov esi, ecx
    c.eax = R32(c.esi);  // 0031D573 mov eax, [esi]
    Push(c, 0x1u);  // 0031D575 push 0x01
    Push(c, 0x0u);  // 0031D577 push 0x00
    W16(c.esi + 0x22u, uint16_t(0x0u));  // 0031D579 mov word ptr [esi+0x22], 0x00
    CallAt(c, R32(c.eax + 0x88u), 0x0031D585);  // 0031D57F call [eax+0x88]
    c.eax = c.esi;  // 0031D585 mov eax, esi
    W32(c.esi + 0x84u, 0x1u);  // 0031D587 mov dword ptr [esi+0x84], 0x01
    W8(c.esi + 0xACu, uint8_t(0x0u));  // 0031D591 mov byte ptr [esi+0xAC], 0x00
    CallAt(c, 0x0031D250, 0x0031D59D);  // 0031D598 call 0x0031D250
    c.eax = c.esi;  // 0031D59D mov eax, esi
    CallAt(c, 0x0031CD50, 0x0031D5A4);  // 0031D59F call 0x0031CD50
    c.ecx = c.esi;  // 0031D5A4 mov ecx, esi
    c.esi = Pop(c);  // 0031D5A6 pop esi
    return Jump(c, 0x00314B20);  // 0031D5A7 jmp 0x00314B20
}

// BonusCharactersMenu_Draw (0031D820)
// the bonus characters: the panel, the objects +0x38, +0x68, +0x6c, +0x70, the quad +0x80 listed, the items
void BonusCharactersMenu_Draw(X86Context& c) {
    Push(c, c.esi);  // 0031D820 push esi
    Push(c, c.edi);  // 0031D821 push edi
    c.edi = c.ecx;  // 0031D822 mov edi, ecx
    c.esi = R32(c.edi + 0x34u);  // 0031D824 mov esi, [edi+0x34]
    if (c.esi != 0) {  // 0031D829 jz 0x0031D830
        CallAt(c, 0x00310010, 0x0031D830);  // 0031D82B call 0x00310010
    }
    c.eax = R32(c.edi + 0x38u);  // 0031D830 mov eax, [edi+0x38]
    if (c.eax != 0) {  // 0031D835 jz 0x0031D83E
        c.ecx = c.eax;  // 0031D837 mov ecx, eax
        c.eax = R32(c.ecx);  // 0031D839 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x3Cu), 0x0031D83E);  // 0031D83B call [eax+0x3C]
    }
    c.eax = R32(c.edi + 0x68u);  // 0031D83E mov eax, [edi+0x68]
    if (c.eax != 0) {  // 0031D843 jz 0x0031D84C
        c.ecx = c.eax;  // 0031D845 mov ecx, eax
        c.edx = R32(c.ecx);  // 0031D847 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x3Cu), 0x0031D84C);  // 0031D849 call [edx+0x3C]
    }
    c.eax = R32(c.edi + 0x6Cu);  // 0031D84C mov eax, [edi+0x6C]
    if (c.eax != 0) {  // 0031D851 jz 0x0031D85A
        c.ecx = c.eax;  // 0031D853 mov ecx, eax
        c.eax = R32(c.ecx);  // 0031D855 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x3Cu), 0x0031D85A);  // 0031D857 call [eax+0x3C]
    }
    c.eax = R32(c.edi + 0x70u);  // 0031D85A mov eax, [edi+0x70]
    if (c.eax != 0) {  // 0031D85F jz 0x0031D868
        c.ecx = c.eax;  // 0031D861 mov ecx, eax
        c.edx = R32(c.ecx);  // 0031D863 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x3Cu), 0x0031D868);  // 0031D865 call [edx+0x3C]
    }
    c.eax = c.edi + 0x80u;  // 0031D868 lea eax, [edi+0x80]
    Push(c, c.eax);  // 0031D86E push eax
    CallAt(c, 0x0005E270, 0x0031D874);  // 0031D86F call 0x0005E270
    c.esp = c.esp + 0x4u;  // 0031D874 add esp, 0x04
    c.ecx = c.edi;  // 0031D877 mov ecx, edi
    c.edi = Pop(c);  // 0031D879 pop edi
    c.esi = Pop(c);  // 0031D87A pop esi
    return Jump(c, 0x00314C30);  // 0031D87B jmp 0x00314C30
}

// BonusCharactersMenu_RestoreSelection (0031D980)
// the bonus characters shown again: no picture (file -1, buffer and page 0), the first item selected, at least one
// character counted as seen, the labels (0x31d880) and the picture loaded, the selection restored
void BonusCharactersMenu_RestoreSelection(X86Context& c) {
    Push(c, c.esi);  // 0031D980 push esi
    c.esi = c.ecx;  // 0031D981 mov esi, ecx
    c.edx = R32(c.esi);  // 0031D983 mov edx, [esi]
    c.eax = 0u;  // 0031D985 xor eax, eax
    Push(c, 0x1u);  // 0031D987 push 0x01
    Push(c, c.eax);  // 0031D989 push eax
    W32(c.esi + 0x74u, 0xFFFFFFFFu);  // 0031D98A mov dword ptr [esi+0x74], 0xFFFFFFFF
    W32(c.esi + 0x78u, c.eax);  // 0031D991 mov [esi+0x78], eax
    W32(c.esi + 0x7Cu, c.eax);  // 0031D994 mov [esi+0x7C], eax
    W16(c.esi + 0x22u, uint16_t((c.eax & 0xFFFF)));  // 0031D997 mov word ptr [esi+0x22], ax
    CallAt(c, R32(c.edx + 0x88u), 0x0031D9A1);  // 0031D99B call [edx+0x88]
    if (int32_t(R32(0x8DCED0u)) < int32_t(0x1u)) {  // 0031D9A8 jnl 0x0031D9B4
        W32(0x8DCED0u, 0x1u);  // 0031D9AA mov dword ptr [0x008DCED0], 0x01
    }
    c.eax = c.esi;  // 0031D9B4 mov eax, esi
    CallAt(c, 0x0031D880, 0x0031D9BB);  // 0031D9B6 call 0x0031D880
    c.eax = c.esi;  // 0031D9BB mov eax, esi
    CallAt(c, 0x0031D5B0, 0x0031D9C2);  // 0031D9BD call 0x0031D5B0
    c.ecx = c.esi;  // 0031D9C2 mov ecx, esi
    c.esi = Pop(c);  // 0031D9C4 pop esi
    return Jump(c, 0x00314B20);  // 0031D9C5 jmp 0x00314B20
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0031C830) { decomp::exact::BonusVehiclesMenu_RestoreSelection(ctx); }
DECOMP_FUNC(0031D570) { decomp::exact::BonusWeaponsMenu_RestoreSelection(ctx); }
DECOMP_FUNC(0031D820) { decomp::exact::BonusCharactersMenu_Draw(ctx); }
DECOMP_FUNC(0031D980) { decomp::exact::BonusCharactersMenu_RestoreSelection(ctx); }
