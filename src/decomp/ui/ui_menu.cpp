// ui / ui_menu: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"
#include <utility>
#include <cmath>

// ---- from cl_draw.cpp ----
// The client's small screen draws, decompiled: a console character, the loading icon, the front end's pillarbox
// bars, and the console's typed characters filtered.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A front-end quad is a 0x64-byte record on the stack: set up (0x5ddb0), placed (0x5ded0: x0, y0, x1, y1), given a
// texture (0x5de20), colour (0x5deb0), alpha (0x5df20) or blend mode (0x5de40), then drawn (0x5e270).
namespace decomp {
namespace {

constexpr uint32_t kQuadInit = 0x0005DDB0;
constexpr uint32_t kQuadRect = 0x0005DED0;
constexpr uint32_t kQuadColor = 0x0005DEB0;
constexpr uint32_t kQuadAlpha = 0x0005DF20;
constexpr uint32_t kQuadDraw = 0x0005E270;

}  // namespace
}  // namespace

// the menu on the stack (ret 4)
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// st(i) of the x87 stack
[[maybe_unused]] static inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
[[maybe_unused]] static inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// UI_DrawPillarboxBars (a menu on the stack, ret 4): two black bars, 0 to 80 and 560 to 640, the full height, their
// alpha the menu's picture's (+0xc, vtable +0x28, on the x87 stack) less 100
static void UI_DrawPillarboxBars(X86Context& c) {
    c.eax = c.esp - 0x64u;  // 00310E10 lea eax, [esp-0x64]
    c.esp = c.esp - 0x64u;  // 00310E14 sub esp, 0x64
    Push(c, c.eax);  // 00310E17 push eax
    CallAt(c, 0x0005DDB0, 0x00310E1D);  // 00310E18 call 0x0005DDB0
    c.ecx = R32(c.esp + 0x6Cu);  // 00310E1D mov ecx, [esp+0x6C]
    c.ecx = R32(c.ecx + 0xCu);  // 00310E21 mov ecx, [ecx+0x0C]
    c.edx = R32(c.ecx);  // 00310E24 mov edx, [ecx]
    c.esp = c.esp + 0x4u;  // 00310E26 add esp, 0x04
    CallAt(c, R32(c.edx + 0x28u), 0x00310E2C);  // 00310E29 call [edx+0x28]
    { uint32_t ea = (uint32_t)(0x83EB90u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00310E2C fsub [0x0083EB90]
    Push(c, c.ecx);  // 00310E32 push ecx
    c.eax = c.esp + 0x4u;  // 00310E33 lea eax, [esp+0x04]
    FstpF(c, c.esp);  // 00310E37 fstp [esp]
    Push(c, c.eax);  // 00310E3A push eax
    CallAt(c, 0x0005DF20, 0x00310E40);  // 00310E3B call 0x0005DF20
    Push(c, 0x43F00000u);  // 00310E40 push 0x43F00000
    Push(c, 0x42A00000u);  // 00310E45 push 0x42A00000
    Push(c, 0x0u);  // 00310E4A push 0x00
    c.ecx = c.esp + 0x14u;  // 00310E4C lea ecx, [esp+0x14]
    Push(c, 0x0u);  // 00310E50 push 0x00
    Push(c, c.ecx);  // 00310E52 push ecx
    CallAt(c, 0x0005DED0, 0x00310E58);  // 00310E53 call 0x0005DED0
    c.edx = c.esp + 0x1Cu;  // 00310E58 lea edx, [esp+0x1C]
    Push(c, 0xFF000000u);  // 00310E5C push 0xFF000000
    Push(c, c.edx);  // 00310E61 push edx
    CallAt(c, 0x0005DEB0, 0x00310E67);  // 00310E62 call 0x0005DEB0
    c.eax = c.esp + 0x24u;  // 00310E67 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00310E6B push eax
    CallAt(c, 0x0005E270, 0x00310E71);  // 00310E6C call 0x0005E270
    Push(c, 0x43F00000u);  // 00310E71 push 0x43F00000
    Push(c, 0x44200000u);  // 00310E76 push 0x44200000
    Push(c, 0x0u);  // 00310E7B push 0x00
    c.ecx = c.esp + 0x34u;  // 00310E7D lea ecx, [esp+0x34]
    Push(c, 0x440C0000u);  // 00310E81 push 0x440C0000
    Push(c, c.ecx);  // 00310E86 push ecx
    CallAt(c, 0x0005DED0, 0x00310E8C);  // 00310E87 call 0x0005DED0
    c.edx = c.esp + 0x3Cu;  // 00310E8C lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00310E90 push edx
    CallAt(c, 0x0005E270, 0x00310E96);  // 00310E91 call 0x0005E270
    c.esp = c.esp + 0x40u;  // 00310E96 add esp, 0x40
    c.esp = c.esp + 0x64u;  // 00310E99 add esp, 0x64
    return Ret(c, 0x4);  // 00310E9C ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00310E10) { decomp::exact::UI_DrawPillarboxBars(ctx); }

// ---- from eng_small3.cpp ----
// Small engine and game functions (a1, third batch): float helpers through the engine's function table, animation
// names, entity weapons and UI text tokens.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// UI_TranslateButtonToken: a '~' token of the text at edi turned into a button image: each known token name (pairs from 0x82d7b4 down) tried with 0x30f9b0 until one matches, its value returned (0 for text not starting with '~')
void UI_TranslateButtonToken(X86Context& c) {
    Push(c, c.ecx);  // 00315620 push ecx
    if (uint32_t(R8(c.edi)) != 0x7Eu) {  // 00315624 jz 0x0031562A
        c.eax = 0u;  // 00315626 xor eax, eax
        c.ecx = Pop(c);  // 00315628 pop ecx
        return Ret(c);  // 00315629 ret
    }
    c.eax = c.esp;  // 0031562A lea eax, [esp]
    Push(c, c.eax);  // 0031562D push eax
    Push(c, 0x82D7BCu);  // 0031562E push 0x82D7BC
    Push(c, c.esi);  // 00315633 push esi
    c.eax = 0x82D7B4u;  // 00315634 mov eax, 0x82D7B4
    c.ecx = c.edi;  // 00315639 mov ecx, edi
    W32(c.esi, 0x82DFEBu);  // 0031563B mov dword ptr [esi], 0x82DFEB
    CallAt(c, 0x0030F9B0, 0x00315646);  // 00315641 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315646 add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_00315652;  // 0031564B jz 0x00315652
loc_0031564D:
    c.eax = R32(c.esp);  // 0031564D mov eax, [esp]
    c.ecx = Pop(c);  // 00315650 pop ecx
    return Ret(c);  // 00315651 ret
loc_00315652:
    c.ecx = c.esp;  // 00315652 lea ecx, [esp]
    Push(c, c.ecx);  // 00315655 push ecx
    Push(c, 0x82D7B0u);  // 00315656 push 0x82D7B0
    Push(c, c.esi);  // 0031565B push esi
    c.eax = 0x82D7A8u;  // 0031565C mov eax, 0x82D7A8
    c.ecx = c.edi;  // 00315661 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315668);  // 00315663 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315668 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 0031566D jnz 0x0031564D
    c.edx = c.esp;  // 0031566F lea edx, [esp]
    Push(c, c.edx);  // 00315672 push edx
    Push(c, 0x82D7A4u);  // 00315673 push 0x82D7A4
    Push(c, c.esi);  // 00315678 push esi
    c.eax = 0x82D79Cu;  // 00315679 mov eax, 0x82D79C
    c.ecx = c.edi;  // 0031567E mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315685);  // 00315680 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315685 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 0031568A jnz 0x0031564D
    c.eax = c.esp;  // 0031568C lea eax, [esp]
    Push(c, c.eax);  // 0031568F push eax
    Push(c, 0x82D798u);  // 00315690 push 0x82D798
    Push(c, c.esi);  // 00315695 push esi
    c.eax = 0x82D78Cu;  // 00315696 mov eax, 0x82D78C
    c.ecx = c.edi;  // 0031569B mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x003156A2);  // 0031569D call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 003156A2 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 003156A7 jnz 0x0031564D
    c.ecx = c.esp;  // 003156A9 lea ecx, [esp]
    Push(c, c.ecx);  // 003156AC push ecx
    Push(c, 0x82D788u);  // 003156AD push 0x82D788
    Push(c, c.esi);  // 003156B2 push esi
    c.eax = 0x82D780u;  // 003156B3 mov eax, 0x82D780
    c.ecx = c.edi;  // 003156B8 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x003156BF);  // 003156BA call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 003156BF add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 003156C4 jnz 0x0031564D
    c.edx = c.esp;  // 003156C6 lea edx, [esp]
    Push(c, c.edx);  // 003156C9 push edx
    Push(c, 0x82D788u);  // 003156CA push 0x82D788
    Push(c, c.esi);  // 003156CF push esi
    c.eax = 0x82D77Cu;  // 003156D0 mov eax, 0x82D77C
    c.ecx = c.edi;  // 003156D5 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x003156DC);  // 003156D7 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 003156DC add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 003156E1 jnz 0x0031564D
    c.eax = c.esp;  // 003156E7 lea eax, [esp]
    Push(c, c.eax);  // 003156EA push eax
    Push(c, 0x82D778u);  // 003156EB push 0x82D778
    Push(c, c.esi);  // 003156F0 push esi
    c.eax = 0x82D774u;  // 003156F1 mov eax, 0x82D774
    c.ecx = c.edi;  // 003156F6 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x003156FD);  // 003156F8 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 003156FD add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 00315702 jnz 0x0031564D
    c.ecx = c.esp;  // 00315708 lea ecx, [esp]
    Push(c, c.ecx);  // 0031570B push ecx
    Push(c, 0x82D7B0u);  // 0031570C push 0x82D7B0
    Push(c, c.esi);  // 00315711 push esi
    c.eax = 0x82D768u;  // 00315712 mov eax, 0x82D768
    c.ecx = c.edi;  // 00315717 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x0031571E);  // 00315719 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 0031571E add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 00315723 jnz 0x0031564D
    c.edx = c.esp;  // 00315729 lea edx, [esp]
    Push(c, c.edx);  // 0031572C push edx
    Push(c, 0x82D764u);  // 0031572D push 0x82D764
    Push(c, c.esi);  // 00315732 push esi
    c.eax = 0x82D760u;  // 00315733 mov eax, 0x82D760
    c.ecx = c.edi;  // 00315738 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x0031573F);  // 0031573A call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 0031573F add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 00315744 jnz 0x0031564D
    c.eax = c.esp;  // 0031574A lea eax, [esp]
    Push(c, c.eax);  // 0031574D push eax
    Push(c, 0x82D75Cu);  // 0031574E push 0x82D75C
    Push(c, c.esi);  // 00315753 push esi
    c.eax = 0x82D758u;  // 00315754 mov eax, 0x82D758
    c.ecx = c.edi;  // 00315759 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315760);  // 0031575B call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315760 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 00315765 jnz 0x0031564D
    c.ecx = c.esp;  // 0031576B lea ecx, [esp]
    Push(c, c.ecx);  // 0031576E push ecx
    Push(c, 0x82D754u);  // 0031576F push 0x82D754
    Push(c, c.esi);  // 00315774 push esi
    c.eax = 0x82D74Cu;  // 00315775 mov eax, 0x82D74C
    c.ecx = c.edi;  // 0031577A mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315781);  // 0031577C call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315781 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 00315786 jnz 0x0031564D
    c.edx = c.esp;  // 0031578C lea edx, [esp]
    Push(c, c.edx);  // 0031578F push edx
    Push(c, 0x82D748u);  // 00315790 push 0x82D748
    Push(c, c.esi);  // 00315795 push esi
    c.eax = 0x82D740u;  // 00315796 mov eax, 0x82D740
    c.ecx = c.edi;  // 0031579B mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x003157A2);  // 0031579D call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 003157A2 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 003157A7 jnz 0x0031564D
    c.eax = c.esp;  // 003157AD lea eax, [esp]
    Push(c, c.eax);  // 003157B0 push eax
    Push(c, 0x82D73Cu);  // 003157B1 push 0x82D73C
    Push(c, c.esi);  // 003157B6 push esi
    c.eax = 0x82D730u;  // 003157B7 mov eax, 0x82D730
    c.ecx = c.edi;  // 003157BC mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x003157C3);  // 003157BE call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 003157C3 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 003157C8 jnz 0x0031564D
    c.ecx = c.esp;  // 003157CE lea ecx, [esp]
    Push(c, c.ecx);  // 003157D1 push ecx
    Push(c, 0x82D72Cu);  // 003157D2 push 0x82D72C
    Push(c, c.esi);  // 003157D7 push esi
    c.eax = 0x82D724u;  // 003157D8 mov eax, 0x82D724
    c.ecx = c.edi;  // 003157DD mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x003157E4);  // 003157DF call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 003157E4 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 003157E9 jnz 0x0031564D
    c.edx = c.esp;  // 003157EF lea edx, [esp]
    Push(c, c.edx);  // 003157F2 push edx
    Push(c, 0x82D720u);  // 003157F3 push 0x82D720
    Push(c, c.esi);  // 003157F8 push esi
    c.eax = 0x82D718u;  // 003157F9 mov eax, 0x82D718
    c.ecx = c.edi;  // 003157FE mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315805);  // 00315800 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315805 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 0031580A jnz 0x0031564D
    c.eax = c.esp;  // 00315810 lea eax, [esp]
    Push(c, c.eax);  // 00315813 push eax
    Push(c, 0x82E058u);  // 00315814 push 0x82E058
    Push(c, c.esi);  // 00315819 push esi
    c.eax = 0x82D710u;  // 0031581A mov eax, 0x82D710
    c.ecx = c.edi;  // 0031581F mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315826);  // 00315821 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315826 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 0031582B jnz 0x0031564D
    c.ecx = c.esp;  // 00315831 lea ecx, [esp]
    Push(c, c.ecx);  // 00315834 push ecx
    Push(c, 0x82D70Cu);  // 00315835 push 0x82D70C
    Push(c, c.esi);  // 0031583A push esi
    c.eax = 0x82D704u;  // 0031583B mov eax, 0x82D704
    c.ecx = c.edi;  // 00315840 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315847);  // 00315842 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315847 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 0031584C jnz 0x0031564D
    c.edx = c.esp;  // 00315852 lea edx, [esp]
    Push(c, c.edx);  // 00315855 push edx
    Push(c, 0x82D700u);  // 00315856 push 0x82D700
    Push(c, c.esi);  // 0031585B push esi
    c.eax = 0x82D6F4u;  // 0031585C mov eax, 0x82D6F4
    c.ecx = c.edi;  // 00315861 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315868);  // 00315863 call 0x0030F9B0
    c.esp = c.esp + 0xCu;  // 00315868 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0031564D;  // 0031586D jnz 0x0031564D
    c.eax = c.esp;  // 00315873 lea eax, [esp]
    Push(c, c.eax);  // 00315876 push eax
    Push(c, 0x82E098u);  // 00315877 push 0x82E098
    Push(c, c.esi);  // 0031587C push esi
    c.eax = 0x82D6E8u;  // 0031587D mov eax, 0x82D6E8
    c.ecx = c.edi;  // 00315882 mov ecx, edi
    CallAt(c, 0x0030F9B0, 0x00315889);  // 00315884 call 0x0030F9B0
    c.ecx = R32(c.esp + 0xCu);  // 00315889 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 0031588D add esp, 0x0C
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 00315890 neg al
    c.eax = ((c.eax & 0xFFu) != 0u) ? 0xFFFFFFFFu : 0u;  // 00315892 sbb eax, eax (the carry of 00315890 neg al)
    c.eax = c.eax & c.ecx;  // 00315894 and eax, ecx
    c.ecx = Pop(c);  // 00315896 pop ecx
    return Ret(c);  // 00315897 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00315620) { UI_TranslateButtonToken(ctx); }

// ---- from fe.cpp ----
// The front end's small helpers, decompiled: play times split and formatted for the save screens, a button token
// matched in a text, a mesh list scaled for the screen's aspect, a panel's two triangles joined into a quad, the
// chapter table's start values, a quad placed and scaled about its center and a picture's bounds.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

uint32_t Low8(uint32_t reg, uint8_t v) { return (reg & ~0xFFu) | v; }

// UI_MatchButtonToken: whether text starts with token (eax), an upper case letter of the text matching its lower
// case in the token: then *value_out = value and *length_out = the token's length. al the answer over the length in
// eax; ecx and edx as the game's compare leaves them
void UI_MatchButtonToken(uint32_t token, uint32_t text, uint32_t value_out, uint32_t value, uint32_t length_out) {
    X86Context& c = *t_ctx;
    uint32_t length = 0;
    while (kernel::G<uint8_t>(token + length) != 0) length++;
    uint32_t ecx = text, edx = token + 1;
    for (uint32_t i = 0; int32_t(i) < int32_t(length); i++) {
        const uint8_t a = kernel::G<uint8_t>(text + i);
        const uint8_t b = kernel::G<uint8_t>(token + i);
        ecx = Low8(ecx, a);
        edx = Low8(edx, b);
        if (a == b) {
            if (a == 0 && b == 0) break;
            continue;
        }
        if (a >= 0x41 && a <= 0x5A) {
            ecx = uint32_t(int32_t(int8_t(a))) + 0x20;
            edx = uint32_t(int32_t(int8_t(b)));
            if (edx == ecx) continue;
        }
        c.eax = length & ~0xFFu;
        c.ecx = ecx;
        c.edx = edx;
        return;
    }
    kernel::W32(value_out, value);
    kernel::W32(length_out, length);
    c.eax = Low8(length, 1);
    c.ecx = value;
    c.edx = value_out;
}

// UIRoot_InitChapterTable: the chapter table (eax, 14 rows of 0x48 bytes) cleared, then each chapter's start values
// set. ecx 1, edx 2
void UIRoot_InitChapterTable(uint32_t table) {
    for (uint32_t o = 0; o < 14 * 0x48; o += 4) at<uint32_t>(table, o) = 0;
    static constexpr struct {
        uint16_t offset;
        uint8_t value;
    } kStart[] = {
        {0xB8, 3},  {0x148, 3}, {0x48, 2},  {0x4C, 2},  {0x54, 1},  {0x58, 2},  {0x5C, 1},  {0x60, 1},  {0x64, 2},
        {0x70, 2},  {0x74, 2},  {0x78, 1},  {0x88, 4},  {0x8C, 2},  {0xBC, 1},  {0xC4, 1},  {0xD4, 2},  {0xD8, 1},
        {0xEC, 1},  {0xF0, 1},  {0xF4, 1},  {0x100, 6}, {0x11C, 2}, {0x164, 2}, {0x174, 1}, {0x194, 4}, {0x1AC, 2},
        {0x1B0, 1}, {0x1B4, 1}, {0x1B8, 1}, {0x1D0, 1}, {0x1D8, 1}, {0x1DC, 2}, {0x1E8, 2}, {0x1F4, 2}, {0x1FC, 1},
        {0x20C, 1}, {0x220, 1}, {0x23C, 2}, {0x248, 1}, {0x24C, 1}, {0x264, 1}, {0x268, 1}, {0x284, 2}, {0x29C, 1},
        {0x2A8, 1}, {0x2B0, 1}, {0x2C0, 1}, {0x2C8, 1}, {0x2CC, 2}, {0x2FC, 1}, {0x310, 1}, {0x314, 2}, {0x31C, 1},
        {0x338, 1}, {0x35C, 2}, {0x3A0, 1}, {0x3A4, 2}, {0x3CC, 1}, {0x3E4, 1}, {0x3EC, 2},
    };
    for (const auto& s : kStart) at<uint32_t>(table, s.offset) = s.value;
    t_ctx->ecx = 1;
    t_ctx->edx = 2;
}
}  // namespace
}  // namespace

// the token in eax, the text in ecx, then the value's pointer, the value and the length's pointer on the stack
DECOMP_FUNC(0030F9B0) {
    decomp::UI_MatchButtonToken(ctx.eax, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the table in eax
DECOMP_FUNC(00312F60) {
    decomp::UIRoot_InitChapterTable(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ---- from fe_construct.cpp ----
// The front end's menus built, decompiled: the base menu's and the grid menu's set-up, the screen manager's, and the
// constructors of the front end's menus (each a menu set up for its owner, its vtable and its own fields cleared),
// the dialog, the dialog manager and the front end's root. FrontEndMenu_Construct calls each constructor with the
// new object in ecx and its owner (the screen manager) in eax; the object comes back in eax.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kAlloc = 0x00042C10;        // the front end's allocation (size)
constexpr uint32_t kAlloc16 = 0x00042C30;      // the same, 16-byte aligned (size)
constexpr uint32_t kMenuItemInit = 0x0032A7E0;  // UIMenuItem_Init(edi item, eax type, text, owner, flag)

// a virtual method with this in ecx and no arguments; its answer in eax
uint32_t Method(uint32_t self, uint32_t slot) {
    return CallReg(&X86Context::ecx, self, at<uint32_t>(at<uint32_t>(self, 0), slot), {});
}

// zeros in count bytes at offsets of the object
void Zero32(uint32_t self, std::initializer_list<uint32_t> offsets) {
    for (uint32_t o : offsets) at<uint32_t>(self, o) = 0;
}
void Zero8(uint32_t self, std::initializer_list<uint32_t> offsets) {
    for (uint32_t o : offsets) at<uint8_t>(self, o) = 0;
}
}  // namespace
uint32_t UIMenu_Init(uint32_t self, int32_t count, uint32_t owner, uint32_t width, uint32_t height, uint16_t word,
                     uint32_t flags);

// UIGridMenu_Init: as UIMenu_Init for a grid menu (vtable 0x008294d8): no size, +0x28 1, every field cleared first;
// the owner's +0x24 method is asked without a check for none
uint32_t UIGridMenu_Init(uint32_t self, int32_t count, uint32_t owner, uint32_t flags) {
    at<uint32_t>(self, 0x2C) = 0;
    at<uint16_t>(self, 0x28) = 1;
    at<uint8_t>(self, 0x31) = 1;
    Zero32(self, {0x0C, 0x10, 0x14, 0x18, 0x04, 0x08});
    at<uint16_t>(self, 0x26) = 0;
    at<uint16_t>(self, 0x2A) = 0;
    at<uint16_t>(self, 0x20) = 0;
    at<uint16_t>(self, 0x22) = 0xFFFF;
    at<uint16_t>(self, 0x24) = 0xFFFF;
    at<uint8_t>(self, 0x30) = 0;
    at<uint32_t>(self, 0) = 0x008294D8;
    at<uint32_t>(self, 4) = Call(kAlloc16, {uint32_t(count) * 4});
    for (int32_t i = 0; i < count; i++) at<uint32_t>(at<uint32_t>(self, 4), uint32_t(i) * 4) = 0;
    at<uint16_t>(self, 0x20) = 0;
    at<uint16_t>(self, 0x22) = 0xFFFF;
    at<uint32_t>(self, 8) = owner;
    at<uint16_t>(self, 0x2A) = uint16_t(flags & 0xFFFFFDFF);
    at<uint16_t>(self, 0x26) = uint16_t(count);
    at<uint32_t>(self, 0x14) = 0x1C;
    at<uint32_t>(self, 0x18) = 0;
    at<uint8_t>(self, 0x33) = uint8_t(Method(owner, 0x24));
    return self;
}

// UIScreenMgr_Init: a screen manager (vtable 0x0082a5f8) with room for count screens, its +0x08, no screen active
// (+0x0c -1); its +0x18 method adds the screens, then each screen's +0x1c method runs
uint32_t UIScreenMgr_Init(uint32_t self, uint32_t count, uint32_t arg) {
    at<uint32_t>(self, 0x10) = count;
    at<uint32_t>(self, 0) = 0x0082A5F8;
    at<uint32_t>(self, 4) = Call(kAlloc16, {count << 2});
    at<uint32_t>(self, 0x14) = 0;
    at<uint32_t>(self, 8) = arg;
    at<uint32_t>(self, 0xC) = 0xFFFFFFFF;
    at<uint8_t>(self, 0x1A) = 0;
    Method(self, 0x18);
    for (int32_t i = 0; i < at<int32_t>(self, 0x14); i++) Method(at<uint32_t>(at<uint32_t>(self, 4), uint32_t(i) * 4), 0x1C);
    return self;
}
namespace {

// the usual front-end menu: count items, 320 by 240, word 8, no flags
void MenuInit(uint32_t self, uint32_t owner, int32_t count) { UIMenu_Init(self, count, owner, 0x140, 0xF0, 8, 0); }

void SetXmm0(float v) { t_ctx->xmm[0].f[0] = v, t_ctx->xmm[0].u[1] = t_ctx->xmm[0].u[2] = t_ctx->xmm[0].u[3] = 0; }
}  // namespace
uint32_t ScreenMenu_Construct(uint32_t self, uint32_t owner);
uint32_t CreateProfileMenu_Construct(uint32_t self, uint32_t owner);
uint32_t LiveMenu_Construct(uint32_t self, uint32_t owner, uint32_t vtable, uint8_t mode, bool flag);

// the single-player and main menus (5 items): vtable 0x00829410 or 0x00829b80
uint32_t MainMenu_Construct(uint32_t self, uint32_t owner, uint32_t vtable) {
    MenuInit(self, owner, 5);
    Zero32(self, {0x34, 0x38, 0x3C, 0x48});
    at<uint8_t>(self, 0x44) = 0;
    at<uint32_t>(self, 0) = vtable;
    at<uint8_t>(self, 0x33) = 5;
    at<float>(self, 0x40) = 0.0f;
    SetXmm0(0.0f);
    return self;
}
uint32_t SpecialMaterialsMenu_Construct(uint32_t self, uint32_t owner);
uint32_t GameplayMenu_Construct(uint32_t self, uint32_t owner);
uint32_t ChapterMenu_Construct(uint32_t self, uint32_t owner);
uint32_t ControllerConfigMenu_Construct(uint32_t self, uint32_t owner);
uint32_t SpecialConceptMenu_Construct(uint32_t self, uint32_t owner);

// the bonus menus with a picture per item: count items, an alpha of 1 (0x0083eb20) at its offset, a cleared word
// table and byte table of count entries, -1 at the selection; per menu the offsets differ
struct BonusLayout {
    uint32_t vtable;
    int32_t count;
    std::initializer_list<uint32_t> zero32;
    std::initializer_list<uint32_t> zero8;
    uint32_t alpha, none, words, bytes, words2;  // words2: a second word table (0 for none)
};
uint32_t BonusMenu_Construct(uint32_t self, uint32_t owner, const BonusLayout& l);
uint32_t ProfileMenu_Construct(uint32_t self, uint32_t owner);

// UIDialog_Construct (3 items, no size, vtable 0x00829d48): two cleared string slots (+0x4c, +0x50, through
// 0x0011d5d0), three empty menu items of type 8 made for it, each item's +0x5c method given 0.6; flag 0x40, +0x54 -1
uint32_t UIDialog_Construct(uint32_t self, uint32_t owner) {
    UIMenu_Init(self, 3, owner, 0, 0, 8, 0);
    at<uint32_t>(self, 0) = 0x00829D48;
    CallReg(&X86Context::ecx, self + 0x4C, 0x0011D5D0, {0});
    CallReg(&X86Context::ecx, self + 0x50, 0x0011D5D0, {0});
    at<uint8_t>(self, 0x33) = 3;
    for (uint32_t k = 0; k < 0x0C; k += 4) {
        const uint32_t item = Call(kAlloc, {0x18});
        uint32_t made = 0;
        if (item != 0) made = CallRegs(kMenuItemInit, {{&X86Context::edi, item}, {&X86Context::eax, 8}}, {0x0082DFEB, self, 1});
        at<uint32_t>(at<uint32_t>(self, 4), k) = made;
    }
    for (int32_t i = 0; i < int32_t(at<int16_t>(self, 0x26)); i++) {
        const uint32_t item = at<uint32_t>(at<uint32_t>(self, 4), uint32_t(i) * 4);
        CallReg(&X86Context::ecx, item, at<uint32_t>(at<uint32_t>(item, 0), 0x5C), {0x3F19999A});
    }
    at<uint8_t>(self, 0x2A) |= 0x40;
    at<uint32_t>(self, 0x34) = 0;
    Zero8(self, {0x58, 0x59, 0x5A});
    Zero32(self, {0x44, 0x48});
    at<float>(self, 0x54) = g(0x0083EB34);
    SetXmm0(g(0x0083EB34));
    return self;
}

// DialogMgr_Construct: a screen manager of 2 (vtable 0x0082881c, +0x1a on) with its cleared 0x48-byte state (+0x1c)
// and two dialogs added
uint32_t DialogMgr_Construct(uint32_t self) {
    UIScreenMgr_Init(self, 2, 0);
    at<uint32_t>(self, 0) = 0x0082881C;
    at<uint8_t>(self, 0x1A) = 1;
    const uint32_t state = Call(kAlloc, {0x48});
    if (state != 0) {
        Zero32(state, {0, 4, 8, 0x0C});
        at<float>(state, 0x3C) = 0.0f;
        at<float>(state, 0x40) = 0.0f;
        Zero32(state, {0x30, 0x10, 0x14, 0x24, 0x28, 0x2C, 0x1C, 0x20});
        Zero8(state, {0x44, 0x45});
        SetXmm0(0.0f);
    }
    at<uint32_t>(self, 0x1C) = state;
    for (int k = 0; k < 2; k++) {
        const uint32_t mem = Call(kAlloc, {0x5C});
        const uint32_t dialog = mem != 0 ? UIDialog_Construct(mem, self) : 0;
        at<uint32_t>(at<uint32_t>(self, 4), at<uint32_t>(self, 0x14) * 4) = dialog;
        at<uint32_t>(self, 0x14) += 1;
    }
    at<uint8_t>(self, 0x20) = 0;
    return self;
}

// UIRoot_Construct (vtable 0x0082a5f4): its table at +0x54 set up (0x00312f60), every field cleared, +0x47 on,
// +0x50 -1, and its 0x3c-byte empty menu (vtable 0x00829280) made at +0x24
uint32_t UIRoot_Construct(uint32_t self) {
    at<uint32_t>(self, 0) = 0x0082A5F4;
    CallEax(0x00312F60, self + 0x54, {});
    Zero32(self, {0x28, 0x2C, 0x30, 0x34});
    at<uint8_t>(self, 0x43) = 0;
    at<float>(self, 0x38) = 0.0f;
    Zero8(self, {0x48, 0x49});
    at<float>(self, 0x444) = 0.0f;
    Zero8(self, {0x45, 0x44, 0x4A, 0x4B, 0x4C, 0x4D, 0x46, 0x4F, 0x4E});
    at<uint8_t>(self, 0x47) = 1;
    at<uint32_t>(self, 0x50) = 0xFFFFFFFF;
    for (uint32_t i = 0; i < 7; i++) {
        at<uint32_t>(self, 4 + i * 4) = 0;
        at<uint8_t>(self, 0x3C + i) = 0;
    }
    SetXmm0(0.0f);
    const uint32_t menu = Call(kAlloc, {0x3C});
    if (menu != 0) {
        Zero32(menu, {0x2C, 0x0C, 0x10, 0x14, 0x18, 0x04, 0x08, 0x34, 0x38});
        at<uint16_t>(menu, 0x26) = 0;
        at<uint16_t>(menu, 0x2A) = 0;
        at<uint16_t>(menu, 0x20) = 0;
        Zero8(menu, {0x30, 0x33});
        at<uint16_t>(menu, 0x28) = 1;
        at<uint16_t>(menu, 0x22) = 0xFFFF;
        at<uint16_t>(menu, 0x24) = 0xFFFF;
        at<uint8_t>(menu, 0x31) = 1;
        at<uint32_t>(menu, 0) = 0x00829280;
    }
    at<uint32_t>(self, 0x24) = menu;
    return self;
}

// in fe_panels.cpp and fe_elements.cpp
uint32_t UIText_Construct(uint32_t ecx, uint32_t edx);
uint32_t UIPicture_Init(uint32_t picture, uint32_t name);
namespace {

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;

}  // namespace

}  // namespace
namespace {

const decomp::BonusLayout kBonusConcepts{0x00828F98, 13, {0x34, 0x38, 0x3C, 0xC8, 0xCC}, {0x44, 0xC0}, 0x40, 0xC4, 0x48, 0x7C, 0x8C};
const decomp::BonusLayout kBonusCharacters{0x00829728, 7, {0x34, 0x38, 0x70, 0x6C, 0x68, 0x78, 0x7C}, {0x40}, 0x3C, 0x74, 0x44, 0x60, 0};
const decomp::BonusLayout kBonusVehicles{0x00829AB8, 6, {0x34, 0x38, 0x3C, 0x44, 0x40, 0x90, 0x94}, {0x4C, 0x88}, 0x48, 0x8C, 0x50, 0x68, 0x70};
const decomp::BonusLayout kBonusWeapons{0x00828868, 10, {0x34, 0x38, 0x3C, 0x44, 0x40, 0xB4, 0xB8}, {0x4C, 0xAC}, 0x48, 0xB0, 0x50, 0x78, 0x84};
const decomp::BonusLayout kBonusMaterials{0x0082A708, 6, {0x34, 0x38, 0x68, 0x6C, 0x70, 0x74, 0x80, 0x84, 0x78, 0x7C, 0x8C, 0x90}, {0x3C, 0x44}, 0x40, 0x88, 0x48, 0x60, 0};
}  // namespace
namespace decomp {
namespace {
constexpr uint32_t kQuadDepth = 0x0005DF20;  // a quad's depth (quad, depth; cdecl)

// a screen added to the manager's table at its count (read after it was built), and the count up by one
void AddScreen(uint32_t self, uint32_t screen) {
    at<uint32_t>(at<uint32_t>(self, 4), at<uint32_t>(self, 0x14) * 4) = screen;
    at<uint32_t>(self, 0x14) += 1;
}

// a screen allocated and built by its constructor (this in ecx, the owner in eax), or none if the allocation failed
uint32_t NewScreen(uint32_t self, uint32_t size, uint32_t (*construct)(uint32_t, uint32_t)) {
    const uint32_t screen = Call(kAlloc, {size});
    return screen != 0 ? construct(screen, self) : 0;
}
uint32_t NewScreenAt(uint32_t self, uint32_t size, uint32_t fn) {
    const uint32_t screen = Call(kAlloc, {size});
    return screen != 0 ? CallRegs(fn, {{&X86Context::ecx, screen}, {&X86Context::eax, self}}, {}) : 0;
}
}  // namespace

// FrontEndMenu_Construct: the front end's screen manager (vtable 0x0082905c, room for 21 screens) and its screens: a
// blank menu (vtable 0x008297f0), the two main menus, an options menu (0x00829348), the gameplay, controller, screen,
// sound, bonus, profile and chapter menus, a grid menu (0x00828c50), the special and live menus, each added in turn;
// two full-screen quads (the left and right halves of 640 by 480) at depth 300, its fields cleared, its +0x18 method
// run, then each screen's +0x1c method
uint32_t FrontEndMenu_Construct(uint32_t self) {
    UIScreenMgr_Init(self, 0x15, 0);
    at<uint32_t>(self, 0) = 0x0082905C;

    uint32_t screen = Call(kAlloc, {0x44});
    if (screen != 0) {
        MenuInit(screen, self, 0);
        SetXmm0(0.0f);
        at<uint8_t>(screen, 0x2A) |= 0x40;
        at<uint32_t>(screen, 0) = 0x008297F0;
        at<uint8_t>(screen, 0x33) = 0;
        at<float>(screen, 0x38) = 0.0f;
        at<uint8_t>(screen, 0x3C) = 0;
        Zero32(screen, {0x40, 0x34});
    }
    AddScreen(self, screen);
    AddScreen(self, NewScreen(self, 0x4C, [](uint32_t s, uint32_t o) { return MainMenu_Construct(s, o, 0x00829B80); }));
    AddScreen(self, NewScreen(self, 0x4C, [](uint32_t s, uint32_t o) { return MainMenu_Construct(s, o, 0x00829410); }));

    screen = Call(kAlloc, {0x40});
    if (screen != 0) {
        MenuInit(screen, self, 3);
        at<uint8_t>(screen, 0x2A) |= 0x80;
        at<uint32_t>(screen, 0) = 0x00829348;
        at<uint8_t>(screen, 0x33) = 7;
        Zero32(screen, {0x34, 0x38, 0x3C});
    }
    AddScreen(self, screen);
    AddScreen(self, NewScreen(self, 0x8C, GameplayMenu_Construct));
    AddScreen(self, NewScreen(self, 0xD8, ControllerConfigMenu_Construct));
    AddScreen(self, NewScreen(self, 0x5C, ScreenMenu_Construct));
    AddScreen(self, NewScreenAt(self, 0x44, 0x00330F80));  // SoundMenu_Construct
    AddScreen(self, NewScreen(self, 0x108, [](uint32_t s, uint32_t o) { return BonusMenu_Construct(s, o, kBonusMaterials); }));
    AddScreen(self, NewScreen(self, 0xF4, [](uint32_t s, uint32_t o) { return BonusMenu_Construct(s, o, kBonusCharacters); }));
    AddScreen(self, NewScreen(self, 0x194, [](uint32_t s, uint32_t o) { return BonusMenu_Construct(s, o, kBonusWeapons); }));
    AddScreen(self, NewScreen(self, 0x1D4, [](uint32_t s, uint32_t o) { return BonusMenu_Construct(s, o, kBonusVehicles); }));
    AddScreen(self, NewScreen(self, 0x20C, [](uint32_t s, uint32_t o) { return BonusMenu_Construct(s, o, kBonusConcepts); }));

    screen = Call(kAlloc, {0x54});
    if (screen != 0) {
        UIGridMenu_Init(screen, 3, self, 0);
        at<uint32_t>(screen, 0) = 0x00828C50;
        at<uint8_t>(screen, 0x33) = 0;
        Zero32(screen, {0x34, 0x38});
        at<uint32_t>(screen, 0x48) = 0xFFFFFFFF;
        at<uint32_t>(screen, 0x50) = 1;
    }
    AddScreen(self, screen);
    AddScreen(self, NewScreen(self, 0x1B4, CreateProfileMenu_Construct));
    AddScreen(self, NewScreen(self, 0x9C, ProfileMenu_Construct));
    AddScreen(self, NewScreenAt(self, 0x44, 0x003308A0));
    AddScreen(self, NewScreen(self, 0x1B8, ChapterMenu_Construct));
    AddScreen(self, NewScreen(self, 0xDC, SpecialMaterialsMenu_Construct));
    AddScreen(self, NewScreen(self, 0x148, SpecialConceptMenu_Construct));
    AddScreen(self, NewScreen(self, 0x4C, [](uint32_t s, uint32_t o) { return LiveMenu_Construct(s, o, 0x0083C7E0, 5, true); }));

    const uint32_t left = self + 0x20, right = self + 0x84;
    Call(kQuadInit, {left});
    Call(kQuadInit, {right});
    Call(kQuadRect, {left, 0, 0, 0x44200000, 0x43A00000});
    Call(kQuadRect, {right, 0, 0x43A00000, 0x44200000, 0x43F00000});
    at<uint8_t>(self, 0xE8) = 0;
    at<uint8_t>(self, 0xF5) = 1;
    at<uint8_t>(self, 0xF4) = 0;
    Zero32(self, {0xF0, 0xEC, 0x1C});
    at<uint32_t>(self, 0x0C) = 0xFFFFFFFF;
    Method(self, 0x18);
    for (int32_t i = 0; i < at<int32_t>(self, 0x14); i++) Method(at<uint32_t>(at<uint32_t>(self, 4), uint32_t(i) * 4), 0x1C);
    Call(kQuadDepth, {left, 0x43960000});
    Call(kQuadDepth, {right, 0x43960000});
    return self;
}
}  // namespace

// this in esi, the item count in edi; owner and flags on the stack (ret 8)
DECOMP_FUNC(00331DC0) {
    ctx.eax = decomp::UIGridMenu_Init(ctx.esi, int32_t(ctx.edi), decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// this in esi, the count in eax; one stack argument (ret 4)
DECOMP_FUNC(003147D0) {
    ctx.eax = decomp::UIScreenMgr_Init(ctx.esi, ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}
#define MENU_CTOR(addr, call)                 \
    DECOMP_FUNC(addr) {                       \
        const uint32_t self = ctx.ecx;        \
        const uint32_t owner = ctx.eax;       \
        ctx.eax = (call);                     \
        (void)self, (void)owner;              \
        decomp::ReturnCdecl(ctx);             \
    }
MENU_CTOR(003312F0, decomp::MainMenu_Construct(self, owner, 0x00829B80))
MENU_CTOR(00331920, decomp::UIDialog_Construct(self, owner))

// the dialog manager in eax
DECOMP_FUNC(00331CB0) {
    ctx.eax = decomp::DialogMgr_Construct(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the root in esi
DECOMP_FUNC(00331E90) {
    ctx.eax = decomp::UIRoot_Construct(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the scroll bar in edi
namespace decomp::exact {
// UIScrollBar_Construct: the front end's scroll bar (this in edi): two texts, at (0, 0) (+0x28, its +0x13c method
// 3) and at (-40, -40) (+0x2c, its +0x110 method 0.8), then its four pictures, each four corners in screen space with
// the colour c8 c8 c8 ff at each: scroll_back (+0x08, x 471..475, y 132..348, size 80), scroll_arrow_top (+0x00, a
// triangle: the tip (472.5, 125) twice, the base 467.5..477.5 at y 130), scroll_arrow_bottom (+0x04, the base at y
// 350, the tip (472.5, 355) twice) and scroll_indicator (+0x0c, x 467.5..477.5, y 130..135, size 50); +0x34 472.5
// (xmm0 too). The corners and colours are built in the game's own stack frame; eax is left as the last picture's
// method answered
static void UIScrollBar_Construct(X86Context& c) {
    c.esp = c.esp - 0xE4u;  // 0032A0E0 sub esp, 0xE4
    Push(c, 0x98u);  // 0032A0E6 push 0x98
    CallAt(c, 0x00042C10, 0x0032A0F0);  // 0032A0EB call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0032A0F0 add esp, 0x04
    if (c.eax != 0) {  // 0032A0F5 jz 0x0032A129
        W8(c.esp, uint8_t(0x0u));  // 0032A0F7 mov byte ptr [esp], 0x00
        W8(c.esp + 0x1u, uint8_t(0x0u));  // 0032A0FB mov byte ptr [esp+0x01], 0x00
        W8(c.esp + 0x2u, uint8_t(0x0u));  // 0032A100 mov byte ptr [esp+0x02], 0x00
        W8(c.esp + 0x3u, uint8_t(0x0u));  // 0032A105 mov byte ptr [esp+0x03], 0x00
        c.ecx = R32(c.esp);  // 0032A10A mov ecx, [esp]
        Push(c, c.ecx);  // 0032A10D push ecx
        Push(c, 0x3F19999Au);  // 0032A10E push 0x3F19999A
        Push(c, 0x1u);  // 0032A113 push 0x01
        Push(c, 0x0u);  // 0032A115 push 0x00
        Push(c, 0x0u);  // 0032A117 push 0x00
        Push(c, 0x0u);  // 0032A119 push 0x00
        Push(c, 0x0u);  // 0032A11B push 0x00
        Push(c, c.eax);  // 0032A11D push eax
        c.ecx = 0u;  // 0032A11E xor ecx, ecx
        c.edx = 0u;  // 0032A120 xor edx, edx
        CallAt(c, 0x00320690, 0x0032A127);  // 0032A122 call 0x00320690
        goto loc_0032A12B;  // 0032A127 jmp 0x0032A12B
    }
    c.eax = 0u;  // 0032A129 xor eax, eax
loc_0032A12B:
    W32(c.edi + 0x28u, c.eax);  // 0032A12B mov [edi+0x28], eax
    c.edx = R32(c.eax);  // 0032A12E mov edx, [eax]
    Push(c, 0x40u);  // 0032A130 push 0x40
    c.ecx = c.eax;  // 0032A132 mov ecx, eax
    CallAt(c, R32(c.edx + 0x50u), 0x0032A137);  // 0032A134 call [edx+0x50]
    c.ecx = R32(c.edi + 0x28u);  // 0032A137 mov ecx, [edi+0x28]
    c.eax = R32(c.ecx);  // 0032A13A mov eax, [ecx]
    W8(c.esp, uint8_t(0x0u));  // 0032A13C mov byte ptr [esp], 0x00
    W8(c.esp + 0x1u, uint8_t(0x0u));  // 0032A140 mov byte ptr [esp+0x01], 0x00
    W8(c.esp + 0x2u, uint8_t(0x0u));  // 0032A145 mov byte ptr [esp+0x02], 0x00
    W8(c.esp + 0x3u, uint8_t(0xFFu));  // 0032A14A mov byte ptr [esp+0x03], 0xFF
    c.edx = R32(c.esp);  // 0032A14F mov edx, [esp]
    Push(c, c.edx);  // 0032A152 push edx
    CallAt(c, R32(c.eax + 0x90u), 0x0032A159);  // 0032A153 call [eax+0x90]
    c.ecx = R32(c.edi + 0x28u);  // 0032A159 mov ecx, [edi+0x28]
    c.eax = R32(c.ecx);  // 0032A15C mov eax, [ecx]
    Push(c, 0x14u);  // 0032A15E push 0x14
    CallAt(c, R32(c.eax + 0xE4u), 0x0032A166);  // 0032A160 call [eax+0xE4]
    c.ecx = R32(c.edi + 0x28u);  // 0032A166 mov ecx, [edi+0x28]
    c.edx = R32(c.ecx);  // 0032A169 mov edx, [ecx]
    Push(c, 0x3u);  // 0032A16B push 0x03
    CallAt(c, R32(c.edx + 0x13Cu), 0x0032A173);  // 0032A16D call [edx+0x13C]
    Push(c, 0x98u);  // 0032A173 push 0x98
    CallAt(c, 0x00042C10, 0x0032A17D);  // 0032A178 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0032A17D add esp, 0x04
    if (c.eax != 0) {  // 0032A182 jz 0x0032A1BC
        W8(c.esp, uint8_t(0x0u));  // 0032A184 mov byte ptr [esp], 0x00
        W8(c.esp + 0x1u, uint8_t(0x0u));  // 0032A188 mov byte ptr [esp+0x01], 0x00
        W8(c.esp + 0x2u, uint8_t(0x0u));  // 0032A18D mov byte ptr [esp+0x02], 0x00
        W8(c.esp + 0x3u, uint8_t(0x0u));  // 0032A192 mov byte ptr [esp+0x03], 0x00
        c.ecx = R32(c.esp);  // 0032A197 mov ecx, [esp]
        Push(c, c.ecx);  // 0032A19A push ecx
        Push(c, 0x3F19999Au);  // 0032A19B push 0x3F19999A
        Push(c, 0x1u);  // 0032A1A0 push 0x01
        Push(c, 0x0u);  // 0032A1A2 push 0x00
        Push(c, 0xC2200000u);  // 0032A1A4 push 0xC2200000
        Push(c, 0xC2200000u);  // 0032A1A9 push 0xC2200000
        Push(c, 0x0u);  // 0032A1AE push 0x00
        Push(c, c.eax);  // 0032A1B0 push eax
        c.ecx = 0u;  // 0032A1B1 xor ecx, ecx
        c.edx = 0u;  // 0032A1B3 xor edx, edx
        CallAt(c, 0x00320690, 0x0032A1BA);  // 0032A1B5 call 0x00320690
        goto loc_0032A1BE;  // 0032A1BA jmp 0x0032A1BE
    }
    c.eax = 0u;  // 0032A1BC xor eax, eax
loc_0032A1BE:
    Push(c, c.ebx);  // 0032A1BE push ebx
    Push(c, c.esi);  // 0032A1BF push esi
    W32(c.edi + 0x2Cu, c.eax);  // 0032A1C0 mov [edi+0x2C], eax
    c.edx = R32(c.eax);  // 0032A1C3 mov edx, [eax]
    Push(c, 0x40u);  // 0032A1C5 push 0x40
    c.ecx = c.eax;  // 0032A1C7 mov ecx, eax
    CallAt(c, R32(c.edx + 0x50u), 0x0032A1CC);  // 0032A1C9 call [edx+0x50]
    c.ecx = R32(c.edi + 0x2Cu);  // 0032A1CC mov ecx, [edi+0x2C]
    c.eax = R32(c.ecx);  // 0032A1CF mov eax, [ecx]
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 0032A1D1 mov byte ptr [esp+0x08], 0x00
    W8(c.esp + 0x9u, uint8_t(0x0u));  // 0032A1D6 mov byte ptr [esp+0x09], 0x00
    W8(c.esp + 0xAu, uint8_t(0x0u));  // 0032A1DB mov byte ptr [esp+0x0A], 0x00
    W8(c.esp + 0xBu, uint8_t(0xFFu));  // 0032A1E0 mov byte ptr [esp+0x0B], 0xFF
    c.edx = R32(c.esp + 0x8u);  // 0032A1E5 mov edx, [esp+0x08]
    Push(c, c.edx);  // 0032A1E9 push edx
    CallAt(c, R32(c.eax + 0x90u), 0x0032A1F0);  // 0032A1EA call [eax+0x90]
    c.ecx = R32(c.edi + 0x2Cu);  // 0032A1F0 mov ecx, [edi+0x2C]
    c.eax = R32(c.ecx);  // 0032A1F3 mov eax, [ecx]
    Push(c, 0x14u);  // 0032A1F5 push 0x14
    CallAt(c, R32(c.eax + 0xE4u), 0x0032A1FD);  // 0032A1F7 call [eax+0xE4]
    c.ecx = R32(c.edi + 0x2Cu);  // 0032A1FD mov ecx, [edi+0x2C]
    c.edx = R32(c.ecx);  // 0032A200 mov edx, [ecx]
    Push(c, 0x3F4CCCCDu);  // 0032A202 push 0x3F4CCCCD
    CallAt(c, R32(c.edx + 0x110u), 0x0032A20D);  // 0032A207 call [edx+0x110]
    LoadSS(c, 1, R32(0x83EF5Cu));  // 0032A20D movss xmm1, dword ptr [0x0083EF5C]
    c.xmm[0] = X86Xmm{};  // 0032A215 xorps xmm0, xmm0
    LoadSS(c, 2, R32(0x83EF58u));  // 0032A218 movss xmm2, dword ptr [0x0083EF58]
    LoadSS(c, 3, R32(0x83EF54u));  // 0032A220 movss xmm3, dword ptr [0x0083EF54]
    SetLow8(c.ebx, 0xC8u);  // 0032A228 mov bl, 0xC8
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0032A22A movss [esp+0x2C], xmm1
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0032A230 movss [esp+0x44], xmm1
    LoadSS(c, 1, R32(0x83EF50u));  // 0032A236 movss xmm1, dword ptr [0x0083EF50]
    Push(c, 0x40u);  // 0032A23E push 0x40
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 0032A240 movss [esp+0x34], xmm2
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0032A246 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[3].u[0]);  // 0032A24C movss [esp+0x3C], xmm3
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0032A252 movss [esp+0x40], xmm2
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0032A258 movss [esp+0x44], xmm0
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0032A25E movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0032A264 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[3].u[0]);  // 0032A26A movss [esp+0x54], xmm3
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0032A270 movss [esp+0x58], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0032A276 movss [esp+0x5C], xmm0
    W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0032A27C mov byte ptr [esp+0x10], bl
    W8(c.esp + 0x11u, uint8_t((c.ebx & 0xFF)));  // 0032A280 mov byte ptr [esp+0x11], bl
    W8(c.esp + 0x12u, uint8_t((c.ebx & 0xFF)));  // 0032A284 mov byte ptr [esp+0x12], bl
    W8(c.esp + 0x13u, uint8_t(0xFFu));  // 0032A288 mov byte ptr [esp+0x13], 0xFF
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 0032A28D mov byte ptr [esp+0x14], bl
    W8(c.esp + 0x15u, uint8_t((c.ebx & 0xFF)));  // 0032A291 mov byte ptr [esp+0x15], bl
    W8(c.esp + 0x16u, uint8_t((c.ebx & 0xFF)));  // 0032A295 mov byte ptr [esp+0x16], bl
    W8(c.esp + 0x17u, uint8_t(0xFFu));  // 0032A299 mov byte ptr [esp+0x17], 0xFF
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 0032A29E mov byte ptr [esp+0x18], bl
    W8(c.esp + 0x19u, uint8_t((c.ebx & 0xFF)));  // 0032A2A2 mov byte ptr [esp+0x19], bl
    W8(c.esp + 0x1Au, uint8_t((c.ebx & 0xFF)));  // 0032A2A6 mov byte ptr [esp+0x1A], bl
    W8(c.esp + 0x1Bu, uint8_t(0xFFu));  // 0032A2AA mov byte ptr [esp+0x1B], 0xFF
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 0032A2AF mov byte ptr [esp+0x1C], bl
    W8(c.esp + 0x1Du, uint8_t((c.ebx & 0xFF)));  // 0032A2B3 mov byte ptr [esp+0x1D], bl
    W8(c.esp + 0x1Eu, uint8_t((c.ebx & 0xFF)));  // 0032A2B7 mov byte ptr [esp+0x1E], bl
    W8(c.esp + 0x1Fu, uint8_t(0xFFu));  // 0032A2BB mov byte ptr [esp+0x1F], 0xFF
    CallAt(c, 0x00042C10, 0x0032A2C5);  // 0032A2C0 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0032A2C5 add esp, 0x04
    if (c.eax != 0) {  // 0032A2CA jz 0x0032A2DA
        Push(c, 0x82CA98u);  // 0032A2CC push 0x82CA98
        c.esi = c.eax;  // 0032A2D1 mov esi, eax
        CallAt(c, 0x00317050, 0x0032A2D8);  // 0032A2D3 call 0x00317050
        goto loc_0032A2DC;  // 0032A2D8 jmp 0x0032A2DC
    }
    c.eax = 0u;  // 0032A2DA xor eax, eax
loc_0032A2DC:
    Push(c, 0x82DFEBu);  // 0032A2DC push 0x82DFEB
    Push(c, 0x42A00000u);  // 0032A2E1 push 0x42A00000
    Push(c, 0x1u);  // 0032A2E6 push 0x01
    c.ecx = c.esp + 0x18u;  // 0032A2E8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0032A2EC push ecx
    c.ecx = c.esp + 0x3Cu;  // 0032A2ED lea ecx, [esp+0x3C]
    W32(c.edi + 0x8u, c.eax);  // 0032A2F1 mov [edi+0x08], eax
    c.edx = R32(c.eax);  // 0032A2F4 mov edx, [eax]
    Push(c, c.ecx);  // 0032A2F6 push ecx
    c.ecx = c.eax;  // 0032A2F7 mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x0032A2FC);  // 0032A2F9 call [edx+0x3C]
    LoadSS(c, 1, R32(0x83EF4Cu));  // 0032A2FC movss xmm1, dword ptr [0x0083EF4C]
    LoadSS(c, 2, R32(0x83EF48u));  // 0032A304 movss xmm2, dword ptr [0x0083EF48]
    c.xmm[0] = X86Xmm{};  // 0032A30C xorps xmm0, xmm0
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 0032A30F movss [esp+0x90], xmm1
    W32(c.esp + 0x9Cu, c.xmm[1].u[0]);  // 0032A318 movss [esp+0x9C], xmm1
    LoadSS(c, 1, R32(0x83EF44u));  // 0032A321 movss xmm1, dword ptr [0x0083EF44]
    W32(c.esp + 0x8Cu, c.xmm[2].u[0]);  // 0032A329 movss [esp+0x8C], xmm2
    W32(c.esp + 0x98u, c.xmm[2].u[0]);  // 0032A332 movss [esp+0x98], xmm2
    LoadSS(c, 2, R32(0x83EF40u));  // 0032A33B movss xmm2, dword ptr [0x0083EF40]
    W32(c.esp + 0xA4u, c.xmm[1].u[0]);  // 0032A343 movss [esp+0xA4], xmm1
    LoadSS(c, 1, R32(0x83EF3Cu));  // 0032A34C movss xmm1, dword ptr [0x0083EF3C]
    Push(c, 0x40u);  // 0032A354 push 0x40
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0032A356 movss [esp+0x98], xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 0032A35F movss [esp+0xA4], xmm0
    W32(c.esp + 0xACu, c.xmm[1].u[0]);  // 0032A368 movss [esp+0xAC], xmm1
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 0032A371 movss [esp+0xB0], xmm0
    W32(c.esp + 0xB4u, c.xmm[2].u[0]);  // 0032A37A movss [esp+0xB4], xmm2
    W32(c.esp + 0xB8u, c.xmm[1].u[0]);  // 0032A383 movss [esp+0xB8], xmm1
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 0032A38C movss [esp+0xBC], xmm0
    CallAt(c, 0x00042C10, 0x0032A39A);  // 0032A395 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0032A39A add esp, 0x04
    if (c.eax != 0) {  // 0032A39F jz 0x0032A3AF
        Push(c, 0x82CA84u);  // 0032A3A1 push 0x82CA84
        c.esi = c.eax;  // 0032A3A6 mov esi, eax
        CallAt(c, 0x00317050, 0x0032A3AD);  // 0032A3A8 call 0x00317050
        goto loc_0032A3B1;  // 0032A3AD jmp 0x0032A3B1
    }
    c.eax = 0u;  // 0032A3AF xor eax, eax
loc_0032A3B1:
    Push(c, 0x82DFEBu);  // 0032A3B1 push 0x82DFEB
    Push(c, 0x42A00000u);  // 0032A3B6 push 0x42A00000
    Push(c, 0x1u);  // 0032A3BB push 0x01
    c.ecx = c.esp + 0x18u;  // 0032A3BD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0032A3C1 push ecx
    c.ecx = c.esp + 0x9Cu;  // 0032A3C2 lea ecx, [esp+0x9C]
    W32(c.edi, c.eax);  // 0032A3C9 mov [edi], eax
    c.edx = R32(c.eax);  // 0032A3CB mov edx, [eax]
    Push(c, c.ecx);  // 0032A3CD push ecx
    c.ecx = c.eax;  // 0032A3CE mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x0032A3D3);  // 0032A3D0 call [edx+0x3C]
    LoadSS(c, 1, R32(0x83EF38u));  // 0032A3D3 movss xmm1, dword ptr [0x0083EF38]
    LoadSS(c, 0, R32(0x83EF44u));  // 0032A3DB movss xmm0, dword ptr [0x0083EF44]
    LoadSS(c, 2, R32(0x83EF40u));  // 0032A3E3 movss xmm2, dword ptr [0x0083EF40]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0032A3EB movss [esp+0x5C], xmm0
    c.xmm[0] = X86Xmm{};  // 0032A3F1 xorps xmm0, xmm0
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 0032A3F4 movss [esp+0x60], xmm1
    W32(c.esp + 0x68u, c.xmm[2].u[0]);  // 0032A3FA movss [esp+0x68], xmm2
    LoadSS(c, 2, R32(0x83EF48u));  // 0032A400 movss xmm2, dword ptr [0x0083EF48]
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 0032A408 movss [esp+0x6C], xmm1
    LoadSS(c, 1, R32(0x83EF34u));  // 0032A40E movss xmm1, dword ptr [0x0083EF34]
    Push(c, 0x40u);  // 0032A416 push 0x40
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0032A418 movss [esp+0x68], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0032A41E movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[2].u[0]);  // 0032A424 movss [esp+0x78], xmm2
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 0032A42A movss [esp+0x7C], xmm1
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0032A430 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[2].u[0]);  // 0032A439 movss [esp+0x84], xmm2
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 0032A442 movss [esp+0x88], xmm1
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0032A44B movss [esp+0x8C], xmm0
    CallAt(c, 0x00042C10, 0x0032A459);  // 0032A454 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0032A459 add esp, 0x04
    if (c.eax != 0) {  // 0032A45E jz 0x0032A46E
        Push(c, 0x82CA70u);  // 0032A460 push 0x82CA70
        c.esi = c.eax;  // 0032A465 mov esi, eax
        CallAt(c, 0x00317050, 0x0032A46C);  // 0032A467 call 0x00317050
        goto loc_0032A470;  // 0032A46C jmp 0x0032A470
    }
    c.eax = 0u;  // 0032A46E xor eax, eax
loc_0032A470:
    Push(c, 0x82DFEBu);  // 0032A470 push 0x82DFEB
    Push(c, 0x42A00000u);  // 0032A475 push 0x42A00000
    Push(c, 0x1u);  // 0032A47A push 0x01
    c.ecx = c.esp + 0x18u;  // 0032A47C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0032A480 push ecx
    c.ecx = c.esp + 0x6Cu;  // 0032A481 lea ecx, [esp+0x6C]
    W32(c.edi + 0x4u, c.eax);  // 0032A485 mov [edi+0x04], eax
    c.edx = R32(c.eax);  // 0032A488 mov edx, [eax]
    Push(c, c.ecx);  // 0032A48A push ecx
    c.ecx = c.eax;  // 0032A48B mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x0032A490);  // 0032A48D call [edx+0x3C]
    LoadSS(c, 1, R32(0x83EF44u));  // 0032A490 movss xmm1, dword ptr [0x0083EF44]
    c.xmm[0] = X86Xmm{};  // 0032A498 xorps xmm0, xmm0
    LoadSS(c, 2, R32(0x83EF3Cu));  // 0032A49B movss xmm2, dword ptr [0x0083EF3C]
    LoadSS(c, 3, R32(0x83EF40u));  // 0032A4A3 movss xmm3, dword ptr [0x0083EF40]
    W32(c.esp + 0xBCu, c.xmm[1].u[0]);  // 0032A4AB movss [esp+0xBC], xmm1
    W32(c.esp + 0xD4u, c.xmm[1].u[0]);  // 0032A4B4 movss [esp+0xD4], xmm1
    LoadSS(c, 1, R32(0x83EF30u));  // 0032A4BD movss xmm1, dword ptr [0x0083EF30]
    Push(c, 0x40u);  // 0032A4C5 push 0x40
    W32(c.esp + 0xC4u, c.xmm[2].u[0]);  // 0032A4C7 movss [esp+0xC4], xmm2
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 0032A4D0 movss [esp+0xC8], xmm0
    W32(c.esp + 0xCCu, c.xmm[3].u[0]);  // 0032A4D9 movss [esp+0xCC], xmm3
    W32(c.esp + 0xD0u, c.xmm[2].u[0]);  // 0032A4E2 movss [esp+0xD0], xmm2
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 0032A4EB movss [esp+0xD4], xmm0
    W32(c.esp + 0xDCu, c.xmm[1].u[0]);  // 0032A4F4 movss [esp+0xDC], xmm1
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 0032A4FD movss [esp+0xE0], xmm0
    W32(c.esp + 0xE4u, c.xmm[3].u[0]);  // 0032A506 movss [esp+0xE4], xmm3
    W32(c.esp + 0xE8u, c.xmm[1].u[0]);  // 0032A50F movss [esp+0xE8], xmm1
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 0032A518 movss [esp+0xEC], xmm0
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0032A521 mov byte ptr [esp+0x20], bl
    W8(c.esp + 0x21u, uint8_t((c.ebx & 0xFF)));  // 0032A525 mov byte ptr [esp+0x21], bl
    W8(c.esp + 0x22u, uint8_t((c.ebx & 0xFF)));  // 0032A529 mov byte ptr [esp+0x22], bl
    W8(c.esp + 0x23u, uint8_t(0xFFu));  // 0032A52D mov byte ptr [esp+0x23], 0xFF
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0032A532 mov byte ptr [esp+0x24], bl
    W8(c.esp + 0x25u, uint8_t((c.ebx & 0xFF)));  // 0032A536 mov byte ptr [esp+0x25], bl
    W8(c.esp + 0x26u, uint8_t((c.ebx & 0xFF)));  // 0032A53A mov byte ptr [esp+0x26], bl
    W8(c.esp + 0x27u, uint8_t(0xFFu));  // 0032A53E mov byte ptr [esp+0x27], 0xFF
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0032A543 mov byte ptr [esp+0x28], bl
    W8(c.esp + 0x29u, uint8_t((c.ebx & 0xFF)));  // 0032A547 mov byte ptr [esp+0x29], bl
    W8(c.esp + 0x2Au, uint8_t((c.ebx & 0xFF)));  // 0032A54B mov byte ptr [esp+0x2A], bl
    W8(c.esp + 0x2Bu, uint8_t(0xFFu));  // 0032A54F mov byte ptr [esp+0x2B], 0xFF
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0032A554 mov byte ptr [esp+0x2C], bl
    W8(c.esp + 0x2Du, uint8_t((c.ebx & 0xFF)));  // 0032A558 mov byte ptr [esp+0x2D], bl
    W8(c.esp + 0x2Eu, uint8_t((c.ebx & 0xFF)));  // 0032A55C mov byte ptr [esp+0x2E], bl
    W8(c.esp + 0x2Fu, uint8_t(0xFFu));  // 0032A560 mov byte ptr [esp+0x2F], 0xFF
    CallAt(c, 0x00042C10, 0x0032A56A);  // 0032A565 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0032A56A add esp, 0x04
    if (c.eax != 0) {  // 0032A56F jz 0x0032A57F
        Push(c, 0x82CA5Cu);  // 0032A571 push 0x82CA5C
        c.esi = c.eax;  // 0032A576 mov esi, eax
        CallAt(c, 0x00317050, 0x0032A57D);  // 0032A578 call 0x00317050
        goto loc_0032A581;  // 0032A57D jmp 0x0032A581
    }
    c.eax = 0u;  // 0032A57F xor eax, eax
loc_0032A581:
    Push(c, 0x82DFEBu);  // 0032A581 push 0x82DFEB
    Push(c, 0x42480000u);  // 0032A586 push 0x42480000
    Push(c, 0x1u);  // 0032A58B push 0x01
    c.ecx = c.esp + 0x28u;  // 0032A58D lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0032A591 push ecx
    c.ecx = c.esp + 0xCCu;  // 0032A592 lea ecx, [esp+0xCC]
    W32(c.edi + 0xCu, c.eax);  // 0032A599 mov [edi+0x0C], eax
    c.edx = R32(c.eax);  // 0032A59C mov edx, [eax]
    Push(c, c.ecx);  // 0032A59E push ecx
    c.ecx = c.eax;  // 0032A59F mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x0032A5A4);  // 0032A5A1 call [edx+0x3C]
    LoadSS(c, 0, R32(0x83EF48u));  // 0032A5A4 movss xmm0, dword ptr [0x0083EF48]
    c.esi = Pop(c);  // 0032A5AC pop esi
    W32(c.edi + 0x34u, c.xmm[0].u[0]);  // 0032A5AD movss [edi+0x34], xmm0
    c.ebx = Pop(c);  // 0032A5B2 pop ebx
    c.esp = c.esp + 0xE4u;  // 0032A5B3 add esp, 0xE4
    return Ret(c);  // 0032A5B9 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0032A0E0) { decomp::exact::UIScrollBar_Construct(ctx); }

// the manager on the stack (ret 4)
DECOMP_FUNC(00336AD0) {
    ctx.eax = decomp::FrontEndMenu_Construct(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// ---- from fe_dialogs.cpp ----
// The front end's message dialogs, decompiled: the save, load, format and delete messages of the profile and
// autosave screens, the pause menu's restart and quit questions, the mission end's retry question and the in-game
// Live questions, the dialog manager's own layout, close, button and update steps, and the bonus materials screen's
// selection.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The dialog manager (0x95f900) is a screen manager of two dialogs (+4; the second is current while +0xc is set),
// +0x1c the shared dialog contents (text panel, title). A dialog: +4 its button items, +0x22 the default button (a
// short), +0x34 the button count, +0x38 the buttons' callbacks (4 bytes each), +0x58 the button row's mode, +0x5a set
// when the default button must be selected again. A message is opened with UI_ShowDialog (its title text in eax), its
// buttons added, then laid out (Dialog_LayoutButtons, the flag in al and the dialog in edi).
namespace decomp {
namespace {

constexpr uint32_t kDialogMgr = 0x0095F900;      // the dialog manager
constexpr uint32_t kSetText = 0x00313F20;        // UIDialog_SetText (esi the contents; two script strings, ret 8)
constexpr uint32_t kStringCopy = 0x0011D5E0;     // ScriptString_Copy (thiscall: ecx the new string; ret 4)
constexpr uint32_t kSetPanel = 0x00313E40;       // the contents' panel sized to the rows (al, esi; the rows, ret 4)
constexpr uint32_t kPauseOverlay = 0x0032DF90;   // CL_UpdatePauseOverlay (esi the contents; the time, ret 4)

// the game's stack depth for the life of the scope with its registers pushed, as the function's own pushes do, so
// that the calls made meanwhile run as deep as the game's own
struct Frame {
    uint32_t saved;
    Frame(std::initializer_list<uint32_t> values) : saved(t_ctx->esp) {
        for (const uint32_t v : values) {
            t_ctx->esp -= 4;
            kernel::W32(t_ctx->esp, v);
        }
    }
    ~Frame() { t_ctx->esp = saved; }
};

// a method of a game object by its vtable slot (thiscall: the object in ecx)
uint32_t VCall(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), slot), args);
}

// DialogMgr_OnButtonUp (thiscall; the button and the pad on the stack, ret 8): the current dialog (+0xc, when
// there is one) told first (+0x84, the pad first); then, while the contents (+0x1c) are scrolling (+0x44 bit 2), the up (4) or
// down (8) button stops that direction (bits 0 and 1) and its arrow's alpha (+0 for up, +4 for down) set to 0.5
void DialogMgr_OnButtonUp(uint32_t mgr, uint32_t button, uint32_t pad) {
    X86Context& c = *t_ctx;
    Frame frame({c.esi, c.edi});
    const int32_t current = at<int32_t>(mgr, 0xC);
    if (current >= 0 && at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(current) * 4) != 0)
        VCall(at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(current) * 4), 0x84, {pad, button});  // the two swapped
    const uint32_t contents = at<uint32_t>(mgr, 0x1C);
    const uint8_t flags = at<uint8_t>(contents, 0x44);
    if ((flags >> 2 & 1) == 0) return;
    if (button == 4) {
        at<uint8_t>(contents, 0x44) = flags & 0xFE;
        VCall(at<uint32_t>(contents, 0), 0x78, {0x3F000000});
    } else if (button == 8) {
        at<uint8_t>(contents, 0x44) = flags & 0xFD;
        VCall(at<uint32_t>(contents, 4), 0x78, {0x3F000000});
    }
}

// DialogMgr_Update (thiscall; the time on the stack, ret 4): the current dialog updated (+0x30), the manager's own
// update (+0x14), the contents' pause overlay (CL_UpdatePauseOverlay, esi the contents), then the manager drawn
// (+0x20) with 1 while the front end (0x95f8f8) exists, else 4; eax that call's
uint32_t DialogMgr_Update(uint32_t mgr, uint32_t time) {
    X86Context& c = *t_ctx;
    Frame frame({c.esi, c.edi});
    const int32_t current = at<int32_t>(mgr, 0xC);
    if (current >= 0 && at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(current) * 4) != 0)
        VCall(at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(current) * 4), 0x30, {time});
    VCall(mgr, 0x14);
    CallReg(&X86Context::esi, at<uint32_t>(mgr, 0x1C), kPauseOverlay, {time});
    const uint32_t fe = title_global<uint32_t>(0x0095F8F8);
    // eax at the call: the front end, else the manager's vtable (the method sets al only)
    return CallRegs(at<uint32_t>(at<uint32_t>(mgr, 0), 0x20), {{&X86Context::ecx, mgr}, {&X86Context::eax, fe != 0 ? fe : at<uint32_t>(mgr, 0)}},
                    {fe != 0 ? 1u : 4u});
}
}  // namespace
}  // namespace

// the flag in al, the dialog in edi
namespace decomp::exact {
static void Dialog_LayoutButtons(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0031F4B0 push ecx
    Push(c, c.ebx);  // 0031F4B1 push ebx
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0031F4B2 mov bl, al
    ua = (c.ebx & 0xFF);
    Push(c, c.ebp);  // 0031F4B6 push ebp
    Push(c, c.esi);  // 0031F4B7 push esi
    W8(c.edi + 0x58u, uint8_t((c.ebx & 0xFF)));  // 0031F4B8 mov byte ptr [edi+0x58], bl
    if (ua != 0) {  // 0031F4BB jz 0x0031F4C2
        c.eax = R32(c.edi + 0x34u);  // 0031F4BD mov eax, [edi+0x34]
        goto loc_0031F4C7;  // 0031F4C0 jmp 0x0031F4C7
    }
    c.eax = 0x1u;  // 0031F4C2 mov eax, 0x01
loc_0031F4C7:
    c.ecx = R32(0x95F900u);  // 0031F4C7 mov ecx, [0x0095F900]
    c.esi = R32(c.ecx + 0x1Cu);  // 0031F4CD mov esi, [ecx+0x1C]
    Push(c, c.eax);  // 0031F4D0 push eax
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x59u)));  // 0031F4D1 mov al, byte ptr [edi+0x59]
    CallAt(c, 0x00313E40, 0x0031F4D9);  // 0031F4D4 call 0x00313E40
    c.eax = R32(c.edi + 0x34u);  // 0031F4D9 mov eax, [edi+0x34]
    c.esi = 0u;  // 0031F4DC xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_0031F4F7;  // 0031F4E0 jle 0x0031F4F7
loc_0031F4E2:
    c.edx = R32(c.edi + 0x4u);  // 0031F4E2 mov edx, [edi+0x04]
    c.ecx = R32(c.edx + c.esi * 4);  // 0031F4E5 mov ecx, [edx+esi*4]
    c.eax = R32(c.ecx);  // 0031F4E8 mov eax, [ecx]
    Push(c, 0x0u);  // 0031F4EA push 0x00
    CallAt(c, R32(c.eax + 0x4Cu), 0x0031F4EF);  // 0031F4EC call [eax+0x4C]
    c.eax = R32(c.edi + 0x34u);  // 0031F4EF mov eax, [edi+0x34]
    c.esi = c.esi + 1u;  // 0031F4F2 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0031F4E2;  // 0031F4F5 jl 0x0031F4E2
loc_0031F4F7:
    if ((c.ebx & 0xFF) == 0) goto loc_0031F586;  // 0031F4F9 jz 0x0031F586
    c.eax = R32(c.edi + 0x34u);  // 0031F4FF mov eax, [edi+0x34]
    c.ebp = 0u;  // 0031F502 xor ebp, ebp
    if (int32_t(c.eax) <= 0) goto loc_0031F5FF;  // 0031F506 jle 0x0031F5FF
    c.esp = c.esp;  // 0031F50C lea esp, [esp]
loc_0031F510:
    c.ecx = R32(0x95F900u);  // 0031F510 mov ecx, [0x0095F900]
    c.esi = R32(c.ecx + 0x1Cu);  // 0031F516 mov esi, [ecx+0x1C]
    c.ecx = R32(c.esi + 0x2Cu);  // 0031F519 mov ecx, [esi+0x2C]
    c.edx = R32(c.ecx);  // 0031F51C mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xC4u), 0x0031F524);  // 0031F51E call [edx+0xC4]
    c.ecx = R32(c.esi + 0x28u);  // 0031F524 mov ecx, [esi+0x28]
    W32(c.esp + 0xCu, c.eax);  // 0031F527 mov [esp+0x0C], eax
    c.eax = R32(c.ecx);  // 0031F52B mov eax, [ecx]
    c.ebx = 0u;  // 0031F52D xor ebx, ebx
    CallAt(c, R32(c.eax + 0xC4u), 0x0031F535);  // 0031F52F call [eax+0xC4]
    if (int32_t(c.eax) > 0) {  // 0031F537 jle 0x0031F549
        c.esi = R32(c.esi + 0x28u);  // 0031F539 mov esi, [esi+0x28]
        c.edx = R32(c.esi);  // 0031F53C mov edx, [esi]
        c.ecx = c.esi;  // 0031F53E mov ecx, esi
        CallAt(c, R32(c.edx + 0xC4u), 0x0031F546);  // 0031F540 call [edx+0xC4]
        c.ebx = c.eax;  // 0031F546 mov ebx, eax
        c.ebx = c.ebx + 1u;  // 0031F548 inc ebx
    }
    c.eax = R32(c.esp + 0xCu);  // 0031F549 mov eax, [esp+0x0C]
    c.ebx = c.ebx + c.eax;  // 0031F54D add ebx, eax
    if (int32_t(c.ebx) > int32_t(0xAu)) {  // 0031F552 jle 0x0031F559
        c.ebx = 0xAu;  // 0031F554 mov ebx, 0x0A
    }
    c.ecx = R32(c.edi + 0x4u);  // 0031F559 mov ecx, [edi+0x04]
    c.ecx = R32(c.ecx + c.ebp * 4);  // 0031F55C mov ecx, [ecx+ebp*4]
    c.edx = R32(c.ecx);  // 0031F55F mov edx, [ecx]
    c.eax = c.ebx + c.ebp * 2 + 0x19u;  // 0031F561 lea eax, [ebx+ebp*2+0x19]
    c.eax = c.eax + c.eax * 4;  // 0031F565 lea eax, [eax+eax*4]
    c.eax = c.eax << 1u;  // 0031F568 shl eax, 0x01
    Push(c, c.ecx);  // 0031F56A push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0031F56B cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0031F56F movss [esp], xmm0
    Push(c, 0x43A00000u);  // 0031F574 push 0x43A00000
    CallAt(c, R32(c.edx + 0x2Cu), 0x0031F57C);  // 0031F579 call [edx+0x2C]
    c.eax = R32(c.edi + 0x34u);  // 0031F57C mov eax, [edi+0x34]
    c.ebp = c.ebp + 1u;  // 0031F57F inc ebp
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_0031F510;  // 0031F582 jl 0x0031F510
    goto loc_0031F5FF;  // 0031F584 jmp 0x0031F5FF
loc_0031F586:
    c.ecx = R32(0x95F900u);  // 0031F586 mov ecx, [0x0095F900]
    c.esi = R32(c.ecx + 0x1Cu);  // 0031F58C mov esi, [ecx+0x1C]
    c.ecx = R32(c.esi + 0x2Cu);  // 0031F58F mov ecx, [esi+0x2C]
    c.edx = R32(c.ecx);  // 0031F592 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xC4u), 0x0031F59A);  // 0031F594 call [edx+0xC4]
    c.ecx = R32(c.esi + 0x28u);  // 0031F59A mov ecx, [esi+0x28]
    c.ebp = c.eax;  // 0031F59D mov ebp, eax
    c.eax = R32(c.ecx);  // 0031F59F mov eax, [ecx]
    c.ebx = 0u;  // 0031F5A1 xor ebx, ebx
    CallAt(c, R32(c.eax + 0xC4u), 0x0031F5A9);  // 0031F5A3 call [eax+0xC4]
    if (int32_t(c.eax) > 0) {  // 0031F5AB jle 0x0031F5BB
        c.ecx = R32(c.esi + 0x28u);  // 0031F5AD mov ecx, [esi+0x28]
        c.edx = R32(c.ecx);  // 0031F5B0 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0xC4u), 0x0031F5B8);  // 0031F5B2 call [edx+0xC4]
        c.ebx = c.eax;  // 0031F5B8 mov ebx, eax
        c.ebx = c.ebx + 1u;  // 0031F5BA inc ebx
    }
    c.eax = c.ebx + c.ebp * 1;  // 0031F5BB lea eax, [ebx+ebp*1]
    if (int32_t(c.eax) > int32_t(0xAu)) {  // 0031F5C1 jle 0x0031F5C8
        c.eax = 0xAu;  // 0031F5C3 mov eax, 0x0A
    }
    c.ecx = R32(c.edi + 0x4u);  // 0031F5C8 mov ecx, [edi+0x04]
    c.ecx = R32(c.ecx);  // 0031F5CB mov ecx, [ecx]
    c.edx = R32(c.ecx);  // 0031F5CD mov edx, [ecx]
    c.eax = c.eax + c.eax * 4 + 0x7Du;  // 0031F5CF lea eax, [eax+eax*4+0x7D]
    c.eax = c.eax << 1u;  // 0031F5D3 shl eax, 0x01
    W32(c.esp + 0xCu, c.eax);  // 0031F5D5 mov [esp+0x0C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0031F5D9 fild [esp+0x0C]
    FstpF(c, c.esp + 0xCu);  // 0031F5DD fstp [esp+0x0C]
    c.esi = R32(c.esp + 0xCu);  // 0031F5E1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0031F5E5 push esi
    Push(c, 0x438C0000u);  // 0031F5E6 push 0x438C0000
    CallAt(c, R32(c.edx + 0x2Cu), 0x0031F5EE);  // 0031F5EB call [edx+0x2C]
    c.eax = R32(c.edi + 0x4u);  // 0031F5EE mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0031F5F1 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 0031F5F4 mov edx, [ecx]
    Push(c, c.esi);  // 0031F5F6 push esi
    Push(c, 0x43B40000u);  // 0031F5F7 push 0x43B40000
    CallAt(c, R32(c.edx + 0x2Cu), 0x0031F5FF);  // 0031F5FC call [edx+0x2C]
loc_0031F5FF:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x5Au)));  // 0031F5FF mov al, byte ptr [edi+0x5A]
    ua = (c.eax & 0xFF);
    c.esi = Pop(c);  // 0031F604 pop esi
    c.ebp = Pop(c);  // 0031F605 pop ebp
    c.ebx = Pop(c);  // 0031F606 pop ebx
    c.ecx = c.edi;  // 0031F607 mov ecx, edi
    if (ua == 0) {  // 0031F609 jnz 0x0031F613
        c.eax = R32(c.edi);  // 0031F60B mov eax, [edi]
        c.esp = c.esp + 0x4u;  // 0031F60D add esp, 0x04
        return Jump(c, R32(c.eax + 0x34u));  // 0031F610 jmp [eax+0x34]
    }
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 0031F613 movsx eax, word ptr [edi+0x22]
    c.edx = R32(c.edi);  // 0031F617 mov edx, [edi]
    Push(c, 0x1u);  // 0031F619 push 0x01
    Push(c, c.eax);  // 0031F61B push eax
    CallAt(c, R32(c.edx + 0x88u), 0x0031F622);  // 0031F61C call [edx+0x88]
    W8(c.edi + 0x5Au, uint8_t(0x0u));  // 0031F622 mov byte ptr [edi+0x5A], 0x00
    c.ecx = Pop(c);  // 0031F626 pop ecx
    return Ret(c);  // 0031F627 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0031F4B0) { decomp::exact::Dialog_LayoutButtons(ctx); }

// the manager in eax
namespace decomp::exact {
// DialogMgr_CloseDialog (the manager in eax): when the second dialog is current (+0xc 1) and the manager is
// stacked (+0x20 bit 1), screen 0 made current again (+0xc), its title (+0x50) and text (+0x4c) given back to the
// contents (UIDialog_SetText, the two strings copied onto the stack), its buttons laid out in its own mode (+0x58)
// and the stacked bit cleared; else the contents (+0x1c) told to close (+0x44 bit 3)
static void DialogMgr_CloseDialog(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0031F6E0 push ebx
    c.ebx = c.eax;  // 0031F6E1 mov ebx, eax
    ua = R32(c.ebx + 0xCu); ub = 0x1u;
    Push(c, c.esi);  // 0031F6E7 push esi
    Push(c, c.edi);  // 0031F6E8 push edi
    if (ua != ub) goto loc_0031F75F;  // 0031F6E9 jnz 0x0031F75F
    c.eax = 0u;  // 0031F6EB xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x20u)));  // 0031F6ED mov al, byte ptr [ebx+0x20]
    c.eax = c.eax >> 1u;  // 0031F6F0 shr eax, 0x01
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_0031F75F;  // 0031F6F4 jz 0x0031F75F
    c.edx = R32(c.ebx);  // 0031F6F6 mov edx, [ebx]
    Push(c, 0x0u);  // 0031F6F8 push 0x00
    c.ecx = c.ebx;  // 0031F6FA mov ecx, ebx
    CallAt(c, R32(c.edx + 0xCu), 0x0031F6FF);  // 0031F6FC call [edx+0x0C]
    c.edi = R32(c.ebx + 0xCu);  // 0031F6FF mov edi, [ebx+0x0C]
    c.ecx = R32(c.ebx + 0x4u);  // 0031F702 mov ecx, [ebx+0x04]
    c.eax = 0u;  // 0031F705 xor eax, eax
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 0031F709 setnz al
    Push(c, c.ecx);  // 0031F70C push ecx
    c.eax = R32(c.ecx + c.eax * 4);  // 0031F70D mov eax, [ecx+eax*4]
    c.eax = c.eax + 0x50u;  // 0031F710 add eax, 0x50
    c.ecx = c.esp;  // 0031F713 mov ecx, esp
    Push(c, c.eax);  // 0031F715 push eax
    CallAt(c, 0x0011D5E0, 0x0031F71B);  // 0031F716 call 0x0011D5E0
    c.eax = R32(c.ebx + 0xCu);  // 0031F71B mov eax, [ebx+0x0C]
    c.edx = 0u;  // 0031F71E xor edx, edx
    ua = c.eax;
    c.eax = R32(c.ebx + 0x4u);  // 0031F722 mov eax, [ebx+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 0031F725 setnz dl
    Push(c, c.ecx);  // 0031F728 push ecx
    c.ecx = c.esp;  // 0031F729 mov ecx, esp
    c.eax = R32(c.eax + c.edx * 4);  // 0031F72B mov eax, [eax+edx*4]
    c.eax = c.eax + 0x4Cu;  // 0031F72E add eax, 0x4C
    Push(c, c.eax);  // 0031F731 push eax
    CallAt(c, 0x0011D5E0, 0x0031F737);  // 0031F732 call 0x0011D5E0
    c.esi = R32(c.ebx + 0x1Cu);  // 0031F737 mov esi, [ebx+0x1C]
    CallAt(c, 0x00313F20, 0x0031F73F);  // 0031F73A call 0x00313F20
    c.edx = R32(c.ebx + 0xCu);  // 0031F73F mov edx, [ebx+0x0C]
    c.ecx = 0u;  // 0031F742 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.ebx + 0x4u);  // 0031F746 mov edx, [ebx+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0031F749 setnz cl
    c.edi = R32(c.edx + c.ecx * 4);  // 0031F74C mov edi, [edx+ecx*4]
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x58u)));  // 0031F74F mov al, byte ptr [edi+0x58]
    CallAt(c, 0x0031F4B0, 0x0031F757);  // 0031F752 call 0x0031F4B0
    W8(c.ebx + 0x20u, uint8_t(uint32_t(R8(c.ebx + 0x20u)) & 0xFDu));  // 0031F757 and byte ptr [ebx+0x20], 0xFD
    c.edi = Pop(c);  // 0031F75B pop edi
    c.esi = Pop(c);  // 0031F75C pop esi
    c.ebx = Pop(c);  // 0031F75D pop ebx
    return Ret(c);  // 0031F75E ret
loc_0031F75F:
    c.ebx = R32(c.ebx + 0x1Cu);  // 0031F75F mov ebx, [ebx+0x1C]
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x44u)));  // 0031F762 mov al, byte ptr [ebx+0x44]
    c.edi = Pop(c);  // 0031F765 pop edi
    SetLow8(c.eax, (c.eax & 0xFF) | 0x8u);  // 0031F766 or al, 0x08
    c.esi = Pop(c);  // 0031F768 pop esi
    W8(c.ebx + 0x44u, uint8_t((c.eax & 0xFF)));  // 0031F769 mov byte ptr [ebx+0x44], al
    c.ebx = Pop(c);  // 0031F76C pop ebx
    return Ret(c);  // 0031F76D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0031F6E0) { decomp::exact::DialogMgr_CloseDialog(ctx); }

// the manager in ecx; the button and the pad on the stack (ret 8)
DECOMP_FUNC(0031F770) {
    decomp::DialogMgr_OnButtonUp(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the manager in ecx; the time on the stack (ret 4)
DECOMP_FUNC(00331C50) {
    ctx.eax = decomp::DialogMgr_Update(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// ---- from fe_draw.cpp ----
// The front end's menus drawn and updated: the menu's items (all, or a scrolling window of them), a panel's pictures
// and texts, the dialog, the background movie's frame and each screen's own draw (the loading screens, pause, the
// options screens, bonus characters, the Live menus), decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A UIMenu (ui_menu.cpp): +4 its items (an array of pointers), +0x1c a timer, +0x20 its first shown item, +0x22 the
// selected one, +0x26 the item count, +0x28 how many are shown at once (all 16-bit), +0x2a its flags (bit 0 a
// scrolling window, bit 1 the window wraps, bit 6 hidden items skipped, bit 7 the timer runs, bit 8 a short timer),
// +0x32 a byte (0xff: the timer stopped), +0x34 its panel. An item: vtable +0x0c draw, +0x10 update (the time),
// +0x24 whether hidden (al). A panel: +0 its pictures, +8 their count, +0xc its texts, +0x14 their count, +0x18 a
// picture not drawn, +0x1c texts hidden. UI objects: vtable +0x3c draw, +0x44 draw (a text; al whether it drew
// nothing), +0x58 set layer, +0x6c set label, +0x7c set alpha. Every method is thiscall; the vtable goes to the
// callee in the register the game's code loads it into.
namespace decomp {
namespace {
uint32_t MethodEdx(uint32_t object, uint32_t slot, uint32_t eax, std::initializer_list<uint32_t> args = {}) {
    const uint32_t vtable = at<uint32_t>(object, 0);
    return CallRegs(at<uint32_t>(vtable, slot), {{&X86Context::ecx, object}, {&X86Context::eax, eax}, {&X86Context::edx, vtable}}, args);
}

// the game's stack depth for the calls made in a scope (the registers its code pushed)
struct Depth {
    uint32_t entry;
    explicit Depth(uint32_t bytes) : entry(t_ctx->esp) { t_ctx->esp = entry - bytes; }
    ~Depth() { t_ctx->esp = entry; }
};
}  // namespace
uint32_t UIMenu_Draw(uint32_t menu, uint32_t eax);

// a menu's update (the time on the stack): when its timer runs (flag bit 7, +0x32 not 0xff) the time is taken off it,
// and once it is used up (0 or less) the menu's timer method (+0xc0) runs and the timer starts again (0x83ebf8, or
// 0x83edd0 with flag bit 8); then every item updated (+0x10, the time). xmm0 and eax as the game's code leaves them
uint32_t UIMenu_Update(uint32_t menu, uint32_t time, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    Depth depth(8);
    eax = uint32_t(at<uint8_t>(menu, 0x2A)) >> 7;
    if ((eax & 1) && at<uint8_t>(menu, 0x32) != 0xFF) {
        const float left = at<float>(menu, 0x1C) - std::bit_cast<float>(time);
        ctx.xmm[0] = {};
        ctx.xmm[0].f[0] = left;
        ctx.xmm[1] = {};
        at<float>(menu, 0x1C) = left;
        if (left <= 0.0f) {
            MethodEdx(menu, 0xC0, eax);
            ctx.xmm[0] = {};
            ctx.xmm[0].u[0] = title_global<uint32_t>(0x0083EBF8);
            eax = uint32_t(at<uint16_t>(menu, 0x2A)) >> 8;
            at<uint32_t>(menu, 0x1C) = title_global<uint32_t>(0x0083EBF8);
            if (eax & 1) {
                ctx.xmm[0].u[0] = title_global<uint32_t>(0x0083EDD0);
                at<uint32_t>(menu, 0x1C) = title_global<uint32_t>(0x0083EDD0);
            }
        }
    }
    if (at<int16_t>(menu, 0x26) <= 0) return eax;
    Depth more(4);
    for (int32_t i = 0; i < at<int16_t>(menu, 0x26); i++) {
        MethodEdx(at<uint32_t>(at<uint32_t>(menu, 4), uint32_t(i) * 4), 0x10, eax, {time});
        eax = uint32_t(int32_t(at<int16_t>(menu, 0x26)));
    }
    return eax;
}

}  // namespace

// the menu in ecx
DECOMP_FUNC(00314C30) {
    ctx.eax = decomp::UIMenu_Draw(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx, the time on the stack (ret 4)
DECOMP_FUNC(00314BA0) {
    ctx.eax = decomp::UIMenu_Update(ctx.ecx, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// the draws: the menu (or dialog) in ecx
namespace decomp::exact {
// the dialog drawn: its three buttons' layer (+0x58: 3 while a dialog is up at 0x95f8f8, else 4), then, when the
// dialog manager's dialog (+0x1c) is shown (its alpha +0x40 at least 0x83eafc), its items. xmm0 that alpha
static void UIDialog_Draw(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0031F690 push esi
    Push(c, c.edi);  // 0031F691 push edi
    c.edi = c.ecx;  // 0031F692 mov edi, ecx
    c.esi = 0u;  // 0031F694 xor esi, esi
loc_0031F696:
    c.eax = R32(0x95F8F8u);  // 0031F696 mov eax, [0x0095F8F8]
    ua = c.eax;
    c.eax = R32(c.edi + 0x4u);  // 0031F69D mov eax, [edi+0x04]
    c.ecx = R32(c.esi + c.eax * 1);  // 0031F6A0 mov ecx, [esi+eax*1]
    c.edx = R32(c.ecx);  // 0031F6A3 mov edx, [ecx]
    if (ua != 0) {  // 0031F6A5 jz 0x0031F6AB
        Push(c, 0x3u);  // 0031F6A7 push 0x03
        goto loc_0031F6AD;  // 0031F6A9 jmp 0x0031F6AD
    }
    Push(c, 0x4u);  // 0031F6AB push 0x04
loc_0031F6AD:
    CallAt(c, R32(c.edx + 0x58u), 0x0031F6B0);  // 0031F6AD call [edx+0x58]
    c.esi = c.esi + 0x4u;  // 0031F6B0 add esi, 0x04
    if (int32_t(c.esi) < int32_t(0xCu)) goto loc_0031F696;  // 0031F6B6 jl 0x0031F696
    c.eax = R32(0x95F900u);  // 0031F6B8 mov eax, [0x0095F900]
    c.ecx = R32(c.eax + 0x1Cu);  // 0031F6BD mov ecx, [eax+0x1C]
    LoadSS(c, 0, R32(c.ecx + 0x40u));  // 0031F6C0 movss xmm0, dword ptr [ecx+0x40]
    if (c.xmm[0].f[0] >= F(0x83EAFCu)) {  // 0031F6CC jb 0x0031F6D7
        c.ecx = c.edi;  // 0031F6CE mov ecx, edi
        c.edi = Pop(c);  // 0031F6D0 pop edi
        c.esi = Pop(c);  // 0031F6D1 pop esi
        return Jump(c, 0x00314C30);  // 0031F6D2 jmp 0x00314C30
    }
    c.edi = Pop(c);  // 0031F6D7 pop edi
    c.esi = Pop(c);  // 0031F6D8 pop esi
    return Ret(c);  // 0031F6D9 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0031F690) { decomp::exact::UIDialog_Draw(ctx); }

// ---- from fe_elements.cpp ----
// The front end's elements (texts, text lines and pictures): their destructors, setters and small getters, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The elements are C++ objects of the game (thiscall: the object in ecx; some of the game's own helpers take it in
// esi or edi). A UI element: +0 the vtable, +8 its depth. A UITextBase: +0x14 a block of its own, +0x1c its text
// (a script string), +0x2c its position (x, y, 0), +0x38 its scale (x, y, 0), +0x54 its name (a script string). A
// UIText adds +0x80 its lines (an array of 0x20-byte text lines, the count in the word before it). A text line: +0x14
// its text (a script string), +0x18 a block of its own. A UIPicture: +0x20 its quads (a pointer vector: data, capacity,
// count +0x28), +0x2c a block, +0x3c its name (a script string).
namespace decomp {
namespace {

constexpr uint32_t X86Context::*kRegEax = &X86Context::eax;
constexpr uint32_t X86Context::*kRegEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kRegEdx = &X86Context::edx;

// a virtual method of an element (thiscall), the vtable in the register the game loads it into
uint32_t Virtual(uint32_t object, uint32_t slot, uint32_t X86Context::*vtable_reg, std::initializer_list<uint32_t> args,
                 std::initializer_list<RegArg> more = {}) {
    X86Context& c = *t_ctx;
    const uint32_t vtable = at<uint32_t>(object, 0);
    const uint32_t saved_eax = c.eax, saved_edx = c.edx;
    for (const RegArg& r : more) c.*r.reg = r.value;
    const uint32_t eax = c.eax, edx = c.edx;
    const uint32_t result = CallRegs(at<uint32_t>(vtable, slot),
                                     {{kRegEcx, object}, {kRegEax, vtable_reg == kRegEax ? vtable : eax},
                                      {kRegEdx, vtable_reg == kRegEdx ? vtable : edx}},
                                     args);
    c.eax = saved_eax, c.edx = saved_edx;
    return result;
}

// UIMenu_ScrollTo: the menu's first shown item (+0x20) set and its rows (+0x28) placed from it: hidden items (vtable
// +0x24, when the menu skips them, flag 0x40 of +0x2a) skipped, wrapping to item 0 past the count (+0x26) when the
// menu wraps (flag 2); each row at x +0xc and y +0x10 + row * the spacing (+0x14), less the margin (+0x18, twice it
// with flag 0x800) unless flag 0x400 (vtable +0x2c: x, y). eax the row count, or as given
uint32_t UIMenu_ScrollTo(uint32_t menu, uint32_t first, uint32_t eax) {
    int32_t item = int32_t(first);
    at<uint16_t>(menu, 0x20) = uint16_t(first);
    if (at<int16_t>(menu, 0x28) <= 0) return eax;
    int32_t row = 0;
    do {
        for (;;) {
            if (item < at<int16_t>(menu, 0x26)) {
                if (!((at<uint8_t>(menu, 0x2A) >> 6) & 1)) break;
                const uint32_t items = at<uint32_t>(menu, 4);
                const uint32_t it = at<uint32_t>(items, uint32_t(item) * 4);
                if (!(Virtual(it, 0x24, kRegEax, {}, {{kRegEdx, items}}) & 0xFF)) break;
            }
            item++;
            if (item < at<int16_t>(menu, 0x26)) continue;
            if (!((at<uint8_t>(menu, 0x2A) >> 1) & 1)) break;
            item = 0;
        }
        const uint32_t flags = uint32_t(int32_t(at<int16_t>(menu, 0x2A)));
        uint32_t y;
        if ((flags >> 10) & 1) {
            y = at<uint32_t>(menu, 0x14) * uint32_t(row);
        } else {
            uint32_t margin = at<uint32_t>(menu, 0x18);
            if ((flags >> 11) & 1) margin <<= 1;
            y = at<uint32_t>(menu, 0x14) * uint32_t(row) - margin;
        }
        y += at<uint32_t>(menu, 0x10);
        const uint32_t it = at<uint32_t>(at<uint32_t>(menu, 4), uint32_t(item) * 4);
        Virtual(it, 0x2C, kRegEdx, {Bits(float(at<int32_t>(menu, 0x0C))), Bits(float(int32_t(y)))}, {{kRegEax, y}});
        row++;
        item++;
    } while (row < at<int16_t>(menu, 0x28));
    return uint32_t(int32_t(at<int16_t>(menu, 0x28)));
}
}  // namespace
}  // namespace

// thiscall: the menu in ecx, the first item on the stack (ret 4)
DECOMP_FUNC(00314E70) {
    ctx.eax = decomp::UIMenu_ScrollTo(ctx.ecx, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// ---- from fe_items.cpp ----
// Front-end drawing helpers, decompiled: a menu item's colour set from its state, the dialog manager's backdrop and
// panel drawn, the pause overlay's fades and colours updated, a text element set up and the difficulty menu's
// pictures shown.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The UI elements are C++ objects of the game (thiscall: the object in ecx): vtable +0x3c draws a text, +0x44 a
// picture, +0x7c places an element (x, y) or sets a picture's alpha, +0x90 sets a colour (one packed word),
// +0xa0 gets a text's string (into a script string the caller releases with 0x11D640).
namespace decomp {
namespace {

constexpr uint32_t kEmpty = 0x0082DFEB;      // ""
constexpr uint32_t kFlush = 0x0005E730;      // the queued 2D draws flushed
constexpr uint32_t kInGame = 0x0095F8F8;     // the front end runs over a game (the pause menus)

// the 2D render states the front end draws with, each set to 0 by a push and a call, the four arguments left on the
// stack for the life of the scope as the game leaves them until its one add esp (the renderer keeps the address of
// a later call's arguments, so the depth must be the game's)
struct DrawStates {
    uint32_t saved;
    DrawStates() : saved(t_ctx->esp) {
        for (uint32_t fn : {0x00062FC0u, 0x0005E430u, 0x0005E4B0u, 0x0005E490u}) {
            t_ctx->esp -= 4;
            kernel::W32(t_ctx->esp, 0);
            Call(fn, {});
        }
    }
    ~DrawStates() { t_ctx->esp = saved; }
};
void SetDrawStates() { DrawStates states; }

// the game's stack depth for the life of the scope (the calls made meanwhile run as deep as the game's own)
struct Depth_fe_items {
    uint32_t saved;
    explicit Depth_fe_items(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~Depth_fe_items() { t_ctx->esp = saved; }
};

}  // namespace

// DialogMgr_DrawBackground: a dialog's backdrop: over a game (0x95F8F8) its frame (+0x30) has +0x18 = -1 and only
// its own picture (+0x10, alpha 1; +0x14 hidden) is drawn; else the picture hidden and either the two wide pictures
// (+0x1c, +0x20; with +0x45) or the normal one (+0x14) shown and drawn; then the border (+0x18) and, while the top
// screen of the dialog manager has items (+0x34), the title text (+0x24)
void DialogMgr_DrawBackground(uint32_t dialog) {
    Depth_fe_items pushed(t_ctx->esp - 4);  // under its push of ecx
    SetDrawStates();
    const uint32_t frame = at<uint32_t>(dialog, 0x30);
    const uint32_t one = Bits(g(0x0083EB20));
    if (title_global<uint32_t>(kInGame) != 0) {
        at<uint32_t>(frame, 0x18) = 0xFFFFFFFF;
        if (at<uint32_t>(dialog, 0x10) != 0) VCall(at<uint32_t>(dialog, 0x10), 0x7C, {0x3F800000});
        if (at<uint32_t>(dialog, 0x14) != 0) VCall(at<uint32_t>(dialog, 0x14), 0x7C, {0});
        VCall(at<uint32_t>(dialog, 0x10), 0x44);
    } else {
        at<uint32_t>(frame, 0x18) = 0;
        const bool wide = at<uint8_t>(dialog, 0x45) != 0;
        if (at<uint32_t>(dialog, 0x10) != 0) VCall(at<uint32_t>(dialog, 0x10), 0x7C, {0});
        if (at<uint32_t>(dialog, 0x14) != 0) VCall(at<uint32_t>(dialog, 0x14), 0x7C, {wide ? 0u : one});
        if (at<uint32_t>(dialog, 0x1C) != 0) VCall(at<uint32_t>(dialog, 0x1C), 0x7C, {wide ? one : 0u});
        if (at<uint32_t>(dialog, 0x20) != 0) VCall(at<uint32_t>(dialog, 0x20), 0x7C, {wide ? one : 0u});
        if (at<uint8_t>(dialog, 0x45) != 0) {
            VCall(at<uint32_t>(dialog, 0x1C), 0x44);
            VCall(at<uint32_t>(dialog, 0x20), 0x44);
        } else {
            VCall(at<uint32_t>(dialog, 0x14), 0x44);
        }
    }
    VCall(at<uint32_t>(dialog, 0x18), 0x44);
    Call(kFlush, {});
    const uint32_t mgr = title_global<uint32_t>(kDialogMgr);
    const uint32_t top = at<uint32_t>(at<uint32_t>(mgr, 4), at<uint32_t>(mgr, 0xC) != 0 ? 4 : 0);
    if (at<int32_t>(top, 0x34) <= 0) return;
    SetDrawStates();
    VCall(at<uint32_t>(dialog, 0x24), 0x3C);
    Call(kFlush, {});
}

}  // namespace

// the item in ecx
namespace decomp::exact {
// UIMenuItem_UpdateColor: a menu item's element (+0x10) coloured by its state (+0x14): state 11 takes the element's
// own colour (+0xb4) through the item's alpha (+0x90; 0x8c, then 0xff for the second), the others the colour table
// 0x95FD30 (16 bytes a state: two colours, a third, and a "no fade" byte). A selected item (+0x15) of a menu
// (+4, its flags +0x2a) blinks between the two (+0x94, 0.4) unless the menu has flag 0x10 or the state no fade;
// highlighted (+0x16, with menu flag 8) it is the first colour at alpha 0x64, else the second (the first with menu
// flag 0x20). An item not selected takes the first colour (at alpha 0x64 when highlighted)
static void UIMenuItem_UpdateColor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0031FD80 sub esp, 0x08
    Push(c, c.ebx);  // 0031FD83 push ebx
    Push(c, c.ebp);  // 0031FD84 push ebp
    Push(c, c.esi);  // 0031FD85 push esi
    c.esi = c.ecx;  // 0031FD86 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x14u)));  // 0031FD88 mov al, byte ptr [esi+0x14]
    ua = (c.eax & 0xFF); ub = 0xBu;
    Push(c, c.edi);  // 0031FD8D push edi
    if (ua == ub) {  // 0031FD8E jnz 0x0031FDE8
        c.ecx = R32(c.esi + 0x10u);  // 0031FD90 mov ecx, [esi+0x10]
        c.eax = R32(c.ecx);  // 0031FD93 mov eax, [ecx]
        c.edx = c.esp + 0x10u;  // 0031FD95 lea edx, [esp+0x10]
        Push(c, c.edx);  // 0031FD99 push edx
        SetLow8(c.ebx, 0x1u);  // 0031FD9A mov bl, 0x01
        CallAt(c, R32(c.eax + 0xB4u), 0x0031FDA2);  // 0031FD9C call [eax+0xB4]
        c.eax = R32(c.eax);  // 0031FDA2 mov eax, [eax]
        c.edx = R32(c.esi);  // 0031FDA4 mov edx, [esi]
        Push(c, 0x8Cu);  // 0031FDA6 push 0x8C
        Push(c, c.eax);  // 0031FDAB push eax
        c.ecx = c.esp + 0x1Cu;  // 0031FDAC lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0031FDB0 push ecx
        c.ecx = c.esi;  // 0031FDB1 mov ecx, esi
        CallAt(c, R32(c.edx + 0x90u), 0x0031FDB9);  // 0031FDB3 call [edx+0x90]
        c.edi = R32(c.eax);  // 0031FDB9 mov edi, [eax]
        c.ecx = R32(c.esi + 0x10u);  // 0031FDBB mov ecx, [esi+0x10]
        c.edx = R32(c.ecx);  // 0031FDBE mov edx, [ecx]
        c.eax = c.esp + 0x14u;  // 0031FDC0 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0031FDC4 push eax
        CallAt(c, R32(c.edx + 0xB4u), 0x0031FDCB);  // 0031FDC5 call [edx+0xB4]
        c.eax = R32(c.eax);  // 0031FDCB mov eax, [eax]
        c.edx = R32(c.esi);  // 0031FDCD mov edx, [esi]
        Push(c, 0xFFu);  // 0031FDCF push 0xFF
        Push(c, c.eax);  // 0031FDD4 push eax
        c.ecx = c.esp + 0x18u;  // 0031FDD5 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0031FDD9 push ecx
        c.ecx = c.esi;  // 0031FDDA mov ecx, esi
        CallAt(c, R32(c.edx + 0x90u), 0x0031FDE2);  // 0031FDDC call [edx+0x90]
        c.edx = R32(c.eax);  // 0031FDE2 mov edx, [eax]
        c.ebp = c.edx;  // 0031FDE4 mov ebp, edx
        goto loc_0031FE0B;  // 0031FDE6 jmp 0x0031FE0B
    }
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 0031FDE8 movsx eax, al
    c.eax = c.eax << 4u;  // 0031FDEB shl eax, 0x04
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x95FD3Cu)));  // 0031FDEE mov cl, byte ptr [eax+0x95FD3C]
    c.edi = R32(c.eax + 0x95FD30u);  // 0031FDF4 mov edi, [eax+0x95FD30]
    c.edx = R32(c.eax + 0x95FD34u);  // 0031FDFA mov edx, [eax+0x95FD34]
    c.ebp = R32(c.eax + 0x95FD38u);  // 0031FE00 mov ebp, [eax+0x95FD38]
    SetLow8(c.ebx, ((c.ecx & 0xFF) == 0) ? 1u : 0u);  // 0031FE08 setz bl
loc_0031FE0B:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x15u)));  // 0031FE0B mov al, byte ptr [esi+0x15]
    if ((c.eax & 0xFF) == 0) goto loc_0031FE6D;  // 0031FE10 jz 0x0031FE6D
    c.eax = R32(c.esi + 0x4u);  // 0031FE12 mov eax, [esi+0x04]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x2Au)))));  // 0031FE15 movsx eax, word ptr [eax+0x2A]
    c.ecx = c.eax;  // 0031FE19 mov ecx, eax
    c.ecx = c.ecx >> 3u;  // 0031FE1B shr ecx, 0x03
    if (((c.ecx & 0xFF) & 0x1u) != 0) {  // 0031FE21 jz 0x0031FE2A
        SetLow8(c.ecx, uint32_t(R8(c.esi + 0x16u)));  // 0031FE23 mov cl, byte ptr [esi+0x16]
        if ((c.ecx & 0xFF) != 0) goto loc_0031FE7B;  // 0031FE28 jnz 0x0031FE7B
    }
    c.ecx = c.eax;  // 0031FE2A mov ecx, eax
    c.ecx = c.ecx >> 4u;  // 0031FE2C shr ecx, 0x04
    if (((c.ecx & 0xFF) & 0x1u) != 0) goto loc_0031FE52;  // 0031FE32 jnz 0x0031FE52
    if ((c.ebx & 0xFF) != 0) goto loc_0031FE52;  // 0031FE36 jnz 0x0031FE52
    c.ecx = R32(c.esi + 0x10u);  // 0031FE38 mov ecx, [esi+0x10]
    c.eax = R32(c.ecx);  // 0031FE3B mov eax, [ecx]
    Push(c, 0x3ECCCCCDu);  // 0031FE3D push 0x3ECCCCCD
    Push(c, c.ebp);  // 0031FE42 push ebp
    Push(c, c.edx);  // 0031FE43 push edx
    CallAt(c, R32(c.eax + 0x94u), 0x0031FE4A);  // 0031FE44 call [eax+0x94]
    c.edi = Pop(c);  // 0031FE4A pop edi
    c.esi = Pop(c);  // 0031FE4B pop esi
    c.ebp = Pop(c);  // 0031FE4C pop ebp
    c.ebx = Pop(c);  // 0031FE4D pop ebx
    c.esp = c.esp + 0x8u;  // 0031FE4E add esp, 0x08
    return Ret(c);  // 0031FE51 ret
loc_0031FE52:
    c.ecx = R32(c.esi + 0x10u);  // 0031FE52 mov ecx, [esi+0x10]
    c.eax = c.eax >> 5u;  // 0031FE55 shr eax, 0x05
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_0031FEA6;  // 0031FE5A jnz 0x0031FEA6
    c.eax = R32(c.ecx);  // 0031FE5C mov eax, [ecx]
    Push(c, c.edx);  // 0031FE5E push edx
    CallAt(c, R32(c.eax + 0x90u), 0x0031FE65);  // 0031FE5F call [eax+0x90]
    c.edi = Pop(c);  // 0031FE65 pop edi
    c.esi = Pop(c);  // 0031FE66 pop esi
    c.ebp = Pop(c);  // 0031FE67 pop ebp
    c.ebx = Pop(c);  // 0031FE68 pop ebx
    c.esp = c.esp + 0x8u;  // 0031FE69 add esp, 0x08
    return Ret(c);  // 0031FE6C ret
loc_0031FE6D:
    c.eax = R32(c.esi + 0x10u);  // 0031FE6D mov eax, [esi+0x10]
    if (c.eax == 0) goto loc_0031FEAF;  // 0031FE72 jz 0x0031FEAF
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x16u)));  // 0031FE74 mov al, byte ptr [esi+0x16]
    if ((c.eax & 0xFF) == 0) goto loc_0031FEA3;  // 0031FE79 jz 0x0031FEA3
loc_0031FE7B:
    c.edx = R32(c.esi);  // 0031FE7B mov edx, [esi]
    Push(c, 0x64u);  // 0031FE7D push 0x64
    Push(c, c.edi);  // 0031FE7F push edi
    c.eax = c.esp + 0x1Cu;  // 0031FE80 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0031FE84 push eax
    c.ecx = c.esi;  // 0031FE85 mov ecx, esi
    CallAt(c, R32(c.edx + 0x90u), 0x0031FE8D);  // 0031FE87 call [edx+0x90]
    c.ecx = R32(c.esi + 0x10u);  // 0031FE8D mov ecx, [esi+0x10]
    c.eax = R32(c.eax);  // 0031FE90 mov eax, [eax]
    c.edx = R32(c.ecx);  // 0031FE92 mov edx, [ecx]
    Push(c, c.eax);  // 0031FE94 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0031FE9B);  // 0031FE95 call [edx+0x90]
    c.edi = Pop(c);  // 0031FE9B pop edi
    c.esi = Pop(c);  // 0031FE9C pop esi
    c.ebp = Pop(c);  // 0031FE9D pop ebp
    c.ebx = Pop(c);  // 0031FE9E pop ebx
    c.esp = c.esp + 0x8u;  // 0031FE9F add esp, 0x08
    return Ret(c);  // 0031FEA2 ret
loc_0031FEA3:
    c.ecx = R32(c.esi + 0x10u);  // 0031FEA3 mov ecx, [esi+0x10]
loc_0031FEA6:
    c.edx = R32(c.ecx);  // 0031FEA6 mov edx, [ecx]
    Push(c, c.edi);  // 0031FEA8 push edi
    CallAt(c, R32(c.edx + 0x90u), 0x0031FEAF);  // 0031FEA9 call [edx+0x90]
loc_0031FEAF:
    c.edi = Pop(c);  // 0031FEAF pop edi
    c.esi = Pop(c);  // 0031FEB0 pop esi
    c.ebp = Pop(c);  // 0031FEB1 pop ebp
    c.ebx = Pop(c);  // 0031FEB2 pop ebx
    c.esp = c.esp + 0x8u;  // 0031FEB3 add esp, 0x08
    return Ret(c);  // 0031FEB6 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0031FD80) { decomp::exact::UIMenuItem_UpdateColor(ctx); }

// the dialog in esi
DECOMP_FUNC(003141C0) {
    decomp::DialogMgr_DrawBackground(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the manager in ecx
namespace decomp::exact {
// DialogMgr_Draw: the selected button (+4 by +0xc, none below 0) drawn (+0x28), then the dialog (+0x1c, the inlined
// 0x314340): its backdrop; a normal dialog (+0x44 bit 2 clear) its body text (+0x2c) and its title (+0x28) when that
// has a string; a scrolling one, clipped to 180,140..460,340, its title placed at 320 and the scroll (+0x3c) plus
// 0x83EDCC, the body 0x8c below plus 20 a title line (+0xc4), and the body's window (+0x100) from the scroll
// (0x83EDC8) less the title's lines
static void DialogMgr_Draw(X86Context& c) {
    goto loc_0031F890;
loc_00314340:
    Push(c, c.ecx);  // 00314340 push ecx
    Push(c, c.ebx);  // 00314341 push ebx
    Push(c, c.esi);  // 00314342 push esi
    c.esi = c.eax;  // 00314343 mov esi, eax
    CallAt(c, 0x003141C0, 0x0031434A);  // 00314345 call 0x003141C0
    c.eax = 0u;  // 0031434A xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x44u)));  // 0031434C mov al, byte ptr [esi+0x44]
    c.eax = c.eax >> 2u;  // 0031434F shr eax, 0x02
    if (((c.eax & 0xFF) & 0x1u) == 0) {  // 00314354 jnz 0x003143BD
        Push(c, 0x0u);  // 00314356 push 0x00
        CallAt(c, 0x00062FC0, 0x0031435D);  // 00314358 call 0x00062FC0
        Push(c, 0x0u);  // 0031435D push 0x00
        CallAt(c, 0x0005E430, 0x00314364);  // 0031435F call 0x0005E430
        Push(c, 0x0u);  // 00314364 push 0x00
        CallAt(c, 0x0005E4B0, 0x0031436B);  // 00314366 call 0x0005E4B0
        Push(c, 0x0u);  // 0031436B push 0x00
        CallAt(c, 0x0005E490, 0x00314372);  // 0031436D call 0x0005E490
        c.ecx = R32(c.esi + 0x2Cu);  // 00314372 mov ecx, [esi+0x2C]
        c.edx = R32(c.ecx);  // 00314375 mov edx, [ecx]
        c.esp = c.esp + 0x10u;  // 00314377 add esp, 0x10
        CallAt(c, R32(c.edx + 0x3Cu), 0x0031437D);  // 0031437A call [edx+0x3C]
        c.ecx = R32(c.esi + 0x28u);  // 0031437D mov ecx, [esi+0x28]
        c.eax = R32(c.ecx);  // 00314380 mov eax, [ecx]
        c.edx = c.esp + 0x8u;  // 00314382 lea edx, [esp+0x08]
        Push(c, c.edx);  // 00314386 push edx
        CallAt(c, R32(c.eax + 0xA0u), 0x0031438D);  // 00314387 call [eax+0xA0]
        Push(c, 0x82DFEBu);  // 0031438D push 0x82DFEB
        Push(c, c.eax);  // 00314392 push eax
        CallAt(c, 0x0011D7C0, 0x00314398);  // 00314393 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00314398 add esp, 0x08
        SetLow8(c.ebx, (c.eax & 0xFF));  // 0031439B mov bl, al
        SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 0031439D neg bl
        SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // sbb bl, bl
        c.ecx = c.esp + 0x8u;  // 003143A1 lea ecx, [esp+0x08]
        SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 003143A5 inc bl
        CallAt(c, 0x0011D640, 0x003143AC);  // 003143A7 call 0x0011D640
        if ((c.ebx & 0xFF) != 0) {  // 003143AE jz 0x003143B8
            c.ecx = R32(c.esi + 0x28u);  // 003143B0 mov ecx, [esi+0x28]
            c.eax = R32(c.ecx);  // 003143B3 mov eax, [ecx]
            CallAt(c, R32(c.eax + 0x3Cu), 0x003143B8);  // 003143B5 call [eax+0x3C]
        }
        CallAt(c, 0x0005E730, 0x003143BD);  // 003143B8 call 0x0005E730
    }
    c.ecx = 0u;  // 003143BD xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x44u)));  // 003143BF mov cl, byte ptr [esi+0x44]
    c.ecx = c.ecx >> 2u;  // 003143C2 shr ecx, 0x02
    if (((c.ecx & 0xFF) & 0x1u) != 0) {  // 003143C8 jz 0x00314504
        Push(c, c.edi);  // 003143CE push edi
        Push(c, 0x0u);  // 003143CF push 0x00
        CallAt(c, 0x00062FC0, 0x003143D6);  // 003143D1 call 0x00062FC0
        Push(c, 0x0u);  // 003143D6 push 0x00
        CallAt(c, 0x0005E430, 0x003143DD);  // 003143D8 call 0x0005E430
        Push(c, 0x0u);  // 003143DD push 0x00
        CallAt(c, 0x0005E4B0, 0x003143E4);  // 003143DF call 0x0005E4B0
        Push(c, 0x0u);  // 003143E4 push 0x00
        CallAt(c, 0x0005E490, 0x003143EB);  // 003143E6 call 0x0005E490
        Push(c, 0x43AA0000u);  // 003143EB push 0x43AA0000
        Push(c, 0x43E60000u);  // 003143F0 push 0x43E60000
        Push(c, 0x430C0000u);  // 003143F5 push 0x430C0000
        Push(c, 0x43340000u);  // 003143FA push 0x43340000
        CallAt(c, 0x00061B70, 0x00314404);  // 003143FF call 0x00061B70
        c.ecx = R32(c.esi + 0x28u);  // 00314404 mov ecx, [esi+0x28]
        c.edx = R32(c.ecx);  // 00314407 mov edx, [ecx]
        c.esp = c.esp + 0x20u;  // 00314409 add esp, 0x20
        c.eax = c.esp + 0xCu;  // 0031440C lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00314410 push eax
        c.edi = 0u;  // 00314411 xor edi, edi
        CallAt(c, R32(c.edx + 0xA0u), 0x00314419);  // 00314413 call [edx+0xA0]
        Push(c, 0x82DFEBu);  // 00314419 push 0x82DFEB
        Push(c, c.eax);  // 0031441E push eax
        CallAt(c, 0x0011D7C0, 0x00314424);  // 0031441F call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00314424 add esp, 0x08
        SetLow8(c.ebx, (c.eax & 0xFF));  // 00314427 mov bl, al
        SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 00314429 neg bl
        SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // sbb bl, bl
        c.ecx = c.esp + 0xCu;  // 0031442D lea ecx, [esp+0x0C]
        SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 00314431 inc bl
        CallAt(c, 0x0011D640, 0x00314438);  // 00314433 call 0x0011D640
        if ((c.ebx & 0xFF) != 0) {  // 0031443A jz 0x0031444E
            c.ecx = R32(c.esi + 0x28u);  // 0031443C mov ecx, [esi+0x28]
            c.edx = R32(c.ecx);  // 0031443F mov edx, [ecx]
            CallAt(c, R32(c.edx + 0xC4u), 0x00314447);  // 00314441 call [edx+0xC4]
            c.eax = c.eax + 1u;  // 00314447 inc eax
            c.edi = c.eax + c.eax * 4;  // 00314448 lea edi, [eax+eax*4]
            c.edi = c.edi << 2u;  // 0031444B shl edi, 0x02
        }
        c.ecx = R32(c.esi + 0x28u);  // 0031444E mov ecx, [esi+0x28]
        LoadSS(c, 0, R32(c.esi + 0x3Cu));  // 00314451 movss xmm0, dword ptr [esi+0x3C]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EDCCu);  // 00314456 addss xmm0, [0x0083EDCC]
        c.eax = R32(c.ecx);  // 0031445E mov eax, [ecx]
        Push(c, c.ecx);  // 00314460 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 00314461 movss [esp], xmm0
        Push(c, 0x43A00000u);  // 00314466 push 0x43A00000
        CallAt(c, R32(c.eax + 0x7Cu), 0x0031446E);  // 0031446B call [eax+0x7C]
        c.ecx = R32(c.esi + 0x2Cu);  // 0031446E mov ecx, [esi+0x2C]
        c.edx = R32(c.ecx);  // 00314471 mov edx, [ecx]
        c.edi = c.edi + 0x8Cu;  // 00314473 add edi, 0x8C
        Push(c, c.ecx);  // 00314479 push ecx
        c.xmm[0].f[0] = float(int32_t(c.edi));  // 0031447A cvtsi2ss xmm0, edi
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x3Cu);  // 0031447E addss xmm0, [esi+0x3C]
        W32(c.esp, c.xmm[0].u[0]);  // 00314483 movss [esp], xmm0
        Push(c, 0x43A00000u);  // 00314488 push 0x43A00000
        CallAt(c, R32(c.edx + 0x7Cu), 0x00314490);  // 0031448D call [edx+0x7C]
        LoadSS(c, 0, R32(c.esi + 0x3Cu));  // 00314490 movss xmm0, dword ptr [esi+0x3C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDC8u);  // 00314495 mulss xmm0, [0x0083EDC8]
        c.ecx = R32(c.esi + 0x28u);  // 0031449D mov ecx, [esi+0x28]
        c.edx = R32(c.ecx);  // 003144A0 mov edx, [ecx]
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003144A2 cvttss2si eax, xmm0
        c.edi = c.edi | 0xFFFFFFFFu;  // 003144A6 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.eax;  // 003144A9 sub edi, eax
        c.eax = c.esp + 0xCu;  // 003144AB lea eax, [esp+0x0C]
        Push(c, c.eax);  // 003144AF push eax
        CallAt(c, R32(c.edx + 0xA0u), 0x003144B6);  // 003144B0 call [edx+0xA0]
        Push(c, 0x82DFEBu);  // 003144B6 push 0x82DFEB
        Push(c, c.eax);  // 003144BB push eax
        CallAt(c, 0x0011D7C0, 0x003144C1);  // 003144BC call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 003144C1 add esp, 0x08
        SetLow8(c.ebx, (c.eax & 0xFF));  // 003144C4 mov bl, al
        SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 003144C6 neg bl
        SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // sbb bl, bl
        c.ecx = c.esp + 0xCu;  // 003144CA lea ecx, [esp+0x0C]
        SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 003144CE inc bl
        CallAt(c, 0x0011D640, 0x003144D5);  // 003144D0 call 0x0011D640
        if ((c.ebx & 0xFF) != 0) {  // 003144D7 jz 0x003144EE
            c.ecx = R32(c.esi + 0x28u);  // 003144D9 mov ecx, [esi+0x28]
            c.edx = R32(c.ecx);  // 003144DC mov edx, [ecx]
            CallAt(c, R32(c.edx + 0x3Cu), 0x003144E1);  // 003144DE call [edx+0x3C]
            c.ecx = R32(c.esi + 0x28u);  // 003144E1 mov ecx, [esi+0x28]
            c.eax = R32(c.ecx);  // 003144E4 mov eax, [ecx]
            CallAt(c, R32(c.eax + 0xC4u), 0x003144EC);  // 003144E6 call [eax+0xC4]
            c.edi = c.edi - c.eax;  // 003144EC sub edi, eax
        }
        c.ecx = R32(c.esi + 0x2Cu);  // 003144EE mov ecx, [esi+0x2C]
        c.edx = R32(c.ecx);  // 003144F1 mov edx, [ecx]
        c.eax = c.edi + 0xCu;  // 003144F3 lea eax, [edi+0x0C]
        Push(c, c.eax);  // 003144F6 push eax
        Push(c, c.edi);  // 003144F7 push edi
        CallAt(c, R32(c.edx + 0x100u), 0x003144FE);  // 003144F8 call [edx+0x100]
        CallAt(c, 0x0005E730, 0x00314503);  // 003144FE call 0x0005E730
        c.edi = Pop(c);  // 00314503 pop edi
    }
    c.esi = Pop(c);  // 00314504 pop esi
    c.ebx = Pop(c);  // 00314505 pop ebx
    c.ecx = Pop(c);  // 00314506 pop ecx
    return Ret(c);  // 00314507 ret
loc_0031F890:
    Push(c, c.esi);  // 0031F890 push esi
    c.esi = c.ecx;  // 0031F891 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0031F893 mov eax, [esi+0x0C]
    if (int32_t(c.eax) >= 0) {  // 0031F898 jl 0x0031F8A5
        c.ecx = R32(c.esi + 0x4u);  // 0031F89A mov ecx, [esi+0x04]
        c.ecx = R32(c.ecx + c.eax * 4);  // 0031F89D mov ecx, [ecx+eax*4]
        c.edx = R32(c.ecx);  // 0031F8A0 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x28u), 0x0031F8A5);  // 0031F8A2 call [edx+0x28]
    }
    c.eax = R32(c.esi + 0x1Cu);  // 0031F8A5 mov eax, [esi+0x1C]
    c.esi = Pop(c);  // 0031F8A8 pop esi
    goto loc_00314340;  // 0031F8A9 jmp 0x00314340
}
}  // namespace decomp::exact
DECOMP_FUNC(0031F890) { decomp::exact::DialogMgr_Draw(ctx); }

// ---- from fe_misc.cpp ----
// Front-end leftovers, decompiled: the memory unit's "not enough blocks" message and the three free space checks that
// show it, the profile keyboard's backspace, the HUD weapon name's construction, a save slot's (and every slot's) set
// up, a profile's defaults, the profile menu's choice of a save slot and its slot texts, the autosave menu's slots
// read, and the difficulty menu's set up.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t X86Context::*kEbx = &X86Context::ebx;
constexpr uint32_t X86Context::*kEsi = &X86Context::esi;
constexpr uint32_t kStrncpy = 0x001EED80;  // strncpy (cdecl)

// the game's stack depth below the entry esp for the life of the scope (its pushes and locals), so the calls run on
// the same stack addresses as in the game (the C library keeps a stack address in a global)
struct Depth_fe_misc {
    uint32_t saved;
    explicit Depth_fe_misc(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~Depth_fe_misc() { t_ctx->esp = saved; }
};


// the "not enough blocks" dialog of the three free space checks, from the game's push esi (and edi) on: the blocks
// needed (0xd1610 of the save's size in bytes: 4 x 0xd1e10 + 2 x 0xd1ec0 + 5 x 0xd1ec0, as a 64-bit value; kept in
// the screen's +0x38 when there is one), the message printed into the game's 0x200-byte frame buffer
// (MemDlg_FormatNotEnoughBlocks), the dialog shown (UI_ShowDialog) with the given button handlers (0x12320), its
// first button selected and highlighted (0x31f4b0). entry the function's entry esp; answers eax with al 0
uint32_t NotEnoughBlocksDialog(uint32_t entry, uint32_t screen, std::initializer_list<uint32_t> handlers) {
    X86Context& c = *t_ctx;
    const uint32_t buffer = entry - 0x200;
    c.esp = entry - 0x208;  // sub esp 0x200, push esi and edi (or edi and esi)
    uint32_t esi = Call(0x000D1E10, {0x400}) << 2;
    c.esp = entry - 0x20C;  // the 0x400 stays on the stack
    esi = esi + Call(0x000D1EC0, {}) * 2;
    const uint32_t n = Call(0x000D1EC0, {});
    const uint32_t bytes = esi + n * 4 + n;
    const uint32_t blocks = CallRegs(0x000D1610, {{kEsi, esi}}, {bytes, uint32_t(int32_t(bytes) >> 31)});
    c.esp = entry - 0x208;
    if (screen != 0) at<uint32_t>(screen, 0x38) = blocks;
    Call(0x0032D130, {title_global<uint32_t>(0x0095F480), buffer});
    if (screen != 0) at<uint8_t>(screen, 0x41) = 1;
    uint32_t mgr = title_global<uint32_t>(0x0095F900);
    CallRegs(0x003319E0, {{kEax, buffer}, {kEsi, esi}}, {mgr, 0, 0, 0x0082DFEB, 1});
    const uint32_t* h = handlers.begin();
    for (size_t i = 0; i + 1 < handlers.size(); i += 2) {
        mgr = title_global<uint32_t>(0x0095F900);
        CallRegs(0x00012320, {{kEax, mgr}, {kEsi, esi}}, {h[i], h[i + 1]});
    }
    mgr = title_global<uint32_t>(0x0095F900);
    const uint32_t index = at<uint32_t>(mgr, 0x0C) != 0 ? 1u : 0u;
    const uint32_t list = at<uint32_t>(mgr, 4);
    const uint32_t eax = CallRegs(0x0031F4B0, {{kEax, (mgr & ~0xFFu) | 1}, {kEcx, index}, {kEdx, list}, {kEsi, esi},
                                               {&X86Context::edi, at<uint32_t>(list, index * 4)}}, {});
    c.esp = entry;
    return eax & ~0xFFu;
}

// MemDlg_CheckFreeSpace3: true (al 1) when a save already exists (0x30c300) or the device has room (0x31ac60); else
// the "not enough blocks" dialog shown with its continue button (0x82b0f4: 0x3125d0) and false
uint32_t MemDlg_CheckFreeSpace3() {
    const uint32_t entry = t_ctx->esp;
    Depth_fe_misc d(0x200);
    uint32_t eax = Call(0x0030C300, {});
    if (eax & 0xFF) return (eax & ~0xFFu) | 1;
    eax = Call(0x0031AC60, {});
    if (eax & 0xFF) return (eax & ~0xFFu) | 1;
    return NotEnoughBlocksDialog(entry, 0, {0x0082B0F4, 0x003125D0});
}

// MemDlg_CheckFreeSpace2: with room (as above) the save menu's warning (0x312870) shown unless 0x8dd1d0, and true;
// else the dialog with its continue (0x31b2e0) and back (0x82b0d8: 0x335410) buttons, and false
uint32_t MemDlg_CheckFreeSpace2() {
    const uint32_t entry = t_ctx->esp;
    Depth_fe_misc d(0x200);
    uint32_t eax = Call(0x0030C300, {});
    if ((eax & 0xFF) == 0) {
        eax = Call(0x0031AC60, {});
        if ((eax & 0xFF) == 0) return NotEnoughBlocksDialog(entry, 0, {0x0082B0F4, 0x0031B2E0, 0x0082B0D8, 0x00335410});
    }
    eax = (eax & ~0xFFu) | title_global<uint8_t>(0x008DD1D0);
    if ((eax & 0xFF) == 0) eax = CallRegs(0x00312870, {{kEax, eax}}, {});  // it sets only al
    return (eax & ~0xFFu) | 1;
}

// MemDlg_CheckFreeSpace (ecx the screen, al whether to check): true unless asked to check and there is no room; then
// the dialog with its continue (0x334410) and back (0x30d040) buttons, the blocks kept in the screen's +0x38 and its
// +0x41 set, and false
uint32_t MemDlg_CheckFreeSpace(uint32_t screen, uint32_t eax) {
    const uint32_t entry = t_ctx->esp;
    if ((eax & 0xFF) == 0) return eax | 1;
    Depth_fe_misc d(0x204);  // sub esp 0x200, push edi
    eax = CallRegs(0x0030C300, {{&X86Context::edi, screen}}, {});
    if (eax & 0xFF) return (eax & ~0xFFu) | 1;
    eax = CallRegs(0x0031AC60, {{&X86Context::edi, screen}}, {});
    if (eax & 0xFF) return (eax & ~0xFFu) | 1;
    return NotEnoughBlocksDialog(entry, screen, {0x0082B0F4, 0x00334410, 0x0082B0D8, 0x0030D040});
}


// a button added to the open dialog (the screen manager's top screen): its text (+0x30) set, its handler kept at
// +0x38 + 4 n, the button enabled (+0x20 with 0) and the count (+0x34) moved on; answers the dialog
uint32_t DialogAddButton(uint32_t text, uint32_t handler) {
    const uint32_t mgr = title_global<uint32_t>(0x0095F900);
    const uint32_t dialog = at<uint32_t>(at<uint32_t>(mgr, 4), (at<uint32_t>(mgr, 0x0C) != 0 ? 1u : 0u) * 4);
    uint32_t n = at<uint32_t>(dialog, 0x34);
    uint32_t button = at<uint32_t>(at<uint32_t>(dialog, 4), n * 4);
    uint32_t vtable = at<uint32_t>(button, 0);
    CallRegs(at<uint32_t>(vtable, 0x30), {{kEcx, button}, {kEdx, vtable}, {kEax, n}, {kEsi, dialog}}, {text});
    n = at<uint32_t>(dialog, 0x34);
    at<uint32_t>(dialog, n * 4 + 0x38) = handler;
    n = at<uint32_t>(dialog, 0x34);
    button = at<uint32_t>(at<uint32_t>(dialog, 4), n * 4);
    vtable = at<uint32_t>(button, 0);
    CallRegs(at<uint32_t>(vtable, 0x20), {{kEcx, button}, {kEax, vtable}, {kEdx, at<uint32_t>(dialog, 4)}, {kEsi, dialog}}, {0});
    at<uint32_t>(dialog, 0x34) += 1;
    return dialog;
}

// MemDlg_CheckSaveDevice (eax the device status; the "device found" flag, ret 4): true (al 1) unless the status is
// -2 or no device was found; then the "no storage" dialog (0x82ad74) shown with its continue (0x334410) and retry
// (0x82af70: 0x338470) buttons, the first selected, and false
uint32_t MemDlg_CheckSaveDevice(uint32_t status, uint8_t found) {
    if (status != 0xFFFFFFFEu) {
        if (found != 0) return (status & ~0xFFu) | 1;
    }
    Depth_fe_misc d(8);  // push esi, edi
    uint32_t mgr = title_global<uint32_t>(0x0095F900);
    CallRegs(0x003319E0, {{kEax, 0x0082AD74}}, {mgr, 0, 0, 0x0082DFEB, 1});
    DialogAddButton(0x0082B0F4, 0x00334410);
    const uint32_t dialog = DialogAddButton(0x0082AF70, 0x00338470);
    mgr = title_global<uint32_t>(0x0095F900);
    const uint32_t index = at<uint32_t>(mgr, 0x0C) != 0 ? 1u : 0u;
    const uint32_t list = at<uint32_t>(mgr, 4);
    const uint32_t eax = CallRegs(0x0031F4B0, {{kEax, (mgr & ~0xFFu) | 1}, {kEcx, index}, {kEdx, list}, {kEsi, dialog},
                                               {&X86Context::edi, at<uint32_t>(list, index * 4)}}, {});
    return eax & ~0xFFu;
}

}  // namespace
}  // namespace

// two stack arguments, the buffer second (ret 8)
namespace decomp::exact {
// MemDlg_FormatNotEnoughBlocks (two stack arguments, the first unused; ret 8): the save device's free blocks read
// (0xd1e10 with 0x400, then 0xd1ec0 twice), the message (0x82aabc) and the blocks unit (0x82aa9c) localized, and
// "%s %d"-style text 0x82b1c8 printed into the buffer with the message and the blocks needed (0x31ac10 of the unit)
static void MemDlg_FormatNotEnoughBlocks(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0032D130 push esi
    Push(c, c.edi);  // 0032D131 push edi
    Push(c, 0x400u);  // 0032D132 push 0x400
    CallAt(c, 0x000D1E10, 0x0032D13C);  // 0032D137 call 0x000D1E10
    c.esp = c.esp + 0x4u;  // 0032D13C add esp, 0x04
    CallAt(c, 0x000D1EC0, 0x0032D144);  // 0032D13F call 0x000D1EC0
    CallAt(c, 0x000D1EC0, 0x0032D149);  // 0032D144 call 0x000D1EC0
    c.esi = R32(0x95F5D8u);  // 0032D149 mov esi, [0x0095F5D8]
    c.edi = 0x82AABCu;  // 0032D14F mov edi, 0x82AABC
    c.eax = c.edi;  // 0032D154 mov eax, edi
    CallAt(c, 0x00024440, 0x0032D15B);  // 0032D156 call 0x00024440
    Push(c, c.eax);  // 0032D15B push eax
    c.eax = c.esi;  // 0032D15C mov eax, esi
    CallAt(c, 0x002984F0, 0x0032D163);  // 0032D15E call 0x002984F0
    if (c.eax == 0) goto loc_0032D173;  // 0032D165 jz 0x0032D173
    c.edi = R32(c.eax + 0x8u);  // 0032D167 mov edi, [eax+0x08]
    if (c.edi != 0) goto loc_0032D173;  // 0032D16C jnz 0x0032D173
    c.edi = 0x8379B4u;  // 0032D16E mov edi, 0x8379B4
loc_0032D173:
    c.esi = 0x82AA9Cu;  // 0032D173 mov esi, 0x82AA9C
    Push(c, c.ebx);  // 0032D178 push ebx
    c.ebx = R32(0x95F5D8u);  // 0032D179 mov ebx, [0x0095F5D8]
    c.eax = c.esi;  // 0032D17F mov eax, esi
    CallAt(c, 0x00024440, 0x0032D186);  // 0032D181 call 0x00024440
    Push(c, c.eax);  // 0032D186 push eax
    c.eax = c.ebx;  // 0032D187 mov eax, ebx
    CallAt(c, 0x002984F0, 0x0032D18E);  // 0032D189 call 0x002984F0
    ua = c.eax;
    c.ebx = Pop(c);  // 0032D190 pop ebx
    if (ua == 0) goto loc_0032D19F;  // 0032D191 jz 0x0032D19F
    c.esi = R32(c.eax + 0x8u);  // 0032D193 mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_0032D19F;  // 0032D198 jnz 0x0032D19F
    c.esi = 0x8379B4u;  // 0032D19A mov esi, 0x8379B4
loc_0032D19F:
    Push(c, c.esi);  // 0032D19F push esi
    CallAt(c, 0x0031AC10, 0x0032D1A5);  // 0032D1A0 call 0x0031AC10
    Push(c, c.eax);  // 0032D1A5 push eax
    c.eax = R32(c.esp + 0x18u);  // 0032D1A6 mov eax, [esp+0x18]
    Push(c, c.edi);  // 0032D1AA push edi
    Push(c, 0x82B1C8u);  // 0032D1AB push 0x82B1C8
    Push(c, c.eax);  // 0032D1B0 push eax
    CallAt(c, 0x001EE901, 0x0032D1B6);  // 0032D1B1 call 0x001EE901
    c.esp = c.esp + 0x14u;  // 0032D1B6 add esp, 0x14
    c.edi = Pop(c);  // 0032D1B9 pop edi
    c.esi = Pop(c);  // 0032D1BA pop esi
    return Ret(c, 0x8);  // 0032D1BB ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(0032D130) { decomp::exact::MemDlg_FormatNotEnoughBlocks(ctx); }

// the list in ebx; the slot and the keep flag (ret 8)
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void SaveSlot_Init(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95E7F8u)));  // 0030C4D0 mov al, byte ptr [0x0095E7F8]
    ua = (c.eax & 0xFF);
    Push(c, c.ebp);  // 0030C4D7 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 0030C4D8 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 0030C4DC push esi
    Push(c, c.edi);  // 0030C4DD push edi
    W8(0x8D50DDu, uint8_t(0x0u));  // 0030C4DE mov byte ptr [0x008D50DD], 0x00
    Push(c, 0x19u);  // 0030C4E5 push 0x19
    if (ua != 0) {  // 0030C4E7 jz 0x0030C4FB
        c.eax = c.ebp;  // 0030C4E9 mov eax, ebp
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3CCu));  // 0030C4EB imul eax, eax, 0x3CC
        c.edi = c.eax + c.ebx * 1;  // 0030C4F1 lea edi, [eax+ebx*1]
        Push(c, 0x82AB00u);  // 0030C4F4 push 0x82AB00
        goto loc_0030C50B;  // 0030C4F9 jmp 0x0030C50B
    }
    c.ecx = c.ebp;  // 0030C4FB mov ecx, ebp
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3CCu));  // 0030C4FD imul ecx, ecx, 0x3CC
    c.edi = c.ecx + c.ebx * 1;  // 0030C503 lea edi, [ecx+ebx*1]
    Push(c, 0x82AAF8u);  // 0030C506 push 0x82AAF8
loc_0030C50B:
    c.esi = c.edi + 0x28Cu;  // 0030C50B lea esi, [edi+0x28C]
    Push(c, c.esi);  // 0030C511 push esi
    CallAt(c, 0x001EED80, 0x0030C517);  // 0030C512 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 0030C517 add esp, 0x0C
    Push(c, 0xCu);  // 0030C51A push 0x0C
    CallAt(c, 0x000D0C80, 0x0030C521);  // 0030C51C call 0x000D0C80
    Push(c, c.eax);  // 0030C521 push eax
    c.edi = c.edi + 0x64Cu;  // 0030C522 add edi, 0x64C
    Push(c, c.edi);  // 0030C528 push edi
    CallAt(c, 0x001EED80, 0x0030C52E);  // 0030C529 call 0x001EED80
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x20u)));  // 0030C52E mov al, byte ptr [esp+0x20]
    c.esp = c.esp + 0xCu;  // 0030C532 add esp, 0x0C
    ua = (c.eax & 0xFF);
    W8(c.ebx + c.ebp * 1 + 0x11E7u, uint8_t(0x1u));  // 0030C537 mov byte ptr [ebx+ebp*1+0x11E7], 0x01
    if (ua == 0) {  // 0030C53F jnz 0x0030C548
        c.ecx = c.ebx;  // 0030C541 mov ecx, ebx
        CallAt(c, 0x0030C1A0, 0x0030C548);  // 0030C543 call 0x0030C1A0
    }
    Push(c, 0x400u);  // 0030C548 push 0x400
    CallAt(c, 0x000D1E10, 0x0030C552);  // 0030C54D call 0x000D1E10
    c.edi = R32(c.ebx + c.ebp * 4 + 0x11C0u);  // 0030C552 mov edi, [ebx+ebp*4+0x11C0]
    c.ecx = c.eax;  // 0030C559 mov ecx, eax
    c.edx = c.ecx;  // 0030C55B mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 0030C55D shr ecx, 0x02
    c.eax = 0u;  // 0030C560 xor eax, eax
    x86_rep_stos(c, kernel::g_base, 4);  // 0030C562 rep stosd
    c.ecx = c.edx;  // 0030C564 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0030C566 and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 0030C569 rep stosb
    c.edi = R32(c.ebx + c.ebp * 4 + 0x11C0u);  // 0030C56B mov edi, [ebx+ebp*4+0x11C0]
    c.ecx = 0xF3u;  // 0030C572 mov ecx, 0xF3
    x86_rep_movs(c, kernel::g_base, 4);  // 0030C577 rep movsd
    c.eax = R32(c.ebx + c.ebp * 4 + 0x11C0u);  // 0030C579 mov eax, [ebx+ebp*4+0x11C0]
    SetLow8(c.ecx, uint32_t(R8(c.ebx + 0x11E6u)));  // 0030C580 mov cl, byte ptr [ebx+0x11E6]
    c.edx = c.ebx + 0x4u;  // 0030C586 lea edx, [ebx+0x04]
    Push(c, c.edx);  // 0030C589 push edx
    W8(c.eax + 0x3CCu, uint8_t((c.ecx & 0xFF)));  // 0030C58A mov byte ptr [eax+0x3CC], cl
    CallAt(c, 0x000D2620, 0x0030C595);  // 0030C590 call 0x000D2620
    c.esp = c.esp + 0x8u;  // 0030C595 add esp, 0x08
    c.edi = Pop(c);  // 0030C598 pop edi
    c.esi = Pop(c);  // 0030C599 pop esi
    W32(c.ebx + 0x11E0u, c.ebp);  // 0030C59A mov [ebx+0x11E0], ebp
    c.ebp = Pop(c);  // 0030C5A0 pop ebp
    return Ret(c, 0x8);  // 0030C5A1 ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(0030C4D0) { decomp::exact::SaveSlot_Init(ctx); }

DECOMP_FUNC(00333E20) {
    ctx.eax = decomp::MemDlg_CheckFreeSpace3();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00335460) {
    ctx.eax = decomp::MemDlg_CheckFreeSpace2();
    decomp::ReturnCdecl(ctx);
}

// the screen in ecx, the check flag in al
DECOMP_FUNC(003344E0) {
    ctx.eax = decomp::MemDlg_CheckFreeSpace(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the device status in eax; the found flag (ret 4)
DECOMP_FUNC(003345D0) {
    ctx.eax = decomp::MemDlg_CheckSaveDevice(ctx.eax, uint8_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}


// the save list (ret 4)
namespace decomp::exact {
// SaveSlot_InitAll (the save list, ret 4): every slot set up as by SaveSlot_Init from a default profile made in the
// game's frame (0x32cf50: its +0xe8 -1; its first byte cleared again for each slot): the name and device, the slot
// marked used, the profile copied into it (+0x1c, 0xe9 words), its save buffer cleared and given the slot's 0xf3
// words, its +0x3cc the list's +0x11e6; then the profile written (0xd2620) and the count 4 kept at +0x11e0
static void SaveSlot_InitAll(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x3A8u;  // 0032D200 sub esp, 0x3A8
    Push(c, c.ebx);  // 0032D206 push ebx
    Push(c, c.ebp);  // 0032D207 push ebp
    Push(c, c.esi);  // 0032D208 push esi
    Push(c, c.edi);  // 0032D209 push edi
    c.esi = c.esp + 0x14u;  // 0032D20A lea esi, [esp+0x14]
    W8(0x8D50DDu, uint8_t(0x0u));  // 0032D20E mov byte ptr [0x008D50DD], 0x00
    W32(c.esp + 0xFCu, 0xFFFFFFFFu);  // 0032D215 mov dword ptr [esp+0xFC], 0xFFFFFFFF
    CallAt(c, 0x0032CF50, 0x0032D225);  // 0032D220 call 0x0032CF50
    c.esi = R32(c.esp + 0x3BCu);  // 0032D225 mov esi, [esp+0x3BC]
    W32(c.esp + 0x10u, 0x0u);  // 0032D22C mov dword ptr [esp+0x10], 0x00
    c.ebp = c.esi + 0x11C0u;  // 0032D234 lea ebp, [esi+0x11C0]
    c.ebx = c.esi + 0x28Cu;  // 0032D23A lea ebx, [esi+0x28C]
loc_0032D240:
    SetLow8(c.eax, uint32_t(R8(0x95E7F8u)));  // 0032D240 mov al, byte ptr [0x0095E7F8]
    ua = (c.eax & 0xFF);
    Push(c, 0x19u);  // 0032D247 push 0x19
    if (ua != 0) {  // 0032D249 jz 0x0032D252
        Push(c, 0x82AB00u);  // 0032D24B push 0x82AB00
        goto loc_0032D257;  // 0032D250 jmp 0x0032D257
    }
    Push(c, 0x82AAF8u);  // 0032D252 push 0x82AAF8
loc_0032D257:
    Push(c, c.ebx);  // 0032D257 push ebx
    CallAt(c, 0x001EED80, 0x0032D25D);  // 0032D258 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 0032D25D add esp, 0x0C
    Push(c, 0xCu);  // 0032D260 push 0x0C
    c.edi = c.ebx + 0x1Cu;  // 0032D262 lea edi, [ebx+0x1C]
    CallAt(c, 0x000D0C80, 0x0032D26A);  // 0032D265 call 0x000D0C80
    Push(c, c.eax);  // 0032D26A push eax
    c.eax = c.edi + 0x3A4u;  // 0032D26B lea eax, [edi+0x3A4]
    Push(c, c.eax);  // 0032D271 push eax
    CallAt(c, 0x001EED80, 0x0032D277);  // 0032D272 call 0x001EED80
    c.ecx = R32(c.esp + 0x1Cu);  // 0032D277 mov ecx, [esp+0x1C]
    W8(c.esi + c.ecx * 1 + 0x11E7u, uint8_t(0x1u));  // 0032D27B mov byte ptr [esi+ecx*1+0x11E7], 0x01
    c.ecx = 0xE9u;  // 0032D283 mov ecx, 0xE9
    c.esi = c.esp + 0x20u;  // 0032D288 lea esi, [esp+0x20]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0032D28C mov byte ptr [esp+0x20], 0x00
    Push(c, 0x400u);  // 0032D291 push 0x400
    x86_rep_movs(c, kernel::g_base, 4);  // 0032D296 rep movsd
    CallAt(c, 0x000D1E10, 0x0032D29D);  // 0032D298 call 0x000D1E10
    c.edi = R32(c.ebp);  // 0032D29D mov edi, [ebp]
    c.ecx = c.eax;  // 0032D2A0 mov ecx, eax
    c.edx = c.ecx;  // 0032D2A2 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 0032D2A4 shr ecx, 0x02
    c.eax = 0u;  // 0032D2A7 xor eax, eax
    x86_rep_stos(c, kernel::g_base, 4);  // 0032D2A9 rep stosd
    c.ecx = c.edx;  // 0032D2AB mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0032D2AD and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 0032D2B0 rep stosb
    c.edi = R32(c.ebp);  // 0032D2B2 mov edi, [ebp]
    c.esi = c.ebx;  // 0032D2B5 mov esi, ebx
    c.ecx = 0xF3u;  // 0032D2B7 mov ecx, 0xF3
    x86_rep_movs(c, kernel::g_base, 4);  // 0032D2BC rep movsd
    c.ecx = R32(c.esp + 0x3CCu);  // 0032D2BE mov ecx, [esp+0x3CC]
    c.eax = R32(c.ebp);  // 0032D2C5 mov eax, [ebp]
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x11E6u)));  // 0032D2C8 mov dl, byte ptr [ecx+0x11E6]
    W8(c.eax + 0x3CCu, uint8_t((c.edx & 0xFF)));  // 0032D2CE mov byte ptr [eax+0x3CC], dl
    c.eax = R32(c.esp + 0x20u);  // 0032D2D4 mov eax, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 0032D2D8 add esp, 0x10
    c.eax = c.eax + 1u;  // 0032D2DB inc eax
    c.ebp = c.ebp + 0x4u;  // 0032D2DC add ebp, 0x04
    c.ebx = c.ebx + 0x3CCu;  // 0032D2DF add ebx, 0x3CC
    ua = c.eax; ub = 0x4u;
    W32(c.esp + 0x10u, c.eax);  // 0032D2E8 mov [esp+0x10], eax
    c.esi = c.ecx;  // 0032D2EC mov esi, ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_0032D240;  // 0032D2EE jl 0x0032D240
    c.eax = c.esi + 0x4u;  // 0032D2F4 lea eax, [esi+0x04]
    Push(c, c.eax);  // 0032D2F7 push eax
    CallAt(c, 0x000D2620, 0x0032D2FD);  // 0032D2F8 call 0x000D2620
    c.ecx = R32(c.esp + 0x14u);  // 0032D2FD mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0032D301 add esp, 0x04
    c.edi = Pop(c);  // 0032D304 pop edi
    W32(c.esi + 0x11E0u, c.ecx);  // 0032D305 mov [esi+0x11E0], ecx
    c.esi = Pop(c);  // 0032D30B pop esi
    c.ebp = Pop(c);  // 0032D30C pop ebp
    c.ebx = Pop(c);  // 0032D30D pop ebx
    c.esp = c.esp + 0x3A8u;  // 0032D30E add esp, 0x3A8
    return Ret(c, 0x4);  // 0032D314 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0032D200) { decomp::exact::SaveSlot_InitAll(ctx); }

// ---- from fe_options.cpp ----
// The front end's options and profile screens, decompiled: the options and gameplay screens' selection restored (with
// the background movie opened once), the advanced options' resume, the single player screen's update, an option
// item's next value, the create profile screen's select and finish, the autosave slot.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// the game's stack depth below the entry esp for the life of the scope (its pushes and locals), so the calls run on
// the same stack addresses as in the game (some callees keep a stack address in a global)
struct Depth_fe_options {
    uint32_t saved;
    explicit Depth_fe_options(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~Depth_fe_options() { t_ctx->esp = saved; }
};

// UIOptionItem_Next: the option's index (+0x18) moved on, wrapping at the count (+0x1c), the select sound played,
// the text (+0x10, its +0x78) set to the value's name (+6 into the entry of the table +0x20) or none; ax -1
uint32_t UIOptionItem_Next(uint32_t item) {
    Depth_fe_options d(4);  // push ebx
    at<int16_t>(item, 0x18) = int16_t(at<uint16_t>(item, 0x18) + 1);
    if (!(at<int16_t>(item, 0x18) < at<int16_t>(item, 0x1C))) at<int16_t>(item, 0x18) = 0;
    CallRegs(0x0032E310, {{kEbx, item}}, {});
    uint32_t entry = at<uint32_t>(at<uint32_t>(item, 0x20), uint32_t(int32_t(at<int16_t>(item, 0x18))) * 4);
    const uint32_t text = at<uint32_t>(item, 0x10);
    const uint32_t vtable = at<uint32_t>(text, 0);
    if (entry != 0) entry += 6;
    const uint32_t eax = CallRegs(at<uint32_t>(vtable, 0x78), {{kEcx, text}, {kEdx, vtable}, {kEbx, item}, {kEax, entry}}, {entry});
    return eax | 0xFFFF;
}
}  // namespace
}  // namespace

// the item in ecx
DECOMP_FUNC(0032E540) {
    ctx.eax = decomp::UIOptionItem_Next(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// ---- from fe_screens.cpp ----
// The front end's screens shown again (their selection restored): the generic UIMenu one, the mission loading
// screens with their mission ranges, the bonus characters' labels, the special concept art's pages and the chapter
// menu's left and right, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Every screen is a UIMenu (ui_menu.cpp): +0 the vtable, +4 its items, +0x22 the selected item and +0x24 the one to
// fall back to (16-bit, -1 none), +0x2a flags, +0x32 a byte reset to 0xff. Menu vtable: +0x10 refresh, +0x1c, +0x34
// (nothing selectable), +0x88 select (index, flag), +0x8c. Item vtable: +0x20 enable (flag), +0x24 whether it refuses
// selection (al), +0x30 text, +0x6c text, +0x7c alpha, +0x9c a float. Every call gets the registers the game's code
// leaves at it (the vtable in eax or edx, the object in ecx, the menu in esi, edi or ebx as the game keeps it).
namespace decomp {
namespace {
constexpr uint32_t kChapter = 0x008DCE48;           // the chapter reached
constexpr uint32_t X86Context::*kEdi = &X86Context::edi;

// the game's stack depth for the life of the scope with one register pushed there, as the game's push does
struct Pushed {
    uint32_t saved;
    explicit Pushed(uint32_t value) : saved(t_ctx->esp) {
        t_ctx->esp -= 4;
        kernel::W32(t_ctx->esp, value);
    }
    ~Pushed() { t_ctx->esp = saved; }
};

uint32_t Vtable(uint32_t object) { return at<uint32_t>(object, 0); }
uint32_t Slot(uint32_t object, uint32_t slot) { return at<uint32_t>(Vtable(object), slot); }

// the game's jmp to another method at the caller's own depth: the call puts its return address in the dead return
// slot, which is put back after
uint32_t TailJump(uint32_t fn, std::initializer_list<RegArg> regs) {
    X86Context& c = *t_ctx;
    const uint32_t return_slot = kernel::R32(c.esp);
    c.esp += 4;
    const uint32_t eax = CallRegs(fn, regs, {});
    c.esp -= 4;
    kernel::W32(c.esp, return_slot);
    return eax;
}

// the selection put back: the fallback (+0x24) when there is none; a selection whose item takes it is selected again
// (+0x88 with the index, 0), else the menu's +0x34; +0x32 reset; then by the flags (+0x2a) bit 0 the menu's +0x8c with
// the index, or bit 6 a jmp to its +0x1c. eax the last call's, or the caller's with the selection in ax
uint32_t UIMenu_RestoreSelection(uint32_t menu, uint32_t eax) {
    uint8_t flags;
    {
        Pushed esi(t_ctx->esi);
        if (at<uint16_t>(menu, 0x22) == 0xFFFF) {
            eax = (eax & 0xFFFF0000u) | at<uint16_t>(menu, 0x24);
            at<uint16_t>(menu, 0x22) = uint16_t(eax);
        }
        eax = (eax & 0xFFFF0000u) | at<uint16_t>(menu, 0x22);
        bool refused = true;
        if (uint16_t(eax) != 0xFFFF) {
            const uint32_t items = at<uint32_t>(menu, 4);
            const uint32_t item = at<uint32_t>(items, uint32_t(int32_t(int16_t(eax))) * 4);
            const uint32_t ivt = Vtable(item);
            eax = CallRegs(at<uint32_t>(ivt, 0x24), {{kEcx, item}, {kEax, ivt}, {kEdx, items}, {kEsi, menu}}, {});
            refused = (eax & 0xFF) != 0;
        }
        if (!refused) {
            const uint32_t selected = uint32_t(int32_t(at<int16_t>(menu, 0x22)));
            const uint32_t vt = Vtable(menu);
            eax = CallRegs(at<uint32_t>(vt, 0x88), {{kEcx, menu}, {kEax, selected}, {kEdx, vt}, {kEsi, menu}},
                           {selected, 0});
        } else {
            const uint32_t vt = Vtable(menu);
            eax = CallRegs(at<uint32_t>(vt, 0x34), {{kEcx, menu}, {kEax, eax}, {kEdx, vt}, {kEsi, menu}}, {});
        }
        flags = at<uint8_t>(menu, 0x2A);
        at<uint8_t>(menu, 0x32) = 0xFF;
        if (flags & 1) {
            const uint32_t selected = uint32_t(int32_t(at<int16_t>(menu, 0x22)));
            const uint32_t vt = Vtable(menu);
            return CallRegs(at<uint32_t>(vt, 0x8C), {{kEcx, menu}, {kEax, vt}, {kEsi, menu}}, {selected});
        }
        if (!((flags >> 6) & 1)) return eax;
    }
    const uint32_t vt = Vtable(menu);
    return TailJump(at<uint32_t>(vt, 0x1C), {{kEcx, menu}, {kEax, vt}, {kEdx, uint32_t(flags >> 6)}});
}

// a chapter picture of a loading screen: its field, the chapter from which it is shown, whether the game's code reads
// the chapter into eax before it and whether it calls through eax (else edx) holding the vtable
struct ChapterPicture {
    uint32_t field;
    int32_t from;
    bool loads_chapter, vtable_in_eax;
};

// a loading screen's missions up to first (eax, from 0) shown (alpha 1 through +0x7c) and, with bl, given the
// screen's color (+0x70: the 4 bytes before flag, set to 0x40 0x40 0x40 0xff once, bit 0 of flag); its chapter
// pictures shown from their chapters and, with bl, colored from the next one past. edi the menu; eax the last call's,
// the chapter or as given
template <size_t N>
uint32_t LoadMenu_ShowMissions(uint32_t menu, int32_t first, uint8_t bl, uint32_t flag,
                               const ChapterPicture (&pictures)[N]) {
    const uint32_t color = flag - 4;
    uint32_t eax = uint32_t(first);
    if (!(title_global<uint8_t>(flag) & 1)) {
        title_global<uint32_t>(flag) |= 1;
        title_global<uint8_t>(color) = 0x40;
        title_global<uint8_t>(color + 1) = 0x40;
        title_global<uint8_t>(color + 2) = 0x40;
        title_global<uint8_t>(color + 3) = 0xFF;
    }
    Pushed ebp(t_ctx->ebp);
    Pushed esi(t_ctx->esi);
    if (first >= 0) {
        for (int32_t i = 0; i <= first; i++) {
            const uint32_t o = at<uint32_t>(menu, 0x48 + uint32_t(i) * 4);
            eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, Vtable(o)}, {kEdi, menu}}, {0x3F800000});  // 1.0f
            if (bl) {
                const uint32_t rgba = title_global<uint32_t>(color);
                eax = CallRegs(Slot(o, 0x70), {{kEcx, o}, {kEax, rgba}, {kEdx, Vtable(o)}, {kEdi, menu}}, {rgba});
            }
        }
    }
    for (const ChapterPicture& p : pictures) {
        if (p.loads_chapter) eax = title_global<uint32_t>(kChapter);
        if (title_global<int32_t>(kChapter) < p.from) continue;
        const uint32_t o = at<uint32_t>(menu, p.field);
        if (p.vtable_in_eax)
            eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, Vtable(o)}, {kEdi, menu}}, {0x3F800000});
        else
            eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, eax}, {kEdx, Vtable(o)}, {kEdi, menu}}, {0x3F800000});
    }
    if (!bl) return eax;
    for (const ChapterPicture& p : pictures) {
        if (title_global<int32_t>(kChapter) <= p.from + 1) continue;
        const uint32_t o = at<uint32_t>(menu, p.field), rgba = title_global<uint32_t>(color);
        eax = CallRegs(Slot(o, 0x70), {{kEcx, o}, {kEax, Vtable(o)}, {kEdx, rgba}, {kEdi, menu}}, {rgba});
    }
    return eax;
}

constexpr ChapterPicture kSicilyPictures[] = {{0x98, 6, false, false}, {0x9C, 7, true, true}, {0xA0, 8, true, false}};
constexpr ChapterPicture kAfricaPictures[] = {{0x10C, 1, false, false}, {0x110, 2, false, true},
                                              {0x114, 3, true, false}, {0x118, 4, false, true},
                                              {0x11C, 5, true, false}};
}  // namespace
}  // namespace

DECOMP_FUNC(00314B20) {
    ctx.eax = decomp::UIMenu_RestoreSelection(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the loading screens' missions shown: the first in eax, the color flag in bl, the menu in edi
DECOMP_FUNC(00313120) {
    ctx.eax = decomp::LoadMenu_ShowMissions(ctx.edi, int32_t(ctx.eax), uint8_t(ctx.ebx), 0x0098B810,
                                            decomp::kSicilyPictures);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00313360) {
    ctx.eax = decomp::LoadMenu_ShowMissions(ctx.edi, int32_t(ctx.eax), uint8_t(ctx.ebx), 0x0098B820,
                                            decomp::kAfricaPictures);
    decomp::ReturnCdecl(ctx);
}

// ---- from ui_menu.cpp ----
// The front end's menus, dialogs and screen managers: their destructors, updates and small helpers, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The menus are C++ objects of the game (thiscall: the object in ecx, some of the game's own helpers take it in eax or
// esi). A UIMenu: +0 the vtable, +4 its items (an array of pointers), +0x22 the selected item (a short), +0x26 the
// item count (a short), +0x2c the handle of its select sound. A screen manager: +4 its screens, +0xc the active one,
// +0x14 their count. Slot 0 of every vtable is the deleting destructor (flags on the stack, bit 0 frees).
namespace decomp {
namespace {

constexpr uint32_t kFree = 0x000428D0;             // Z_Free (cdecl)
constexpr uint32_t kAlignedFree = 0x000939B0;      // Mem_AlignedFree (cdecl)
constexpr uint32_t kStringRelease = 0x0011D640;    // ScriptString_Release (thiscall: ecx the string)
constexpr uint32_t kStopChannel = 0x002C3400;      // S_StopChannel (edi the channel)
constexpr uint32_t kPtrVectorResize = 0x00013970;  // a pointer vector resized (esi the vector, ebx the size)
constexpr uint32_t kLayoutButtons = 0x0031F4B0;    // Dialog_LayoutButtons (al the flag, edi the dialog)
constexpr uint32_t kFindFont = 0x0030F2B0;         // R_FindFont (eax the name; the flag on the stack, ret 4)
constexpr uint32_t kFixedString = 0x00011060;     // a fixed (hashed) string made from a name (thiscall, ret 4)
constexpr uint32_t kFindTexture = 0x00063530;     // nglFindTexture (cdecl)
constexpr uint32_t kFindFontAddRef = 0x000658C0;  // nglFindFontAddRef (cdecl)
constexpr uint32_t kStickHeld = 0x0030EA00;        // whether the active pad points in a UI direction bit (cdecl)

constexpr uint32_t kMenuVtable = 0x0082A628;      // UIMenu
constexpr uint32_t kMenuItemVtable = 0x008290C8;  // UIMenuItem
constexpr uint32_t kOptionVtable = 0x00829680;    // UIOptionItem
constexpr uint32_t kScreenMgrVtable = 0x0082A5F8; // UIScreenMgr

// a menu's item i (+4)
uint32_t MenuItem(uint32_t menu, int32_t i) { return at<uint32_t>(at<uint32_t>(menu, 4), uint32_t(i) * 4); }

// the font index of a name, through a 31-character copy of it on the stack; 8 when there is none
uint32_t FontIndex(uint32_t name) {
    GuestArray<uint8_t, 0x20> copy({});
    Call(kStrncpy, {copy.addr(), name, 0x1F});
    at<uint8_t>(copy.addr(), 0x1F) = 0;
    return CallEax(kFindFont, copy.addr(), {1});
}

// the same with eax as the game's code leaves it at the call (some of these methods hand back eax with only al set)
uint32_t VCallEax(uint32_t object, uint32_t slot, uint32_t eax, std::initializer_list<uint32_t> args = {}) {
    return CallRegs(at<uint32_t>(at<uint32_t>(object, 0), slot), {{&X86Context::ecx, object}, {&X86Context::eax, eax}}, args);
}

// an object's deleting destructor (vtable slot 0) with flags 1: destroyed and freed
uint32_t Delete(uint32_t object) { return VCall(object, 0, {1}); }

// the sound table's channel of a handle (0x962860: {channel, generation} per slot), 0 when the handle is stale
uint32_t LiveChannel(uint32_t handle) {
    const uint32_t slot = handle & 0xFFF;
    if (slot >= 0x200 || (handle >> 12) != title_global<uint32_t>(0x00962864 + slot * 8)) return 0;
    return title_global<uint32_t>(0x00962860 + slot * 8);
}
}  // namespace

// a panel's elements deleted: its pictures (a vector at +0, count +8) and texts (a vector at +0xc, count +0x14), each
// vector then cut to 0; the panel in eax; eax the last resize's
uint32_t Panel_FreeElements(uint32_t panel) {
    for (int32_t i = 0; i < at<int32_t>(panel, 8); i++)
        if (const uint32_t picture = at<uint32_t>(at<uint32_t>(panel, 0), uint32_t(i) * 4)) Delete(picture);
    CallRegs(kPtrVectorResize, {{&X86Context::esi, panel}, {&X86Context::ebx, 0}}, {});
    for (int32_t i = 0; i < at<int32_t>(panel, 0x14); i++)
        if (const uint32_t text = at<uint32_t>(at<uint32_t>(panel, 0xC), uint32_t(i) * 4)) Delete(text);
    return CallRegs(kPtrVectorResize, {{&X86Context::esi, panel + 0xC}, {&X86Context::ebx, 0}}, {});
}

// a panel's elements deleted and both vectors' storage freed (+0xc, then +0); eax the last free's, or 0
uint32_t Panel_Clear(uint32_t panel) {
    Panel_FreeElements(panel);
    uint32_t eax = at<uint32_t>(panel, 0xC);
    if (eax) {
        Call(kAlignedFree, {eax});
        at<uint32_t>(panel, 0xC) = 0;
    }
    eax = at<uint32_t>(panel, 0);
    if (eax) {
        eax = Call(kAlignedFree, {eax});
        at<uint32_t>(panel, 0) = 0;
    }
    return eax;
}

// a menu's panel (when it has one) cleared and freed, as the menus' destructors do it inline
uint32_t Panel_Delete(uint32_t panel) {
    Panel_Clear(panel);
    return Call(kFree, {panel});
}

// a menu's items deleted and their array freed (+4, count +0x26), its select sound (+0x2c) stopped while it plays,
// then the three cleared; the menu in esi. eax: the stop's result, else the sound's slot
uint32_t UIMenu_FreeItems(uint32_t menu) {
    for (int32_t i = 0; i < at<int16_t>(menu, 0x26); i++) {
        if (const uint32_t item = at<uint32_t>(at<uint32_t>(menu, 4), uint32_t(i) * 4)) Delete(item);
        at<uint32_t>(at<uint32_t>(menu, 4), uint32_t(i) * 4) = 0;
    }
    Call(kFree, {at<uint32_t>(menu, 4)});
    const uint32_t handle = at<uint32_t>(menu, 0x2C);
    uint32_t eax = handle & 0xFFF;
    if (const uint32_t channel = LiveChannel(handle)) eax = CallReg(&X86Context::edi, channel, kStopChannel, {});
    at<uint32_t>(menu, 0x2C) = 0;
    at<uint32_t>(menu, 4) = 0;
    at<int16_t>(menu, 0x26) = 0;
    return eax;
}

// UIMenu's destructor
uint32_t UIMenu_Dtor(uint32_t menu) {
    at<uint32_t>(menu, 0) = kMenuVtable;
    return UIMenu_FreeItems(menu);
}

// a dialog: its two strings (+0x50, +0x4c) released, then a menu's destruction
uint32_t UIDialog_DeletingDtor(uint32_t dialog, uint32_t flags) {
    at<uint32_t>(dialog, 0) = 0x00829D48;
    CallReg(&X86Context::ecx, dialog + 0x50, kStringRelease, {});
    CallReg(&X86Context::ecx, dialog + 0x4C, kStringRelease, {});
    UIMenu_Dtor(dialog);
    if (flags & 1) Call(kFree, {dialog});
    return dialog;
}

// a menu item: its sub-element (+0x10) deleted when it owns it (+0x17)
uint32_t UIMenuItem_DeletingDtor(uint32_t item, uint32_t flags) {
    at<uint32_t>(item, 0) = kMenuItemVtable;
    if (at<uint8_t>(item, 0x17) && at<uint32_t>(item, 0x10)) Delete(at<uint32_t>(item, 0x10));
    if (flags & 1) Call(kFree, {item});
    return item;
}

// an option item (stdcall): its choice strings released (an array at +0x20, its count in the word before it, from the
// last) and the array freed, its sound (+0x24) stopped while it plays, then a menu item's destruction. eax: the
// sub-element's delete, else the sound's result with its low byte the owns flag (+0x17). The delete is the game's tail
// jump, which first writes its flags 1 over the item's own argument slot (arg_slot, when the caller passed one there)
uint32_t UIOptionItem_Dtor(uint32_t item, uint32_t arg_slot) {
    at<uint32_t>(item, 0) = kOptionVtable;
    if (const uint32_t strings = at<uint32_t>(item, 0x20)) {
        const int32_t count = at<int32_t>(strings, uint32_t(-4));
        for (int32_t i = count - 1; i >= 0; i--) CallReg(&X86Context::ecx, strings + uint32_t(i) * 4, kStringRelease, {});
        Call(kFree, {strings - 4});
    }
    const uint32_t handle = at<uint32_t>(item, 0x24);
    uint32_t eax = handle & 0xFFF;
    if (const uint32_t channel = LiveChannel(handle)) eax = CallReg(&X86Context::edi, channel, kStopChannel, {});
    const uint8_t owns = at<uint8_t>(item, 0x17);
    eax = (eax & ~0xFFu) | owns;
    at<uint32_t>(item, 0) = kMenuItemVtable;
    if (owns && at<uint32_t>(item, 0x10)) {
        if (arg_slot) kernel::W32(arg_slot, 1);
        eax = Delete(at<uint32_t>(item, 0x10));
    }
    return eax;
}

uint32_t UIOptionItem_DeletingDtor(uint32_t item, uint32_t flags) {
    UIOptionItem_Dtor(item, 0);
    if (flags & 1) Call(kFree, {item});
    return item;
}

// a screen manager: its screens deleted (all but slot 0x10) and their array freed
uint32_t UIScreenMgr_Dtor(uint32_t mgr) {
    at<uint32_t>(mgr, 0) = kScreenMgrVtable;
    for (int32_t i = 0; i < at<int32_t>(mgr, 0x14); i++) {
        if (i == 0x10) continue;
        if (const uint32_t screen = at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(i) * 4)) Delete(screen);
    }
    return Call(kFree, {at<uint32_t>(mgr, 4)});
}

uint32_t UIScreenMgr_DeletingDtor(uint32_t mgr, uint32_t flags) {
    UIScreenMgr_Dtor(mgr);
    if (flags & 1) Call(kFree, {mgr});
    return mgr;
}

// the in-game screens: a screen manager with its own vtable
uint32_t InGameScreens_DeletingDtor(uint32_t mgr, uint32_t flags) {
    at<uint32_t>(mgr, 0) = 0x008286CC;
    UIScreenMgr_Dtor(mgr);
    if (flags & 1) Call(kFree, {mgr});
    return mgr;
}

// the root menu: its panel (+0x34) and its child (+0x38) deleted, then a menu's destruction; the menu in eax
uint32_t UIRootMenu_Dtor(uint32_t menu) {
    at<uint32_t>(menu, 0) = 0x00829280;
    if (const uint32_t panel = at<uint32_t>(menu, 0x34)) Panel_Delete(panel);
    if (const uint32_t child = at<uint32_t>(menu, 0x38)) Delete(child);
    return UIMenu_Dtor(menu);
}

uint32_t UIRootMenu_DeletingDtor(uint32_t menu, uint32_t flags) {
    UIRootMenu_Dtor(menu);
    if (flags & 1) Call(kFree, {menu});
    return menu;
}

// the title menu: its panel (+0x34) deleted, then a menu's destruction; the menu in eax
uint32_t TitleMenu_Dtor(uint32_t menu) {
    at<uint32_t>(menu, 0) = 0x008297F0;
    if (const uint32_t panel = at<uint32_t>(menu, 0x34)) Panel_Delete(panel);
    return UIMenu_Dtor(menu);
}

uint32_t TitleMenu_DeletingDtor(uint32_t menu, uint32_t flags) {
    TitleMenu_Dtor(menu);
    if (flags & 1) Call(kFree, {menu});
    return menu;
}

// the main menu: its panel (+0x38) and its child (+0x34) deleted, then a menu's destruction; the menu in eax
uint32_t MainMenu_Dtor(uint32_t menu) {
    at<uint32_t>(menu, 0) = 0x00829B80;
    if (const uint32_t panel = at<uint32_t>(menu, 0x38)) Panel_Delete(panel);
    if (const uint32_t child = at<uint32_t>(menu, 0x34)) Delete(child);
    return UIMenu_Dtor(menu);
}

// the UI root: its six screen managers deleted (+0x28, +0x2c, +0x30, +0x20, +0x24, +0x34); eax the last delete's, else
// the caller's
uint32_t UIRoot_Dtor(uint32_t root, uint32_t eax) {
    at<uint32_t>(root, 0) = 0x0082A5F4;
    for (uint32_t offset : {0x28u, 0x2Cu, 0x30u, 0x20u, 0x24u, 0x34u})
        if (const uint32_t mgr = at<uint32_t>(root, offset)) eax = Delete(mgr);
    return eax;
}

uint32_t UIRoot_DeletingDtor(uint32_t root, uint32_t flags, uint32_t eax) {
    UIRoot_Dtor(root, eax);
    if (flags & 1) Call(kFree, {root});
    return root;
}

// the dialog manager's contents (the manager's data in edi): its six pictures and texts (+0x28, +0x2c, +0, +4, +8,
// +0xc) deleted, its panel (+0x30) deleted, then +0x24; eax the last call's, else the caller's
uint32_t DialogMgr_DestroyContents(uint32_t data, uint32_t eax) {
    for (uint32_t offset : {0x28u, 0x2Cu, 0u, 4u, 8u, 0xCu})
        if (const uint32_t element = at<uint32_t>(data, offset)) eax = Delete(element);
    if (const uint32_t panel = at<uint32_t>(data, 0x30)) eax = Panel_Delete(panel);
    if (const uint32_t element = at<uint32_t>(data, 0x24)) eax = Delete(element);
    return eax;
}

// the dialog manager: its contents (+0x1c) destroyed and freed, its two dialogs (+4) deleted, then a screen
// manager's destruction
uint32_t DialogMgr_Dtor(uint32_t mgr, uint32_t eax) {
    at<uint32_t>(mgr, 0) = 0x0082881C;
    if (const uint32_t data = at<uint32_t>(mgr, 0x1C)) {
        DialogMgr_DestroyContents(data, eax);
        Call(kFree, {data});
    }
    for (uint32_t i = 0; i < 2; i++)
        if (const uint32_t dialog = at<uint32_t>(at<uint32_t>(mgr, 4), i * 4)) Delete(dialog);
    return UIScreenMgr_Dtor(mgr);
}

uint32_t DialogMgr_DeletingDtor(uint32_t mgr, uint32_t flags, uint32_t eax) {
    DialogMgr_Dtor(mgr, eax);
    if (flags & 1) Call(kFree, {mgr});
    return mgr;
}

// the dialog manager's current dialog (+4, the second while +0xc is set): its default button (+0x22) set and its
// layout marked dirty (+0x5a); the manager in eax; returns the dialog
uint32_t UI_DialogSetDefaultButton(uint32_t mgr, uint16_t button) {
    const uint32_t dialog = at<uint32_t>(at<uint32_t>(mgr, 4), at<uint32_t>(mgr, 0xC) != 0 ? 4 : 0);
    at<uint16_t>(dialog, 0x22) = button;
    at<uint8_t>(dialog, 0x5A) = 1;
    return dialog;
}

// the current dialog's buttons laid out (Dialog_LayoutButtons: the flag in al, the dialog in edi); the manager in eax
uint32_t UI_DialogLayoutButtons(uint32_t mgr, uint8_t flag) {
    const uint32_t dialog = at<uint32_t>(at<uint32_t>(mgr, 4), at<uint32_t>(mgr, 0xC) != 0 ? 4 : 0);
    return CallRegs(kLayoutButtons, {{&X86Context::eax, (mgr & ~0xFFu) | flag}, {&X86Context::edi, dialog}}, {});
}

// a menu's selected item (+0x22) accepted: when the item does not take it itself (its vtable +0x24 returns 0), the
// menu's own accept (+0x38) with the index; eax the last call's, else the caller's
uint32_t UIMenu_OnAccept(uint32_t menu, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    const int16_t selected = at<int16_t>(menu, 0x22);
    if (selected < 0) return eax;
    eax = VCallEax(MenuItem(menu, selected), 0x24, uint32_t(int32_t(selected)));
    if (eax & 0xFF) return eax;
    return VCallEax(menu, 0x38, at<uint32_t>(menu, 0), {uint32_t(int32_t(selected))});
}

// the first item that does not refuse selection (vtable +0x24 returning 0 stops the walk) selected through the
// menu's +0x88 (index, 0); eax the last call's, the count, or the caller's
uint32_t UIMenu_SelectFirst(uint32_t menu, uint32_t eax) {
    int32_t i = 0;
    for (; i < at<int16_t>(menu, 0x26); i++) {
        eax = VCallEax(MenuItem(menu, i), 0x24, at<uint32_t>(menu, 4));
        if (!(eax & 0xFF)) break;
        eax = uint32_t(int32_t(at<int16_t>(menu, 0x26)));
    }
    if (i < at<int16_t>(menu, 0x26)) eax = VCallEax(menu, 0x88, eax, {uint32_t(i), 0});
    return eax;
}

// every item's layer set (vtable +0x60 with both arguments); eax the count, else the caller's
uint32_t UIMenu_SetItemsLayer(uint32_t menu, uint32_t a, uint32_t b, uint32_t eax) {
    for (int32_t i = 0; i < at<int16_t>(menu, 0x26); i++) {
        VCallEax(MenuItem(menu, i), 0x60, at<uint32_t>(menu, 4), {a, b});
        eax = uint32_t(int32_t(at<int16_t>(menu, 0x26)));
    }
    return eax;
}

// every item's scale set (vtable +0x5c); eax the count, else the caller's
uint32_t UIMenu_SetItemsScale(uint32_t menu, uint32_t scale, uint32_t eax) {
    for (int32_t i = 0; i < at<int16_t>(menu, 0x26); i++) {
        VCallEax(MenuItem(menu, i), 0x5C, at<uint32_t>(menu, 4), {scale});
        eax = uint32_t(int32_t(at<int16_t>(menu, 0x26)));
    }
    return eax;
}

// a screen manager's frame: the active screen's update (vtable +0x30, the argument passed on), then the manager's
// own (+0x14); the in-game screens' update is the same code
uint32_t UIScreenMgr_Update(uint32_t mgr, uint32_t arg) {
    const int32_t active = at<int32_t>(mgr, 0xC);
    uint32_t eax = uint32_t(active);
    if (active >= 0) {
        if (const uint32_t screen = at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(active) * 4))
            eax = VCallEax(screen, 0x30, arg, {arg});
    }
    return VCallEax(mgr, 0x14, eax);
}

// the manager's layout (vtable +0x18), then each screen's (+0x1c); eax the count
uint32_t UIScreenMgr_LayoutAll(uint32_t mgr) {
    VCallEax(mgr, 0x18, at<uint32_t>(mgr, 0));
    for (int32_t i = 0; i < at<int32_t>(mgr, 0x14); i++)
        VCallEax(at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(i) * 4), 0x1C, uint32_t(at<int32_t>(mgr, 0x14)));
    return uint32_t(at<int32_t>(mgr, 0x14));
}

// the stick's UI directions (bits 4 to 32) read into the manager's held bits (+0x18, a short); eax the last read's,
// or the last bit's mask
uint32_t UIScreenMgr_ReadStickDirections(uint32_t mgr) {
    uint32_t eax = 0;
    for (uint32_t bit = 4; bit <= 0x20; bit <<= 1) {
        eax = Call(kStickHeld, {bit});
        if (eax & 0xFF) {
            at<uint16_t>(mgr, 0x18) |= uint16_t(bit);
        } else {
            eax = ~bit;
            at<uint16_t>(mgr, 0x18) &= uint16_t(eax);
        }
    }
    return eax;
}

// a font table's entry for a name (eax) set to a font (esi): the font (+4, 4 bytes an entry) and whether it is
// loaded (+0x3c, a byte an entry); the table in edi. Returns the index (8: no such font, nothing set)
uint32_t UIFontTable_SetByName(uint32_t table, uint32_t name, uint32_t font) {
    const uint32_t index = FontIndex(name);
    if (index == 8) return index;
    at<uint32_t>(table, index * 4 + 4) = font;
    at<uint8_t>(table, index + 0x3C) = font != 0;
    return index;
}

// the same on the UI's own font table (ui_fonts 0x95f8d4, ui_fontLoaded 0x95f90c)
uint32_t UI_SetFontByName(uint32_t name, uint32_t font) {
    const uint32_t index = FontIndex(name);
    if (index == 8) return index;
    title_global<uint32_t>(0x0095F8D4 + index * 4) = font;
    title_global<uint8_t>(0x0095F90C + index) = font != 0;
    return index;
}

// a grid menu's move: the neighbour (a short at off of the selected item: +8 up, +0xa down, +0xc left, +0xe right),
// then, unless flag 3 of +0x2a is set, past every item whose vtable +0x24 says so (hidden) along the same direction
// until back at the selection (+0x22, then nothing done); a neighbour found is selected with sound (vtable +0x88,
// (index, 1)). eax the select's, else the selection or the flag byte shifted as the game's code leaves them
uint32_t UIGridMenu_Move(uint32_t menu, uint32_t off) {
    int32_t index = at<int16_t>(MenuItem(menu, at<int16_t>(menu, 0x22)), off);
    uint32_t eax = uint32_t(at<uint8_t>(menu, 0x2A)) >> 3;
    if (!(eax & 1)) {
        while (index >= 0) {
            if (!(VCallEax(MenuItem(menu, index), 0x24, eax) & 0xFF)) break;
            eax = uint32_t(int32_t(at<int16_t>(menu, 0x22)));
            if (index == int32_t(eax)) break;
            index = at<int16_t>(MenuItem(menu, index), off);
        }
        eax = uint32_t(int32_t(at<int16_t>(menu, 0x22)));
        if (index == int32_t(eax)) return eax;
    }
    if (index >= 0) eax = VCallEax(menu, 0x88, eax, {uint32_t(index), 1});
    return eax;
}

// the UI button of a pad bit (eax): 1 -> 15, 4 -> 3, 8 -> 1, 0x10 -> 0, 0x20 -> 2, 0x40 -> 5, 0x80 -> 6, 0x100 -> 4,
// 0x200 -> 7, 0x400 -> 9, 0x800 -> 8, 0x1000 -> 11, 0x2000 -> 10, anything else 14
uint32_t UIScreenMgr_PadBitToButton(int32_t bit) {
    switch (bit) {
        case 1: return 15;
        case 4: return 3;
        case 8: return 1;
        case 0x10: return 0;
        case 0x20: return 2;
        case 0x40: return 5;
        case 0x80: return 6;
        case 0x100: return 4;
        case 0x200: return 7;
        case 0x400: return 9;
        case 0x800: return 8;
        case 0x1000: return 11;
        case 0x2000: return 10;
        default: return 14;
    }
}

// a menu's selection set (ecx the menu, the index on the stack; the second argument is not read): unless the menu is
// locked (+0x30), every item (+4, count +0x26 a short) told whether it is the selected one (vtable +0x1c,
// (selected, 1)) and recoloured (+0x94), then the index stored (+0x22). eax the last recolour's, else the caller's
// with its low byte the lock
uint32_t UIMenu_SetSelection(uint32_t menu, int32_t index, uint32_t eax) {
    const uint8_t locked = at<uint8_t>(menu, 0x30);
    eax = (eax & ~0xFFu) | locked;
    if (locked) return eax;
    for (int16_t i = 0; i < at<int16_t>(menu, 0x26); i++) {
        VCallEax(MenuItem(menu, i), 0x1C, at<uint32_t>(menu, 4), {int32_t(i) == index ? 1u : 0u, 1});
        eax = VCallEax(MenuItem(menu, i), 0x94, at<uint32_t>(menu, 4));
    }
    at<int16_t>(menu, 0x22) = int16_t(index);
    return eax;
}

// a menu item made (the item in esi): UIMenuItem's vtable, its text (+0x10, edi) and menu (+4, ecx), the menu's flag
// from its vtable +0xa4 at +0x14, +0x15 and its hidden flag (+0x16) cleared, its four neighbours (+8 .. +0xe)
// -1; its text told (vtable +0x40, 1) when there is one, then its colour updated (+0x94), and whether it owns its
// text (+0x17) set. Returns the item
uint32_t UIMenuItem_Ctor(uint32_t item, uint32_t text, uint32_t menu, uint8_t owns) {
    at<uint32_t>(item, 0) = kMenuItemVtable;
    at<uint32_t>(item, 0x10) = text;
    at<uint32_t>(item, 4) = menu;
    const uint32_t flag = VCallEax(menu, 0xA4, at<uint32_t>(menu, 0));
    at<uint8_t>(item, 0x14) = uint8_t(flag);
    at<uint8_t>(item, 0x15) = 0;
    at<uint8_t>(item, 0x16) = 0;
    for (uint32_t d = 0; d < 4; d++) at<int16_t>(item, 8 + d * 2) = -1;
    if (text) VCallEax(text, 0x40, 0xFFFFFFFFu, {1});
    VCallEax(item, 0x94, at<uint32_t>(item, 0));
    at<uint8_t>(item, 0x17) = owns;
    return item;
}

// a button added to the dialog manager's (eax) current dialog (+4: the first, or the second when +0xc is set): the
// next button (the dialog's items at +4, the count so far +0x34) given its text (vtable +0x30) and shown (+0x20, 0),
// its callback stored (+0x38, 4 bytes a button), the count raised. eax the show's
uint32_t UI_DialogAddButton(uint32_t mgr, uint32_t text, uint32_t callback) {
    const uint32_t dialog = at<uint32_t>(at<uint32_t>(mgr, 4), at<uint32_t>(mgr, 0xC) != 0 ? 4 : 0);
    VCallEax(MenuItem(dialog, at<int32_t>(dialog, 0x34)), 0x30, text, {text});
    at<uint32_t>(dialog, 0x38 + at<uint32_t>(dialog, 0x34) * 4) = callback;
    const uint32_t eax = VCallEax(MenuItem(dialog, at<int32_t>(dialog, 0x34)), 0x20, at<uint32_t>(dialog, 0x34), {0});
    at<uint32_t>(dialog, 0x34) += 1;
    return eax;
}

// a font of the UI's font names (0x95f7e8, 32 bytes a name; the index in edi) loaded into a font table (+4, 4 bytes
// a font): the name hashed into a fixed string in the game's frame (0x20 below the return address), its texture
// looked up (nglFindTexture), then hashed again and the font found with a reference (nglFindFontAddRef); the calls
// at the game's depth. eax the font
uint32_t UIFontTable_AcquireFont(uint32_t index, uint32_t table) {
    X86Context& ctx = *t_ctx;
    const uint32_t name = 0x0095F7E8 + index * 32;
    const uint32_t entry = ctx.esp, fixed = entry - 0x20;
    ctx.esp = entry - 0x24;
    CallReg(&X86Context::ecx, fixed, kFixedString, {name});
    Call(kFindTexture, {fixed});
    CallReg(&X86Context::ecx, fixed, kFixedString, {name});
    const uint32_t font = Call(kFindFontAddRef, {fixed});
    ctx.esp = entry;
    at<uint32_t>(table, index * 4 + 4) = font;
    return font;
}
}  // namespace

DECOMP_FUNC(0032EAB0) {
    ctx.eax = decomp::UIMenu_Dtor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the deleting destructors: the object in ecx, the flags on the stack (ret 4); they return the object
namespace decomp::exact {
static void UIMenu_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 00013690 push esi
    c.esi = c.ecx;  // 00013691 mov esi, ecx
    W32(c.esi, 0x82A628u);  // 00013693 mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x0001369E);  // 00013699 call 0x0032EA00
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000136A3 jz 0x000136AE
        Push(c, c.esi);  // 000136A5 push esi
        CallAt(c, 0x000428D0, 0x000136AB);  // 000136A6 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000136AB add esp, 0x04
    }
    c.eax = c.esi;  // 000136AE mov eax, esi
    c.esi = Pop(c);  // 000136B0 pop esi
    return Ret(c, 0x4);  // 000136B1 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00013690) { decomp::exact::UIMenu_DeletingDtor(ctx); }

DECOMP_FUNC(000122E0) {
    ctx.eax = decomp::UIDialog_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00011E70) {
    ctx.eax = decomp::UIMenuItem_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// stdcall: the item on the stack (ret 4)
DECOMP_FUNC(0032E5E0) {
    ctx.eax = decomp::UIOptionItem_Dtor(decomp::Arg(ctx, 0), ctx.esp + 4);
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000136C0) {
    ctx.eax = decomp::UIOptionItem_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00314790) {
    ctx.eax = decomp::UIScreenMgr_Dtor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00011F90) {
    ctx.eax = decomp::UIScreenMgr_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000122B0) {
    ctx.eax = decomp::InGameScreens_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the menu in eax
DECOMP_FUNC(00012140) {
    ctx.eax = decomp::UIRootMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000121B0) {
    ctx.eax = decomp::UIRootMenu_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the menu in eax
DECOMP_FUNC(00012220) {
    ctx.eax = decomp::TitleMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012290) {
    ctx.eax = decomp::TitleMenu_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the menu in eax
DECOMP_FUNC(00012520) {
    ctx.eax = decomp::MainMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
static void MainMenu_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 00012590 push esi
    c.esi = c.ecx;  // 00012591 mov esi, ecx
    c.eax = c.esi;  // 00012593 mov eax, esi
    CallAt(c, 0x00012520, 0x0001259A);  // 00012595 call 0x00012520
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001259F jz 0x000125AA
        Push(c, c.esi);  // 000125A1 push esi
        CallAt(c, 0x000428D0, 0x000125A7);  // 000125A2 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000125A7 add esp, 0x04
    }
    c.eax = c.esi;  // 000125AA mov eax, esi
    c.esi = Pop(c);  // 000125AC pop esi
    return Ret(c, 0x4);  // 000125AD ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00012590) { decomp::exact::MainMenu_DeletingDtor(ctx); }

DECOMP_FUNC(0030F470) {
    ctx.eax = decomp::UIRoot_Dtor(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013670) {
    ctx.eax = decomp::UIRoot_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// the manager's data in edi
namespace decomp::exact {
static void DialogMgr_DestroyContents(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.edi + 0x28u);  // 0032A5C0 mov ecx, [edi+0x28]
    if (c.ecx != 0) {  // 0032A5C5 jz 0x0032A5CD
        c.eax = R32(c.ecx);  // 0032A5C7 mov eax, [ecx]
        Push(c, 0x1u);  // 0032A5C9 push 0x01
        CallAt(c, R32(c.eax), 0x0032A5CD);  // 0032A5CB call [eax]
    }
    c.ecx = R32(c.edi + 0x2Cu);  // 0032A5CD mov ecx, [edi+0x2C]
    if (c.ecx != 0) {  // 0032A5D2 jz 0x0032A5DA
        c.edx = R32(c.ecx);  // 0032A5D4 mov edx, [ecx]
        Push(c, 0x1u);  // 0032A5D6 push 0x01
        CallAt(c, R32(c.edx), 0x0032A5DA);  // 0032A5D8 call [edx]
    }
    c.ecx = R32(c.edi);  // 0032A5DA mov ecx, [edi]
    if (c.ecx != 0) {  // 0032A5DE jz 0x0032A5E6
        c.eax = R32(c.ecx);  // 0032A5E0 mov eax, [ecx]
        Push(c, 0x1u);  // 0032A5E2 push 0x01
        CallAt(c, R32(c.eax), 0x0032A5E6);  // 0032A5E4 call [eax]
    }
    c.ecx = R32(c.edi + 0x4u);  // 0032A5E6 mov ecx, [edi+0x04]
    if (c.ecx != 0) {  // 0032A5EB jz 0x0032A5F3
        c.edx = R32(c.ecx);  // 0032A5ED mov edx, [ecx]
        Push(c, 0x1u);  // 0032A5EF push 0x01
        CallAt(c, R32(c.edx), 0x0032A5F3);  // 0032A5F1 call [edx]
    }
    c.ecx = R32(c.edi + 0x8u);  // 0032A5F3 mov ecx, [edi+0x08]
    if (c.ecx != 0) {  // 0032A5F8 jz 0x0032A600
        c.eax = R32(c.ecx);  // 0032A5FA mov eax, [ecx]
        Push(c, 0x1u);  // 0032A5FC push 0x01
        CallAt(c, R32(c.eax), 0x0032A600);  // 0032A5FE call [eax]
    }
    c.ecx = R32(c.edi + 0xCu);  // 0032A600 mov ecx, [edi+0x0C]
    if (c.ecx != 0) {  // 0032A605 jz 0x0032A60D
        c.edx = R32(c.ecx);  // 0032A607 mov edx, [ecx]
        Push(c, 0x1u);  // 0032A609 push 0x01
        CallAt(c, R32(c.edx), 0x0032A60D);  // 0032A60B call [edx]
    }
    Push(c, c.esi);  // 0032A60D push esi
    c.esi = R32(c.edi + 0x30u);  // 0032A60E mov esi, [edi+0x30]
    if (c.esi != 0) {  // 0032A613 jz 0x0032A651
        c.eax = c.esi;  // 0032A615 mov eax, esi
        CallAt(c, 0x00316620, 0x0032A61C);  // 0032A617 call 0x00316620
        c.eax = R32(c.esi + 0xCu);  // 0032A61C mov eax, [esi+0x0C]
        if (c.eax != 0) {  // 0032A621 jz 0x0032A633
            Push(c, c.eax);  // 0032A623 push eax
            CallAt(c, 0x000939B0, 0x0032A629);  // 0032A624 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0032A629 add esp, 0x04
            W32(c.esi + 0xCu, 0x0u);  // 0032A62C mov dword ptr [esi+0x0C], 0x00
        }
        c.eax = R32(c.esi);  // 0032A633 mov eax, [esi]
        if (c.eax != 0) {  // 0032A637 jz 0x0032A648
            Push(c, c.eax);  // 0032A639 push eax
            CallAt(c, 0x000939B0, 0x0032A63F);  // 0032A63A call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0032A63F add esp, 0x04
            W32(c.esi, 0x0u);  // 0032A642 mov dword ptr [esi], 0x00
        }
        Push(c, c.esi);  // 0032A648 push esi
        CallAt(c, 0x000428D0, 0x0032A64E);  // 0032A649 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0032A64E add esp, 0x04
    }
    c.ecx = R32(c.edi + 0x24u);  // 0032A651 mov ecx, [edi+0x24]
    ua = c.ecx;
    c.esi = Pop(c);  // 0032A656 pop esi
    if (ua != 0) {  // 0032A657 jz 0x0032A65F
        c.eax = R32(c.ecx);  // 0032A659 mov eax, [ecx]
        Push(c, 0x1u);  // 0032A65B push 0x01
        CallAt(c, R32(c.eax), 0x0032A65F);  // 0032A65D call [eax]
    }
    return Ret(c);  // 0032A65F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0032A5C0) { decomp::exact::DialogMgr_DestroyContents(ctx); }

namespace decomp::exact {
static void DialogMgr_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0032DF40 push ebx
    Push(c, c.esi);  // 0032DF41 push esi
    c.ebx = c.ecx;  // 0032DF42 mov ebx, ecx
    Push(c, c.edi);  // 0032DF44 push edi
    c.edi = R32(c.ebx + 0x1Cu);  // 0032DF45 mov edi, [ebx+0x1C]
    ua = c.edi;
    W32(c.ebx, 0x82881Cu);  // 0032DF4A mov dword ptr [ebx], 0x82881C
    if (ua != 0) {  // 0032DF50 jz 0x0032DF60
        CallAt(c, 0x0032A5C0, 0x0032DF57);  // 0032DF52 call 0x0032A5C0
        Push(c, c.edi);  // 0032DF57 push edi
        CallAt(c, 0x000428D0, 0x0032DF5D);  // 0032DF58 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0032DF5D add esp, 0x04
    }
    c.esi = 0u;  // 0032DF60 xor esi, esi
loc_0032DF62:
    c.eax = R32(c.ebx + 0x4u);  // 0032DF62 mov eax, [ebx+0x04]
    c.ecx = R32(c.esi + c.eax * 1);  // 0032DF65 mov ecx, [esi+eax*1]
    if (c.ecx != 0) {  // 0032DF6A jz 0x0032DF72
        c.edx = R32(c.ecx);  // 0032DF6C mov edx, [ecx]
        Push(c, 0x1u);  // 0032DF6E push 0x01
        CallAt(c, R32(c.edx), 0x0032DF72);  // 0032DF70 call [edx]
    }
    c.esi = c.esi + 0x4u;  // 0032DF72 add esi, 0x04
    if (int32_t(c.esi) < int32_t(0x8u)) goto loc_0032DF62;  // 0032DF78 jl 0x0032DF62
    c.edi = Pop(c);  // 0032DF7A pop edi
    c.esi = Pop(c);  // 0032DF7B pop esi
    c.ecx = c.ebx;  // 0032DF7C mov ecx, ebx
    c.ebx = Pop(c);  // 0032DF7E pop ebx
    return Jump(c, 0x00314790);  // 0032DF7F jmp 0x00314790
}
}  // namespace decomp::exact
DECOMP_FUNC(0032DF40) { decomp::exact::DialogMgr_Dtor(ctx); }

DECOMP_FUNC(000137A0) {
    ctx.eax = decomp::DialogMgr_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// the manager in eax, the button on the stack (ret 4)
DECOMP_FUNC(00012370) {
    ctx.eax = decomp::UI_DialogSetDefaultButton(ctx.eax, uint16_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}

// the manager in eax, the flag on the stack (ret 4)
DECOMP_FUNC(00012390) {
    ctx.eax = decomp::UI_DialogLayoutButtons(ctx.eax, uint8_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}

// the menu in ecx, one unused stack argument (ret 4)
DECOMP_FUNC(0030EF20) {
    ctx.eax = decomp::UIMenu_OnAccept(ctx.ecx, ctx.eax);
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0030EF50) {
    ctx.eax = decomp::UIMenu_SelectFirst(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx, two stack arguments (ret 8)
DECOMP_FUNC(0030EF90) {
    ctx.eax = decomp::UIMenu_SetItemsLayer(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.eax);
    ctx.esp += 4 + 8;
}

// the menu in ecx, the scale on the stack (ret 4)
DECOMP_FUNC(0030EFD0) {
    ctx.eax = decomp::UIMenu_SetItemsScale(ctx.ecx, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// the manager in ecx, the argument on the stack (ret 4)
DECOMP_FUNC(0030EEA0) {
    ctx.eax = decomp::UIScreenMgr_Update(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00313CE0) {
    ctx.eax = decomp::UIScreenMgr_Update(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0030EED0) {
    ctx.eax = decomp::UIScreenMgr_LayoutAll(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00314750) {
    ctx.eax = decomp::UIScreenMgr_ReadStickDirections(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the table in edi, the name in eax, the font in esi
DECOMP_FUNC(0030F380) {
    ctx.eax = decomp::UIFontTable_SetByName(ctx.edi, ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the name in eax, the font in esi
DECOMP_FUNC(00315360) {
    ctx.eax = decomp::UI_SetFontByName(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the grid moves: the menu in ecx
DECOMP_FUNC(003148B0) {
    ctx.eax = decomp::UIGridMenu_Move(ctx.ecx, 0xE);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00314920) {
    ctx.eax = decomp::UIGridMenu_Move(ctx.ecx, 0xC);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00314990) {
    ctx.eax = decomp::UIGridMenu_Move(ctx.ecx, 0xA);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00314A00) {
    ctx.eax = decomp::UIGridMenu_Move(ctx.ecx, 0x8);
    decomp::ReturnCdecl(ctx);
}

// the bit in eax
DECOMP_FUNC(0030EB40) {
    ctx.eax = decomp::UIScreenMgr_PadBitToButton(int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx, the index and a flag on the stack (ret 8)
DECOMP_FUNC(0030F020) {
    ctx.eax = decomp::UIMenu_SetSelection(ctx.ecx, int32_t(decomp::Arg(ctx, 0)), ctx.eax);
    ctx.esp += 4 + 8;
}

// the item in esi, its text in edi, its menu in ecx, whether it owns the text on the stack (ret 4)
DECOMP_FUNC(00011BA0) {
    ctx.eax = decomp::UIMenuItem_Ctor(ctx.esi, ctx.edi, ctx.ecx, uint8_t(decomp::Arg(ctx, 0)));
    ctx.ecx = (ctx.ecx & ~0xFFu) | (decomp::Arg(ctx, 0) & 0xFF);
    ctx.esp += 4 + 4;
}

// the manager in eax, the text and the callback on the stack (ret 8)
namespace decomp::exact {
static void UI_DialogAddButton(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.eax + 0xCu);  // 00012320 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00012323 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00012327 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0001232A setnz cl
    Push(c, c.esi);  // 0001232D push esi
    c.esi = R32(c.edx + c.ecx * 4);  // 0001232E mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00012331 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00012334 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00012337 mov ecx, [ecx+eax*4]
    c.eax = R32(c.esp + 0x8u);  // 0001233A mov eax, [esp+0x08]
    c.edx = R32(c.ecx);  // 0001233E mov edx, [ecx]
    Push(c, c.eax);  // 00012340 push eax
    CallAt(c, R32(c.edx + 0x30u), 0x00012344);  // 00012341 call [edx+0x30]
    c.ecx = R32(c.esi + 0x34u);  // 00012344 mov ecx, [esi+0x34]
    c.edx = R32(c.esp + 0xCu);  // 00012347 mov edx, [esp+0x0C]
    W32(c.esi + c.ecx * 4 + 0x38u, c.edx);  // 0001234B mov [esi+ecx*4+0x38], edx
    c.eax = R32(c.esi + 0x34u);  // 0001234F mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00012352 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00012355 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00012358 mov edx, [ecx]
    Push(c, 0x0u);  // 0001235A push 0x00
    CallAt(c, R32(c.edx + 0x20u), 0x0001235F);  // 0001235C call [edx+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 0001235F inc [esi+0x34]
    c.esi = Pop(c);  // 00012362 pop esi
    return Ret(c, 0x8);  // 00012363 ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(00012320) { decomp::exact::UI_DialogAddButton(ctx); }

// the index in edi, the table on the stack (ret 4)
DECOMP_FUNC(00320120) {
    ctx.eax = decomp::UIFontTable_AcquireFont(ctx.edi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// ---- from ui_small.cpp ----
// Small front-end functions: menu movie panels, pictures and quads, HUD compass and weapon name, chapter menu, dialogs,
// menu items and localized text.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// UIMovie_ShowFirst: a menu's movie panel (esi): when the device (0x90259c) and its flags allow, the screen cleared (0x62fc0, 0x5e430, 0x5e4b0, 0x5e490), the first picture (+0x2c) and the second (+0x30) shown, +0x4e set by whether the second was
void UIMovie_ShowFirst(X86Context& c) {
    c.eax = R32(0x90259Cu);  // 003153D0 mov eax, [0x0090259C]
    if (c.eax == 0) goto loc_0031543C;  // 003153D7 jz 0x0031543C
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x49u)));  // 003153D9 mov al, byte ptr [esi+0x49]
    if ((c.eax & 0xFF) == 0) goto loc_0031543C;  // 003153DE jz 0x0031543C
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x3Cu)));  // 003153E0 mov al, byte ptr [esi+0x3C]
    if ((c.eax & 0xFF) == 0) goto loc_0031543C;  // 003153E5 jz 0x0031543C
    c.eax = R32(c.esi + 0x30u);  // 003153E7 mov eax, [esi+0x30]
    if (c.eax != 0) {  // 003153EC jz 0x003153F5
        c.ecx = R32(c.eax + 0xCu);  // 003153EE mov ecx, [eax+0x0C]
        if (int32_t(c.ecx) >= 0) goto loc_00315425;  // 003153F3 jnl 0x00315425
    }
    Push(c, 0x0u);  // 003153F5 push 0x00
    CallAt(c, 0x00062FC0, 0x003153FC);  // 003153F7 call 0x00062FC0
    Push(c, 0x0u);  // 003153FC push 0x00
    CallAt(c, 0x0005E430, 0x00315403);  // 003153FE call 0x0005E430
    Push(c, 0x0u);  // 00315403 push 0x00
    CallAt(c, 0x0005E4B0, 0x0031540A);  // 00315405 call 0x0005E4B0
    Push(c, 0x0u);  // 0031540A push 0x00
    CallAt(c, 0x0005E490, 0x00315411);  // 0031540C call 0x0005E490
    c.ecx = R32(c.esi + 0x2Cu);  // 00315411 mov ecx, [esi+0x2C]
    c.eax = R32(c.ecx);  // 00315414 mov eax, [ecx]
    c.esp = c.esp + 0x10u;  // 00315416 add esp, 0x10
    CallAt(c, R32(c.eax + 0x1Cu), 0x0031541C);  // 00315419 call [eax+0x1C]
    CallAt(c, 0x0005E730, 0x00315421);  // 0031541C call 0x0005E730
    W8(c.esi + 0x4Eu, uint8_t(0x0u));  // 00315421 mov byte ptr [esi+0x4E], 0x00
loc_00315425:
    c.ecx = R32(c.esi + 0x30u);  // 00315425 mov ecx, [esi+0x30]
    if (c.ecx == 0) goto loc_0031543C;  // 0031542A jz 0x0031543C
    c.eax = R32(c.ecx + 0xCu);  // 0031542C mov eax, [ecx+0x0C]
    if (int32_t(c.eax) < 0) goto loc_0031543C;  // 00315431 jl 0x0031543C
    c.edx = R32(c.ecx);  // 00315433 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x1Cu), 0x00315438);  // 00315435 call [edx+0x1C]
    W8(c.esi + 0x4Eu, uint8_t(0x1u));  // 00315438 mov byte ptr [esi+0x4E], 0x01
loc_0031543C:
    return Ret(c);  // 0031543C ret
}

// UIMovie_SetFrame: the movie panel's frame set on its pictures (+0x30, +0x28 through their +0x10 method) with the panel's flag +0x4e set by which one is shown (ret 4)
void UIMovie_SetFrame(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esi + 0x30u);  // 00315560 mov ecx, [esi+0x30]
    ua = c.ecx;
    Push(c, c.edi);  // 00315565 push edi
    c.edi = R32(c.esp + 0x8u);  // 00315566 mov edi, [esp+0x08]
    if (ua == 0) goto loc_0031559F;  // 0031556A jz 0x0031559F
    c.eax = R32(c.ecx + 0xCu);  // 0031556C mov eax, [ecx+0x0C]
    if (int32_t(c.eax) < 0) goto loc_0031559F;  // 00315571 jl 0x0031559F
    c.eax = R32(c.ecx);  // 00315573 mov eax, [ecx]
    Push(c, c.edi);  // 00315575 push edi
    CallAt(c, R32(c.eax + 0x10u), 0x00315579);  // 00315576 call [eax+0x10]
    c.eax = R32(c.esi + 0x28u);  // 00315579 mov eax, [esi+0x28]
    ua = c.eax;
    W8(c.esi + 0x4Eu, uint8_t(0x1u));  // 0031557E mov byte ptr [esi+0x4E], 0x01
    if (ua == 0) goto loc_003155C3;  // 00315582 jz 0x003155C3
    c.ecx = R32(c.eax + 0xCu);  // 00315584 mov ecx, [eax+0x0C]
    if (int32_t(c.ecx) < 0) goto loc_003155C3;  // 00315589 jl 0x003155C3
    if (int32_t(c.ecx) >= int32_t(R32(c.eax + 0x10u))) goto loc_003155C3;  // 0031558E jnl 0x003155C3
    c.edx = R32(c.eax + 0x4u);  // 00315590 mov edx, [eax+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00315593 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00315596 mov eax, [ecx]
    Push(c, 0x1u);  // 00315598 push 0x01
    CallAt(c, R32(c.eax + 0x18u), 0x0031559D);  // 0031559A call [eax+0x18]
    goto loc_003155C3;  // 0031559D jmp 0x003155C3
loc_0031559F:
    c.eax = R32(c.esi + 0x28u);  // 0031559F mov eax, [esi+0x28]
    if (c.eax == 0) goto loc_003155BF;  // 003155A4 jz 0x003155BF
    c.ecx = R32(c.eax + 0xCu);  // 003155A6 mov ecx, [eax+0x0C]
    if (int32_t(c.ecx) < 0) goto loc_003155BF;  // 003155AB jl 0x003155BF
    if (int32_t(c.ecx) >= int32_t(R32(c.eax + 0x10u))) goto loc_003155BF;  // 003155B0 jnl 0x003155BF
    c.edx = R32(c.eax + 0x4u);  // 003155B2 mov edx, [eax+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 003155B5 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 003155B8 mov eax, [ecx]
    Push(c, 0x0u);  // 003155BA push 0x00
    CallAt(c, R32(c.eax + 0x18u), 0x003155BF);  // 003155BC call [eax+0x18]
loc_003155BF:
    W8(c.esi + 0x4Eu, uint8_t(0x0u));  // 003155BF mov byte ptr [esi+0x4E], 0x00
loc_003155C3:
    c.ecx = R32(c.esi + 0x28u);  // 003155C3 mov ecx, [esi+0x28]
    if (c.ecx != 0) {  // 003155C8 jz 0x003155D0
        c.edx = R32(c.ecx);  // 003155CA mov edx, [ecx]
        Push(c, c.edi);  // 003155CC push edi
        CallAt(c, R32(c.edx + 0x10u), 0x003155D0);  // 003155CD call [edx+0x10]
    }
    c.edi = Pop(c);  // 003155D0 pop edi
    return Ret(c, 0x4);  // 003155D1 ret 0x04
}

// Dialog_Update: a dialog's update (0x314ba0): its timer (+0x54) counted down by the time given, the callback (+0x48) run when it ends, and its state set to 3 or 4 (+0xa0 method) by 0x95f8f8 (ret 4)
void Dialog_Update(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.esp + 0x4u);  // 0031F630 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0031F634 push esi
    Push(c, c.eax);  // 0031F635 push eax
    c.esi = c.ecx;  // 0031F636 mov esi, ecx
    CallAt(c, 0x00314BA0, 0x0031F63D);  // 0031F638 call 0x00314BA0
    LoadSS(c, 0, R32(c.esi + 0x54u));  // 0031F63D movss xmm0, dword ptr [esi+0x54]
    c.xmm[1] = X86Xmm{};  // 0031F642 xorps xmm1, xmm1
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_0031F663;  // 0031F648 jb 0x0031F663
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x8u);  // 0031F64A subss xmm0, [esp+0x08]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x54u, c.xmm[0].u[0]);  // 0031F653 movss [esi+0x54], xmm0
    if (!(fa > fb)) goto loc_0031F663;  // 0031F658 jbe 0x0031F663
    c.eax = R32(c.esi + 0x48u);  // 0031F65A mov eax, [esi+0x48]
    if (c.eax == 0) goto loc_0031F663;  // 0031F65F jz 0x0031F663
    CallAt(c, c.eax, 0x0031F663);  // 0031F661 call eax
loc_0031F663:
    c.eax = R32(0x95F8F8u);  // 0031F663 mov eax, [0x0095F8F8]
    ua = c.eax;
    c.ecx = c.esi;  // 0031F66A mov ecx, esi
    if (ua != 0) {  // 0031F66C jz 0x0031F67C
        c.edx = R32(c.esi);  // 0031F66E mov edx, [esi]
        Push(c, 0x3u);  // 0031F670 push 0x03
        CallAt(c, R32(c.edx + 0xA0u), 0x0031F678);  // 0031F672 call [edx+0xA0]
        c.esi = Pop(c);  // 0031F678 pop esi
        return Ret(c, 0x4);  // 0031F679 ret 0x04
    }
    c.eax = R32(c.esi);  // 0031F67C mov eax, [esi]
    Push(c, 0x4u);  // 0031F67E push 0x04
    CallAt(c, R32(c.eax + 0xA0u), 0x0031F686);  // 0031F680 call [eax+0xA0]
    c.esi = Pop(c);  // 0031F686 pop esi
    return Ret(c, 0x4);  // 0031F687 ret 0x04
}

// UIMenuItem_Init: a menu item (edi, vtable 0x8290c8) made: its text object (0x315b10 or 0x320690) with the font and string given, its owner and flags set, its handler run (+0x94) (ret 0xc)
void UIMenuItem_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0032A7E0 push ebx
    Push(c, c.ebp);  // 0032A7E1 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 0032A7E2 mov ebp, [esp+0x10]
    Push(c, c.esi);  // 0032A7E6 push esi
    c.esi = c.eax;  // 0032A7E7 mov esi, eax
    ua = c.esi; ub = 0x8u;
    W32(c.edi, 0x8290C8u);  // 0032A7EC mov dword ptr [edi], 0x8290C8
    if (ua == ub) {  // 0032A7F2 jnz 0x0032A802
        c.eax = R32(c.ebp);  // 0032A7F4 mov eax, [ebp]
        c.ecx = c.ebp;  // 0032A7F7 mov ecx, ebp
        CallAt(c, R32(c.eax + 0xA8u), 0x0032A7FF);  // 0032A7F9 call [eax+0xA8]
        c.esi = R32(c.eax + 0x8u);  // 0032A7FF mov esi, [eax+0x08]
    }
    if (R32(c.esp + 0x18u) == 0x1u) {  // 0032A807 jnz 0x0032A84F
        Push(c, 0x60u);  // 0032A809 push 0x60
        CallAt(c, 0x00042C10, 0x0032A810);  // 0032A80B call 0x00042C10
        c.ebx = 0u;  // 0032A810 xor ebx, ebx
        c.esp = c.esp + 0x4u;  // 0032A812 add esp, 0x04
        if (c.eax != c.ebx) {  // 0032A817 jz 0x0032A84B
            c.edx = R32(c.esp + 0x10u);  // 0032A819 mov edx, [esp+0x10]
            W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 0032A81D mov byte ptr [esp+0x18], bl
            W8(c.esp + 0x19u, uint8_t((c.ebx & 0xFF)));  // 0032A821 mov byte ptr [esp+0x19], bl
            W8(c.esp + 0x1Au, uint8_t((c.ebx & 0xFF)));  // 0032A825 mov byte ptr [esp+0x1A], bl
            W8(c.esp + 0x1Bu, uint8_t((c.ebx & 0xFF)));  // 0032A829 mov byte ptr [esp+0x1B], bl
            c.ecx = R32(c.esp + 0x18u);  // 0032A82D mov ecx, [esp+0x18]
            Push(c, c.ecx);  // 0032A831 push ecx
            Push(c, c.ebx);  // 0032A832 push ebx
            Push(c, c.ebx);  // 0032A833 push ebx
            Push(c, 0x3F800000u);  // 0032A834 push 0x3F800000
            Push(c, 0x2u);  // 0032A839 push 0x02
            Push(c, c.ebx);  // 0032A83B push ebx
            Push(c, c.ebx);  // 0032A83C push ebx
            Push(c, c.ebx);  // 0032A83D push ebx
            Push(c, c.edx);  // 0032A83E push edx
            Push(c, c.esi);  // 0032A83F push esi
            c.esi = c.eax;  // 0032A840 mov esi, eax
            CallAt(c, 0x00315B10, 0x0032A847);  // 0032A842 call 0x00315B10
            c.esi = c.eax;  // 0032A847 mov esi, eax
            goto loc_0032A8AD;  // 0032A849 jmp 0x0032A8AD
        }
        c.esi = 0u;  // 0032A84B xor esi, esi
        goto loc_0032A8AD;  // 0032A84D jmp 0x0032A8AD
    }
    Push(c, 0x98u);  // 0032A84F push 0x98
    CallAt(c, 0x00042C10, 0x0032A859);  // 0032A854 call 0x00042C10
    c.ebx = 0u;  // 0032A859 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0032A85B add esp, 0x04
    if (c.eax != c.ebx) {  // 0032A860 jz 0x0032A890
        W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 0032A862 mov byte ptr [esp+0x14], bl
        W8(c.esp + 0x15u, uint8_t((c.ebx & 0xFF)));  // 0032A866 mov byte ptr [esp+0x15], bl
        W8(c.esp + 0x16u, uint8_t((c.ebx & 0xFF)));  // 0032A86A mov byte ptr [esp+0x16], bl
        W8(c.esp + 0x17u, uint8_t((c.ebx & 0xFF)));  // 0032A86E mov byte ptr [esp+0x17], bl
        c.ecx = R32(c.esp + 0x14u);  // 0032A872 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 0032A876 push ecx
        Push(c, 0x3F800000u);  // 0032A877 push 0x3F800000
        Push(c, 0x2u);  // 0032A87C push 0x02
        Push(c, c.ebx);  // 0032A87E push ebx
        Push(c, c.ebx);  // 0032A87F push ebx
        Push(c, c.ebx);  // 0032A880 push ebx
        Push(c, c.esi);  // 0032A881 push esi
        Push(c, c.eax);  // 0032A882 push eax
        c.ecx = 0u;  // 0032A883 xor ecx, ecx
        c.edx = 0u;  // 0032A885 xor edx, edx
        CallAt(c, 0x00320690, 0x0032A88C);  // 0032A887 call 0x00320690
        c.esi = c.eax;  // 0032A88C mov esi, eax
        goto loc_0032A892;  // 0032A88E jmp 0x0032A892
    }
    c.esi = 0u;  // 0032A890 xor esi, esi
loc_0032A892:
    c.eax = R32(c.esp + 0x18u);  // 0032A892 mov eax, [esp+0x18]
    c.edx = R32(c.esi);  // 0032A896 mov edx, [esi]
    Push(c, c.eax);  // 0032A898 push eax
    c.ecx = c.esi;  // 0032A899 mov ecx, esi
    CallAt(c, R32(c.edx + 0x13Cu), 0x0032A8A1);  // 0032A89B call [edx+0x13C]
    c.eax = R32(c.esp + 0x10u);  // 0032A8A1 mov eax, [esp+0x10]
    c.edx = R32(c.esi);  // 0032A8A5 mov edx, [esi]
    Push(c, c.eax);  // 0032A8A7 push eax
    c.ecx = c.esi;  // 0032A8A8 mov ecx, esi
    CallAt(c, R32(c.edx + 0x78u), 0x0032A8AD);  // 0032A8AA call [edx+0x78]
loc_0032A8AD:
    W32(c.edi + 0x10u, c.esi);  // 0032A8AD mov [edi+0x10], esi
    W32(c.edi + 0x4u, c.ebp);  // 0032A8B0 mov [edi+0x04], ebp
    c.edx = R32(c.ebp);  // 0032A8B3 mov edx, [ebp]
    c.ecx = c.ebp;  // 0032A8B6 mov ecx, ebp
    CallAt(c, R32(c.edx + 0xA4u), 0x0032A8BE);  // 0032A8B8 call [edx+0xA4]
    W8(c.edi + 0x14u, uint8_t((c.eax & 0xFF)));  // 0032A8BE mov byte ptr [edi+0x14], al
    c.eax = c.eax | 0xFFFFFFFFu;  // 0032A8C1 or eax, 0xFFFFFFFF
    ua = c.esi; ub = c.ebx;
    W8(c.edi + 0x15u, uint8_t((c.ebx & 0xFF)));  // 0032A8C6 mov byte ptr [edi+0x15], bl
    W8(c.edi + 0x16u, uint8_t((c.ebx & 0xFF)));  // 0032A8C9 mov byte ptr [edi+0x16], bl
    W16(c.edi + 0x8u, uint16_t((c.eax & 0xFFFF)));  // 0032A8CC mov word ptr [edi+0x08], ax
    W16(c.edi + 0xAu, uint16_t((c.eax & 0xFFFF)));  // 0032A8D0 mov word ptr [edi+0x0A], ax
    W16(c.edi + 0xCu, uint16_t((c.eax & 0xFFFF)));  // 0032A8D4 mov word ptr [edi+0x0C], ax
    W16(c.edi + 0xEu, uint16_t((c.eax & 0xFFFF)));  // 0032A8D8 mov word ptr [edi+0x0E], ax
    if (ua != ub) {  // 0032A8DC jz 0x0032A8E7
        c.eax = R32(c.esi);  // 0032A8DE mov eax, [esi]
        Push(c, 0x1u);  // 0032A8E0 push 0x01
        c.ecx = c.esi;  // 0032A8E2 mov ecx, esi
        CallAt(c, R32(c.eax + 0x40u), 0x0032A8E7);  // 0032A8E4 call [eax+0x40]
    }
    c.edx = R32(c.edi);  // 0032A8E7 mov edx, [edi]
    c.ecx = c.edi;  // 0032A8E9 mov ecx, edi
    CallAt(c, R32(c.edx + 0x94u), 0x0032A8F1);  // 0032A8EB call [edx+0x94]
    W8(c.edi + 0x17u, uint8_t(0x1u));  // 0032A8F1 mov byte ptr [edi+0x17], 0x01
    c.eax = R32(c.esi);  // 0032A8F5 mov eax, [esi]
    Push(c, c.ebx);  // 0032A8F7 push ebx
    c.ecx = c.esi;  // 0032A8F8 mov ecx, esi
    CallAt(c, R32(c.eax + 0x40u), 0x0032A8FD);  // 0032A8FA call [eax+0x40]
    c.esi = Pop(c);  // 0032A8FD pop esi
    c.ebp = Pop(c);  // 0032A8FE pop ebp
    c.eax = c.edi;  // 0032A8FF mov eax, edi
    c.ebx = Pop(c);  // 0032A901 pop ebx
    return Ret(c, 0xC);  // 0032A902 ret 0x0C
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(003153D0) { UIMovie_ShowFirst(ctx); }
DECOMP_FUNC(00315560) { UIMovie_SetFrame(ctx); }
DECOMP_FUNC(0031F630) { Dialog_Update(ctx); }
DECOMP_FUNC(0032A7E0) { UIMenuItem_Init(ctx); }

// ---- from ui_sounds.cpp ----
// The front end's sounds, decompiled: a menu's selection sound, its option item's, the keyboard's typing sound, the
// screen manager's screen change with its sound, and an effect's sound resumed.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A sound handle: its low 12 bits index the handle table 0x962860 (8 bytes each: the sound's entry, the generation),
// the bits above its generation. The sounds are played by SoundSystem_Play (0x2c30a0, ecx the sound system
// 0x95f4c4; the handle out, three words, the colour and position vectors, four -1.0) after the sound's id is looked up
// by name (0xc5810), the id in eax.
namespace decomp {
namespace {

constexpr uint32_t kSoundByName = 0x000C5810;  // the sound's id by its name (cdecl), -1 when none
constexpr uint32_t kSoundStatus = 0x000C4400;  // a sound's status by its id (cdecl)
constexpr uint32_t kPlay = 0x002C30A0;         // SoundSystem_Play (thiscall, ret 0x28)
constexpr uint32_t kMinusOne = 0xBF800000;     // -1.0f

// the frame of a function aligned to 16 below its push ebp, less size
uint32_t AlignedFrame(uint32_t entry, uint32_t size) { return ((entry - 4) & ~15u) - size; }

// the sound's table entry for a handle, 0 when the handle is stale
uint32_t HandleEntry(uint32_t handle) {
    const uint32_t index = handle & 0xFFF;
    if (int32_t(index) >= 0x200) return 0;
    if ((handle >> 12) != title_global<uint32_t>(index * 8 + 0x00962864)) return 0;
    return title_global<uint32_t>(index * 8 + 0x00962860);
}

// whether the handle's sound is still going (its status 2, 3, 4 or 5), the status in eax
bool StillPlaying(uint32_t handle, uint32_t& eax) {
    const uint32_t entry = HandleEntry(handle);
    if (entry == 0) return false;
    const uint32_t id = at<uint32_t>(entry, 0);
    if (id == 0xFFFFFFFFu) return false;
    eax = Call(kSoundStatus, {id});
    return eax == 4 || eax == 2 || eax == 3 || eax == 5;
}

// the default colour (0x82e110) and position (0x82e290) vectors put in the frame after the handle out
void SoundVectors(uint32_t out) {
    for (uint32_t i = 0; i < 4; i++) {
        kernel::W32(out + 4 + i * 4, title_global<uint32_t>(0x0082E110 + i * 4));
        kernel::W32(out + 0x14 + i * 4, title_global<uint32_t>(0x0082E290 + i * 4));
    }
}

// SoundSystem_Play at the game's esp (after its pushes the call's own) of the sound id (eax): the handle into out;
// regs as the game has them
uint32_t Play(uint32_t id, uint32_t out, uint32_t loops, std::initializer_list<RegArg> regs) {
    X86Context& c = *t_ctx;
    const uint32_t saved[7] = {c.eax, c.ecx, c.edx, c.ebx, c.esi, c.edi, c.ebp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    c.eax = id;
    c.ecx = title_global<uint32_t>(0x0095F4C4);
    const uint32_t eax = kernel::CallGuest(c, kPlay, {out, 0, loops, 0, out + 0x14, out + 4, kMinusOne, kMinusOne, kMinusOne, kMinusOne});
    c.eax = saved[0], c.ecx = saved[1], c.edx = saved[2], c.ebx = saved[3], c.esi = saved[4], c.edi = saved[5], c.ebp = saved[6];
    return eax;
}

// UIMenu_PlaySelectSound (thiscall: the menu): the selection sound (0x82cc00) played once, its handle kept at +0x2c
// (0 when there is no such sound)
uint32_t UIMenu_PlaySelectSound(uint32_t menu) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t a = AlignedFrame(entry, 0x24);
    const uint32_t out = a;
    const uint32_t system = title_global<uint32_t>(0x0095F4C4);
    ctx.esp = a - 0x0C;  // push ebx, esi, edi
    SoundVectors(out);
    const uint32_t id = CallRegs(kSoundByName, {{kEbx, system}, {kEsi, menu}}, {0x0082CC00});
    uint32_t eax = 0;
    if (id != 0xFFFFFFFFu) {
        Play(id, out, 1, {{kEbx, system}, {kEsi, menu}, {kEdi, 0}});
        eax = kernel::R32(out);
    }
    at<uint32_t>(menu, 0x2C) = eax;
    ctx.esp = entry;
    return eax;
}

// UIMenu_PlaySelectSoundIfIdle (thiscall: the menu): the same unless the sound of the handle +0x2c is still going
uint32_t UIMenu_PlaySelectSoundIfIdle(uint32_t menu) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t a = AlignedFrame(entry, 0x24);
    const uint32_t out = a;
    ctx.esp = a - 0x0C;  // push ebx, esi, edi
    uint32_t eax = 0;
    if (StillPlaying(at<uint32_t>(menu, 0x2C), eax)) {
        ctx.esp = entry;
        return eax;
    }
    const uint32_t system = title_global<uint32_t>(0x0095F4C4);
    SoundVectors(out);
    const uint32_t id = CallRegs(kSoundByName, {{kEbx, menu}, {kEdi, system}}, {0x0082CC00});
    eax = 0;
    if (id != 0xFFFFFFFFu) {
        Play(id, out, 1, {{kEbx, menu}, {kEsi, 0}, {kEdi, system}});
        eax = kernel::R32(out);
    }
    at<uint32_t>(menu, 0x2C) = eax;
    ctx.esp = entry;
    return eax;
}

// UIScreenMgr_SetActiveScreen (thiscall: the screen manager; the screen's index, ret 4): the open screen (+0xc, -1 for
// none) told it is left (its +0x44 method with the new screen, none for a negative index); with a screen the new one
// told it is entered (its +0x3c method with the old index) and the screen change sound (0x82cbf0) played; the
// manager's +0x18 method then, and the index kept at +0xc
uint32_t UIScreenMgr_SetActiveScreen(uint32_t mgr, uint32_t index) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t a = AlignedFrame(entry, 0x24);
    const uint32_t out = a;
    ctx.esp = a - 0x0C;  // push ebx, esi, edi
    uint32_t eax = at<uint32_t>(mgr, 0x0C);
    if (eax != 0xFFFFFFFFu) {
        const uint32_t next = int32_t(index) >= 0 ? at<uint32_t>(at<uint32_t>(mgr, 4), index * 4) : 0;
        const uint32_t screen = at<uint32_t>(at<uint32_t>(mgr, 4), eax * 4);
        const uint32_t vtable = at<uint32_t>(screen, 0);
        CallRegs(at<uint32_t>(vtable, 0x44), {{kEax, vtable}, {kEcx, screen}, {kEdx, next}, {kEsi, mgr}, {kEdi, index}}, {next});
    }
    eax = at<uint32_t>(mgr, 0x0C);
    at<uint32_t>(mgr, 0x0C) = index;
    if (int32_t(index) >= 0) {
        const uint32_t screen = at<uint32_t>(at<uint32_t>(mgr, 4), index * 4);
        const uint32_t vtable = at<uint32_t>(screen, 0);
        CallRegs(at<uint32_t>(vtable, 0x3C), {{kEax, eax}, {kEcx, screen}, {kEdx, vtable}, {kEsi, mgr}, {kEdi, index}}, {eax});
        SoundVectors(out);
        const uint32_t system = title_global<uint32_t>(0x0095F4C4);
        kernel::W32(out, system);
        const uint32_t id = CallRegs(kSoundByName, {{kEbx, 0}, {kEsi, mgr}, {kEdi, index}}, {0x0082CBF0});
        if (id != 0xFFFFFFFFu) Play(id, out, 1, {{kEbx, 0}, {kEsi, mgr}, {kEdi, index}});
    }
    const uint32_t vtable = at<uint32_t>(mgr, 0);
    eax = CallRegs(at<uint32_t>(vtable, 0x18), {{kEcx, mgr}, {kEdx, vtable}, {kEsi, mgr}, {kEdi, index}}, {});
    at<uint32_t>(mgr, 0x0C) = index;
    ctx.esp = entry;
    return eax;
}
}  // namespace
}  // namespace

// thiscall: the menu in ecx
DECOMP_FUNC(0032E8F0) {
    ctx.eax = decomp::UIMenu_PlaySelectSound(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// thiscall: the menu in ecx
DECOMP_FUNC(0032E7A0) {
    ctx.eax = decomp::UIMenu_PlaySelectSoundIfIdle(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the option item in ebx
namespace decomp::exact {
// UIOptionItem_PlaySelectSound (ebx the option item): with its sound flag (+0x28) the selection sound played unless
// the sound of the handle +0x24 is still going; the handle kept at +0x24. eax as the game leaves it
static void UIOptionItem_PlaySelectSound(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0032E310 push ebp
    c.ebp = c.esp;  // 0032E311 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0032E313 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 0032E316 sub esp, 0x28
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x28u)));  // 0032E319 mov al, byte ptr [ebx+0x28]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 0032E31E push esi
    Push(c, c.edi);  // 0032E31F push edi
    if (ua == 0) goto loc_0032E453;  // 0032E320 jz 0x0032E453
    c.ecx = R32(c.ebx + 0x24u);  // 0032E326 mov ecx, [ebx+0x24]
    c.eax = c.ecx;  // 0032E329 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0032E32B and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0032E3AB;  // 0032E335 jnl 0x0032E3AB
    c.esi = R32(c.eax * 8 + 0x962864u);  // 0032E337 mov esi, [eax*8+0x962864]
    c.edx = c.ecx;  // 0032E33E mov edx, ecx
    c.edx = c.edx >> 12u;  // 0032E340 shr edx, 0x0C
    if (c.edx != c.esi) goto loc_0032E3AB;  // 0032E345 jnz 0x0032E3AB
    c.edx = R32(c.eax * 8 + 0x962860u);  // 0032E347 mov edx, [eax*8+0x962860]
    if (c.edx == 0) goto loc_0032E3AB;  // 0032E350 jz 0x0032E3AB
    c.eax = c.ecx;  // 0032E352 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0032E354 and eax, 0xFFF
    c.edx = 0u;  // 0032E359 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0032E377;  // 0032E360 jnl 0x0032E377
    c.esi = R32(c.eax * 8 + 0x962864u);  // 0032E362 mov esi, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 0032E369 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_0032E377;  // 0032E36E jnz 0x0032E377
    c.edx = R32(c.eax * 8 + 0x962860u);  // 0032E370 mov edx, [eax*8+0x962860]
loc_0032E377:
    c.edx = R32(c.edx);  // 0032E377 mov edx, [edx]
    if (c.edx == 0xFFFFFFFFu) goto loc_0032E3AB;  // 0032E37C jz 0x0032E3AB
    Push(c, c.edx);  // 0032E37E push edx
    CallAt(c, 0x000C4400, 0x0032E384);  // 0032E37F call 0x000C4400
    c.esp = c.esp + 0x4u;  // 0032E384 add esp, 0x04
    if (c.eax == 0x4u) goto loc_0032E453;  // 0032E38A jz 0x0032E453
    if (c.eax == 0x2u) goto loc_0032E453;  // 0032E393 jz 0x0032E453
    if (c.eax == 0x3u) goto loc_0032E453;  // 0032E39C jz 0x0032E453
    if (c.eax == 0x5u) goto loc_0032E453;  // 0032E3A5 jz 0x0032E453
loc_0032E3AB:
    c.eax = R32(0x82E110u);  // 0032E3AB mov eax, [0x0082E110]
    c.ecx = R32(0x82E114u);  // 0032E3B0 mov ecx, [0x0082E114]
    c.edx = R32(0x82E118u);  // 0032E3B6 mov edx, [0x0082E118]
    c.edi = R32(0x95F4C4u);  // 0032E3BC mov edi, [0x0095F4C4]
    W32(c.esp + 0x10u, c.eax);  // 0032E3C2 mov [esp+0x10], eax
    c.eax = R32(0x82E11Cu);  // 0032E3C6 mov eax, [0x0082E11C]
    W32(c.esp + 0x14u, c.ecx);  // 0032E3CB mov [esp+0x14], ecx
    c.ecx = R32(0x82E290u);  // 0032E3CF mov ecx, [0x0082E290]
    W32(c.esp + 0x18u, c.edx);  // 0032E3D5 mov [esp+0x18], edx
    c.edx = R32(0x82E294u);  // 0032E3D9 mov edx, [0x0082E294]
    W32(c.esp + 0x1Cu, c.eax);  // 0032E3DF mov [esp+0x1C], eax
    c.eax = R32(0x82E298u);  // 0032E3E3 mov eax, [0x0082E298]
    W32(c.esp + 0x20u, c.ecx);  // 0032E3E8 mov [esp+0x20], ecx
    c.ecx = R32(0x82E29Cu);  // 0032E3EC mov ecx, [0x0082E29C]
    Push(c, 0x82CC00u);  // 0032E3F2 push 0x82CC00
    W32(c.esp + 0x28u, c.edx);  // 0032E3F7 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0032E3FB mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.ecx);  // 0032E3FF mov [esp+0x30], ecx
    c.esi = 0u;  // 0032E403 xor esi, esi
    CallAt(c, 0x000C5810, 0x0032E40A);  // 0032E405 call 0x000C5810
    c.esp = c.esp + 0x4u;  // 0032E40A add esp, 0x04
    if (c.eax == 0xFFFFFFFFu) {  // 0032E410 jnz 0x0032E41D
        c.eax = 0u;  // 0032E412 xor eax, eax
        W32(c.ebx + 0x24u, c.eax);  // 0032E414 mov [ebx+0x24], eax
        c.edi = Pop(c);  // 0032E417 pop edi
        c.esi = Pop(c);  // 0032E418 pop esi
        c.esp = c.ebp;  // 0032E419 mov esp, ebp
        c.ebp = Pop(c);  // 0032E41B pop ebp
        return Ret(c);  // 0032E41C ret
    }
    Push(c, 0xBF800000u);  // 0032E41D push 0xBF800000
    Push(c, 0xBF800000u);  // 0032E422 push 0xBF800000
    Push(c, 0xBF800000u);  // 0032E427 push 0xBF800000
    Push(c, 0xBF800000u);  // 0032E42C push 0xBF800000
    c.edx = c.esp + 0x20u;  // 0032E431 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0032E435 push edx
    c.ecx = c.esp + 0x34u;  // 0032E436 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0032E43A push ecx
    Push(c, 0x0u);  // 0032E43B push 0x00
    Push(c, 0x1u);  // 0032E43D push 0x01
    Push(c, c.esi);  // 0032E43F push esi
    c.edx = c.esp + 0x30u;  // 0032E440 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0032E444 push edx
    c.ecx = c.edi;  // 0032E445 mov ecx, edi
    CallAt(c, 0x002C30A0, 0x0032E44C);  // 0032E447 call 0x002C30A0
    c.eax = R32(c.esp + 0xCu);  // 0032E44C mov eax, [esp+0x0C]
    W32(c.ebx + 0x24u, c.eax);  // 0032E450 mov [ebx+0x24], eax
loc_0032E453:
    c.edi = Pop(c);  // 0032E453 pop edi
    c.esi = Pop(c);  // 0032E454 pop esi
    c.esp = c.ebp;  // 0032E455 mov esp, ebp
    c.ebp = Pop(c);  // 0032E457 pop ebp
    return Ret(c);  // 0032E458 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0032E310) { decomp::exact::UIOptionItem_PlaySelectSound(ctx); }

// thiscall: the screen manager in ecx; the index (ret 4)
DECOMP_FUNC(0032E6A0) {
    ctx.eax = decomp::UIScreenMgr_SetActiveScreen(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// ---- from a1_r26.cpp ----
// Agent 1, round 26: small front end functions (0x30BE60-0x338960): menu and dialog callbacks, save and profile
// storage checks, bonus image loaders, UI text, picture and HUD element methods, pause screen unpausing and the
// launch loading screen.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Methods take their object in ecx (thiscall)
// unless a comment says otherwise; menu objects hang off the screens at [0x95F8F8]+4 (+0x3C, +0x40) and
// [0x95F8FC]+4 (+0x1C), and the dialog manager is [0x95F900].
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// ChapterMenu_AdvanceCheatStepB (0030C690): while +0x1B0 is set, steps the +0x1B4 sequence on from 2 or 3
void ChapterMenu_AdvanceCheatStepB(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x1B0u)));  // 0030C690 mov al, byte ptr [ecx+0x1B0]
    if ((c.eax & 0xFF) == 0) goto loc_0030C6B1;  // 0030C698 jz 0x0030C6B1
    c.eax = R32(c.ecx + 0x1B4u);  // 0030C69A mov eax, [ecx+0x1B4]
    if (c.eax != 0x2u) {  // 0030C6A3 jz 0x0030C6AA
        if (c.eax != 0x3u) goto loc_0030C6B1;  // 0030C6A8 jnz 0x0030C6B1
    }
    c.eax = c.eax + 1u;  // 0030C6AA inc eax
    W32(c.ecx + 0x1B4u, c.eax);  // 0030C6AB mov [ecx+0x1B4], eax
loc_0030C6B1:
    return Ret(c, 0x4);  // 0030C6B1 ret 0x04
}

// ChapterMenu_AdvanceCheatStepA (0030C6C0): while +0x1B0 is set, steps the +0x1B4 sequence on from 0 or 1
void ChapterMenu_AdvanceCheatStepA(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x1B0u)));  // 0030C6C0 mov al, byte ptr [ecx+0x1B0]
    if ((c.eax & 0xFF) == 0) goto loc_0030C6E0;  // 0030C6C8 jz 0x0030C6E0
    c.eax = R32(c.ecx + 0x1B4u);  // 0030C6CA mov eax, [ecx+0x1B4]
    if (c.eax != 0) {  // 0030C6D2 jz 0x0030C6D9
        if (c.eax != 0x1u) goto loc_0030C6E0;  // 0030C6D7 jnz 0x0030C6E0
    }
    c.eax = c.eax + 1u;  // 0030C6D9 inc eax
    W32(c.ecx + 0x1B4u, c.eax);  // 0030C6DA mov [ecx+0x1B4], eax
loc_0030C6E0:
    return Ret(c, 0x4);  // 0030C6E0 ret 0x04
}

// UIMenu_EmptyHook_30F000 (0030F000): empty menu virtual
void UIMenu_EmptyHook_30F000(X86Context& c) {
    return Ret(c);  // 0030F000 ret
}

// UIMenu_EmptyHook_30F010 (0030F010): empty menu virtual
void UIMenu_EmptyHook_30F010(X86Context& c) {
    return Ret(c);  // 0030F010 ret
}

// UIMenu_ClearRepeatDirection (00314AA0): clears the held direction when a matching direction key is released
void UIMenu_ClearRepeatDirection(X86Context& c) {
    c.eax = 0u;  // 00314AA0 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2Au)));  // 00314AA2 mov al, byte ptr [ecx+0x2A]
    c.eax = c.eax >> 7u;  // 00314AA5 shr eax, 0x07
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_00314AD0;  // 00314AAA jz 0x00314AD0
    c.eax = R32(c.esp + 0x8u);  // 00314AAC mov eax, [esp+0x08]
    if (c.eax == 0x4u) goto loc_00314AC4;  // 00314AB3 jz 0x00314AC4
    if (c.eax == 0x8u) goto loc_00314AC4;  // 00314AB8 jz 0x00314AC4
    if (c.eax == 0x10u) goto loc_00314AC4;  // 00314ABD jz 0x00314AC4
    if (c.eax != 0x20u) goto loc_00314AD0;  // 00314AC2 jnz 0x00314AD0
loc_00314AC4:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x32u)))));  // 00314AC4 movsx edx, byte ptr [ecx+0x32]
    if (c.eax != c.edx) goto loc_00314AD0;  // 00314ACA jnz 0x00314AD0
    W8(c.ecx + 0x32u, uint8_t(0xFFu));  // 00314ACC mov byte ptr [ecx+0x32], 0xFF
loc_00314AD0:
    return Ret(c, 0x8);  // 00314AD0 ret 0x08
}

// UIMenu_SetScrollFlags (00314E30): clears the scroll flags and sets 0x400 or 0x800 from the arguments
void UIMenu_SetScrollFlags(X86Context& c) {
    uint32_t ua = 0;
    W8(c.ecx + 0x2Bu, uint8_t(uint32_t(R8(c.ecx + 0x2Bu)) & 0xF3u));  // 00314E30 and byte ptr [ecx+0x2B], 0xF3
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x4u)));  // 00314E34 mov dl, byte ptr [esp+0x04]
    c.eax = 0u;  // 00314E38 xor eax, eax
    ua = (c.edx & 0xFF);
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x2Au)));  // 00314E3C mov ax, word ptr [ecx+0x2A]
    if (ua != 0) {  // 00314E40 jz 0x00314E4E
        c.eax = c.eax | 0x400u;  // 00314E42 or eax, 0x400
        W16(c.ecx + 0x2Au, uint16_t((c.eax & 0xFFFF)));  // 00314E47 mov word ptr [ecx+0x2A], ax
        return Ret(c, 0x8);  // 00314E4B ret 0x08
    }
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x8u)));  // 00314E4E mov dl, byte ptr [esp+0x08]
    if ((c.edx & 0xFF) != 0) {  // 00314E54 jz 0x00314E5F
        c.eax = c.eax | 0x800u;  // 00314E56 or eax, 0x800
        W16(c.ecx + 0x2Au, uint16_t((c.eax & 0xFFFF)));  // 00314E5B mov word ptr [ecx+0x2A], ax
    }
    return Ret(c, 0x8);  // 00314E5F ret 0x08
}

// MainScreen_SetActive (00331C30): resets the fade state when no dialog is up, then makes the screen active
void MainScreen_SetActive(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 00331C30 mov eax, [ecx+0x0C]
    if (int32_t(c.eax) < 0) {  // 00331C35 jnl 0x00331C46
        c.eax = R32(c.ecx + 0x1Cu);  // 00331C37 mov eax, [ecx+0x1C]
        c.xmm[0] = X86Xmm{};  // 00331C3A xorps xmm0, xmm0
        W8(c.eax + 0x45u, uint8_t(0x0u));  // 00331C3D mov byte ptr [eax+0x45], 0x00
        W32(c.eax + 0x40u, c.xmm[0].u[0]);  // 00331C41 movss [eax+0x40], xmm0
    }
    return Jump(c, 0x0032E6A0);  // 00331C46 jmp 0x0032E6A0
}
}  // namespace
DECOMP_FUNC(0030C690) { decomp::ChapterMenu_AdvanceCheatStepB(ctx); }
DECOMP_FUNC(0030C6C0) { decomp::ChapterMenu_AdvanceCheatStepA(ctx); }
DECOMP_FUNC(0030F000) { decomp::UIMenu_EmptyHook_30F000(ctx); }
DECOMP_FUNC(0030F010) { decomp::UIMenu_EmptyHook_30F010(ctx); }
DECOMP_FUNC(00314AA0) { decomp::UIMenu_ClearRepeatDirection(ctx); }
DECOMP_FUNC(00314E30) { decomp::UIMenu_SetScrollFlags(ctx); }
DECOMP_FUNC(00331C30) { decomp::MainScreen_SetActive(ctx); }

// ---- a3 round 1 ----
// Agent 3, round 1: small functions of 0x1E0000 and above: the at-exit of the UI root.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r1.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// AtExit_UIRoot (00379890): at exit: the UI root 0x95F8D0 destroyed (UIRoot_Dtor)
void AtExit_UIRoot(X86Context& c) {
    c.ecx = 0x95F8D0u;  // 00379890 mov ecx, 0x95F8D0
    return Jump(c, 0x0030F470);  // 00379895 jmp 0x0030F470
}
}  // namespace decomp

DECOMP_FUNC(00379890) { decomp::AtExit_UIRoot(ctx); }
// ---- a1 round 1 ----
// Agent 1, round 1: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// UIMenu82A628_DeletingDtor (00013720): a menu's deleting destructor (vtables 0x82A628, 0x829E0C at +0x34): its items freed (UIMenu_FreeItems), the object freed when bit 0 of the flag is set
void UIMenu82A628_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 00013720 push esi
    c.esi = c.ecx;  // 00013721 mov esi, ecx
    W32(c.esi + 0x34u, 0x829E0Cu);  // 00013723 mov dword ptr [esi+0x34], 0x829E0C
    W32(c.esi, 0x82A628u);  // 0001372A mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00013735);  // 00013730 call 0x0032EA00
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001373A jz 0x00013745
        Push(c, c.esi);  // 0001373C push esi
        CallAt(c, 0x000428D0, 0x00013742);  // 0001373D call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00013742 add esp, 0x04
    }
    c.eax = c.esi;  // 00013745 mov eax, esi
    c.esi = Pop(c);  // 00013747 pop esi
    return Ret(c, 0x4);  // 00013748 ret 0x04
}

}  // namespace
}  // namespace
DECOMP_FUNC(00013720) { decomp::UIMenu82A628_DeletingDtor(ctx); }

// ---- a3 round 2 ----
// Agent 3, round 2: small functions of 0x1E0000 and above: the title menu constructor and panel and frame drawing.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r2.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// UI_PresentFramesWithContent (0030F190): when the screen esi has content (+0x24): one or two whole frames (nglBeginFrame ... nglEndFrame) with the content drawn in a cleared scene (vtable +0x28); one frame when the menu (+0x49) shows a state 2 to 5
void UI_PresentFramesWithContent(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esi + 0x24u);  // 0030F190 mov eax, [esi+0x24]
    if (c.eax == 0) goto loc_0030F203;  // 0030F195 jz 0x0030F203
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x49u)));  // 0030F197 mov al, byte ptr [esi+0x49]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 0030F19C push edi
    c.edi = 0x2u;  // 0030F19D mov edi, 0x02
    if (ua == 0) goto loc_0030F1C2;  // 0030F1A2 jz 0x0030F1C2
    c.eax = R32(c.esi + 0x2Cu);  // 0030F1A4 mov eax, [esi+0x2C]
    c.eax = R32(c.eax + 0xCu);  // 0030F1A7 mov eax, [eax+0x0C]
    if (c.eax == c.edi) goto loc_0030F1BD;  // 0030F1AC jz 0x0030F1BD
    if (c.eax == 0x3u) goto loc_0030F1BD;  // 0030F1B1 jz 0x0030F1BD
    if (c.eax == 0x4u) goto loc_0030F1BD;  // 0030F1B6 jz 0x0030F1BD
    if (c.eax != 0x5u) goto loc_0030F1C2;  // 0030F1BB jnz 0x0030F1C2
loc_0030F1BD:
    c.edi = 0x1u;  // 0030F1BD mov edi, 0x01
loc_0030F1C2:
    if (int32_t(c.edi) <= 0) goto loc_0030F202;  // 0030F1C4 jle 0x0030F202
loc_0030F1C6:
    CallAt(c, 0x00064690, 0x0030F1CB);  // 0030F1C6 call 0x00064690
    Push(c, 0x0u);  // 0030F1CB push 0x00
    CallAt(c, 0x00062FC0, 0x0030F1D2);  // 0030F1CD call 0x00062FC0
    Push(c, 0xF3u);  // 0030F1D2 push 0xF3
    CallAt(c, 0x0005E430, 0x0030F1DC);  // 0030F1D7 call 0x0005E430
    Push(c, 0x0u);  // 0030F1DC push 0x00
    CallAt(c, 0x0005E4B0, 0x0030F1E3);  // 0030F1DE call 0x0005E4B0
    Push(c, 0x0u);  // 0030F1E3 push 0x00
    CallAt(c, 0x0005E490, 0x0030F1EA);  // 0030F1E5 call 0x0005E490
    c.ecx = R32(c.esi + 0x24u);  // 0030F1EA mov ecx, [esi+0x24]
    c.edx = R32(c.ecx);  // 0030F1ED mov edx, [ecx]
    c.esp = c.esp + 0x10u;  // 0030F1EF add esp, 0x10
    CallAt(c, R32(c.edx + 0x28u), 0x0030F1F5);  // 0030F1F2 call [edx+0x28]
    CallAt(c, 0x0005E730, 0x0030F1FA);  // 0030F1F5 call 0x0005E730
    CallAt(c, 0x00064EC0, 0x0030F1FF);  // 0030F1FA call 0x00064EC0
    c.edi = c.edi - 1u;  // 0030F1FF dec edi
    if (c.edi != 0) goto loc_0030F1C6;  // 0030F200 jnz 0x0030F1C6
loc_0030F202:
    c.edi = Pop(c);  // 0030F202 pop edi
loc_0030F203:
    return Ret(c);  // 0030F203 ret
}

// UIPanel_DrawScene (003154B0): draws a panel: its background (+0x20, vtable +0x18) unless hidden (+0x49), then unless +0x4F its content in its own scene (vtable +0x14 when it has no movie playing) and its movie (+0x30, vtable +0x1C)
void UIPanel_DrawScene(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x49u)));  // 003154B0 mov al, byte ptr [esi+0x49]
    if ((c.eax & 0xFF) == 0) {  // 003154B5 jnz 0x003154BF
        c.ecx = R32(c.esi + 0x20u);  // 003154B7 mov ecx, [esi+0x20]
        c.eax = R32(c.ecx);  // 003154BA mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x18u), 0x003154BF);  // 003154BC call [eax+0x18]
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4Fu)));  // 003154BF mov al, byte ptr [esi+0x4F]
    if ((c.eax & 0xFF) != 0) goto loc_0031551C;  // 003154C4 jnz 0x0031551C
    Push(c, 0x0u);  // 003154C6 push 0x00
    CallAt(c, 0x00062FC0, 0x003154CD);  // 003154C8 call 0x00062FC0
    Push(c, 0x0u);  // 003154CD push 0x00
    CallAt(c, 0x0005E430, 0x003154D4);  // 003154CF call 0x0005E430
    Push(c, 0x0u);  // 003154D4 push 0x00
    CallAt(c, 0x0005E4B0, 0x003154DB);  // 003154D6 call 0x0005E4B0
    Push(c, 0x0u);  // 003154DB push 0x00
    CallAt(c, 0x0005E490, 0x003154E2);  // 003154DD call 0x0005E490
    c.eax = R32(c.esi + 0x30u);  // 003154E2 mov eax, [esi+0x30]
    c.esp = c.esp + 0x10u;  // 003154E5 add esp, 0x10
    if (c.eax != 0) {  // 003154EA jz 0x003154FA
        c.ecx = R32(c.eax + 0xCu);  // 003154EC mov ecx, [eax+0x0C]
        if (int32_t(c.ecx) >= 0) goto loc_00315502;  // 003154F1 jnl 0x00315502
        SetLow8(c.eax, uint32_t(R8(c.esi + 0x49u)));  // 003154F3 mov al, byte ptr [esi+0x49]
        if ((c.eax & 0xFF) != 0) goto loc_00315502;  // 003154F8 jnz 0x00315502
    }
    c.ecx = R32(c.esi + 0x20u);  // 003154FA mov ecx, [esi+0x20]
    c.edx = R32(c.ecx);  // 003154FD mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x14u), 0x00315502);  // 003154FF call [edx+0x14]
loc_00315502:
    CallAt(c, 0x0005E730, 0x00315507);  // 00315502 call 0x0005E730
    c.eax = R32(c.esi + 0x30u);  // 00315507 mov eax, [esi+0x30]
    if (c.eax == 0) goto loc_0031551C;  // 0031550C jz 0x0031551C
    c.ecx = R32(c.eax + 0xCu);  // 0031550E mov ecx, [eax+0x0C]
    if (int32_t(c.ecx) < 0) goto loc_0031551C;  // 00315513 jl 0x0031551C
    c.ecx = c.eax;  // 00315515 mov ecx, eax
    c.eax = R32(c.ecx);  // 00315517 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0x1Cu));  // 00315519 jmp [eax+0x1C]
loc_0031551C:
    return Ret(c);  // 0031551C ret
}

// TitleMenu_Construct (00331D80): constructs the title menu: a 320x240 menu (UIMenu_Init) with its flags (bit 0x40 of +0x2A set), its fields cleared and its vtable 0x8297F0
void TitleMenu_Construct(X86Context& c) {
    Push(c, c.ebx);  // 00331D80 push ebx
    Push(c, c.esi);  // 00331D81 push esi
    Push(c, c.edi);  // 00331D82 push edi
    c.ebx = 0u;  // 00331D83 xor ebx, ebx
    Push(c, c.ebx);  // 00331D85 push ebx
    Push(c, 0x8u);  // 00331D86 push 0x08
    Push(c, 0xF0u);  // 00331D88 push 0xF0
    Push(c, 0x140u);  // 00331D8D push 0x140
    c.esi = c.ecx;  // 00331D92 mov esi, ecx
    Push(c, c.eax);  // 00331D94 push eax
    c.edi = 0u;  // 00331D95 xor edi, edi
    CallAt(c, 0x00315210, 0x00331D9C);  // 00331D97 call 0x00315210
    c.xmm[0] = X86Xmm{};  // 00331D9C xorps xmm0, xmm0
    W8(c.esi + 0x2Au, uint8_t(uint32_t(R8(c.esi + 0x2Au)) | 0x40u));  // 00331D9F or byte ptr [esi+0x2A], 0x40
    c.edi = Pop(c);  // 00331DA3 pop edi
    W8(c.esi + 0x33u, uint8_t((c.ebx & 0xFF)));  // 00331DA4 mov byte ptr [esi+0x33], bl
    W8(c.esi + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00331DA7 mov byte ptr [esi+0x3C], bl
    W32(c.esi + 0x40u, c.ebx);  // 00331DAA mov [esi+0x40], ebx
    W32(c.esi + 0x34u, c.ebx);  // 00331DAD mov [esi+0x34], ebx
    W32(c.esi, 0x8297F0u);  // 00331DB0 mov dword ptr [esi], 0x8297F0
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 00331DB6 movss [esi+0x38], xmm0
    c.eax = c.esi;  // 00331DBB mov eax, esi
    c.esi = Pop(c);  // 00331DBD pop esi
    c.ebx = Pop(c);  // 00331DBE pop ebx
    return Ret(c);  // 00331DBF ret
}
}  // namespace decomp

DECOMP_FUNC(0030F190) { decomp::UI_PresentFramesWithContent(ctx); }
DECOMP_FUNC(003154B0) { decomp::UIPanel_DrawScene(ctx); }
DECOMP_FUNC(00331D80) { decomp::TitleMenu_Construct(ctx); }

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: menu widgets: text tables, toggles and scroll quads.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r3.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// UIScroll_NudgeQuad (00310EA0): nudges a quad of a scroll menu by a step in the direction pressed and redraws it
void UIScroll_NudgeQuad(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00310EA0 sub esp, 0x08
    if (int32_t(c.ecx) >= int32_t(0xCu)) goto loc_00310F67;  // 00310EA6 jnl 0x00310F67
    c.eax = c.ecx;  // 00310EAC mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00310EAE cdq
    c.edx = c.edx & 0x3u;  // 00310EAF and edx, 0x03
    c.eax = c.eax + c.edx;  // 00310EB2 add eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00310EB4 sar eax, 0x02
    c.eax = c.eax + 1u;  // 00310EB7 inc eax
    c.ecx = c.ecx & 0x80000003u;  // 00310EB8 and ecx, 0x80000003
    if (int32_t(c.ecx) < 0) {  // 00310EBE jns 0x00310EC5
        c.ecx = c.ecx - 1u;  // 00310EC0 dec ecx
        c.ecx = c.ecx | 0xFFFFFFFCu;  // 00310EC1 or ecx, 0xFFFFFFFC
        c.ecx = c.ecx + 1u;  // 00310EC4 inc ecx
    }
    LoadSS(c, 0, R32(c.esi + c.eax * 4 + 0x84u));  // 00310EC5 movss xmm0, dword ptr [esi+eax*4+0x84]
    LoadSS(c, 1, R32(c.esi + c.eax * 4 + 0x94u));  // 00310ECE movss xmm1, dword ptr [esi+eax*4+0x94]
    c.eax = R32(0x948F64u);  // 00310ED7 mov eax, [0x00948F64]
    ua = c.eax;
    LoadSS(c, 2, R32(0x83EB5Cu));  // 00310EDE movss xmm2, dword ptr [0x0083EB5C]
    if (ua == 0) goto loc_00310F05;  // 00310EE6 jz 0x00310F05
    if (c.ecx == 0) goto loc_00310EFB;  // 00310EEA jz 0x00310EFB
    if (c.ecx == 0x2u) goto loc_00310EFB;  // 00310EEF jz 0x00310EFB
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EC78u);  // 00310EF1 addss xmm0, [0x0083EC78]
    goto loc_00310F18;  // 00310EF9 jmp 0x00310F18
loc_00310EFB:
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EC78u);  // 00310EFB subss xmm0, [0x0083EC78]
    goto loc_00310F18;  // 00310F03 jmp 0x00310F18
loc_00310F05:
    if (c.ecx == 0) goto loc_00310F14;  // 00310F07 jz 0x00310F14
    if (c.ecx == 0x2u) goto loc_00310F14;  // 00310F0C jz 0x00310F14
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00310F0E addss xmm0, xmm2
    goto loc_00310F18;  // 00310F12 jmp 0x00310F18
loc_00310F14:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00310F14 subss xmm0, xmm2
loc_00310F18:
    ua = c.ecx; ub = 0x2u;
    W32(c.esp, c.xmm[0].u[0]);  // 00310F1B movss [esp], xmm0
    if (int32_t(ua) < int32_t(ub)) {  // 00310F20 jnl 0x00310F28
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00310F22 subss xmm1, xmm2
        goto loc_00310F2C;  // 00310F26 jmp 0x00310F2C
    }
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 00310F28 addss xmm1, xmm2
loc_00310F2C:
    c.ecx = R32(c.esi + c.edi * 4 + 0x6Cu);  // 00310F2C mov ecx, [esi+edi*4+0x6C]
    c.eax = R32(c.ecx);  // 00310F30 mov eax, [ecx]
    Push(c, 0x1u);  // 00310F32 push 0x01
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00310F34 movss [esp+0x08], xmm1
    CallAt(c, R32(c.eax + 0x34u), 0x00310F3D);  // 00310F3A call [eax+0x34]
    c.eax = R32(c.esp + 0x4u);  // 00310F3D mov eax, [esp+0x04]
    c.ecx = R32(c.esi + c.edi * 4 + 0x6Cu);  // 00310F41 mov ecx, [esi+edi*4+0x6C]
    c.edx = R32(c.ecx);  // 00310F45 mov edx, [ecx]
    Push(c, c.eax);  // 00310F47 push eax
    c.eax = R32(c.esp + 0x4u);  // 00310F48 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00310F4C push eax
    CallAt(c, R32(c.edx + 0x8Cu), 0x00310F53);  // 00310F4D call [edx+0x8C]
    c.ecx = R32(c.esi + c.edi * 4 + 0x6Cu);  // 00310F53 mov ecx, [esi+edi*4+0x6C]
    c.edx = R32(c.ecx);  // 00310F57 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x00310F5C);  // 00310F59 call [edx+0x44]
    c.ecx = R32(c.esi + c.edi * 4 + 0x6Cu);  // 00310F5C mov ecx, [esi+edi*4+0x6C]
    c.eax = R32(c.ecx);  // 00310F60 mov eax, [ecx]
    Push(c, 0x0u);  // 00310F62 push 0x00
    CallAt(c, R32(c.eax + 0x34u), 0x00310F67);  // 00310F64 call [eax+0x34]
loc_00310F67:
    c.esp = c.esp + 0x8u;  // 00310F67 add esp, 0x08
    return Ret(c);  // 00310F6A ret
}

// UIToggle_OnSelect (003139F0): toggles the selected option of a menu (+0x7C) and sets its colour, the highlight and refreshes the menu
void UIToggle_OnSelect(X86Context& c) {
    uint32_t ua = 0;
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x22u)));  // 003139F0 mov ax, word ptr [esi+0x22]
    if (int16_t((c.eax & 0xFFFF)) < 0) goto loc_00313AA3;  // 003139F7 jl 0x00313AA3
    if (int16_t((c.eax & 0xFFFF)) >= int16_t(0x5u)) goto loc_00313AA3;  // 00313A01 jnl 0x00313AA3
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00313A07 movsx eax, ax
    SetLow8(c.edx, uint32_t(R8(c.eax + c.esi * 1 + 0x7Cu)));  // 00313A0A mov dl, byte ptr [eax+esi*1+0x7C]
    c.eax = c.eax + c.esi * 1 + 0x7Cu;  // 00313A0E lea eax, [eax+esi*1+0x7C]
    SetLow8(c.ecx, ((c.edx & 0xFF) == 0) ? 1u : 0u);  // 00313A14 setz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00313A17 mov byte ptr [eax], cl
    c.ecx = R32(0x95F5DCu);  // 00313A19 mov ecx, [0x0095F5DC]
    ua = c.ecx;
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00313A21 movsx eax, word ptr [esi+0x22]
    if (ua != 0) {  // 00313A25 jz 0x00313A2B
        if (c.eax == 0) goto loc_00313A49;  // 00313A29 jz 0x00313A49
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.esi * 1 + 0x7Cu)));  // 00313A2B mov cl, byte ptr [eax+esi*1+0x7C]
    ua = (c.ecx & 0xFF);
    c.ecx = 0x82C550u;  // 00313A31 mov ecx, 0x82C550
    if (ua == 0) {  // 00313A36 jnz 0x00313A3D
        c.ecx = 0x82C540u;  // 00313A38 mov ecx, 0x82C540
    }
    c.eax = R32(c.esi + c.eax * 4 + 0x3Cu);  // 00313A3D mov eax, [esi+eax*4+0x3C]
    c.edx = R32(c.eax);  // 00313A41 mov edx, [eax]
    Push(c, c.ecx);  // 00313A43 push ecx
    c.ecx = c.eax;  // 00313A44 mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00313A49);  // 00313A46 call [edx+0x6C]
loc_00313A49:
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x4u)));  // 00313A49 mov dl, byte ptr [esp+0x04]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00313A4D movsx eax, word ptr [esi+0x22]
    LoadSS(c, 0, R32(0x83EBF8u));  // 00313A51 movss xmm0, dword ptr [0x0083EBF8]
    c.ecx = 0u;  // 00313A59 xor ecx, ecx
    SetLow8(c.ecx, ((c.edx & 0xFF) != 0) ? 1u : 0u);  // 00313A5D setnz cl
    W32(c.esi + 0x88u, c.eax);  // 00313A60 mov [esi+0x88], eax
    W32(c.esi + 0x84u, c.xmm[0].u[0]);  // 00313A66 movss [esi+0x84], xmm0
    c.eax = c.ecx + c.eax * 2 + 0x14u;  // 00313A6E lea eax, [ecx+eax*2+0x14]
    c.ecx = R32(c.esi + c.eax * 4);  // 00313A72 mov ecx, [esi+eax*4]
    ua = c.ecx;
    c.eax = c.esi + c.eax * 4;  // 00313A77 lea eax, [esi+eax*4]
    if (ua != 0) {  // 00313A7A jz 0x00313A9C
        c.eax = R32(c.eax);  // 00313A7C mov eax, [eax]
        c.edx = R32(c.eax);  // 00313A7E mov edx, [eax]
        SetLow8(c.ecx, 0xFFu);  // 00313A80 mov cl, 0xFF
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00313A82 mov byte ptr [esp+0x04], cl
        W8(c.esp + 0x5u, uint8_t((c.ecx & 0xFF)));  // 00313A86 mov byte ptr [esp+0x05], cl
        W8(c.esp + 0x6u, uint8_t((c.ecx & 0xFF)));  // 00313A8A mov byte ptr [esp+0x06], cl
        W8(c.esp + 0x7u, uint8_t((c.ecx & 0xFF)));  // 00313A8E mov byte ptr [esp+0x07], cl
        c.ecx = R32(c.esp + 0x4u);  // 00313A92 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00313A96 push ecx
        c.ecx = c.eax;  // 00313A97 mov ecx, eax
        CallAt(c, R32(c.edx + 0x70u), 0x00313A9C);  // 00313A99 call [edx+0x70]
    }
    c.edx = R32(c.esi);  // 00313A9C mov edx, [esi]
    c.ecx = c.esi;  // 00313A9E mov ecx, esi
    CallAt(c, R32(c.edx + 0x10u), 0x00313AA3);  // 00313AA0 call [edx+0x10]
loc_00313AA3:
    return Ret(c, 0x4);  // 00313AA3 ret 0x04
}

// UITextTable_SelectNext (0032E180): selects the next row of a text table, playing the move sound
void UITextTable_SelectNext(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0032E180 push ebp
    c.ebp = c.esp;  // 0032E181 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0032E183 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 0032E186 sub esp, 0x28
    c.edx = R32(c.ecx + 0x20u);  // 0032E189 mov edx, [ecx+0x20]
    c.eax = R32(c.ecx + 0x50u);  // 0032E18C mov eax, [ecx+0x50]
    c.edx = c.edx - 1u;  // 0032E18F dec edx
    ua = c.eax; ub = c.edx;
    Push(c, c.esi);  // 0032E192 push esi
    Push(c, c.edi);  // 0032E193 push edi
    if (ua >= ub) goto loc_0032E1AC;  // 0032E194 jnb 0x0032E1AC
    c.edx = R32(c.ecx + 0x48u);  // 0032E196 mov edx, [ecx+0x48]
    c.esi = R32(c.ecx + 0x4Cu);  // 0032E199 mov esi, [ecx+0x4C]
    c.eax = c.eax + 1u;  // 0032E19C inc eax
    c.esi = c.esi + c.edx;  // 0032E19D add esi, edx
    ua = c.eax; ub = c.esi;
    W32(c.ecx + 0x50u, c.eax);  // 0032E1A1 mov [ecx+0x50], eax
    if (ua < ub) goto loc_0032E1AC;  // 0032E1A4 jb 0x0032E1AC
    c.eax = c.eax - c.edx;  // 0032E1A6 sub eax, edx
    c.eax = c.eax + 1u;  // 0032E1A8 inc eax
    W32(c.ecx + 0x4Cu, c.eax);  // 0032E1A9 mov [ecx+0x4C], eax
loc_0032E1AC:
    c.eax = R32(0x82E110u);  // 0032E1AC mov eax, [0x0082E110]
    c.ecx = R32(0x82E114u);  // 0032E1B1 mov ecx, [0x0082E114]
    c.edx = R32(0x82E118u);  // 0032E1B7 mov edx, [0x0082E118]
    c.edi = R32(0x95F4C4u);  // 0032E1BD mov edi, [0x0095F4C4]
    W32(c.esp + 0x10u, c.eax);  // 0032E1C3 mov [esp+0x10], eax
    c.eax = R32(0x82E11Cu);  // 0032E1C7 mov eax, [0x0082E11C]
    W32(c.esp + 0x14u, c.ecx);  // 0032E1CC mov [esp+0x14], ecx
    c.ecx = R32(0x82E290u);  // 0032E1D0 mov ecx, [0x0082E290]
    W32(c.esp + 0x18u, c.edx);  // 0032E1D6 mov [esp+0x18], edx
    c.edx = R32(0x82E294u);  // 0032E1DA mov edx, [0x0082E294]
    W32(c.esp + 0x1Cu, c.eax);  // 0032E1E0 mov [esp+0x1C], eax
    c.eax = R32(0x82E298u);  // 0032E1E4 mov eax, [0x0082E298]
    W32(c.esp + 0x20u, c.ecx);  // 0032E1E9 mov [esp+0x20], ecx
    c.ecx = R32(0x82E29Cu);  // 0032E1ED mov ecx, [0x0082E29C]
    Push(c, 0x82CBF0u);  // 0032E1F3 push 0x82CBF0
    W32(c.esp + 0x28u, c.edx);  // 0032E1F8 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0032E1FC mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.ecx);  // 0032E200 mov [esp+0x30], ecx
    c.esi = 0u;  // 0032E204 xor esi, esi
    CallAt(c, 0x000C5810, 0x0032E20B);  // 0032E206 call 0x000C5810
    c.esp = c.esp + 0x4u;  // 0032E20B add esp, 0x04
    if (c.eax != 0xFFFFFFFFu) {  // 0032E211 jz 0x0032E241
        Push(c, 0xBF800000u);  // 0032E213 push 0xBF800000
        Push(c, 0xBF800000u);  // 0032E218 push 0xBF800000
        Push(c, 0xBF800000u);  // 0032E21D push 0xBF800000
        Push(c, 0xBF800000u);  // 0032E222 push 0xBF800000
        c.edx = c.esp + 0x20u;  // 0032E227 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0032E22B push edx
        c.ecx = c.esp + 0x34u;  // 0032E22C lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0032E230 push ecx
        Push(c, c.esi);  // 0032E231 push esi
        Push(c, 0x1u);  // 0032E232 push 0x01
        Push(c, c.esi);  // 0032E234 push esi
        c.edx = c.esp + 0x30u;  // 0032E235 lea edx, [esp+0x30]
        Push(c, c.edx);  // 0032E239 push edx
        c.ecx = c.edi;  // 0032E23A mov ecx, edi
        CallAt(c, 0x002C30A0, 0x0032E241);  // 0032E23C call 0x002C30A0
    }
    c.edi = Pop(c);  // 0032E241 pop edi
    SetLow16(c.eax, (c.eax & 0xFFFF) | 0xFFFFu);  // 0032E242 or ax, 0xFFFF
    c.esi = Pop(c);  // 0032E246 pop esi
    c.esp = c.ebp;  // 0032E247 mov esp, ebp
    c.ebp = Pop(c);  // 0032E249 pop ebp
    return Ret(c);  // 0032E24A ret
}

// UITextTable_SelectPrev (0032E250): selects the previous row of a text table, playing the move sound
void UITextTable_SelectPrev(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0032E250 push ebp
    c.ebp = c.esp;  // 0032E251 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0032E253 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 0032E256 sub esp, 0x28
    c.eax = R32(c.ecx + 0x50u);  // 0032E259 mov eax, [ecx+0x50]
    ua = c.eax;
    Push(c, c.esi);  // 0032E25E push esi
    Push(c, c.edi);  // 0032E25F push edi
    if (int32_t(ua) == 0) goto loc_0032E270;  // 0032E260 jbe 0x0032E270
    c.edx = R32(c.ecx + 0x4Cu);  // 0032E262 mov edx, [ecx+0x4C]
    c.eax = c.eax - 1u;  // 0032E265 dec eax
    ua = c.eax; ub = c.edx;
    W32(c.ecx + 0x50u, c.eax);  // 0032E268 mov [ecx+0x50], eax
    if (ua >= ub) goto loc_0032E270;  // 0032E26B jnb 0x0032E270
    W32(c.ecx + 0x4Cu, c.eax);  // 0032E26D mov [ecx+0x4C], eax
loc_0032E270:
    c.eax = R32(0x82E110u);  // 0032E270 mov eax, [0x0082E110]
    c.ecx = R32(0x82E114u);  // 0032E275 mov ecx, [0x0082E114]
    c.edx = R32(0x82E118u);  // 0032E27B mov edx, [0x0082E118]
    c.edi = R32(0x95F4C4u);  // 0032E281 mov edi, [0x0095F4C4]
    W32(c.esp + 0x10u, c.eax);  // 0032E287 mov [esp+0x10], eax
    c.eax = R32(0x82E11Cu);  // 0032E28B mov eax, [0x0082E11C]
    W32(c.esp + 0x14u, c.ecx);  // 0032E290 mov [esp+0x14], ecx
    c.ecx = R32(0x82E290u);  // 0032E294 mov ecx, [0x0082E290]
    W32(c.esp + 0x18u, c.edx);  // 0032E29A mov [esp+0x18], edx
    c.edx = R32(0x82E294u);  // 0032E29E mov edx, [0x0082E294]
    W32(c.esp + 0x1Cu, c.eax);  // 0032E2A4 mov [esp+0x1C], eax
    c.eax = R32(0x82E298u);  // 0032E2A8 mov eax, [0x0082E298]
    W32(c.esp + 0x20u, c.ecx);  // 0032E2AD mov [esp+0x20], ecx
    c.ecx = R32(0x82E29Cu);  // 0032E2B1 mov ecx, [0x0082E29C]
    Push(c, 0x82CBF0u);  // 0032E2B7 push 0x82CBF0
    W32(c.esp + 0x28u, c.edx);  // 0032E2BC mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0032E2C0 mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.ecx);  // 0032E2C4 mov [esp+0x30], ecx
    c.esi = 0u;  // 0032E2C8 xor esi, esi
    CallAt(c, 0x000C5810, 0x0032E2CF);  // 0032E2CA call 0x000C5810
    c.esp = c.esp + 0x4u;  // 0032E2CF add esp, 0x04
    if (c.eax != 0xFFFFFFFFu) {  // 0032E2D5 jz 0x0032E305
        Push(c, 0xBF800000u);  // 0032E2D7 push 0xBF800000
        Push(c, 0xBF800000u);  // 0032E2DC push 0xBF800000
        Push(c, 0xBF800000u);  // 0032E2E1 push 0xBF800000
        Push(c, 0xBF800000u);  // 0032E2E6 push 0xBF800000
        c.edx = c.esp + 0x20u;  // 0032E2EB lea edx, [esp+0x20]
        Push(c, c.edx);  // 0032E2EF push edx
        c.ecx = c.esp + 0x34u;  // 0032E2F0 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0032E2F4 push ecx
        Push(c, c.esi);  // 0032E2F5 push esi
        Push(c, 0x1u);  // 0032E2F6 push 0x01
        Push(c, c.esi);  // 0032E2F8 push esi
        c.edx = c.esp + 0x30u;  // 0032E2F9 lea edx, [esp+0x30]
        Push(c, c.edx);  // 0032E2FD push edx
        c.ecx = c.edi;  // 0032E2FE mov ecx, edi
        CallAt(c, 0x002C30A0, 0x0032E305);  // 0032E300 call 0x002C30A0
    }
    c.edi = Pop(c);  // 0032E305 pop edi
    SetLow16(c.eax, (c.eax & 0xFFFF) | 0xFFFFu);  // 0032E306 or ax, 0xFFFF
    c.esi = Pop(c);  // 0032E30A pop esi
    c.esp = c.ebp;  // 0032E30B mov esp, ebp
    c.ebp = Pop(c);  // 0032E30D pop ebp
    return Ret(c);  // 0032E30E ret
}
}  // namespace decomp

DECOMP_FUNC(00310EA0) { decomp::UIScroll_NudgeQuad(ctx); }
DECOMP_FUNC(003139F0) { decomp::UIToggle_OnSelect(ctx); }
DECOMP_FUNC(0032E180) { decomp::UITextTable_SelectNext(ctx); }
DECOMP_FUNC(0032E250) { decomp::UITextTable_SelectPrev(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: menu layout, selection and dialog text.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r4.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
}  // namespace

// UIDialog_SetText (00313F20): sets a dialog's text: newlines expanded, the lines laid out and the box sized
void UIDialog_SetText(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00313F20 sub esp, 0x08
    Push(c, c.ebx);  // 00313F23 push ebx
    Push(c, c.ebp);  // 00313F24 push ebp
    Push(c, c.edi);  // 00313F25 push edi
    Push(c, c.ecx);  // 00313F26 push ecx
    c.eax = c.esp + 0x1Cu;  // 00313F27 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 00313F2B mov ecx, esp
    Push(c, c.eax);  // 00313F2D push eax
    CallAt(c, 0x0011D5E0, 0x00313F33);  // 00313F2E call 0x0011D5E0
    c.edi = c.esp + 0x14u;  // 00313F33 lea edi, [esp+0x14]
    CallAt(c, 0x0030F4D0, 0x00313F3C);  // 00313F37 call 0x0030F4D0
    c.ecx = R32(c.esi + 0x2Cu);  // 00313F3C mov ecx, [esi+0x2C]
    c.edi = R32(c.ecx);  // 00313F3F mov edi, [ecx]
    c.esp = c.esp + 0x4u;  // 00313F41 add esp, 0x04
    Push(c, 0xBF800000u);  // 00313F44 push 0xBF800000
    Push(c, 0x118u);  // 00313F49 push 0x118
    Push(c, c.ecx);  // 00313F4E push ecx
    c.edx = c.esp + 0x1Cu;  // 00313F4F lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 00313F53 mov ecx, esp
    Push(c, c.edx);  // 00313F55 push edx
    CallAt(c, 0x0011D5E0, 0x00313F5B);  // 00313F56 call 0x0011D5E0
    c.ecx = R32(c.esi + 0x2Cu);  // 00313F5B mov ecx, [esi+0x2C]
    CallAt(c, R32(c.edi + 0x14Cu), 0x00313F64);  // 00313F5E call [edi+0x14C]
    c.eax = R32(c.esi + 0x28u);  // 00313F64 mov eax, [esi+0x28]
    c.edi = R32(c.eax);  // 00313F67 mov edi, [eax]
    Push(c, 0xBF800000u);  // 00313F69 push 0xBF800000
    Push(c, 0x118u);  // 00313F6E push 0x118
    Push(c, c.ecx);  // 00313F73 push ecx
    c.edx = c.esp + 0x28u;  // 00313F74 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 00313F78 mov ecx, esp
    Push(c, c.edx);  // 00313F7A push edx
    CallAt(c, 0x0011D5E0, 0x00313F80);  // 00313F7B call 0x0011D5E0
    c.ecx = R32(c.esi + 0x28u);  // 00313F80 mov ecx, [esi+0x28]
    CallAt(c, R32(c.edi + 0x144u), 0x00313F89);  // 00313F83 call [edi+0x144]
    c.eax = R32(0x95F8F8u);  // 00313F89 mov eax, [0x0095F8F8]
    c.ecx = R32(c.esi + 0x2Cu);  // 00313F8E mov ecx, [esi+0x2C]
    c.ebx = 0u;  // 00313F91 xor ebx, ebx
    if (c.eax != c.ebx) {  // 00313F95 jz 0x00313FAA
        W8(c.esp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00313F97 mov byte ptr [esp+0x0C], bl
        W8(c.esp + 0xDu, uint8_t((c.ebx & 0xFF)));  // 00313F9B mov byte ptr [esp+0x0D], bl
        W8(c.esp + 0xEu, uint8_t((c.ebx & 0xFF)));  // 00313F9F mov byte ptr [esp+0x0E], bl
        W8(c.esp + 0xFu, uint8_t(0xFFu));  // 00313FA3 mov byte ptr [esp+0x0F], 0xFF
        goto loc_00313FBC;  // 00313FA8 jmp 0x00313FBC
    }
    SetLow8(c.eax, 0xFFu);  // 00313FAA mov al, 0xFF
    W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 00313FAC mov byte ptr [esp+0x0C], al
    W8(c.esp + 0xDu, uint8_t((c.eax & 0xFF)));  // 00313FB0 mov byte ptr [esp+0x0D], al
    W8(c.esp + 0xEu, uint8_t((c.eax & 0xFF)));  // 00313FB4 mov byte ptr [esp+0x0E], al
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 00313FB8 mov byte ptr [esp+0x0F], al
loc_00313FBC:
    c.edx = R32(c.esp + 0xCu);  // 00313FBC mov edx, [esp+0x0C]
    c.eax = R32(c.ecx);  // 00313FC0 mov eax, [ecx]
    Push(c, c.edx);  // 00313FC2 push edx
    CallAt(c, R32(c.eax + 0x90u), 0x00313FC9);  // 00313FC3 call [eax+0x90]
    c.ecx = R32(c.esi + 0x2Cu);  // 00313FC9 mov ecx, [esi+0x2C]
    W8(c.esi + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00313FCC mov byte ptr [esi+0x44], bl
    c.eax = R32(c.ecx);  // 00313FCF mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xC4u), 0x00313FD7);  // 00313FD1 call [eax+0xC4]
    c.ecx = R32(c.esi + 0x28u);  // 00313FD7 mov ecx, [esi+0x28]
    c.edx = R32(c.ecx);  // 00313FDA mov edx, [ecx]
    c.ebp = c.eax;  // 00313FDC mov ebp, eax
    c.edi = 0u;  // 00313FDE xor edi, edi
    CallAt(c, R32(c.edx + 0xC4u), 0x00313FE6);  // 00313FE0 call [edx+0xC4]
    if (int32_t(c.eax) > 0) {  // 00313FE8 jle 0x00313FF8
        c.ecx = R32(c.esi + 0x28u);  // 00313FEA mov ecx, [esi+0x28]
        c.eax = R32(c.ecx);  // 00313FED mov eax, [ecx]
        CallAt(c, R32(c.eax + 0xC4u), 0x00313FF5);  // 00313FEF call [eax+0xC4]
        c.edi = c.eax;  // 00313FF5 mov edi, eax
        c.edi = c.edi + 1u;  // 00313FF7 inc edi
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x44u)));  // 00313FF8 mov al, byte ptr [esi+0x44]
    c.edi = c.edi + c.ebp;  // 00313FFB add edi, ebp
    if (int32_t(c.edi) > int32_t(0xAu)) {  // 00314000 jle 0x00314006
        SetLow8(c.eax, (c.eax & 0xFF) | 0x4u);  // 00314002 or al, 0x04
        goto loc_00314008;  // 00314004 jmp 0x00314008
    }
    SetLow8(c.eax, (c.eax & 0xFF) & 0xFBu);  // 00314006 and al, 0xFB
loc_00314008:
    c.ecx = 0u;  // 00314008 xor ecx, ecx
    SetLow8(c.ecx, (c.eax & 0xFF));  // 0031400A mov cl, al
    W8(c.esi + 0x44u, uint8_t((c.eax & 0xFF)));  // 0031400C mov byte ptr [esi+0x44], al
    c.ecx = c.ecx >> 2u;  // 0031400F shr ecx, 0x02
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1u);  // 00314012 and cl, 0x01
    W8(c.esp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 00314015 mov byte ptr [esp+0x0C], cl
    c.ecx = R32(c.esi);  // 00314019 mov ecx, [esi]
    c.edi = R32(c.esp + 0xCu);  // 0031401B mov edi, [esp+0x0C]
    c.edx = R32(c.ecx);  // 0031401F mov edx, [ecx]
    Push(c, c.edi);  // 00314021 push edi
    CallAt(c, R32(c.edx + 0x34u), 0x00314025);  // 00314022 call [edx+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00314025 mov ecx, [esi+0x04]
    c.eax = R32(c.ecx);  // 00314028 mov eax, [ecx]
    Push(c, c.edi);  // 0031402A push edi
    CallAt(c, R32(c.eax + 0x34u), 0x0031402E);  // 0031402B call [eax+0x34]
    c.ecx = R32(c.esi + 0x8u);  // 0031402E mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 00314031 mov edx, [ecx]
    Push(c, c.edi);  // 00314033 push edi
    CallAt(c, R32(c.edx + 0x34u), 0x00314037);  // 00314034 call [edx+0x34]
    c.ecx = R32(c.esi + 0xCu);  // 00314037 mov ecx, [esi+0x0C]
    c.eax = R32(c.ecx);  // 0031403A mov eax, [ecx]
    Push(c, c.edi);  // 0031403C push edi
    CallAt(c, R32(c.eax + 0x34u), 0x00314040);  // 0031403D call [eax+0x34]
    c.ecx = c.esp + 0x1Cu;  // 00314040 lea ecx, [esp+0x1C]
    Push(c, 0x82DFEBu);  // 00314044 push 0x82DFEB
    Push(c, c.ecx);  // 00314049 push ecx
    c.edi = 0u;  // 0031404A xor edi, edi
    CallAt(c, 0x0011D7C0, 0x00314051);  // 0031404C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00314051 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00314056 jnz 0x00314066
        c.ecx = R32(c.esi + 0x28u);  // 00314058 mov ecx, [esi+0x28]
        c.edx = R32(c.ecx);  // 0031405B mov edx, [ecx]
        CallAt(c, R32(c.edx + 0xC4u), 0x00314063);  // 0031405D call [edx+0xC4]
        c.edi = c.eax;  // 00314063 mov edi, eax
        c.edi = c.edi + 1u;  // 00314065 inc edi
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x44u)));  // 00314066 mov al, byte ptr [esi+0x44]
    c.ecx = 0u;  // 00314069 xor ecx, ecx
    SetLow8(c.ecx, (c.eax & 0xFF));  // 0031406B mov cl, al
    c.ecx = c.ecx >> 2u;  // 0031406D shr ecx, 0x02
    ua = (c.ecx & 0xFF); ub = 0x1u;
    c.ecx = R32(c.esi + 0x2Cu);  // 00314073 mov ecx, [esi+0x2C]
    if ((ua & ub) != 0) {  // 00314076 jz 0x003140E0
        c.xmm[0] = X86Xmm{};  // 00314078 xorps xmm0, xmm0
        SetLow8(c.eax, (c.eax & 0xFF) & 0xFCu);  // 0031407B and al, 0xFC
        W32(c.esi + 0x3Cu, c.xmm[0].u[0]);  // 0031407D movss [esi+0x3C], xmm0
        W8(c.esi + 0x44u, uint8_t((c.eax & 0xFF)));  // 00314082 mov byte ptr [esi+0x44], al
        c.edx = R32(c.ecx);  // 00314085 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0xD4u), 0x0031408D);  // 00314087 call [edx+0xD4]
        c.eax = c.edi + c.edi * 4;  // 0031408D lea eax, [edi+edi*4]
        c.eax = c.eax << 2u;  // 00314090 shl eax, 0x02
        W32(c.esp + 0xCu, c.eax);  // 00314093 mov [esp+0x0C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00314097 fiadd [esp+0x0C]
        CallAt(c, 0x001F0BF4, 0x003140A0);  // 0031409B call 0x001F0BF4
        c.ecx = 0xC8u;  // 003140A0 mov ecx, 0xC8
        c.ecx = c.ecx - c.eax;  // 003140A5 sub ecx, eax
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 003140A7 cvtsi2ss xmm0, ecx
        c.ecx = R32(c.esi);  // 003140AB mov ecx, [esi]
        W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 003140AD movss [esi+0x38], xmm0
        c.edx = R32(c.ecx);  // 003140B2 mov edx, [ecx]
        Push(c, 0x3F000000u);  // 003140B4 push 0x3F000000
        CallAt(c, R32(c.edx + 0x78u), 0x003140BC);  // 003140B9 call [edx+0x78]
        c.ecx = R32(c.esi + 0x4u);  // 003140BC mov ecx, [esi+0x04]
        c.eax = R32(c.ecx);  // 003140BF mov eax, [ecx]
        Push(c, 0x3F000000u);  // 003140C1 push 0x3F000000
        CallAt(c, R32(c.eax + 0x78u), 0x003140C9);  // 003140C6 call [eax+0x78]
        c.ecx = R32(c.esi + 0xCu);  // 003140C9 mov ecx, [esi+0x0C]
        c.eax = R32(c.esi + 0x34u);  // 003140CC mov eax, [esi+0x34]
        c.edx = R32(c.ecx);  // 003140CF mov edx, [ecx]
        Push(c, 0x43068000u);  // 003140D1 push 0x43068000
        Push(c, c.eax);  // 003140D6 push eax
        CallAt(c, R32(c.edx + 0x8Cu), 0x003140DD);  // 003140D7 call [edx+0x8C]
        c.ecx = R32(c.esi + 0x2Cu);  // 003140DD mov ecx, [esi+0x2C]
    }
    c.edx = R32(c.ecx);  // 003140E0 mov edx, [ecx]
    Push(c, 0x40u);  // 003140E2 push 0x40
    CallAt(c, R32(c.edx + 0x50u), 0x003140E7);  // 003140E4 call [edx+0x50]
    c.ecx = R32(c.esi + 0x28u);  // 003140E7 mov ecx, [esi+0x28]
    c.eax = R32(c.ecx);  // 003140EA mov eax, [ecx]
    Push(c, 0x40u);  // 003140EC push 0x40
    CallAt(c, R32(c.eax + 0x50u), 0x003140F1);  // 003140EE call [eax+0x50]
    c.ecx = c.esp + 0x10u;  // 003140F1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x003140FA);  // 003140F5 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 003140FA lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x00314103);  // 003140FE call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00314103 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x0031410C);  // 00314107 call 0x0011D640
    c.edi = Pop(c);  // 0031410C pop edi
    c.ebp = Pop(c);  // 0031410D pop ebp
    c.ebx = Pop(c);  // 0031410E pop ebx
    c.esp = c.esp + 0x8u;  // 0031410F add esp, 0x08
    return Ret(c, 0x8);  // 00314112 ret 0x08
}

// UIMenu_Layout (00314CE0): lays out a menu's items one under another from its position and spacing
void UIMenu_Layout(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00314CE0 push ebx
    Push(c, c.ebp);  // 00314CE1 push ebp
    Push(c, c.esi);  // 00314CE2 push esi
    c.esi = c.ecx;  // 00314CE3 mov esi, ecx
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x26u)));  // 00314CE5 mov ax, word ptr [esi+0x26]
    SetLow16(c.ecx, uint32_t(R16(c.esi + 0x28u)));  // 00314CE9 mov cx, word ptr [esi+0x28]
    ua = (c.eax & 0xFFFF); ub = (c.ecx & 0xFFFF);
    Push(c, c.edi);  // 00314CF0 push edi
    c.ebx = 0x1u;  // 00314CF1 mov ebx, 0x01
    if (int16_t(ua) > int16_t(ub)) {  // 00314CF6 jle 0x00314CFC
        W16(c.esi + 0x2Au, uint16_t(uint32_t(R16(c.esi + 0x2Au)) | (c.ebx & 0xFFFF)));  // 00314CF8 or word ptr [esi+0x2A], bx
    }
    if ((uint32_t(R8(c.esi + 0x2Au)) & (c.ebx & 0xFF)) != 0) {  // 00314CFF jz 0x00314D06
        c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 00314D01 movsx eax, cx
        goto loc_00314D41;  // 00314D04 jmp 0x00314D41
    }
    c.ecx = 0u;  // 00314D06 xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x2Au)));  // 00314D08 mov cl, byte ptr [esi+0x2A]
    c.ecx = c.ecx >> 6u;  // 00314D0B shr ecx, 0x06
    if (((c.ebx & 0xFF) & (c.ecx & 0xFF)) == 0) goto loc_00314D3E;  // 00314D10 jz 0x00314D3E
    c.ebp = 0u;  // 00314D12 xor ebp, ebp
    c.edi = 0u;  // 00314D14 xor edi, edi
    if (int16_t((c.eax & 0xFFFF)) <= 0) goto loc_00314D39;  // 00314D19 jle 0x00314D39
    goto loc_00314D20;  // 00314D1B jmp 0x00314D20
loc_00314D20:
    c.edx = R32(c.esi + 0x4u);  // 00314D20 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.edi * 4);  // 00314D23 mov ecx, [edx+edi*4]
    c.eax = R32(c.ecx);  // 00314D26 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x24u), 0x00314D2B);  // 00314D28 call [eax+0x24]
    if ((c.eax & 0xFF) == 0) {  // 00314D2D jnz 0x00314D30
        c.ebp = c.ebp + 1u;  // 00314D2F inc ebp
    }
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 00314D30 movsx ecx, word ptr [esi+0x26]
    c.edi = c.edi + 1u;  // 00314D34 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_00314D20;  // 00314D37 jl 0x00314D20
loc_00314D39:
    c.eax = c.ebp - 0x1u;  // 00314D39 lea eax, [ebp-0x01]
    goto loc_00314D42;  // 00314D3C jmp 0x00314D42
loc_00314D3E:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00314D3E movsx eax, ax
loc_00314D41:
    c.eax = c.eax - 1u;  // 00314D41 dec eax
loc_00314D42:
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esi + 0x14u)));  // 00314D42 imul eax, [esi+0x14]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00314D46 cdq
    c.eax = c.eax - c.edx;  // 00314D47 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 00314D49 sar eax, 0x01
    ua = uint32_t(R16(c.esi + 0x26u)); ub = (c.ebx & 0xFFFF);
    W32(c.esi + 0x18u, c.eax);  // 00314D4F mov [esi+0x18], eax
    if (int16_t(ua) >= int16_t(ub)) {  // 00314D52 jl 0x00314D62
        c.edx = R32(c.esi);  // 00314D54 mov edx, [esi]
        Push(c, 0x0u);  // 00314D56 push 0x00
        Push(c, 0x0u);  // 00314D58 push 0x00
        c.ecx = c.esi;  // 00314D5A mov ecx, esi
        CallAt(c, R32(c.edx + 0x88u), 0x00314D62);  // 00314D5C call [edx+0x88]
    }
    W8(c.esi + 0x2Bu, uint8_t(uint32_t(R8(c.esi + 0x2Bu)) | 0x2u));  // 00314D62 or byte ptr [esi+0x2B], 0x02
    if ((uint32_t(R8(c.esi + 0x2Au)) & (c.ebx & 0xFF)) != 0) {  // 00314D69 jz 0x00314D7C
        c.eax = R32(c.esi);  // 00314D6B mov eax, [esi]
        Push(c, 0x0u);  // 00314D6D push 0x00
        c.ecx = c.esi;  // 00314D6F mov ecx, esi
        CallAt(c, R32(c.eax + 0x8Cu), 0x00314D77);  // 00314D71 call [eax+0x8C]
        c.edi = Pop(c);  // 00314D77 pop edi
        c.esi = Pop(c);  // 00314D78 pop esi
        c.ebp = Pop(c);  // 00314D79 pop ebp
        c.ebx = Pop(c);  // 00314D7A pop ebx
        return Ret(c);  // 00314D7B ret
    }
    c.ebp = 0u;  // 00314D7C xor ebp, ebp
    c.edi = 0u;  // 00314D7E xor edi, edi
    if (int16_t(uint32_t(R16(c.esi + 0x26u))) <= int16_t((c.ebp & 0xFFFF))) goto loc_00314E1D;  // 00314D84 jle 0x00314E1D
    c.ebx = c.ebx;  // 00314D8A lea ebx, [ebx]
loc_00314D90:
    c.ecx = 0u;  // 00314D90 xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x2Au)));  // 00314D92 mov cl, byte ptr [esi+0x2A]
    c.ecx = c.ecx >> 6u;  // 00314D95 shr ecx, 0x06
    if (((c.ebx & 0xFF) & (c.ecx & 0xFF)) != 0) {  // 00314D9A jz 0x00314DAB
        c.edx = R32(c.esi + 0x4u);  // 00314D9C mov edx, [esi+0x04]
        c.ecx = R32(c.edx + c.ebp * 4);  // 00314D9F mov ecx, [edx+ebp*4]
        c.eax = R32(c.ecx);  // 00314DA2 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x24u), 0x00314DA7);  // 00314DA4 call [eax+0x24]
        if ((c.eax & 0xFF) != 0) goto loc_00314E10;  // 00314DA9 jnz 0x00314E10
    }
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x2Au)))));  // 00314DAB movsx eax, word ptr [esi+0x2A]
    c.ecx = c.eax;  // 00314DAF mov ecx, eax
    c.ecx = c.ecx >> 10u;  // 00314DB1 shr ecx, 0x0A
    if (((c.ebx & 0xFF) & (c.ecx & 0xFF)) != 0) {  // 00314DB6 jz 0x00314DC5
        c.eax = R32(c.esi + 0x14u);  // 00314DB8 mov eax, [esi+0x14]
        c.ecx = R32(c.esi + 0x10u);  // 00314DBB mov ecx, [esi+0x10]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edi));  // 00314DBE imul eax, edi
        c.eax = c.eax + c.ecx;  // 00314DC1 add eax, ecx
        goto loc_00314DED;  // 00314DC3 jmp 0x00314DED
    }
    c.eax = c.eax >> 11u;  // 00314DC5 shr eax, 0x0B
    ua = (c.ebx & 0xFF); ub = (c.eax & 0xFF);
    c.eax = R32(c.esi + 0x14u);  // 00314DCA mov eax, [esi+0x14]
    if ((ua & ub) != 0) {  // 00314DCD jz 0x00314DE0
        c.edx = R32(c.esi + 0x18u);  // 00314DCF mov edx, [esi+0x18]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edi));  // 00314DD2 imul eax, edi
        c.ecx = R32(c.esi + 0x10u);  // 00314DD5 mov ecx, [esi+0x10]
        c.edx = c.edx << 1u;  // 00314DD8 shl edx, 0x01
        c.eax = c.eax - c.edx;  // 00314DDA sub eax, edx
        c.eax = c.eax + c.ecx;  // 00314DDC add eax, ecx
        goto loc_00314DED;  // 00314DDE jmp 0x00314DED
    }
    c.edx = R32(c.esi + 0x10u);  // 00314DE0 mov edx, [esi+0x10]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edi));  // 00314DE3 imul eax, edi
    c.ecx = R32(c.esi + 0x18u);  // 00314DE6 mov ecx, [esi+0x18]
    c.eax = c.eax + c.edx;  // 00314DE9 add eax, edx
    c.eax = c.eax - c.ecx;  // 00314DEB sub eax, ecx
loc_00314DED:
    c.ecx = R32(c.esi + 0x4u);  // 00314DED mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.ebp * 4);  // 00314DF0 mov ecx, [ecx+ebp*4]
    c.edx = R32(c.ecx);  // 00314DF3 mov edx, [ecx]
    c.esp = c.esp - 0x8u;  // 00314DF5 sub esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00314DF8 cvtsi2ss xmm0, eax
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00314DFC movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.esi + 0xCu)));  // 00314E02 cvtsi2ss xmm0, [esi+0x0C]
    W32(c.esp, c.xmm[0].u[0]);  // 00314E07 movss [esp], xmm0
    CallAt(c, R32(c.edx + 0x2Cu), 0x00314E0F);  // 00314E0C call [edx+0x2C]
    c.edi = c.edi + 1u;  // 00314E0F inc edi
loc_00314E10:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 00314E10 movsx eax, word ptr [esi+0x26]
    c.ebp = c.ebp + 1u;  // 00314E14 inc ebp
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_00314D90;  // 00314E17 jl 0x00314D90
loc_00314E1D:
    c.edi = Pop(c);  // 00314E1D pop edi
    c.esi = Pop(c);  // 00314E1E pop esi
    c.ebp = Pop(c);  // 00314E1F pop ebp
    c.ebx = Pop(c);  // 00314E20 pop ebx
    return Ret(c);  // 00314E21 ret
}

// UIMenu_SelectPrev (00314F40): selects the previous enabled item of a menu, wrapping round
void UIMenu_SelectPrev(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00314F40 push esi
    c.esi = c.ecx;  // 00314F41 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x30u)));  // 00314F43 mov al, byte ptr [esi+0x30]
    if ((c.eax & 0xFF) != 0) goto loc_00315078;  // 00314F48 jnz 0x00315078
    c.eax = 0u;  // 00314F4E xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x2Au)));  // 00314F50 mov al, byte ptr [esi+0x2A]
    Push(c, c.edi);  // 00314F53 push edi
    c.eax = c.eax >> 1u;  // 00314F54 shr eax, 0x01
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_00314F8E;  // 00314F58 jnz 0x00314F8E
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x22u)));  // 00314F5A mov ax, word ptr [esi+0x22]
    if ((c.eax & 0xFFFF) == 0) goto loc_00315077;  // 00314F61 jz 0x00315077
    c.edi = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00314F67 movsx edi, ax
    c.edi = c.edi - 1u;  // 00314F6A dec edi
    if (int32_t(c.edi) < 0) goto loc_00315077;  // 00314F6B js 0x00315077
loc_00314F71:
    c.ecx = R32(c.esi + 0x4u);  // 00314F71 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.edi * 4);  // 00314F74 mov ecx, [ecx+edi*4]
    c.edx = R32(c.ecx);  // 00314F77 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x00314F7C);  // 00314F79 call [edx+0x24]
    if ((c.eax & 0xFF) != 0) {  // 00314F7E jz 0x00314F86
        c.edi = c.edi - 1u;  // 00314F80 dec edi
        if (int32_t(c.edi) >= 0) goto loc_00314F71;  // 00314F81 jns 0x00314F71
        c.edi = Pop(c);  // 00314F83 pop edi
        c.esi = Pop(c);  // 00314F84 pop esi
        return Ret(c);  // 00314F85 ret
    }
    if (int32_t(c.edi) < 0) goto loc_00315077;  // 00314F88 jl 0x00315077
loc_00314F8E:
    if ((uint32_t(R8(c.esi + 0x2Au)) & 0x1u) == 0) goto loc_00314FFF;  // 00314F92 jz 0x00314FFF
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x20u)));  // 00314F94 mov ax, word ptr [esi+0x20]
    if (uint32_t(R16(c.esi + 0x22u)) != (c.eax & 0xFFFF)) goto loc_00314FFF;  // 00314F9C jnz 0x00314FFF
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 00314F9E movsx ecx, word ptr [esi+0x26]
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00314FA2 movsx eax, ax
    c.eax = c.eax + c.ecx * 1 - 0x1u;  // 00314FA5 lea eax, [eax+ecx*1-0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00314FA9 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x314FAA, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x314FAA, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x314FAA, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00314FAA idiv ecx
    c.ecx = 0u;  // 00314FAC xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x2Au)));  // 00314FAE mov cl, byte ptr [esi+0x2A]
    c.ecx = c.ecx >> 6u;  // 00314FB1 shr ecx, 0x06
    ua = (c.ecx & 0xFF); ub = 0x1u;
    c.edi = c.edx;  // 00314FB7 mov edi, edx
    if ((ua & ub) == 0) goto loc_00314FF4;  // 00314FB9 jz 0x00314FF4
    c.edx = R32(c.esi + 0x4u);  // 00314FBB mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.edi * 4);  // 00314FBE mov ecx, [edx+edi*4]
    c.eax = R32(c.ecx);  // 00314FC1 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x24u), 0x00314FC6);  // 00314FC3 call [eax+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_00314FF4;  // 00314FC8 jz 0x00314FF4
    c.ebx = c.ebx;  // 00314FCA lea ebx, [ebx]
loc_00314FD0:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00314FD0 movsx ecx, word ptr [esi+0x22]
    if (c.edi == c.ecx) goto loc_00314FF4;  // 00314FD6 jz 0x00314FF4
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 00314FD8 movsx ecx, word ptr [esi+0x26]
    c.eax = c.ecx + c.edi * 1 - 0x1u;  // 00314FDC lea eax, [ecx+edi*1-0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00314FE0 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x314FE1, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x314FE1, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x314FE1, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00314FE1 idiv ecx
    c.edi = c.edx;  // 00314FE3 mov edi, edx
    c.edx = R32(c.esi + 0x4u);  // 00314FE5 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.edi * 4);  // 00314FE8 mov ecx, [edx+edi*4]
    c.eax = R32(c.ecx);  // 00314FEB mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x24u), 0x00314FF0);  // 00314FED call [eax+0x24]
    if ((c.eax & 0xFF) != 0) goto loc_00314FD0;  // 00314FF2 jnz 0x00314FD0
loc_00314FF4:
    c.edx = R32(c.esi);  // 00314FF4 mov edx, [esi]
    Push(c, c.edi);  // 00314FF6 push edi
    c.ecx = c.esi;  // 00314FF7 mov ecx, esi
    CallAt(c, R32(c.edx + 0x8Cu), 0x00314FFF);  // 00314FF9 call [edx+0x8C]
loc_00314FFF:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 00314FFF movsx ecx, word ptr [esi+0x26]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00315003 movsx eax, word ptr [esi+0x22]
    c.eax = c.eax + c.ecx * 1 - 0x1u;  // 00315007 lea eax, [eax+ecx*1-0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0031500B cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x31500C, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x31500C, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x31500C, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0031500C idiv ecx
    c.ecx = 0u;  // 0031500E xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x2Au)));  // 00315010 mov cl, byte ptr [esi+0x2A]
    c.ecx = c.ecx >> 3u;  // 00315013 shr ecx, 0x03
    ua = (c.ecx & 0xFF); ub = 0x1u;
    c.edi = c.edx;  // 00315019 mov edi, edx
    if ((ua & ub) != 0) goto loc_00315054;  // 0031501B jnz 0x00315054
    c.edx = R32(c.esi + 0x4u);  // 0031501D mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.edi * 4);  // 00315020 mov ecx, [edx+edi*4]
    c.eax = R32(c.ecx);  // 00315023 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x24u), 0x00315028);  // 00315025 call [eax+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_00315054;  // 0031502A jz 0x00315054
    c.esp = c.esp;  // 0031502C lea esp, [esp]
loc_00315030:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00315030 movsx ecx, word ptr [esi+0x22]
    if (c.edi == c.ecx) goto loc_00315054;  // 00315036 jz 0x00315054
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 00315038 movsx ecx, word ptr [esi+0x26]
    c.eax = c.ecx + c.edi * 1 - 0x1u;  // 0031503C lea eax, [ecx+edi*1-0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00315040 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x315041, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x315041, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x315041, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00315041 idiv ecx
    c.edi = c.edx;  // 00315043 mov edi, edx
    c.edx = R32(c.esi + 0x4u);  // 00315045 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.edi * 4);  // 00315048 mov ecx, [edx+edi*4]
    c.eax = R32(c.ecx);  // 0031504B mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x24u), 0x00315050);  // 0031504D call [eax+0x24]
    if ((c.eax & 0xFF) != 0) goto loc_00315030;  // 00315052 jnz 0x00315030
loc_00315054:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00315054 movsx ecx, word ptr [esi+0x22]
    if (c.edi == c.ecx) goto loc_0031506A;  // 0031505A jz 0x0031506A
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x31u)));  // 0031505C mov al, byte ptr [esi+0x31]
    if ((c.eax & 0xFF) == 0) goto loc_0031506A;  // 00315061 jz 0x0031506A
    c.edx = R32(c.esi);  // 00315063 mov edx, [esi]
    c.ecx = c.esi;  // 00315065 mov ecx, esi
    CallAt(c, R32(c.edx + 0x10u), 0x0031506A);  // 00315067 call [edx+0x10]
loc_0031506A:
    c.eax = R32(c.esi);  // 0031506A mov eax, [esi]
    Push(c, 0x1u);  // 0031506C push 0x01
    Push(c, c.edi);  // 0031506E push edi
    c.ecx = c.esi;  // 0031506F mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x00315077);  // 00315071 call [eax+0x88]
loc_00315077:
    c.edi = Pop(c);  // 00315077 pop edi
loc_00315078:
    c.esi = Pop(c);  // 00315078 pop esi
    return Ret(c);  // 00315079 ret
}

// UIMenu_SelectNext (00315080): selects the next enabled item of a menu, wrapping round
void UIMenu_SelectNext(X86Context& c) {
    Push(c, c.esi);  // 00315080 push esi
    c.esi = c.ecx;  // 00315081 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x30u)));  // 00315083 mov al, byte ptr [esi+0x30]
    if ((c.eax & 0xFF) != 0) goto loc_003151B7;  // 00315088 jnz 0x003151B7
    c.eax = 0u;  // 0031508E xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x2Au)));  // 00315090 mov al, byte ptr [esi+0x2A]
    Push(c, c.edi);  // 00315093 push edi
    c.eax = c.eax >> 1u;  // 00315094 shr eax, 0x01
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_003150D8;  // 00315098 jnz 0x003150D8
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 0031509A movsx eax, word ptr [esi+0x26]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031509E movsx ecx, word ptr [esi+0x22]
    c.edx = c.eax - 0x1u;  // 003150A2 lea edx, [eax-0x01]
    if (c.ecx == c.edx) goto loc_003151B6;  // 003150A7 jz 0x003151B6
    c.edi = c.ecx + 0x1u;  // 003150AD lea edi, [ecx+0x01]
    if (int32_t(c.edi) >= int32_t(c.eax)) goto loc_003150CC;  // 003150B2 jnl 0x003150CC
loc_003150B4:
    c.eax = R32(c.esi + 0x4u);  // 003150B4 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + c.edi * 4);  // 003150B7 mov ecx, [eax+edi*4]
    c.edx = R32(c.ecx);  // 003150BA mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x003150BF);  // 003150BC call [edx+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_003150CC;  // 003150C1 jz 0x003150CC
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 003150C3 movsx eax, word ptr [esi+0x26]
    c.edi = c.edi + 1u;  // 003150C7 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_003150B4;  // 003150CA jl 0x003150B4
loc_003150CC:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 003150CC movsx ecx, word ptr [esi+0x26]
    if (int32_t(c.edi) >= int32_t(c.ecx)) goto loc_003151B6;  // 003150D2 jnl 0x003151B6
loc_003150D8:
    if ((uint32_t(R8(c.esi + 0x2Au)) & 0x1u) == 0) goto loc_00315146;  // 003150DC jz 0x00315146
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x28u)))));  // 003150DE movsx edx, word ptr [esi+0x28]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x20u)))));  // 003150E2 movsx eax, word ptr [esi+0x20]
    c.ecx = c.edx + c.eax * 1 - 0x1u;  // 003150E6 lea ecx, [edx+eax*1-0x01]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 003150EA movsx edx, word ptr [esi+0x22]
    if (c.edx != c.ecx) goto loc_00315146;  // 003150F0 jnz 0x00315146
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 003150F2 movsx ecx, word ptr [esi+0x26]
    c.eax = c.eax + 1u;  // 003150F6 inc eax
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 003150F7 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x3150F8, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x3150F8, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x3150F8, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 003150F8 idiv ecx
    c.edi = c.edx;  // 003150FA mov edi, edx
    c.edx = 0u;  // 003150FC xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x2Au)));  // 003150FE mov dl, byte ptr [esi+0x2A]
    c.edx = c.edx >> 6u;  // 00315101 shr edx, 0x06
    if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_0031513B;  // 00315107 jz 0x0031513B
    c.eax = R32(c.esi + 0x4u);  // 00315109 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + c.edi * 4);  // 0031510C mov ecx, [eax+edi*4]
    c.edx = R32(c.ecx);  // 0031510F mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x00315114);  // 00315111 call [edx+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_0031513B;  // 00315116 jz 0x0031513B
loc_00315118:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00315118 movsx eax, word ptr [esi+0x22]
    if (c.edi == c.eax) goto loc_0031513B;  // 0031511E jz 0x0031513B
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 00315120 movsx ecx, word ptr [esi+0x26]
    c.eax = c.edi + 0x1u;  // 00315124 lea eax, [edi+0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00315127 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x315128, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x315128, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x315128, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00315128 idiv ecx
    c.edi = c.edx;  // 0031512A mov edi, edx
    c.edx = R32(c.esi + 0x4u);  // 0031512C mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.edi * 4);  // 0031512F mov ecx, [edx+edi*4]
    c.eax = R32(c.ecx);  // 00315132 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x24u), 0x00315137);  // 00315134 call [eax+0x24]
    if ((c.eax & 0xFF) != 0) goto loc_00315118;  // 00315139 jnz 0x00315118
loc_0031513B:
    c.edx = R32(c.esi);  // 0031513B mov edx, [esi]
    Push(c, c.edi);  // 0031513D push edi
    c.ecx = c.esi;  // 0031513E mov ecx, esi
    CallAt(c, R32(c.edx + 0x8Cu), 0x00315146);  // 00315140 call [edx+0x8C]
loc_00315146:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00315146 movsx eax, word ptr [esi+0x22]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 0031514A movsx ecx, word ptr [esi+0x26]
    c.eax = c.eax + 1u;  // 0031514E inc eax
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0031514F cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x315150, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x315150, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x315150, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00315150 idiv ecx
    c.edi = c.edx;  // 00315152 mov edi, edx
    c.edx = 0u;  // 00315154 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x2Au)));  // 00315156 mov dl, byte ptr [esi+0x2A]
    c.edx = c.edx >> 3u;  // 00315159 shr edx, 0x03
    if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_00315193;  // 0031515F jnz 0x00315193
    c.eax = R32(c.esi + 0x4u);  // 00315161 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + c.edi * 4);  // 00315164 mov ecx, [eax+edi*4]
    c.edx = R32(c.ecx);  // 00315167 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031516C);  // 00315169 call [edx+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_00315193;  // 0031516E jz 0x00315193
loc_00315170:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00315170 movsx eax, word ptr [esi+0x22]
    if (c.edi == c.eax) goto loc_00315193;  // 00315176 jz 0x00315193
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 00315178 movsx ecx, word ptr [esi+0x26]
    c.eax = c.edi + 0x1u;  // 0031517C lea eax, [edi+0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0031517F cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x315180, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x315180, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x315180, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00315180 idiv ecx
    c.edi = c.edx;  // 00315182 mov edi, edx
    c.edx = R32(c.esi + 0x4u);  // 00315184 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.edi * 4);  // 00315187 mov ecx, [edx+edi*4]
    c.eax = R32(c.ecx);  // 0031518A mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x24u), 0x0031518F);  // 0031518C call [eax+0x24]
    if ((c.eax & 0xFF) != 0) goto loc_00315170;  // 00315191 jnz 0x00315170
loc_00315193:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00315193 movsx ecx, word ptr [esi+0x22]
    if (c.edi == c.ecx) goto loc_003151A9;  // 00315199 jz 0x003151A9
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x31u)));  // 0031519B mov al, byte ptr [esi+0x31]
    if ((c.eax & 0xFF) == 0) goto loc_003151A9;  // 003151A0 jz 0x003151A9
    c.edx = R32(c.esi);  // 003151A2 mov edx, [esi]
    c.ecx = c.esi;  // 003151A4 mov ecx, esi
    CallAt(c, R32(c.edx + 0x10u), 0x003151A9);  // 003151A6 call [edx+0x10]
loc_003151A9:
    c.eax = R32(c.esi);  // 003151A9 mov eax, [esi]
    Push(c, 0x1u);  // 003151AB push 0x01
    Push(c, c.edi);  // 003151AD push edi
    c.ecx = c.esi;  // 003151AE mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x003151B6);  // 003151B0 call [eax+0x88]
loc_003151B6:
    c.edi = Pop(c);  // 003151B6 pop edi
loc_003151B7:
    c.esi = Pop(c);  // 003151B7 pop esi
    return Ret(c);  // 003151B8 ret
}
}  // namespace decomp

DECOMP_FUNC(00313F20) { decomp::UIDialog_SetText(ctx); }
DECOMP_FUNC(00314CE0) { decomp::UIMenu_Layout(ctx); }
DECOMP_FUNC(00314F40) { decomp::UIMenu_SelectPrev(ctx); }
DECOMP_FUNC(00315080) { decomp::UIMenu_SelectNext(ctx); }

// ---- a3 round 5 ----
// Agent 3, round 5: game functions of 0x1E0000 and above: menu list layout and the chapter list.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r5.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
}  // namespace

// ChapterMenu_UpdateList (0030C9A0): updates the chapter menu's list
void ChapterMenu_UpdateList(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edi + 0x34u);  // 0030C9A0 mov eax, [edi+0x34]
    c.esp = c.esp - 0x8u;  // 0030C9A3 sub esp, 0x08
    if (c.eax == 0) goto loc_0030CC08;  // 0030C9A8 jz 0x0030CC08
    c.ecx = R32(0x8DCE44u);  // 0030C9AE mov ecx, [0x008DCE44]
    c.eax = 0xDu;  // 0030C9B4 mov eax, 0x0D
    if (int32_t(c.ecx) > int32_t(c.eax)) {  // 0030C9BB jle 0x0030C9C2
        W32(0x8DCE44u, c.eax);  // 0030C9BD mov [0x008DCE44], eax
    }
    if (int32_t(R32(0x8DCE48u)) > int32_t(c.eax)) {  // 0030C9C8 jle 0x0030C9CF
        W32(0x8DCE48u, c.eax);  // 0030C9CA mov [0x008DCE48], eax
    }
    if (int16_t(uint32_t(R16(c.edi + 0x22u))) > int16_t((c.eax & 0xFFFF))) {  // 0030C9D3 jle 0x0030C9D9
        W16(c.edi + 0x22u, uint16_t((c.eax & 0xFFFF)));  // 0030C9D5 mov word ptr [edi+0x22], ax
    }
    if (int32_t(R32(c.edi + 0x1ACu)) > int32_t(c.eax)) {  // 0030C9DF jle 0x0030C9E7
        W32(c.edi + 0x1ACu, c.eax);  // 0030C9E1 mov [edi+0x1AC], eax
    }
    Push(c, c.ebx);  // 0030C9E7 push ebx
    Push(c, c.ebp);  // 0030C9E8 push ebp
    Push(c, c.esi);  // 0030C9E9 push esi
    c.esi = c.edi + 0x3Cu;  // 0030C9EA lea esi, [edi+0x3C]
    c.ebx = 0u;  // 0030C9ED xor ebx, ebx
    c.ebp = c.esi;  // 0030C9EF mov ebp, esi
loc_0030C9F1:
    if (int32_t(R32(0x8DCE44u)) >= int32_t(c.ebx)) goto loc_0030CA0E;  // 0030C9F7 jnl 0x0030CA0E
    if (c.ebx == 0) goto loc_0030CA0E;  // 0030C9FB jz 0x0030CA0E
    c.ecx = R32(c.ebp);  // 0030C9FD mov ecx, [ebp]
    c.eax = R32(c.ecx);  // 0030CA00 mov eax, [ecx]
    Push(c, 0x3F800000u);  // 0030CA02 push 0x3F800000
    CallAt(c, R32(c.eax + 0x7Cu), 0x0030CA0A);  // 0030CA07 call [eax+0x7C]
    Push(c, 0x1u);  // 0030CA0A push 0x01
    goto loc_0030CA1A;  // 0030CA0C jmp 0x0030CA1A
loc_0030CA0E:
    c.ecx = R32(c.ebp);  // 0030CA0E mov ecx, [ebp]
    c.eax = R32(c.ecx);  // 0030CA11 mov eax, [ecx]
    Push(c, 0x0u);  // 0030CA13 push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0030CA18);  // 0030CA15 call [eax+0x7C]
    Push(c, 0x0u);  // 0030CA18 push 0x00
loc_0030CA1A:
    c.ecx = R32(c.edi + 0x4u);  // 0030CA1A mov ecx, [edi+0x04]
    c.ecx = R32(c.ecx + c.ebx * 4);  // 0030CA1D mov ecx, [ecx+ebx*4]
    c.edx = R32(c.ecx);  // 0030CA20 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x20u), 0x0030CA25);  // 0030CA22 call [edx+0x20]
    c.ebx = c.ebx + 1u;  // 0030CA25 inc ebx
    c.ebp = c.ebp + 0x4u;  // 0030CA26 add ebp, 0x04
    if (int32_t(c.ebx) < int32_t(0xEu)) goto loc_0030C9F1;  // 0030CA2C jl 0x0030C9F1
    c.eax = R32(c.edi + 0x1ACu);  // 0030CA2E mov eax, [edi+0x1AC]
    ua = c.eax;
    W32(c.edi + 0x190u, c.eax);  // 0030CA36 mov [edi+0x190], eax
    if (int32_t(ua) < 0) {  // 0030CA3C jnl 0x0030CA48
        W32(c.edi + 0x190u, 0x0u);  // 0030CA3E mov dword ptr [edi+0x190], 0x00
    }
    c.ecx = R32(c.edi + 0x190u);  // 0030CA48 mov ecx, [edi+0x190]
    c.eax = 0xDu;  // 0030CA4E mov eax, 0x0D
    if (int32_t(c.ecx) > int32_t(c.eax)) {  // 0030CA55 jle 0x0030CA5D
        W32(c.edi + 0x190u, c.eax);  // 0030CA57 mov [edi+0x190], eax
    }
    c.eax = R32(c.edi + 0x190u);  // 0030CA5D mov eax, [edi+0x190]
    W32(c.edi + 0x194u, c.eax);  // 0030CA63 mov [edi+0x194], eax
    c.eax = R32(c.edi + c.eax * 4 + 0x74u);  // 0030CA69 mov eax, [edi+eax*4+0x74]
    c.edx = R32(c.eax);  // 0030CA6D mov edx, [eax]
    c.ecx = c.eax;  // 0030CA6F mov ecx, eax
    CallAt(c, R32(c.edx + 0x9Cu), 0x0030CA77);  // 0030CA71 call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.edi + 0x198u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 0030CA77 fst [edi+0x198]
    x87_push(c, double(F(0x83EC64u)));  // 0030CA7D fld [0x0083EC64]
    W32(c.esp + 0x10u, 0xEu);  // 0030CA83 mov dword ptr [esp+0x10], 0x0E
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0030CA8B fsub st0, st1
    FstpF(c, c.esp + 0xCu);  // 0030CA8D fstp [esp+0x0C]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0030CA91 fstp st0
loc_0030CA93:
    c.ecx = R32(c.esi);  // 0030CA93 mov ecx, [esi]
    c.edx = R32(c.ecx);  // 0030CA95 mov edx, [ecx]
    c.eax = c.ecx;  // 0030CA97 mov eax, ecx
    c.ebp = R32(c.eax);  // 0030CA99 mov ebp, [eax]
    c.ebx = c.ecx;  // 0030CA9B mov ebx, ecx
    CallAt(c, R32(c.edx + 0xA0u), 0x0030CAA3);  // 0030CA9D call [edx+0xA0]
    c.eax = R32(c.ebx);  // 0030CAA3 mov eax, [ebx]
    Push(c, c.ecx);  // 0030CAA5 push ecx
    c.ecx = c.ebx;  // 0030CAA6 mov ecx, ebx
    FstpF(c, c.esp);  // 0030CAA8 fstp [esp]
    CallAt(c, R32(c.eax + 0x9Cu), 0x0030CAB1);  // 0030CAAB call [eax+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0030CAB1 fadd [esp+0x10]
    Push(c, c.ecx);  // 0030CAB5 push ecx
    c.ecx = R32(c.esi);  // 0030CAB6 mov ecx, [esi]
    FstpF(c, c.esp);  // 0030CAB8 fstp [esp]
    CallAt(c, R32(c.ebp + 0x8Cu), 0x0030CAC1);  // 0030CABB call [ebp+0x8C]
    c.ecx = R32(c.esi + 0x38u);  // 0030CAC1 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 0030CAC4 mov eax, [ecx]
    c.edx = c.ecx;  // 0030CAC6 mov edx, ecx
    c.ebp = R32(c.edx);  // 0030CAC8 mov ebp, [edx]
    c.ebx = c.ecx;  // 0030CACA mov ebx, ecx
    CallAt(c, R32(c.eax + 0xA0u), 0x0030CAD2);  // 0030CACC call [eax+0xA0]
    c.edx = R32(c.ebx);  // 0030CAD2 mov edx, [ebx]
    Push(c, c.ecx);  // 0030CAD4 push ecx
    c.ecx = c.ebx;  // 0030CAD5 mov ecx, ebx
    FstpF(c, c.esp);  // 0030CAD7 fstp [esp]
    CallAt(c, R32(c.edx + 0x9Cu), 0x0030CAE0);  // 0030CADA call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0030CAE0 fadd [esp+0x10]
    Push(c, c.ecx);  // 0030CAE4 push ecx
    c.ecx = R32(c.esi + 0x38u);  // 0030CAE5 mov ecx, [esi+0x38]
    FstpF(c, c.esp);  // 0030CAE8 fstp [esp]
    CallAt(c, R32(c.ebp + 0x8Cu), 0x0030CAF1);  // 0030CAEB call [ebp+0x8C]
    c.ecx = R32(c.esi + 0x70u);  // 0030CAF1 mov ecx, [esi+0x70]
    c.edx = R32(c.ecx);  // 0030CAF4 mov edx, [ecx]
    c.eax = c.ecx;  // 0030CAF6 mov eax, ecx
    c.ebp = R32(c.eax);  // 0030CAF8 mov ebp, [eax]
    c.ebx = c.ecx;  // 0030CAFA mov ebx, ecx
    CallAt(c, R32(c.edx + 0xA0u), 0x0030CB02);  // 0030CAFC call [edx+0xA0]
    c.eax = R32(c.ebx);  // 0030CB02 mov eax, [ebx]
    Push(c, c.ecx);  // 0030CB04 push ecx
    c.ecx = c.ebx;  // 0030CB05 mov ecx, ebx
    FstpF(c, c.esp);  // 0030CB07 fstp [esp]
    CallAt(c, R32(c.eax + 0x9Cu), 0x0030CB10);  // 0030CB0A call [eax+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0030CB10 fadd [esp+0x10]
    Push(c, c.ecx);  // 0030CB14 push ecx
    c.ecx = R32(c.esi + 0x70u);  // 0030CB15 mov ecx, [esi+0x70]
    FstpF(c, c.esp);  // 0030CB18 fstp [esp]
    CallAt(c, R32(c.ebp + 0x8Cu), 0x0030CB21);  // 0030CB1B call [ebp+0x8C]
    c.ecx = R32(c.esi + 0xA8u);  // 0030CB21 mov ecx, [esi+0xA8]
    c.eax = R32(c.ecx);  // 0030CB27 mov eax, [ecx]
    c.edx = c.ecx;  // 0030CB29 mov edx, ecx
    c.ebx = R32(c.edx);  // 0030CB2B mov ebx, [edx]
    CallAt(c, R32(c.eax + 0xC8u), 0x0030CB33);  // 0030CB2D call [eax+0xC8]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0030CB33 fadd [esp+0x0C]
    Push(c, c.ecx);  // 0030CB37 push ecx
    c.ecx = R32(c.esi + 0xA8u);  // 0030CB38 mov ecx, [esi+0xA8]
    FstpF(c, c.esp);  // 0030CB3E fstp [esp]
    CallAt(c, R32(c.ebx + 0x80u), 0x0030CB47);  // 0030CB41 call [ebx+0x80]
    c.ecx = R32(c.esi + 0xE0u);  // 0030CB47 mov ecx, [esi+0xE0]
    c.eax = R32(c.ecx);  // 0030CB4D mov eax, [ecx]
    c.edx = c.ecx;  // 0030CB4F mov edx, ecx
    c.ebx = R32(c.edx);  // 0030CB51 mov ebx, [edx]
    CallAt(c, R32(c.eax + 0xC8u), 0x0030CB59);  // 0030CB53 call [eax+0xC8]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0030CB59 fadd [esp+0x0C]
    Push(c, c.ecx);  // 0030CB5D push ecx
    c.ecx = R32(c.esi + 0xE0u);  // 0030CB5E mov ecx, [esi+0xE0]
    FstpF(c, c.esp);  // 0030CB64 fstp [esp]
    CallAt(c, R32(c.ebx + 0x80u), 0x0030CB6D);  // 0030CB67 call [ebx+0x80]
    c.ecx = R32(c.esi + 0x118u);  // 0030CB6D mov ecx, [esi+0x118]
    c.eax = R32(c.ecx);  // 0030CB73 mov eax, [ecx]
    c.edx = c.ecx;  // 0030CB75 mov edx, ecx
    c.ebx = R32(c.edx);  // 0030CB77 mov ebx, [edx]
    CallAt(c, R32(c.eax + 0xC8u), 0x0030CB7F);  // 0030CB79 call [eax+0xC8]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0030CB7F fadd [esp+0x0C]
    Push(c, c.ecx);  // 0030CB83 push ecx
    c.ecx = R32(c.esi + 0x118u);  // 0030CB84 mov ecx, [esi+0x118]
    FstpF(c, c.esp);  // 0030CB8A fstp [esp]
    CallAt(c, R32(c.ebx + 0x80u), 0x0030CB93);  // 0030CB8D call [ebx+0x80]
    c.ecx = R32(c.esi + 0x70u);  // 0030CB93 mov ecx, [esi+0x70]
    c.edx = R32(c.ecx);  // 0030CB96 mov edx, [ecx]
    Push(c, 0x3F800000u);  // 0030CB98 push 0x3F800000
    CallAt(c, R32(c.edx + 0x64u), 0x0030CBA0);  // 0030CB9D call [edx+0x64]
    c.ecx = R32(c.esi + 0x38u);  // 0030CBA0 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 0030CBA3 mov eax, [ecx]
    Push(c, 0x3F800000u);  // 0030CBA5 push 0x3F800000
    CallAt(c, R32(c.eax + 0x64u), 0x0030CBAD);  // 0030CBAA call [eax+0x64]
    c.eax = R32(c.esp + 0x10u);  // 0030CBAD mov eax, [esp+0x10]
    c.esi = c.esi + 0x4u;  // 0030CBB1 add esi, 0x04
    c.eax = c.eax - 1u;  // 0030CBB4 dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 0030CBB5 mov [esp+0x10], eax
    if (ua != 0) goto loc_0030CA93;  // 0030CBB9 jnz 0x0030CA93
    c.ecx = R32(c.edi + 0x190u);  // 0030CBBF mov ecx, [edi+0x190]
    c.ecx = R32(c.edi + c.ecx * 4 + 0xACu);  // 0030CBC5 mov ecx, [edi+ecx*4+0xAC]
    c.edx = R32(c.ecx);  // 0030CBCC mov edx, [ecx]
    Push(c, 0x3F800000u);  // 0030CBCE push 0x3F800000
    CallAt(c, R32(c.edx + 0x7Cu), 0x0030CBD6);  // 0030CBD3 call [edx+0x7C]
    c.eax = R32(c.edi + 0x190u);  // 0030CBD6 mov eax, [edi+0x190]
    c.ecx = R32(c.edi + c.eax * 4 + 0xACu);  // 0030CBDC mov ecx, [edi+eax*4+0xAC]
    c.eax = R32(c.edi + 0x1A4u);  // 0030CBE3 mov eax, [edi+0x1A4]
    c.edx = R32(c.ecx);  // 0030CBE9 mov edx, [ecx]
    Push(c, c.eax);  // 0030CBEB push eax
    CallAt(c, R32(c.edx + 0x64u), 0x0030CBEF);  // 0030CBEC call [edx+0x64]
    c.ecx = R32(c.edi + 0x190u);  // 0030CBEF mov ecx, [edi+0x190]
    c.ecx = R32(c.edi + c.ecx * 4 + 0x74u);  // 0030CBF5 mov ecx, [edi+ecx*4+0x74]
    c.eax = R32(c.edi + 0x1A4u);  // 0030CBF9 mov eax, [edi+0x1A4]
    c.edx = R32(c.ecx);  // 0030CBFF mov edx, [ecx]
    Push(c, c.eax);  // 0030CC01 push eax
    CallAt(c, R32(c.edx + 0x64u), 0x0030CC05);  // 0030CC02 call [edx+0x64]
    c.esi = Pop(c);  // 0030CC05 pop esi
    c.ebp = Pop(c);  // 0030CC06 pop ebp
    c.ebx = Pop(c);  // 0030CC07 pop ebx
loc_0030CC08:
    c.esp = c.esp + 0x8u;  // 0030CC08 add esp, 0x08
    return Ret(c);  // 0030CC0B ret
}
}  // namespace decomp

DECOMP_FUNC(0030C9A0) { decomp::ChapterMenu_UpdateList(ctx); }

// ---- a3 round 6 ----
// Agent 3, round 6: game functions of 0x1E0000 and above: menu list layout.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// The branch search found no cases for these (its made-up pointers fault or call through unknown pointers), so they
// are checked with hand-written cases (tools/decomp/tests/a3_r6.h) that build the objects they read.
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// UIList_UpdateScrollLayout (0030C6F0): lays out a menu list's scrolled rows and fades
void UIList_UpdateScrollLayout(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0xCu;  // 0030C6F0 sub esp, 0x0C
    c.eax = R32(c.edi + 0x190u);  // 0030C6F3 mov eax, [edi+0x190]
    c.ecx = R32(c.edi + c.eax * 4 + 0x74u);  // 0030C6F9 mov ecx, [edi+eax*4+0x74]
    c.edx = R32(c.ecx);  // 0030C6FD mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x9Cu), 0x0030C705);  // 0030C6FF call [edx+0x9C]
    FstpF(c, c.esp + 0x4u);  // 0030C705 fstp [esp+0x04]
    c.eax = R32(c.edi + 0x190u);  // 0030C709 mov eax, [edi+0x190]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0030C70F movss xmm1, dword ptr [esp+0x10]
    LoadSS(c, 0, R32(0x83EC64u));  // 0030C715 movss xmm0, dword ptr [0x0083EC64]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x198u);  // 0030C71D subss xmm0, [edi+0x198]
    LoadSS(c, 2, R32(c.esp + 0x4u));  // 0030C725 movss xmm2, dword ptr [esp+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x198u);  // 0030C72B subss xmm2, [edi+0x198]
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.edi + 0x19Cu);  // 0030C733 divss xmm1, [edi+0x19C]
    c.ecx = R32(c.edi + c.eax * 4 + 0x74u);  // 0030C73B mov ecx, [edi+eax*4+0x74]
    c.edx = R32(c.ecx);  // 0030C73F mov edx, [ecx]
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 0030C741 divss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 0030C745 addss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0030C749 mulss xmm0, xmm1
    W32(c.esp, c.xmm[2].u[0]);  // 0030C74D movss [esp], xmm2
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0030C752 movss [esp+0x10], xmm0
    CallAt(c, R32(c.edx + 0x9Cu), 0x0030C75E);  // 0030C758 call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0030C75E fadd [esp+0x10]
    FstpF(c, c.esp + 0x4u);  // 0030C762 fstp [esp+0x04]
    x87_push(c, double(F(0x83EC64u)));  // 0030C766 fld [0x0083EC64]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0030C76C movss xmm0, dword ptr [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 0030C772 fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0030C776 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0030C778 fstp st0
    if (da > db) {  // 0030C77A jbe 0x0030C785
        if (c.xmm[0].f[0] > F(c.edi + 0x198u)) goto loc_0030C79F;  // 0030C783 jnbe 0x0030C79F
    }
    LoadSS(c, 1, R32(0x83EC64u));  // 0030C785 movss xmm1, dword ptr [0x0083EC64]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0030C7CF;  // 0030C790 jbe 0x0030C7CF
    LoadSS(c, 1, R32(c.edi + 0x198u));  // 0030C792 movss xmm1, dword ptr [edi+0x198]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0030C7CF;  // 0030C79D jbe 0x0030C7CF
loc_0030C79F:
    c.eax = R32(c.edi + 0x190u);  // 0030C79F mov eax, [edi+0x190]
    c.ecx = R32(c.edi + c.eax * 4 + 0x74u);  // 0030C7A5 mov ecx, [edi+eax*4+0x74]
    c.edx = R32(c.ecx);  // 0030C7A9 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x9Cu), 0x0030C7B1);  // 0030C7AB call [edx+0x9C]
    { uint32_t ea = (uint32_t)(0x83EC64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 0030C7B1 fsubr [0x0083EC64]
    LoadSS(c, 0, R32(0x83EB20u));  // 0030C7B7 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp, c.xmm[0].u[0]);  // 0030C7BF movss [esp], xmm0
    FstpF(c, c.esp + 0x10u);  // 0030C7C4 fstp [esp+0x10]
    W8(c.edi + 0x1A8u, uint8_t(0x0u));  // 0030C7C8 mov byte ptr [edi+0x1A8], 0x00
loc_0030C7CF:
    Push(c, c.ebx);  // 0030C7CF push ebx
    Push(c, c.ebp);  // 0030C7D0 push ebp
    Push(c, c.esi);  // 0030C7D1 push esi
    c.esi = c.edi + 0x74u;  // 0030C7D2 lea esi, [edi+0x74]
    W32(c.esp + 0x10u, 0xEu);  // 0030C7D5 mov dword ptr [esp+0x10], 0x0E
    c.ecx = c.ecx;  // 0030C7DD lea ecx, [ecx]
loc_0030C7E0:
    c.ecx = R32(c.esi - 0x38u);  // 0030C7E0 mov ecx, [esi-0x38]
    c.edx = R32(c.ecx);  // 0030C7E3 mov edx, [ecx]
    c.eax = c.ecx;  // 0030C7E5 mov eax, ecx
    c.ebp = R32(c.eax);  // 0030C7E7 mov ebp, [eax]
    c.ebx = c.ecx;  // 0030C7E9 mov ebx, ecx
    CallAt(c, R32(c.edx + 0xA0u), 0x0030C7F1);  // 0030C7EB call [edx+0xA0]
    c.eax = R32(c.ebx);  // 0030C7F1 mov eax, [ebx]
    Push(c, c.ecx);  // 0030C7F3 push ecx
    c.ecx = c.ebx;  // 0030C7F4 mov ecx, ebx
    FstpF(c, c.esp);  // 0030C7F6 fstp [esp]
    CallAt(c, R32(c.eax + 0x9Cu), 0x0030C7FF);  // 0030C7F9 call [eax+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0030C7FF fadd [esp+0x20]
    Push(c, c.ecx);  // 0030C803 push ecx
    c.ecx = R32(c.esi - 0x38u);  // 0030C804 mov ecx, [esi-0x38]
    FstpF(c, c.esp);  // 0030C807 fstp [esp]
    CallAt(c, R32(c.ebp + 0x8Cu), 0x0030C810);  // 0030C80A call [ebp+0x8C]
    c.ecx = R32(c.esi);  // 0030C810 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 0030C812 mov eax, [ecx]
    c.edx = c.ecx;  // 0030C814 mov edx, ecx
    c.ebp = R32(c.edx);  // 0030C816 mov ebp, [edx]
    c.ebx = c.ecx;  // 0030C818 mov ebx, ecx
    CallAt(c, R32(c.eax + 0xA0u), 0x0030C820);  // 0030C81A call [eax+0xA0]
    c.edx = R32(c.ebx);  // 0030C820 mov edx, [ebx]
    Push(c, c.ecx);  // 0030C822 push ecx
    c.ecx = c.ebx;  // 0030C823 mov ecx, ebx
    FstpF(c, c.esp);  // 0030C825 fstp [esp]
    CallAt(c, R32(c.edx + 0x9Cu), 0x0030C82E);  // 0030C828 call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0030C82E fadd [esp+0x20]
    Push(c, c.ecx);  // 0030C832 push ecx
    c.ecx = R32(c.esi);  // 0030C833 mov ecx, [esi]
    FstpF(c, c.esp);  // 0030C835 fstp [esp]
    CallAt(c, R32(c.ebp + 0x8Cu), 0x0030C83E);  // 0030C838 call [ebp+0x8C]
    c.ecx = R32(c.esi + 0x38u);  // 0030C83E mov ecx, [esi+0x38]
    c.edx = R32(c.ecx);  // 0030C841 mov edx, [ecx]
    c.eax = c.ecx;  // 0030C843 mov eax, ecx
    c.ebp = R32(c.eax);  // 0030C845 mov ebp, [eax]
    c.ebx = c.ecx;  // 0030C847 mov ebx, ecx
    CallAt(c, R32(c.edx + 0xA0u), 0x0030C84F);  // 0030C849 call [edx+0xA0]
    c.eax = R32(c.ebx);  // 0030C84F mov eax, [ebx]
    Push(c, c.ecx);  // 0030C851 push ecx
    c.ecx = c.ebx;  // 0030C852 mov ecx, ebx
    FstpF(c, c.esp);  // 0030C854 fstp [esp]
    CallAt(c, R32(c.eax + 0x9Cu), 0x0030C85D);  // 0030C857 call [eax+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0030C85D fadd [esp+0x20]
    Push(c, c.ecx);  // 0030C861 push ecx
    c.ecx = R32(c.esi + 0x38u);  // 0030C862 mov ecx, [esi+0x38]
    FstpF(c, c.esp);  // 0030C865 fstp [esp]
    CallAt(c, R32(c.ebp + 0x8Cu), 0x0030C86E);  // 0030C868 call [ebp+0x8C]
    c.ecx = R32(c.esi + 0x70u);  // 0030C86E mov ecx, [esi+0x70]
    c.ebx = R32(c.esp + 0x1Cu);  // 0030C871 mov ebx, [esp+0x1C]
    c.edx = R32(c.ecx);  // 0030C875 mov edx, [ecx]
    Push(c, 0x0u);  // 0030C877 push 0x00
    Push(c, c.ebx);  // 0030C879 push ebx
    CallAt(c, R32(c.edx + 0x70u), 0x0030C87D);  // 0030C87A call [edx+0x70]
    c.ecx = R32(c.esi + 0xA8u);  // 0030C87D mov ecx, [esi+0xA8]
    c.eax = R32(c.ecx);  // 0030C883 mov eax, [ecx]
    Push(c, 0x0u);  // 0030C885 push 0x00
    Push(c, c.ebx);  // 0030C887 push ebx
    CallAt(c, R32(c.eax + 0x70u), 0x0030C88B);  // 0030C888 call [eax+0x70]
    c.ecx = R32(c.esi + 0xE0u);  // 0030C88B mov ecx, [esi+0xE0]
    c.edx = R32(c.ecx);  // 0030C891 mov edx, [ecx]
    Push(c, 0x0u);  // 0030C893 push 0x00
    Push(c, c.ebx);  // 0030C895 push ebx
    CallAt(c, R32(c.edx + 0x70u), 0x0030C899);  // 0030C896 call [edx+0x70]
    c.eax = R32(c.esp + 0x10u);  // 0030C899 mov eax, [esp+0x10]
    c.esi = c.esi + 0x4u;  // 0030C89D add esi, 0x04
    c.eax = c.eax - 1u;  // 0030C8A0 dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 0030C8A1 mov [esp+0x10], eax
    if (ua != 0) goto loc_0030C7E0;  // 0030C8A5 jnz 0x0030C7E0
    c.eax = R32(c.edi + 0x190u);  // 0030C8AB mov eax, [edi+0x190]
    c.ecx = R32(c.edi + c.eax * 4 + 0xACu);  // 0030C8B1 mov ecx, [edi+eax*4+0xAC]
    c.eax = R32(c.esp + 0xCu);  // 0030C8B8 mov eax, [esp+0x0C]
    c.edx = R32(c.ecx);  // 0030C8BC mov edx, [ecx]
    Push(c, c.eax);  // 0030C8BE push eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x0030C8C2);  // 0030C8BF call [edx+0x7C]
    x87_push(c, double(F(c.edi + 0x1A4u)));  // 0030C8C2 fld [edi+0x1A4]
    { uint32_t ea = (uint32_t)(0x83EB10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0030C8C8 fsub [0x0083EB10]
    c.ecx = R32(c.edi + 0x190u);  // 0030C8CE mov ecx, [edi+0x190]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0030C8D4 fmul [esp+0x0C]
    c.ecx = R32(c.edi + c.ecx * 4 + 0xACu);  // 0030C8D8 mov ecx, [edi+ecx*4+0xAC]
    c.edx = R32(c.ecx);  // 0030C8DF mov edx, [ecx]
    Push(c, c.ecx);  // 0030C8E1 push ecx
    { uint32_t ea = (uint32_t)(0x83EB10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0030C8E2 fadd [0x0083EB10]
    FstpF(c, c.esp);  // 0030C8E8 fstp [esp]
    CallAt(c, R32(c.edx + 0x64u), 0x0030C8EE);  // 0030C8EB call [edx+0x64]
    x87_push(c, double(F(c.edi + 0x1A4u)));  // 0030C8EE fld [edi+0x1A4]
    c.eax = R32(c.edi + 0x190u);  // 0030C8F4 mov eax, [edi+0x190]
    { uint32_t ea = (uint32_t)(0x83EB10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0030C8FA fsub [0x0083EB10]
    c.ecx = R32(c.edi + c.eax * 4 + 0x74u);  // 0030C900 mov ecx, [edi+eax*4+0x74]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0030C904 fmul [esp+0x0C]
    c.edx = R32(c.ecx);  // 0030C908 mov edx, [ecx]
    Push(c, c.ecx);  // 0030C90A push ecx
    { uint32_t ea = (uint32_t)(0x83EB10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0030C90B fadd [0x0083EB10]
    FstpF(c, c.esp);  // 0030C911 fstp [esp]
    CallAt(c, R32(c.edx + 0x64u), 0x0030C917);  // 0030C914 call [edx+0x64]
    c.eax = R32(c.edi + 0x194u);  // 0030C917 mov eax, [edi+0x194]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0030C91D fld [esp+0x0C]
    c.ecx = R32(c.edi + c.eax * 4 + 0xACu);  // 0030C921 mov ecx, [edi+eax*4+0xAC]
    { uint32_t ea = (uint32_t)(0x83EB10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 0030C928 fsubr [0x0083EB10]
    c.edx = R32(c.ecx);  // 0030C92E mov edx, [ecx]
    Push(c, c.ecx);  // 0030C930 push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); kernel::G<double>(ea) = ST(c, 0); }  // 0030C931 fst [esp+0x14]
    FstpF(c, c.esp);  // 0030C935 fstp [esp]
    CallAt(c, R32(c.edx + 0x7Cu), 0x0030C93B);  // 0030C938 call [edx+0x7C]
    x87_push(c, double(F(c.edi + 0x1A4u)));  // 0030C93B fld [edi+0x1A4]
    c.eax = R32(c.edi + 0x194u);  // 0030C941 mov eax, [edi+0x194]
    { uint32_t ea = (uint32_t)(0x83EB10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0030C947 fsub [0x0083EB10]
    c.ecx = R32(c.edi + c.eax * 4 + 0xACu);  // 0030C94D mov ecx, [edi+eax*4+0xAC]
    c.edx = R32(c.ecx);  // 0030C954 mov edx, [ecx]
    Push(c, c.ecx);  // 0030C956 push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0030C957 fmul [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83EB10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0030C95B fadd [0x0083EB10]
    FstpF(c, c.esp);  // 0030C961 fstp [esp]
    CallAt(c, R32(c.edx + 0x64u), 0x0030C967);  // 0030C964 call [edx+0x64]
    x87_push(c, double(F(c.edi + 0x1A4u)));  // 0030C967 fld [edi+0x1A4]
    c.eax = R32(c.edi + 0x194u);  // 0030C96D mov eax, [edi+0x194]
    { uint32_t ea = (uint32_t)(0x83EB10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0030C973 fsub [0x0083EB10]
    c.ecx = R32(c.edi + c.eax * 4 + 0x74u);  // 0030C979 mov ecx, [edi+eax*4+0x74]
    c.edx = R32(c.ecx);  // 0030C97D mov edx, [ecx]
    Push(c, c.ecx);  // 0030C97F push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0030C980 fmul [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83EB10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0030C984 fadd [0x0083EB10]
    FstpF(c, c.esp);  // 0030C98A fstp [esp]
    CallAt(c, R32(c.edx + 0x64u), 0x0030C990);  // 0030C98D call [edx+0x64]
    c.esi = Pop(c);  // 0030C990 pop esi
    c.ebp = Pop(c);  // 0030C991 pop ebp
    c.ebx = Pop(c);  // 0030C992 pop ebx
    c.esp = c.esp + 0xCu;  // 0030C993 add esp, 0x0C
    return Ret(c, 0x4);  // 0030C996 ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(0030C6F0) { decomp::UIList_UpdateScrollLayout(ctx); }

// ---- a3 round 7 ----
// Agent 3, round 7: game functions of 0x209000-0x373400 (Live and voice, streaming and file system, loading screens, menus, actors, doors, ragdolls, renderer and client init).
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n7.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// FE_PlaceMenuItem (00310F70): the item edi of the menu esi placed: its y (+0x94) moved by the layout (+0xe4: 3 by the row ecx, clamped to 2: -22, -2 or 18; 2: -15 or 15), then the item hidden (method +0x34 1), moved to (+0x84, y) (+0x8c), refreshed (+0x44) and shown (+0x34 0)
void FE_PlaceMenuItem(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00310F70 push ecx
    if (int32_t(c.ecx) > int32_t(0x2u)) {  // 00310F74 jle 0x00310F7B
        c.ecx = 0x2u;  // 00310F76 mov ecx, 0x02
    }
    c.edx = R32(c.esi + 0xE4u);  // 00310F7B mov edx, [esi+0xE4]
    ua = c.edx; ub = 0x3u;
    LoadSS(c, 0, R32(c.esi + 0x94u));  // 00310F84 movss xmm0, dword ptr [esi+0x94]
    W32(c.esp, c.xmm[0].u[0]);  // 00310F8C movss [esp], xmm0
    if (ua != ub) goto loc_00310FBB;  // 00310F91 jnz 0x00310FBB
    if (c.ecx == 0) {  // 00310F95 jnz 0x00310F9E
        c.eax = 0xFFFFFFEAu;  // 00310F97 mov eax, 0xFFFFFFEA
        goto loc_00310FAB;  // 00310F9C jmp 0x00310FAB
    }
    c.eax = c.ecx;  // 00310F9E mov eax, ecx
    c.eax = c.eax - 1u;  // 00310FA0 dec eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 00310FA1 neg eax; 00310FA3 sbb eax, eax (-1 when eax was not 0)
    c.eax = c.eax & 0x14u;  // 00310FA5 and eax, 0x14
    c.eax = c.eax + 0xFFFFFFFEu;  // 00310FA8 add eax, 0xFFFFFFFE
loc_00310FAB:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00310FAB cvtsi2ss xmm1, eax
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00310FAF addss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 00310FB3 movaps xmm0, xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 00310FB6 movss [esp], xmm0
loc_00310FBB:
    if (c.edx == 0x2u) {  // 00310FBE jnz 0x00310FD7
        c.ecx = (c.ecx != 0) ? 0xFFFFFFFFu : 0u;  // 00310FC0 neg ecx; 00310FC2 sbb ecx, ecx (-1 when ecx was not 0)
        c.ecx = c.ecx & 0x1Eu;  // 00310FC4 and ecx, 0x1E
        c.ecx = c.ecx + 0xFFFFFFF1u;  // 00310FC7 add ecx, 0xFFFFFFF1
        c.xmm[1].f[0] = float(int32_t(c.ecx));  // 00310FCA cvtsi2ss xmm1, ecx
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00310FCE addss xmm1, xmm0
        W32(c.esp, c.xmm[1].u[0]);  // 00310FD2 movss [esp], xmm1
    }
    c.ecx = R32(c.esi + c.edi * 4 + 0x6Cu);  // 00310FD7 mov ecx, [esi+edi*4+0x6C]
    c.eax = R32(c.ecx);  // 00310FDB mov eax, [ecx]
    Push(c, 0x1u);  // 00310FDD push 0x01
    CallAt(c, R32(c.eax + 0x34u), 0x00310FE2);  // 00310FDF call [eax+0x34]
    c.eax = R32(c.esp);  // 00310FE2 mov eax, [esp]
    c.ecx = R32(c.esi + c.edi * 4 + 0x6Cu);  // 00310FE5 mov ecx, [esi+edi*4+0x6C]
    c.edx = R32(c.ecx);  // 00310FE9 mov edx, [ecx]
    Push(c, c.eax);  // 00310FEB push eax
    c.eax = R32(c.esi + 0x84u);  // 00310FEC mov eax, [esi+0x84]
    Push(c, c.eax);  // 00310FF2 push eax
    CallAt(c, R32(c.edx + 0x8Cu), 0x00310FF9);  // 00310FF3 call [edx+0x8C]
    c.ecx = R32(c.esi + c.edi * 4 + 0x6Cu);  // 00310FF9 mov ecx, [esi+edi*4+0x6C]
    c.edx = R32(c.ecx);  // 00310FFD mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x00311002);  // 00310FFF call [edx+0x44]
    c.ecx = R32(c.esi + c.edi * 4 + 0x6Cu);  // 00311002 mov ecx, [esi+edi*4+0x6C]
    c.eax = R32(c.ecx);  // 00311006 mov eax, [ecx]
    Push(c, 0x0u);  // 00311008 push 0x00
    CallAt(c, R32(c.eax + 0x34u), 0x0031100D);  // 0031100A call [eax+0x34]
    c.ecx = Pop(c);  // 0031100D pop ecx
    return Ret(c);  // 0031100E ret
}

// Movie_Draw (00315440): the movie player esi drawn when movies are on (0x90259c), it is open (+0x48) and playing (+0x3c): its texture (+0x28, method +0x1c) drawn in a scene of its own (nglPushScene, no clear, no depth, nglPopScene); its sound (+0x30) played when valid, +0x4e telling whether it was
void Movie_Draw(X86Context& c) {
    c.eax = R32(0x90259Cu);  // 00315440 mov eax, [0x0090259C]
    if (c.eax == 0) goto loc_0031549F;  // 00315447 jz 0x0031549F
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x48u)));  // 00315449 mov al, byte ptr [esi+0x48]
    if ((c.eax & 0xFF) == 0) goto loc_0031549F;  // 0031544E jz 0x0031549F
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x3Cu)));  // 00315450 mov al, byte ptr [esi+0x3C]
    if ((c.eax & 0xFF) == 0) goto loc_0031549F;  // 00315455 jz 0x0031549F
    Push(c, 0x0u);  // 00315457 push 0x00
    CallAt(c, 0x00062FC0, 0x0031545E);  // 00315459 call 0x00062FC0
    Push(c, 0x0u);  // 0031545E push 0x00
    CallAt(c, 0x0005E430, 0x00315465);  // 00315460 call 0x0005E430
    Push(c, 0x0u);  // 00315465 push 0x00
    CallAt(c, 0x0005E4B0, 0x0031546C);  // 00315467 call 0x0005E4B0
    Push(c, 0x0u);  // 0031546C push 0x00
    CallAt(c, 0x0005E490, 0x00315473);  // 0031546E call 0x0005E490
    c.ecx = R32(c.esi + 0x28u);  // 00315473 mov ecx, [esi+0x28]
    c.eax = R32(c.ecx);  // 00315476 mov eax, [ecx]
    c.esp = c.esp + 0x10u;  // 00315478 add esp, 0x10
    CallAt(c, R32(c.eax + 0x1Cu), 0x0031547E);  // 0031547B call [eax+0x1C]
    CallAt(c, 0x0005E730, 0x00315483);  // 0031547E call 0x0005E730
    c.ecx = R32(c.esi + 0x30u);  // 00315483 mov ecx, [esi+0x30]
    if (c.ecx == 0) goto loc_0031549B;  // 00315488 jz 0x0031549B
    c.eax = R32(c.ecx + 0xCu);  // 0031548A mov eax, [ecx+0x0C]
    if (int32_t(c.eax) < 0) goto loc_0031549B;  // 0031548F jl 0x0031549B
    c.edx = R32(c.ecx);  // 00315491 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x1Cu), 0x00315496);  // 00315493 call [edx+0x1C]
    W8(c.esi + 0x4Eu, uint8_t(0x1u));  // 00315496 mov byte ptr [esi+0x4E], 0x01
    return Ret(c);  // 0031549A ret
loc_0031549B:
    W8(c.esi + 0x4Eu, uint8_t(0x0u));  // 0031549B mov byte ptr [esi+0x4E], 0x00
loc_0031549F:
    return Ret(c);  // 0031549F ret
}
}  // namespace decomp

DECOMP_FUNC(00310F70) { decomp::FE_PlaceMenuItem(ctx); }
DECOMP_FUNC(00315440) { decomp::Movie_Draw(ctx); }

// ---- a3 round 8 ----
// Agent 3, round 8: game, client, Live, stream, front end and file functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n8.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
inline double& ST_a3r8(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline uint32_t LahfOf_a3r8(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity_a3r8(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (v & 1) == 0;
}
}  // namespace

// UI_StickDirectionHeld (0030EA00): whether the menu direction in the argument (4 .. 32 by a jump table: left, right, up, down) is held on the pad 0x8d50d8: the left stick (IN_PadGetStick) past 64 that way, or the d-pad buttons (IN_PadButtonDown 0 .. 3) as a full push; 0 for any other direction
void UI_StickDirectionHeld(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 0030EA00 sub esp, 0x08
    c.edx = R32(0x8D50D8u);  // 0030EA03 mov edx, [0x008D50D8]
    c.eax = c.esp;  // 0030EA09 lea eax, [esp]
    Push(c, c.eax);  // 0030EA0C push eax
    c.ecx = c.esp + 0x8u;  // 0030EA0D lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0030EA11 push ecx
    Push(c, 0x0u);  // 0030EA12 push 0x00
    Push(c, c.edx);  // 0030EA14 push edx
    W32(c.esp + 0x14u, 0x0u);  // 0030EA15 mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x10u, 0x0u);  // 0030EA1D mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x00055E40, 0x0030EA2A);  // 0030EA25 call 0x00055E40
    c.ecx = c.eax;  // 0030EA2A mov ecx, eax
    CallAt(c, 0x000569C0, 0x0030EA31);  // 0030EA2C call 0x000569C0
    c.eax = R32(0x8D50D8u);  // 0030EA31 mov eax, [0x008D50D8]
    Push(c, 0x3u);  // 0030EA36 push 0x03
    Push(c, c.eax);  // 0030EA38 push eax
    CallAt(c, 0x00055E40, 0x0030EA3E);  // 0030EA39 call 0x00055E40
    c.ecx = c.eax;  // 0030EA3E mov ecx, eax
    CallAt(c, 0x00056100, 0x0030EA45);  // 0030EA40 call 0x00056100
    if (c.eax != 0) {  // 0030EA47 jz 0x0030EA50
        W32(c.esp, 0xFFFFFF80u);  // 0030EA49 mov dword ptr [esp], 0xFFFFFF80
    }
    c.ecx = R32(0x8D50D8u);  // 0030EA50 mov ecx, [0x008D50D8]
    Push(c, 0x1u);  // 0030EA56 push 0x01
    Push(c, c.ecx);  // 0030EA58 push ecx
    CallAt(c, 0x00055E40, 0x0030EA5E);  // 0030EA59 call 0x00055E40
    c.ecx = c.eax;  // 0030EA5E mov ecx, eax
    CallAt(c, 0x00056100, 0x0030EA65);  // 0030EA60 call 0x00056100
    if (c.eax != 0) {  // 0030EA67 jz 0x0030EA70
        W32(c.esp, 0x80u);  // 0030EA69 mov dword ptr [esp], 0x80
    }
    c.edx = R32(0x8D50D8u);  // 0030EA70 mov edx, [0x008D50D8]
    Push(c, 0x0u);  // 0030EA76 push 0x00
    Push(c, c.edx);  // 0030EA78 push edx
    CallAt(c, 0x00055E40, 0x0030EA7E);  // 0030EA79 call 0x00055E40
    c.ecx = c.eax;  // 0030EA7E mov ecx, eax
    CallAt(c, 0x00056100, 0x0030EA85);  // 0030EA80 call 0x00056100
    if (c.eax != 0) {  // 0030EA87 jz 0x0030EA91
        W32(c.esp + 0x4u, 0xFFFFFF80u);  // 0030EA89 mov dword ptr [esp+0x04], 0xFFFFFF80
    }
    c.eax = R32(0x8D50D8u);  // 0030EA91 mov eax, [0x008D50D8]
    Push(c, 0x2u);  // 0030EA96 push 0x02
    Push(c, c.eax);  // 0030EA98 push eax
    CallAt(c, 0x00055E40, 0x0030EA9E);  // 0030EA99 call 0x00055E40
    c.ecx = c.eax;  // 0030EA9E mov ecx, eax
    CallAt(c, 0x00056100, 0x0030EAA5);  // 0030EAA0 call 0x00056100
    ua = c.eax;
    c.ecx = 0x80u;  // 0030EAA7 mov ecx, 0x80
    if (ua == 0) {  // 0030EAAC jnz 0x0030EAB2
        c.ecx = R32(c.esp + 0x4u);  // 0030EAAE mov ecx, [esp+0x04]
    }
    c.eax = R32(c.esp + 0xCu);  // 0030EAB2 mov eax, [esp+0x0C]
    c.eax = c.eax + 0xFFFFFFFCu;  // 0030EAB6 add eax, 0xFFFFFFFC
    if (c.eax > 0x1Cu) goto loc_0030EB02;  // 0030EABC jnbe 0x0030EB02
    c.edx = uint32_t(R8(c.eax + 0x30EB1Cu));  // 0030EABE movzx edx, byte ptr [eax+0x30EB1C]
    switch (R32(c.edx * 4 + 0x30EB08u)) {  // 0030EAC5 jmp [edx*4+0x30EB08]
    case 0x30EACCu: goto loc_0030EACC;
    case 0x30EADBu: goto loc_0030EADB;
    case 0x30EAEAu: goto loc_0030EAEA;
    case 0x30EAF6u: goto loc_0030EAF6;
    case 0x30EB02u: goto loc_0030EB02;
    default: return Jump(c, R32(c.edx * 4 + 0x30EB08u));
    }
loc_0030EACC:
    c.ecx = R32(c.esp);  // 0030EACC mov ecx, [esp]
    c.eax = 0u;  // 0030EACF xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(0xFFFFFFC0u)) ? 1u : 0u);  // 0030EAD4 setl al
    c.esp = c.esp + 0x8u;  // 0030EAD7 add esp, 0x08
    return Ret(c);  // 0030EADA ret
loc_0030EADB:
    c.ecx = R32(c.esp);  // 0030EADB mov ecx, [esp]
    c.eax = 0u;  // 0030EADE xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(0x40u)) ? 1u : 0u);  // 0030EAE3 setnle al
    c.esp = c.esp + 0x8u;  // 0030EAE6 add esp, 0x08
    return Ret(c);  // 0030EAE9 ret
loc_0030EAEA:
    c.eax = 0u;  // 0030EAEA xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(0xFFFFFFC0u)) ? 1u : 0u);  // 0030EAEF setl al
    c.esp = c.esp + 0x8u;  // 0030EAF2 add esp, 0x08
    return Ret(c);  // 0030EAF5 ret
loc_0030EAF6:
    c.eax = 0u;  // 0030EAF6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(0x40u)) ? 1u : 0u);  // 0030EAFB setnle al
    c.esp = c.esp + 0x8u;  // 0030EAFE add esp, 0x08
    return Ret(c);  // 0030EB01 ret
loc_0030EB02:
    SetLow8(c.eax, 0u);  // 0030EB02 xor al, al
    c.esp = c.esp + 0x8u;  // 0030EB04 add esp, 0x08
    return Ret(c);  // 0030EB07 ret
}

// LoadSicilyMenu_SetProgress (00313240): the Sicily loading screen (eax, missions 6 .. 8) told the load progress in the argument (ret 4): at 2.0 (done) the mission's picture (+0x98, +0x9c, +0xa0) set to white (0x98b814, once) and the missions shown in full (LoadSicilyMenu_ShowMissions); else the bar grown to the progress (+0x44) and on the loading screen (0x95f8fc state 4) the screen updated twice
void LoadSicilyMenu_SetProgress(X86Context& c) {
    double da = 0, db = 0;
    x87_push(c, double(F(c.esp + 0x4u)));  // 00313240 fld [esp+0x04]
    Push(c, c.ebx);  // 00313244 push ebx
    { uint32_t ea = (uint32_t)(0x83ED38u); x87_push(c, kernel::G<double>(ea)); }  // 00313245 fld [0x0083ED38]
    Push(c, c.edi);  // 0031324B push edi
    da = ST_a3r8(c, 0); db = ST_a3r8(c, 1); x87_pop(c);  // 0031324C fucomip st0, st1
    { ST_a3r8(c, 0) = ST_a3r8(c, 0); x87_pop(c); }  // 0031324E fstp st0
    c.edi = c.eax;  // 00313250 mov edi, eax
    SetHigh8(c.eax, LahfOf_a3r8(da, db));  // 00313252 lahf
    if (EvenParity_a3r8(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_003132D7;  // 00313256 jp 0x003132D7
    SetLow8(c.ecx, uint32_t(R8(0x98B818u)));  // 00313258 mov cl, byte ptr [0x0098B818]
    c.eax = 0x1u;  // 0031325E mov eax, 0x01
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {  // 00313265 jnz 0x0031328B
        c.ecx = R32(0x98B818u);  // 00313267 mov ecx, [0x0098B818]
        c.ecx = c.ecx | c.eax;  // 0031326D or ecx, eax
        SetLow8(c.eax, 0xFFu);  // 0031326F mov al, 0xFF
        W32(0x98B818u, c.ecx);  // 00313271 mov [0x0098B818], ecx
        W8(0x98B814u, uint8_t((c.eax & 0xFF)));  // 00313277 mov byte ptr [0x0098B814], al
        W8(0x98B815u, uint8_t((c.eax & 0xFF)));  // 0031327C mov byte ptr [0x0098B815], al
        W8(0x98B816u, uint8_t((c.eax & 0xFF)));  // 00313281 mov byte ptr [0x0098B816], al
        W8(0x98B817u, uint8_t((c.eax & 0xFF)));  // 00313286 mov byte ptr [0x0098B817], al
    }
    c.eax = R32(0x8DCE48u);  // 0031328B mov eax, [0x008DCE48]
    if (c.eax == 0x6u) {  // 00313293 jnz 0x0031329D
        c.ecx = R32(c.edi + 0x98u);  // 00313295 mov ecx, [edi+0x98]
        goto loc_003132B5;  // 0031329B jmp 0x003132B5
    }
    if (c.eax == 0x7u) {  // 003132A0 jnz 0x003132AA
        c.ecx = R32(c.edi + 0x9Cu);  // 003132A2 mov ecx, [edi+0x9C]
        goto loc_003132B5;  // 003132A8 jmp 0x003132B5
    }
    if (c.eax != 0x8u) goto loc_003132C1;  // 003132AD jnz 0x003132C1
    c.ecx = R32(c.edi + 0xA0u);  // 003132AF mov ecx, [edi+0xA0]
loc_003132B5:
    c.edx = R32(0x98B814u);  // 003132B5 mov edx, [0x0098B814]
    c.eax = R32(c.ecx);  // 003132BB mov eax, [ecx]
    Push(c, c.edx);  // 003132BD push edx
    CallAt(c, R32(c.eax + 0x70u), 0x003132C1);  // 003132BE call [eax+0x70]
loc_003132C1:
    c.eax = R32(c.edi + 0x40u);  // 003132C1 mov eax, [edi+0x40]
    c.ecx = R32(c.edi + 0x3Cu);  // 003132C4 mov ecx, [edi+0x3C]
    c.eax = c.eax + c.ecx * 1 - 0x1u;  // 003132C7 lea eax, [eax+ecx*1-0x01]
    SetLow8(c.ebx, 0u);  // 003132CB xor bl, bl
    CallAt(c, 0x00313120, 0x003132D2);  // 003132CD call 0x00313120
    c.edi = Pop(c);  // 003132D2 pop edi
    c.ebx = Pop(c);  // 003132D3 pop ebx
    return Ret(c, 0x4);  // 003132D4 ret 0x04
loc_003132D7:
    c.xmm[0].f[0] = float(int32_t(R32(c.edi + 0x40u)));  // 003132D7 cvtsi2ss xmm0, [edi+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0xCu);  // 003132DC mulss xmm0, [esp+0x0C]
    c.eax = R32(c.edi + 0x3Cu);  // 003132E2 mov eax, [edi+0x3C]
    c.ecx = R32(c.edi + 0x44u);  // 003132E5 mov ecx, [edi+0x44]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003132E8 cvttss2si edx, xmm0
    c.eax = c.edx + c.eax * 1 - 0x1u;  // 003132EC lea eax, [edx+eax*1-0x01]
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_00313314;  // 003132F2 jle 0x00313314
    SetLow8(c.ebx, 0u);  // 003132F4 xor bl, bl
    W32(c.edi + 0x44u, c.eax);  // 003132F6 mov [edi+0x44], eax
    CallAt(c, 0x00313120, 0x003132FE);  // 003132F9 call 0x00313120
    c.ecx = R32(0x95F8FCu);  // 003132FE mov ecx, [0x0095F8FC]
    if (R32(c.ecx + 0xCu) != 0x4u) goto loc_00313314;  // 00313308 jnz 0x00313314
    CallAt(c, 0x002F1E60, 0x0031330F);  // 0031330A call 0x002F1E60
    CallAt(c, 0x002F1E60, 0x00313314);  // 0031330F call 0x002F1E60
loc_00313314:
    c.edi = Pop(c);  // 00313314 pop edi
    c.ebx = Pop(c);  // 00313315 pop ebx
    return Ret(c, 0x4);  // 00313316 ret 0x04
}

// LoadAfricaMenu_SetProgress (003134E0): the Africa loading screen (eax, missions 1 .. 5) told the load progress in the argument (ret 4): at 2.0 (done) the mission's picture (+0x10c .. +0x11c) set to white (0x98b824, once) and the missions shown in full (LoadAfricaMenu_ShowMissions); else the bar grown to the progress (+0x44) and on the loading screen (0x95f8fc state 3) the screen updated twice
void LoadAfricaMenu_SetProgress(X86Context& c) {
    double da = 0, db = 0;
    x87_push(c, double(F(c.esp + 0x4u)));  // 003134E0 fld [esp+0x04]
    Push(c, c.ebx);  // 003134E4 push ebx
    { uint32_t ea = (uint32_t)(0x83ED38u); x87_push(c, kernel::G<double>(ea)); }  // 003134E5 fld [0x0083ED38]
    Push(c, c.edi);  // 003134EB push edi
    da = ST_a3r8(c, 0); db = ST_a3r8(c, 1); x87_pop(c);  // 003134EC fucomip st0, st1
    { ST_a3r8(c, 0) = ST_a3r8(c, 0); x87_pop(c); }  // 003134EE fstp st0
    c.edi = c.eax;  // 003134F0 mov edi, eax
    SetHigh8(c.eax, LahfOf_a3r8(da, db));  // 003134F2 lahf
    if (EvenParity_a3r8(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0031358B;  // 003134F6 jp 0x0031358B
    SetLow8(c.eax, uint32_t(R8(0x98B828u)));  // 003134FC mov al, byte ptr [0x0098B828]
    c.ecx = 0x1u;  // 00313501 mov ecx, 0x01
    if (((c.ecx & 0xFF) & (c.eax & 0xFF)) == 0) {  // 00313508 jnz 0x00313526
        W32(0x98B828u, R32(0x98B828u) | c.ecx);  // 0031350A or [0x0098B828], ecx
        SetLow8(c.eax, 0xFFu);  // 00313510 mov al, 0xFF
        W8(0x98B824u, uint8_t((c.eax & 0xFF)));  // 00313512 mov byte ptr [0x0098B824], al
        W8(0x98B825u, uint8_t((c.eax & 0xFF)));  // 00313517 mov byte ptr [0x0098B825], al
        W8(0x98B826u, uint8_t((c.eax & 0xFF)));  // 0031351C mov byte ptr [0x0098B826], al
        W8(0x98B827u, uint8_t((c.eax & 0xFF)));  // 00313521 mov byte ptr [0x0098B827], al
    }
    c.eax = R32(0x8DCE48u);  // 00313526 mov eax, [0x008DCE48]
    if (c.eax == c.ecx) {  // 0031352D jnz 0x00313537
        c.ecx = R32(c.edi + 0x10Cu);  // 0031352F mov ecx, [edi+0x10C]
        goto loc_00313569;  // 00313535 jmp 0x00313569
    }
    if (c.eax == 0x2u) {  // 0031353A jnz 0x00313544
        c.ecx = R32(c.edi + 0x110u);  // 0031353C mov ecx, [edi+0x110]
        goto loc_00313569;  // 00313542 jmp 0x00313569
    }
    if (c.eax == 0x3u) {  // 00313547 jnz 0x00313551
        c.ecx = R32(c.edi + 0x114u);  // 00313549 mov ecx, [edi+0x114]
        goto loc_00313569;  // 0031354F jmp 0x00313569
    }
    if (c.eax == 0x4u) {  // 00313554 jnz 0x0031355E
        c.ecx = R32(c.edi + 0x118u);  // 00313556 mov ecx, [edi+0x118]
        goto loc_00313569;  // 0031355C jmp 0x00313569
    }
    if (int32_t(c.eax) < int32_t(0x5u)) goto loc_00313575;  // 00313561 jl 0x00313575
    c.ecx = R32(c.edi + 0x11Cu);  // 00313563 mov ecx, [edi+0x11C]
loc_00313569:
    c.edx = R32(0x98B824u);  // 00313569 mov edx, [0x0098B824]
    c.eax = R32(c.ecx);  // 0031356F mov eax, [ecx]
    Push(c, c.edx);  // 00313571 push edx
    CallAt(c, R32(c.eax + 0x70u), 0x00313575);  // 00313572 call [eax+0x70]
loc_00313575:
    c.eax = R32(c.edi + 0x40u);  // 00313575 mov eax, [edi+0x40]
    c.ecx = R32(c.edi + 0x3Cu);  // 00313578 mov ecx, [edi+0x3C]
    c.eax = c.eax + c.ecx * 1 - 0x1u;  // 0031357B lea eax, [eax+ecx*1-0x01]
    SetLow8(c.ebx, 0u);  // 0031357F xor bl, bl
    CallAt(c, 0x00313360, 0x00313586);  // 00313581 call 0x00313360
    c.edi = Pop(c);  // 00313586 pop edi
    c.ebx = Pop(c);  // 00313587 pop ebx
    return Ret(c, 0x4);  // 00313588 ret 0x04
loc_0031358B:
    c.xmm[0].f[0] = float(int32_t(R32(c.edi + 0x40u)));  // 0031358B cvtsi2ss xmm0, [edi+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0xCu);  // 00313590 mulss xmm0, [esp+0x0C]
    c.eax = R32(c.edi + 0x3Cu);  // 00313596 mov eax, [edi+0x3C]
    c.ecx = R32(c.edi + 0x44u);  // 00313599 mov ecx, [edi+0x44]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0031359C cvttss2si edx, xmm0
    c.eax = c.edx + c.eax * 1 - 0x1u;  // 003135A0 lea eax, [edx+eax*1-0x01]
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_003135C8;  // 003135A6 jle 0x003135C8
    SetLow8(c.ebx, 0u);  // 003135A8 xor bl, bl
    W32(c.edi + 0x44u, c.eax);  // 003135AA mov [edi+0x44], eax
    CallAt(c, 0x00313360, 0x003135B2);  // 003135AD call 0x00313360
    c.ecx = R32(0x95F8FCu);  // 003135B2 mov ecx, [0x0095F8FC]
    if (R32(c.ecx + 0xCu) != 0x3u) goto loc_003135C8;  // 003135BC jnz 0x003135C8
    CallAt(c, 0x002F1E60, 0x003135C3);  // 003135BE call 0x002F1E60
    CallAt(c, 0x002F1E60, 0x003135C8);  // 003135C3 call 0x002F1E60
loc_003135C8:
    c.edi = Pop(c);  // 003135C8 pop edi
    c.ebx = Pop(c);  // 003135C9 pop ebx
    return Ret(c, 0x4);  // 003135CA ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(0030EA00) { decomp::UI_StickDirectionHeld(ctx); }
DECOMP_FUNC(00313240) { decomp::LoadSicilyMenu_SetProgress(ctx); }
DECOMP_FUNC(003134E0) { decomp::LoadAfricaMenu_SetProgress(ctx); }

// ---- a3 round 9 ----
// Agent 3, round 9: actor, Live, stream, client, server, localization and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n9.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// FE_LoadTheatreBackground (0031FF30): loads the background of a theatre (Africa, Sicily or Europe)
void FE_LoadTheatreBackground(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x84u;  // 0031FF30 sub esp, 0x84
    Push(c, c.ebx);  // 0031FF36 push ebx
    Push(c, c.esi);  // 0031FF37 push esi
    c.esi = c.eax;  // 0031FF38 mov esi, eax
    c.ecx = R32(c.esi + 0x28u);  // 0031FF3A mov ecx, [esi+0x28]
    if (c.ecx != 0) {  // 0031FF3F jz 0x0031FF4E
        c.eax = R32(c.ecx);  // 0031FF41 mov eax, [ecx]
        Push(c, 0x1u);  // 0031FF43 push 0x01
        CallAt(c, R32(c.eax), 0x0031FF47);  // 0031FF45 call [eax]
        W32(c.esi + 0x28u, 0x0u);  // 0031FF47 mov dword ptr [esi+0x28], 0x00
    }
    c.ecx = R32(0x95F5DCu);  // 0031FF4E mov ecx, [0x0095F5DC]
    c.ecx = c.ecx - 1u;  // 0031FF54 dec ecx
    ua = c.ecx; ub = 0x3u;
    W8(0x8D50DDu, uint8_t(0x0u));  // 0031FF58 mov byte ptr [0x008D50DD], 0x00
    c.eax = 0x82D014u;  // 0031FF5F mov eax, 0x82D014
    if (ua > ub) goto loc_0031FF87;  // 0031FF64 jnbe 0x0031FF87
    switch (R32(c.ecx * 4 + 0x3200D8u)) {  // 0031FF66 jmp [ecx*4+0x3200D8]
    case 0x31FF6Du: goto loc_0031FF6D;
    case 0x31FF7Bu: goto loc_0031FF7B;
    case 0x31FF82u: goto loc_0031FF82;
    case 0x31FF74u: goto loc_0031FF74;
    default: return Jump(c, R32(c.ecx * 4 + 0x3200D8u));
    }
loc_0031FF6D:
    c.eax = 0x82D010u;  // 0031FF6D mov eax, 0x82D010
    goto loc_0031FF87;  // 0031FF72 jmp 0x0031FF87
loc_0031FF74:
    c.eax = 0x82D00Cu;  // 0031FF74 mov eax, 0x82D00C
    goto loc_0031FF87;  // 0031FF79 jmp 0x0031FF87
loc_0031FF7B:
    c.eax = 0x82D008u;  // 0031FF7B mov eax, 0x82D008
    goto loc_0031FF87;  // 0031FF80 jmp 0x0031FF87
loc_0031FF82:
    c.eax = 0x82D004u;  // 0031FF82 mov eax, 0x82D004
loc_0031FF87:
    c.ecx = R32(0x8DCE48u);  // 0031FF87 mov ecx, [0x008DCE48]
    if (int32_t(c.ecx) <= 0) goto loc_0031FFC4;  // 0031FF8F jle 0x0031FFC4
    if (int32_t(c.ecx) >= int32_t(0x9u)) goto loc_0031FFC4;  // 0031FF94 jnl 0x0031FFC4
    ua = c.ecx; ub = 0x5u;
    Push(c, c.eax);  // 0031FF99 push eax
    if (int32_t(ua) <= int32_t(ub)) {  // 0031FF9A jnle 0x0031FFB0
        Push(c, 0x82CFD4u);  // 0031FF9C push 0x82CFD4
        CallAt(c, 0x002A93D0, 0x0031FFA6);  // 0031FFA1 call 0x002A93D0
        c.ecx = R32(0x95F6F4u);  // 0031FFA6 mov ecx, [0x0095F6F4]
        Push(c, c.eax);  // 0031FFAC push eax
        Push(c, c.ecx);  // 0031FFAD push ecx
        goto loc_0031FFD6;  // 0031FFAE jmp 0x0031FFD6
    }
    Push(c, 0x82CFBCu);  // 0031FFB0 push 0x82CFBC
    CallAt(c, 0x002A93D0, 0x0031FFBA);  // 0031FFB5 call 0x002A93D0
    c.edx = R32(0x95F6F4u);  // 0031FFBA mov edx, [0x0095F6F4]
    Push(c, c.eax);  // 0031FFC0 push eax
    Push(c, c.edx);  // 0031FFC1 push edx
    goto loc_0031FFD6;  // 0031FFC2 jmp 0x0031FFD6
loc_0031FFC4:
    Push(c, c.eax);  // 0031FFC4 push eax
    Push(c, 0x82CFECu);  // 0031FFC5 push 0x82CFEC
    CallAt(c, 0x002A93D0, 0x0031FFCF);  // 0031FFCA call 0x002A93D0
    Push(c, c.eax);  // 0031FFCF push eax
    c.eax = R32(0x95F6F4u);  // 0031FFD0 mov eax, [0x0095F6F4]
    Push(c, c.eax);  // 0031FFD5 push eax
loc_0031FFD6:
    CallAt(c, 0x000C9D40, 0x0031FFDB);  // 0031FFD6 call 0x000C9D40
    c.ebx = c.eax;  // 0031FFDB mov ebx, eax
    c.esp = c.esp + 0x10u;  // 0031FFDD add esp, 0x10
    if (c.ebx == 0xFFFFFFFFu) goto loc_003200CC;  // 0031FFE3 jz 0x003200CC
    Push(c, c.ebp);  // 0031FFE9 push ebp
    Push(c, c.edi);  // 0031FFEA push edi
    Push(c, c.ebx);  // 0031FFEB push ebx
    CallAt(c, 0x000C9D10, 0x0031FFF1);  // 0031FFEC call 0x000C9D10
    c.edi = c.eax;  // 0031FFF1 mov edi, eax
    Push(c, 0x30000u);  // 0031FFF3 push 0x30000
    c.esi = c.edi + 0x7FFFu;  // 0031FFF8 lea esi, [edi+0x7FFF]
    c.esi = c.esi & 0xFFFF8000u;  // 0031FFFE and esi, 0xFFFF8000
    Push(c, 0x80u);  // 00320004 push 0x80
    Push(c, c.esi);  // 00320009 push esi
    CallAt(c, 0x00093950, 0x0032000F);  // 0032000A call 0x00093950
    Push(c, c.esi);  // 0032000F push esi
    c.ebp = c.eax;  // 00320010 mov ebp, eax
    Push(c, c.ebp);  // 00320012 push ebp
    Push(c, 0x0u);  // 00320013 push 0x00
    Push(c, c.ebx);  // 00320015 push ebx
    CallAt(c, 0x000CAFF0, 0x0032001B);  // 00320016 call 0x000CAFF0
    c.esp = c.esp + 0x20u;  // 0032001B add esp, 0x20
    Push(c, 0x82CFB4u);  // 0032001E push 0x82CFB4
    c.ecx = c.esp + 0x14u;  // 00320023 lea ecx, [esp+0x14]
    CallAt(c, 0x00011060, 0x0032002C);  // 00320027 call 0x00011060
    Push(c, c.edi);  // 0032002C push edi
    Push(c, c.ebp);  // 0032002D push ebp
    c.ecx = c.esp + 0x18u;  // 0032002E lea ecx, [esp+0x18]
    Push(c, 0x0u);  // 00320032 push 0x00
    Push(c, c.ecx);  // 00320034 push ecx
    CallAt(c, 0x000635A0, 0x0032003A);  // 00320035 call 0x000635A0
    c.edx = c.esp + 0x40u;  // 0032003A lea edx, [esp+0x40]
    Push(c, c.edx);  // 0032003E push edx
    c.esi = c.eax;  // 0032003F mov esi, eax
    CallAt(c, 0x0005DDB0, 0x00320046);  // 00320041 call 0x0005DDB0
    Push(c, 0x43F00000u);  // 00320046 push 0x43F00000
    Push(c, 0x44200000u);  // 0032004B push 0x44200000
    Push(c, 0x0u);  // 00320050 push 0x00
    c.eax = c.esp + 0x50u;  // 00320052 lea eax, [esp+0x50]
    Push(c, 0x0u);  // 00320056 push 0x00
    Push(c, c.eax);  // 00320058 push eax
    CallAt(c, 0x0005DED0, 0x0032005E);  // 00320059 call 0x0005DED0
    c.ecx = c.esp + 0x58u;  // 0032005E lea ecx, [esp+0x58]
    Push(c, c.esi);  // 00320062 push esi
    Push(c, c.ecx);  // 00320063 push ecx
    CallAt(c, 0x0005DE20, 0x00320069);  // 00320064 call 0x0005DE20
    c.edx = c.esp + 0x60u;  // 00320069 lea edx, [esp+0x60]
    Push(c, 0x43960000u);  // 0032006D push 0x43960000
    Push(c, c.edx);  // 00320072 push edx
    CallAt(c, 0x0005DF20, 0x00320078);  // 00320073 call 0x0005DF20
    c.esp = c.esp + 0x38u;  // 00320078 add esp, 0x38
    c.edi = 0x2u;  // 0032007B mov edi, 0x02
loc_00320080:
    CallAt(c, 0x00064660, 0x00320085);  // 00320080 call 0x00064660
    CallAt(c, 0x00064690, 0x0032008A);  // 00320085 call 0x00064690
    Push(c, 0xF3u);  // 0032008A push 0xF3
    CallAt(c, 0x0005E430, 0x00320094);  // 0032008F call 0x0005E430
    Push(c, 0x0u);  // 00320094 push 0x00
    CallAt(c, 0x0005E490, 0x0032009B);  // 00320096 call 0x0005E490
    c.eax = c.esp + 0x38u;  // 0032009B lea eax, [esp+0x38]
    Push(c, c.eax);  // 0032009F push eax
    CallAt(c, 0x0005E270, 0x003200A5);  // 003200A0 call 0x0005E270
    c.esp = c.esp + 0xCu;  // 003200A5 add esp, 0x0C
    CallAt(c, 0x00064EC0, 0x003200AD);  // 003200A8 call 0x00064EC0
    c.edi = c.edi - 1u;  // 003200AD dec edi
    if (c.edi != 0) goto loc_00320080;  // 003200AE jnz 0x00320080
    CallAt(c, 0x00064660, 0x003200B5);  // 003200B0 call 0x00064660
    Push(c, c.esi);  // 003200B5 push esi
    CallAt(c, 0x00063630, 0x003200BB);  // 003200B6 call 0x00063630
    Push(c, c.ebx);  // 003200BB push ebx
    CallAt(c, 0x000CAC90, 0x003200C1);  // 003200BC call 0x000CAC90
    Push(c, c.ebp);  // 003200C1 push ebp
    CallAt(c, 0x000939B0, 0x003200C7);  // 003200C2 call 0x000939B0
    c.esp = c.esp + 0xCu;  // 003200C7 add esp, 0x0C
    c.edi = Pop(c);  // 003200CA pop edi
    c.ebp = Pop(c);  // 003200CB pop ebp
loc_003200CC:
    c.esi = Pop(c);  // 003200CC pop esi
    c.ebx = Pop(c);  // 003200CD pop ebx
    c.esp = c.esp + 0x84u;  // 003200CE add esp, 0x84
    return Ret(c);  // 003200D4 ret
}
}  // namespace decomp

DECOMP_FUNC(0031FF30) { decomp::FE_LoadTheatreBackground(ctx); }

// ---- a3 round 10 ----
// Agent 3, round 10: actor, vehicle, mover, cgame, file system, stream, input and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n10.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// UIScreenMgr_OnButtonDown (0030EC70): passes a button press to the active screen
void UIScreenMgr_OnButtonDown(X86Context& c) {
    Push(c, c.esi);  // 0030EC70 push esi
    c.esi = c.ecx;  // 0030EC71 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0030EC73 mov eax, [esi+0x0C]
    if (int32_t(c.eax) < 0) goto loc_0030EE1C;  // 0030EC78 jl 0x0030EE1C
    c.ecx = R32(c.esi + 0x4u);  // 0030EC7E mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0030EC81 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 0030EC84 mov edx, [ecx]
    Push(c, c.ebx);  // 0030EC86 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0030EC87 mov ebx, [esp+0x0C]
    Push(c, c.edi);  // 0030EC8B push edi
    c.edi = R32(c.esp + 0x14u);  // 0030EC8C mov edi, [esp+0x14]
    Push(c, c.ebx);  // 0030EC90 push ebx
    Push(c, c.edi);  // 0030EC91 push edi
    CallAt(c, R32(c.edx + 0x80u), 0x0030EC98);  // 0030EC92 call [edx+0x80]
    if (int32_t(c.ebx) > int32_t(0x80u)) goto loc_0030ED6C;  // 0030EC9E jnle 0x0030ED6C
    if (c.ebx == 0x80u) goto loc_0030ED57;  // 0030ECA4 jz 0x0030ED57
    c.eax = c.ebx - 0x1u;  // 0030ECAA lea eax, [ebx-0x01]
    if (c.eax > 0x3Fu) goto loc_0030EE1A;  // 0030ECB0 jnbe 0x0030EE1A
    c.eax = uint32_t(R8(c.eax + 0x30EE40u));  // 0030ECB6 movzx eax, byte ptr [eax+0x30EE40]
    switch (R32(c.eax * 4 + 0x30EE20u)) {  // 0030ECBD jmp [eax*4+0x30EE20]
    case 0x30ECC4u: goto loc_0030ECC4;
    case 0x30ECD9u: goto loc_0030ECD9;
    case 0x30ECEEu: goto loc_0030ECEE;
    case 0x30ED03u: goto loc_0030ED03;
    case 0x30ED18u: goto loc_0030ED18;
    case 0x30ED2Du: goto loc_0030ED2D;
    case 0x30ED42u: goto loc_0030ED42;
    case 0x30EE1Au: goto loc_0030EE1A;
    default: return Jump(c, R32(c.eax * 4 + 0x30EE20u));
    }
loc_0030ECC4:
    c.ecx = R32(c.esi + 0xCu);  // 0030ECC4 mov ecx, [esi+0x0C]
    c.edx = R32(c.esi + 0x4u);  // 0030ECC7 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0030ECCA mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 0030ECCD mov eax, [ecx]
    Push(c, c.edi);  // 0030ECCF push edi
    CallAt(c, R32(c.eax + 0x48u), 0x0030ECD3);  // 0030ECD0 call [eax+0x48]
    c.edi = Pop(c);  // 0030ECD3 pop edi
    c.ebx = Pop(c);  // 0030ECD4 pop ebx
    c.esi = Pop(c);  // 0030ECD5 pop esi
    return Ret(c, 0x8);  // 0030ECD6 ret 0x08
loc_0030ECD9:
    c.ecx = R32(c.esi + 0xCu);  // 0030ECD9 mov ecx, [esi+0x0C]
    c.edx = R32(c.esi + 0x4u);  // 0030ECDC mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0030ECDF mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 0030ECE2 mov eax, [ecx]
    Push(c, c.edi);  // 0030ECE4 push edi
    CallAt(c, R32(c.eax + 0x4Cu), 0x0030ECE8);  // 0030ECE5 call [eax+0x4C]
    c.edi = Pop(c);  // 0030ECE8 pop edi
    c.ebx = Pop(c);  // 0030ECE9 pop ebx
    c.esi = Pop(c);  // 0030ECEA pop esi
    return Ret(c, 0x8);  // 0030ECEB ret 0x08
loc_0030ECEE:
    c.ecx = R32(c.esi + 0xCu);  // 0030ECEE mov ecx, [esi+0x0C]
    c.edx = R32(c.esi + 0x4u);  // 0030ECF1 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0030ECF4 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 0030ECF7 mov eax, [ecx]
    Push(c, c.edi);  // 0030ECF9 push edi
    CallAt(c, R32(c.eax + 0x50u), 0x0030ECFD);  // 0030ECFA call [eax+0x50]
    c.edi = Pop(c);  // 0030ECFD pop edi
    c.ebx = Pop(c);  // 0030ECFE pop ebx
    c.esi = Pop(c);  // 0030ECFF pop esi
    return Ret(c, 0x8);  // 0030ED00 ret 0x08
loc_0030ED03:
    c.ecx = R32(c.esi + 0xCu);  // 0030ED03 mov ecx, [esi+0x0C]
    c.edx = R32(c.esi + 0x4u);  // 0030ED06 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0030ED09 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 0030ED0C mov eax, [ecx]
    Push(c, c.edi);  // 0030ED0E push edi
    CallAt(c, R32(c.eax + 0x54u), 0x0030ED12);  // 0030ED0F call [eax+0x54]
    c.edi = Pop(c);  // 0030ED12 pop edi
    c.ebx = Pop(c);  // 0030ED13 pop ebx
    c.esi = Pop(c);  // 0030ED14 pop esi
    return Ret(c, 0x8);  // 0030ED15 ret 0x08
loc_0030ED18:
    c.ecx = R32(c.esi + 0xCu);  // 0030ED18 mov ecx, [esi+0x0C]
    c.edx = R32(c.esi + 0x4u);  // 0030ED1B mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0030ED1E mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 0030ED21 mov eax, [ecx]
    Push(c, c.edi);  // 0030ED23 push edi
    CallAt(c, R32(c.eax + 0x58u), 0x0030ED27);  // 0030ED24 call [eax+0x58]
    c.edi = Pop(c);  // 0030ED27 pop edi
    c.ebx = Pop(c);  // 0030ED28 pop ebx
    c.esi = Pop(c);  // 0030ED29 pop esi
    return Ret(c, 0x8);  // 0030ED2A ret 0x08
loc_0030ED2D:
    c.ecx = R32(c.esi + 0xCu);  // 0030ED2D mov ecx, [esi+0x0C]
    c.edx = R32(c.esi + 0x4u);  // 0030ED30 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0030ED33 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 0030ED36 mov eax, [ecx]
    Push(c, c.edi);  // 0030ED38 push edi
    CallAt(c, R32(c.eax + 0x5Cu), 0x0030ED3C);  // 0030ED39 call [eax+0x5C]
    c.edi = Pop(c);  // 0030ED3C pop edi
    c.ebx = Pop(c);  // 0030ED3D pop ebx
    c.esi = Pop(c);  // 0030ED3E pop esi
    return Ret(c, 0x8);  // 0030ED3F ret 0x08
loc_0030ED42:
    c.ecx = R32(c.esi + 0xCu);  // 0030ED42 mov ecx, [esi+0x0C]
    c.edx = R32(c.esi + 0x4u);  // 0030ED45 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0030ED48 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 0030ED4B mov eax, [ecx]
    Push(c, c.edi);  // 0030ED4D push edi
    CallAt(c, R32(c.eax + 0x60u), 0x0030ED51);  // 0030ED4E call [eax+0x60]
    c.edi = Pop(c);  // 0030ED51 pop edi
    c.ebx = Pop(c);  // 0030ED52 pop ebx
    c.esi = Pop(c);  // 0030ED53 pop esi
    return Ret(c, 0x8);  // 0030ED54 ret 0x08
loc_0030ED57:
    c.ecx = R32(c.esi + 0xCu);  // 0030ED57 mov ecx, [esi+0x0C]
    c.edx = R32(c.esi + 0x4u);  // 0030ED5A mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0030ED5D mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 0030ED60 mov eax, [ecx]
    Push(c, c.edi);  // 0030ED62 push edi
    CallAt(c, R32(c.eax + 0x64u), 0x0030ED66);  // 0030ED63 call [eax+0x64]
    c.edi = Pop(c);  // 0030ED66 pop edi
    c.ebx = Pop(c);  // 0030ED67 pop ebx
    c.esi = Pop(c);  // 0030ED68 pop esi
    return Ret(c, 0x8);  // 0030ED69 ret 0x08
loc_0030ED6C:
    if (int32_t(c.ebx) <= int32_t(0x800u)) {  // 0030ED72 jnle 0x0030EDE6
        if (c.ebx != 0x800u) {  // 0030ED74 jz 0x0030EDD1
            if (c.ebx != 0x100u) {  // 0030ED7C jz 0x0030EDBC
                if (c.ebx != 0x200u) {  // 0030ED84 jz 0x0030EDA7
                    if (c.ebx != 0x400u) goto loc_0030EE1A;  // 0030ED8C jnz 0x0030EE1A
                    c.ecx = R32(c.esi + 0xCu);  // 0030ED92 mov ecx, [esi+0x0C]
                    c.edx = R32(c.esi + 0x4u);  // 0030ED95 mov edx, [esi+0x04]
                    c.ecx = R32(c.edx + c.ecx * 4);  // 0030ED98 mov ecx, [edx+ecx*4]
                    c.eax = R32(c.ecx);  // 0030ED9B mov eax, [ecx]
                    Push(c, c.edi);  // 0030ED9D push edi
                    CallAt(c, R32(c.eax + 0x70u), 0x0030EDA1);  // 0030ED9E call [eax+0x70]
                    c.edi = Pop(c);  // 0030EDA1 pop edi
                    c.ebx = Pop(c);  // 0030EDA2 pop ebx
                    c.esi = Pop(c);  // 0030EDA3 pop esi
                    return Ret(c, 0x8);  // 0030EDA4 ret 0x08
                }
                c.ecx = R32(c.esi + 0xCu);  // 0030EDA7 mov ecx, [esi+0x0C]
                c.edx = R32(c.esi + 0x4u);  // 0030EDAA mov edx, [esi+0x04]
                c.ecx = R32(c.edx + c.ecx * 4);  // 0030EDAD mov ecx, [edx+ecx*4]
                c.eax = R32(c.ecx);  // 0030EDB0 mov eax, [ecx]
                Push(c, c.edi);  // 0030EDB2 push edi
                CallAt(c, R32(c.eax + 0x6Cu), 0x0030EDB6);  // 0030EDB3 call [eax+0x6C]
                c.edi = Pop(c);  // 0030EDB6 pop edi
                c.ebx = Pop(c);  // 0030EDB7 pop ebx
                c.esi = Pop(c);  // 0030EDB8 pop esi
                return Ret(c, 0x8);  // 0030EDB9 ret 0x08
            }
            c.ecx = R32(c.esi + 0xCu);  // 0030EDBC mov ecx, [esi+0x0C]
            c.edx = R32(c.esi + 0x4u);  // 0030EDBF mov edx, [esi+0x04]
            c.ecx = R32(c.edx + c.ecx * 4);  // 0030EDC2 mov ecx, [edx+ecx*4]
            c.eax = R32(c.ecx);  // 0030EDC5 mov eax, [ecx]
            Push(c, c.edi);  // 0030EDC7 push edi
            CallAt(c, R32(c.eax + 0x68u), 0x0030EDCB);  // 0030EDC8 call [eax+0x68]
            c.edi = Pop(c);  // 0030EDCB pop edi
            c.ebx = Pop(c);  // 0030EDCC pop ebx
            c.esi = Pop(c);  // 0030EDCD pop esi
            return Ret(c, 0x8);  // 0030EDCE ret 0x08
        }
        c.ecx = R32(c.esi + 0xCu);  // 0030EDD1 mov ecx, [esi+0x0C]
        c.edx = R32(c.esi + 0x4u);  // 0030EDD4 mov edx, [esi+0x04]
        c.ecx = R32(c.edx + c.ecx * 4);  // 0030EDD7 mov ecx, [edx+ecx*4]
        c.eax = R32(c.ecx);  // 0030EDDA mov eax, [ecx]
        Push(c, c.edi);  // 0030EDDC push edi
        CallAt(c, R32(c.eax + 0x74u), 0x0030EDE0);  // 0030EDDD call [eax+0x74]
        c.edi = Pop(c);  // 0030EDE0 pop edi
        c.ebx = Pop(c);  // 0030EDE1 pop ebx
        c.esi = Pop(c);  // 0030EDE2 pop esi
        return Ret(c, 0x8);  // 0030EDE3 ret 0x08
    }
    if (c.ebx != 0x1000u) {  // 0030EDEC jz 0x0030EE0B
        if (c.ebx != 0x2000u) goto loc_0030EE1A;  // 0030EDF4 jnz 0x0030EE1A
        c.ecx = R32(c.esi + 0xCu);  // 0030EDF6 mov ecx, [esi+0x0C]
        c.edx = R32(c.esi + 0x4u);  // 0030EDF9 mov edx, [esi+0x04]
        c.ecx = R32(c.edx + c.ecx * 4);  // 0030EDFC mov ecx, [edx+ecx*4]
        c.eax = R32(c.ecx);  // 0030EDFF mov eax, [ecx]
        Push(c, c.edi);  // 0030EE01 push edi
        CallAt(c, R32(c.eax + 0x7Cu), 0x0030EE05);  // 0030EE02 call [eax+0x7C]
        c.edi = Pop(c);  // 0030EE05 pop edi
        c.ebx = Pop(c);  // 0030EE06 pop ebx
        c.esi = Pop(c);  // 0030EE07 pop esi
        return Ret(c, 0x8);  // 0030EE08 ret 0x08
    }
    c.ecx = R32(c.esi + 0xCu);  // 0030EE0B mov ecx, [esi+0x0C]
    c.edx = R32(c.esi + 0x4u);  // 0030EE0E mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0030EE11 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 0030EE14 mov eax, [ecx]
    Push(c, c.edi);  // 0030EE16 push edi
    CallAt(c, R32(c.eax + 0x78u), 0x0030EE1A);  // 0030EE17 call [eax+0x78]
loc_0030EE1A:
    c.edi = Pop(c);  // 0030EE1A pop edi
    c.ebx = Pop(c);  // 0030EE1B pop ebx
loc_0030EE1C:
    c.esi = Pop(c);  // 0030EE1C pop esi
    return Ret(c, 0x8);  // 0030EE1D ret 0x08
}
}  // namespace decomp

DECOMP_FUNC(0030EC70) { decomp::UIScreenMgr_OnButtonDown(ctx); }
