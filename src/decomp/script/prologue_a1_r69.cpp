// script / PROLOGUE mission section, agent 1 round 69: prologue level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_prologue_RedshirtCallLines (00421CE0): the texts PRO_ADDL03_RED_Sargethis, PRO_ADDL02_RED_Sargeover, PRO_ADDL01_RED_Sargecome, GEN_ING_CUNNINGHAM_01, GEN_ING_CUNNINGHAM_02, GEN_ING_CUNNINGHAM_03, GEN_ING_CUNNINGHAM_04, GEN_ING_CUNNINGHAM_05, GEN_ING_CUNNINGHAM_06, GEN_ING_GOMEZ_01, GEN_ING_GOMEZ_02, GEN_ING_GOMEZ_03, GEN_ING_GOMEZ_04, GEN_ING_GOMEZ_05, GEN_ING_GOMEZ_06, GEN_ING_JPSTEW_01, GEN_ING_JPSTEW_02, GEN_ING_JPSTEW_03, GEN_ING_JPSTEW_04, GEN_ING_JPSTEW_05, GEN_ING_JPSTEW_06, GEN_ING_MENVILLE_01, GEN_ING_MENVILLE_02, GEN_ING_MENVILLE_03, GEN_ING_MENVILLE_04, GEN_ING_MENVILLE_05, GEN_ING_MENVILLE_06, GEN_ING_NORTH_01, GEN_ING_NORTH_02, GEN_ING_NORTH_03, GEN_ING_NORTH_04, GEN_ING_NORTH_05, GEN_ING_NORTH_06, GEN_ING_RMCALL_01, GEN_ING_RMCALL_02, GEN_ING_RMCALL_03, GEN_ING_RMCALL_04, GEN_ING_RMCALL_06, GEN_ING_TATASCIORE_01, GEN_ING_TATASCIORE_02, GEN_ING_TATASCIORE_03, GEN_ING_TATASCIORE_04, GEN_ING_TATASCIORE_06, GEN_ING_YURI_01, GEN_ING_YURI_02, GEN_ING_YURI_03, GEN_ING_YURI_04, GEN_ING_YURI_05, GEN_ING_YURI_06; calls ScriptString_FromText, BroLvl_prologue_RandomManDownMedicLine, ScriptString_Copy; the script interface's 0x92222C
void BroLvl_prologue_RedshirtCallLines(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00421CE0 push ecx
    c.ecx = R32(0x922EC0u);  // 00421CE1 mov ecx, [0x00922EC0]
    c.edx = R32(c.esp + 0x14u);  // 00421CE7 mov edx, [esp+0x14]
    Push(c, c.esi);  // 00421CED push esi
    c.esi = R32(c.esp + 0x14u);  // 00421CEE mov esi, [esp+0x14]
    c.eax = c.ecx;  // 00421CF2 mov eax, ecx
    if (c.edx != c.ecx) c.eax = c.edx;  // 00421CF4 cmovnz eax, edx (flags of 00421CEB cmp edx, ecx)
    ua = c.esi; ub = 0xF90D48F4u;
    W32(c.esp + 0x4u, 0x0u);  // 00421CFD mov dword ptr [esp+0x04], 0x00
    if (ua == ub) {  // 00421D05 jnz 0x00421D64
        if (c.edx == c.ecx) {  // 00421D09 jnz 0x00421D16
            Push(c, 0x3u);  // 00421D0B push 0x03
            CallAt(c, R32(0x92222Cu), 0x00421D13);  // 00421D0D call [0x0092222C]
            c.esp = c.esp + 0x4u;  // 00421D13 add esp, 0x04
        }
        ua = c.eax; ub = 0x0u;
        c.eax = c.eax - 0x0u;  // 00421D16 sub eax, 0x00
        if (ua != ub) {  // 00421D19 jz 0x00421D4F
            c.eax = c.eax - 1u;  // 00421D1B dec eax
            if (c.eax != 0) {  // 00421D1C jz 0x00421D3A
                c.eax = c.eax - 1u;  // 00421D1E dec eax
                if (c.eax != 0) goto loc_0042217D;  // 00421D1F jnz 0x0042217D
                c.esi = R32(c.esp + 0xCu);  // 00421D25 mov esi, [esp+0x0C]
                Push(c, 0x7F5620u);  // 00421D29 push 0x7F5620
                c.ecx = c.esi;  // 00421D2E mov ecx, esi
                CallAt(c, 0x0011EB50, 0x00421D35);  // 00421D30 call 0x0011EB50
                c.eax = c.esi;  // 00421D35 mov eax, esi
                c.esi = Pop(c);  // 00421D37 pop esi
                c.ecx = Pop(c);  // 00421D38 pop ecx
                return Ret(c);  // 00421D39 ret
            }
            c.esi = R32(c.esp + 0xCu);  // 00421D3A mov esi, [esp+0x0C]
            Push(c, 0x7F5604u);  // 00421D3E push 0x7F5604
            c.ecx = c.esi;  // 00421D43 mov ecx, esi
            CallAt(c, 0x0011EB50, 0x00421D4A);  // 00421D45 call 0x0011EB50
            c.eax = c.esi;  // 00421D4A mov eax, esi
            c.esi = Pop(c);  // 00421D4C pop esi
            c.ecx = Pop(c);  // 00421D4D pop ecx
            return Ret(c);  // 00421D4E ret
        }
        c.esi = R32(c.esp + 0xCu);  // 00421D4F mov esi, [esp+0x0C]
        Push(c, 0x7F55E8u);  // 00421D53 push 0x7F55E8
        c.ecx = c.esi;  // 00421D58 mov ecx, esi
        CallAt(c, 0x0011EB50, 0x00421D5F);  // 00421D5A call 0x0011EB50
        c.eax = c.esi;  // 00421D5F mov eax, esi
        c.esi = Pop(c);  // 00421D61 pop esi
        c.ecx = Pop(c);  // 00421D62 pop ecx
        return Ret(c);  // 00421D63 ret
    }
    if (c.esi != 0x226688FCu) goto loc_00422156;  // 00421D6A jnz 0x00422156
    if (c.edx == c.ecx) {  // 00421D72 jnz 0x00421D7F
        Push(c, 0x2Fu);  // 00421D74 push 0x2F
        CallAt(c, R32(0x92222Cu), 0x00421D7C);  // 00421D76 call [0x0092222C]
        c.esp = c.esp + 0x4u;  // 00421D7C add esp, 0x04
    }
    c.eax = c.eax - 1u;  // 00421D7F dec eax
    if (c.eax > 0x2Du) goto loc_0042217D;  // 00421D83 jnbe 0x0042217D
    switch (R32(c.eax * 4 + 0x422194u)) {  // 00421D89 jmp [eax*4+0x422194]
    case 0x421D90u: goto loc_00421D90;
    case 0x421DA5u: goto loc_00421DA5;
    case 0x421DBAu: goto loc_00421DBA;
    case 0x421DCFu: goto loc_00421DCF;
    case 0x421DE4u: goto loc_00421DE4;
    case 0x421DF9u: goto loc_00421DF9;
    case 0x421E0Eu: goto loc_00421E0E;
    case 0x421E23u: goto loc_00421E23;
    case 0x421E38u: goto loc_00421E38;
    case 0x421E4Du: goto loc_00421E4D;
    case 0x421E62u: goto loc_00421E62;
    case 0x421E77u: goto loc_00421E77;
    case 0x421E8Cu: goto loc_00421E8C;
    case 0x421EA1u: goto loc_00421EA1;
    case 0x421EB6u: goto loc_00421EB6;
    case 0x421ECBu: goto loc_00421ECB;
    case 0x421EE0u: goto loc_00421EE0;
    case 0x421EF5u: goto loc_00421EF5;
    case 0x421F0Au: goto loc_00421F0A;
    case 0x421F1Fu: goto loc_00421F1F;
    case 0x421F34u: goto loc_00421F34;
    case 0x421F49u: goto loc_00421F49;
    case 0x421F5Eu: goto loc_00421F5E;
    case 0x421F73u: goto loc_00421F73;
    case 0x421F88u: goto loc_00421F88;
    case 0x421F9Du: goto loc_00421F9D;
    case 0x421FB2u: goto loc_00421FB2;
    case 0x421FC7u: goto loc_00421FC7;
    case 0x421FDCu: goto loc_00421FDC;
    case 0x421FF1u: goto loc_00421FF1;
    case 0x422006u: goto loc_00422006;
    case 0x42201Bu: goto loc_0042201B;
    case 0x422030u: goto loc_00422030;
    case 0x422045u: goto loc_00422045;
    case 0x42205Au: goto loc_0042205A;
    case 0x42206Fu: goto loc_0042206F;
    case 0x422084u: goto loc_00422084;
    case 0x422099u: goto loc_00422099;
    case 0x4220AEu: goto loc_004220AE;
    case 0x4220C3u: goto loc_004220C3;
    case 0x4220D8u: goto loc_004220D8;
    case 0x4220EDu: goto loc_004220ED;
    case 0x422102u: goto loc_00422102;
    case 0x422117u: goto loc_00422117;
    case 0x42212Cu: goto loc_0042212C;
    case 0x422141u: goto loc_00422141;
    default: return Jump(c, R32(c.eax * 4 + 0x422194u));
    }
loc_00421D90:
    c.esi = R32(c.esp + 0xCu);  // 00421D90 mov esi, [esp+0x0C]
    Push(c, 0x7F55D0u);  // 00421D94 push 0x7F55D0
    c.ecx = c.esi;  // 00421D99 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421DA0);  // 00421D9B call 0x0011EB50
    c.eax = c.esi;  // 00421DA0 mov eax, esi
    c.esi = Pop(c);  // 00421DA2 pop esi
    c.ecx = Pop(c);  // 00421DA3 pop ecx
    return Ret(c);  // 00421DA4 ret
loc_00421DA5:
    c.esi = R32(c.esp + 0xCu);  // 00421DA5 mov esi, [esp+0x0C]
    Push(c, 0x7F55B8u);  // 00421DA9 push 0x7F55B8
    c.ecx = c.esi;  // 00421DAE mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421DB5);  // 00421DB0 call 0x0011EB50
    c.eax = c.esi;  // 00421DB5 mov eax, esi
    c.esi = Pop(c);  // 00421DB7 pop esi
    c.ecx = Pop(c);  // 00421DB8 pop ecx
    return Ret(c);  // 00421DB9 ret
loc_00421DBA:
    c.esi = R32(c.esp + 0xCu);  // 00421DBA mov esi, [esp+0x0C]
    Push(c, 0x7F55A0u);  // 00421DBE push 0x7F55A0
    c.ecx = c.esi;  // 00421DC3 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421DCA);  // 00421DC5 call 0x0011EB50
    c.eax = c.esi;  // 00421DCA mov eax, esi
    c.esi = Pop(c);  // 00421DCC pop esi
    c.ecx = Pop(c);  // 00421DCD pop ecx
    return Ret(c);  // 00421DCE ret
loc_00421DCF:
    c.esi = R32(c.esp + 0xCu);  // 00421DCF mov esi, [esp+0x0C]
    Push(c, 0x7F5588u);  // 00421DD3 push 0x7F5588
    c.ecx = c.esi;  // 00421DD8 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421DDF);  // 00421DDA call 0x0011EB50
    c.eax = c.esi;  // 00421DDF mov eax, esi
    c.esi = Pop(c);  // 00421DE1 pop esi
    c.ecx = Pop(c);  // 00421DE2 pop ecx
    return Ret(c);  // 00421DE3 ret
loc_00421DE4:
    c.esi = R32(c.esp + 0xCu);  // 00421DE4 mov esi, [esp+0x0C]
    Push(c, 0x7F5570u);  // 00421DE8 push 0x7F5570
    c.ecx = c.esi;  // 00421DED mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421DF4);  // 00421DEF call 0x0011EB50
    c.eax = c.esi;  // 00421DF4 mov eax, esi
    c.esi = Pop(c);  // 00421DF6 pop esi
    c.ecx = Pop(c);  // 00421DF7 pop ecx
    return Ret(c);  // 00421DF8 ret
loc_00421DF9:
    c.esi = R32(c.esp + 0xCu);  // 00421DF9 mov esi, [esp+0x0C]
    Push(c, 0x7F5558u);  // 00421DFD push 0x7F5558
    c.ecx = c.esi;  // 00421E02 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421E09);  // 00421E04 call 0x0011EB50
    c.eax = c.esi;  // 00421E09 mov eax, esi
    c.esi = Pop(c);  // 00421E0B pop esi
    c.ecx = Pop(c);  // 00421E0C pop ecx
    return Ret(c);  // 00421E0D ret
loc_00421E0E:
    c.esi = R32(c.esp + 0xCu);  // 00421E0E mov esi, [esp+0x0C]
    Push(c, 0x7F5544u);  // 00421E12 push 0x7F5544
    c.ecx = c.esi;  // 00421E17 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421E1E);  // 00421E19 call 0x0011EB50
    c.eax = c.esi;  // 00421E1E mov eax, esi
    c.esi = Pop(c);  // 00421E20 pop esi
    c.ecx = Pop(c);  // 00421E21 pop ecx
    return Ret(c);  // 00421E22 ret
loc_00421E23:
    c.esi = R32(c.esp + 0xCu);  // 00421E23 mov esi, [esp+0x0C]
    Push(c, 0x7F5530u);  // 00421E27 push 0x7F5530
    c.ecx = c.esi;  // 00421E2C mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421E33);  // 00421E2E call 0x0011EB50
    c.eax = c.esi;  // 00421E33 mov eax, esi
    c.esi = Pop(c);  // 00421E35 pop esi
    c.ecx = Pop(c);  // 00421E36 pop ecx
    return Ret(c);  // 00421E37 ret
loc_00421E38:
    c.esi = R32(c.esp + 0xCu);  // 00421E38 mov esi, [esp+0x0C]
    Push(c, 0x7F551Cu);  // 00421E3C push 0x7F551C
    c.ecx = c.esi;  // 00421E41 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421E48);  // 00421E43 call 0x0011EB50
    c.eax = c.esi;  // 00421E48 mov eax, esi
    c.esi = Pop(c);  // 00421E4A pop esi
    c.ecx = Pop(c);  // 00421E4B pop ecx
    return Ret(c);  // 00421E4C ret
loc_00421E4D:
    c.esi = R32(c.esp + 0xCu);  // 00421E4D mov esi, [esp+0x0C]
    Push(c, 0x7F5508u);  // 00421E51 push 0x7F5508
    c.ecx = c.esi;  // 00421E56 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421E5D);  // 00421E58 call 0x0011EB50
    c.eax = c.esi;  // 00421E5D mov eax, esi
    c.esi = Pop(c);  // 00421E5F pop esi
    c.ecx = Pop(c);  // 00421E60 pop ecx
    return Ret(c);  // 00421E61 ret
loc_00421E62:
    c.esi = R32(c.esp + 0xCu);  // 00421E62 mov esi, [esp+0x0C]
    Push(c, 0x7F54F4u);  // 00421E66 push 0x7F54F4
    c.ecx = c.esi;  // 00421E6B mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421E72);  // 00421E6D call 0x0011EB50
    c.eax = c.esi;  // 00421E72 mov eax, esi
    c.esi = Pop(c);  // 00421E74 pop esi
    c.ecx = Pop(c);  // 00421E75 pop ecx
    return Ret(c);  // 00421E76 ret
loc_00421E77:
    c.esi = R32(c.esp + 0xCu);  // 00421E77 mov esi, [esp+0x0C]
    Push(c, 0x7F54E0u);  // 00421E7B push 0x7F54E0
    c.ecx = c.esi;  // 00421E80 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421E87);  // 00421E82 call 0x0011EB50
    c.eax = c.esi;  // 00421E87 mov eax, esi
    c.esi = Pop(c);  // 00421E89 pop esi
    c.ecx = Pop(c);  // 00421E8A pop ecx
    return Ret(c);  // 00421E8B ret
loc_00421E8C:
    c.esi = R32(c.esp + 0xCu);  // 00421E8C mov esi, [esp+0x0C]
    Push(c, 0x7F54CCu);  // 00421E90 push 0x7F54CC
    c.ecx = c.esi;  // 00421E95 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421E9C);  // 00421E97 call 0x0011EB50
    c.eax = c.esi;  // 00421E9C mov eax, esi
    c.esi = Pop(c);  // 00421E9E pop esi
    c.ecx = Pop(c);  // 00421E9F pop ecx
    return Ret(c);  // 00421EA0 ret
loc_00421EA1:
    c.esi = R32(c.esp + 0xCu);  // 00421EA1 mov esi, [esp+0x0C]
    Push(c, 0x7F54B8u);  // 00421EA5 push 0x7F54B8
    c.ecx = c.esi;  // 00421EAA mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421EB1);  // 00421EAC call 0x0011EB50
    c.eax = c.esi;  // 00421EB1 mov eax, esi
    c.esi = Pop(c);  // 00421EB3 pop esi
    c.ecx = Pop(c);  // 00421EB4 pop ecx
    return Ret(c);  // 00421EB5 ret
loc_00421EB6:
    c.esi = R32(c.esp + 0xCu);  // 00421EB6 mov esi, [esp+0x0C]
    Push(c, 0x7F54A4u);  // 00421EBA push 0x7F54A4
    c.ecx = c.esi;  // 00421EBF mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421EC6);  // 00421EC1 call 0x0011EB50
    c.eax = c.esi;  // 00421EC6 mov eax, esi
    c.esi = Pop(c);  // 00421EC8 pop esi
    c.ecx = Pop(c);  // 00421EC9 pop ecx
    return Ret(c);  // 00421ECA ret
loc_00421ECB:
    c.esi = R32(c.esp + 0xCu);  // 00421ECB mov esi, [esp+0x0C]
    Push(c, 0x7F5490u);  // 00421ECF push 0x7F5490
    c.ecx = c.esi;  // 00421ED4 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421EDB);  // 00421ED6 call 0x0011EB50
    c.eax = c.esi;  // 00421EDB mov eax, esi
    c.esi = Pop(c);  // 00421EDD pop esi
    c.ecx = Pop(c);  // 00421EDE pop ecx
    return Ret(c);  // 00421EDF ret
loc_00421EE0:
    c.esi = R32(c.esp + 0xCu);  // 00421EE0 mov esi, [esp+0x0C]
    Push(c, 0x7F547Cu);  // 00421EE4 push 0x7F547C
    c.ecx = c.esi;  // 00421EE9 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421EF0);  // 00421EEB call 0x0011EB50
    c.eax = c.esi;  // 00421EF0 mov eax, esi
    c.esi = Pop(c);  // 00421EF2 pop esi
    c.ecx = Pop(c);  // 00421EF3 pop ecx
    return Ret(c);  // 00421EF4 ret
loc_00421EF5:
    c.esi = R32(c.esp + 0xCu);  // 00421EF5 mov esi, [esp+0x0C]
    Push(c, 0x7F5468u);  // 00421EF9 push 0x7F5468
    c.ecx = c.esi;  // 00421EFE mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421F05);  // 00421F00 call 0x0011EB50
    c.eax = c.esi;  // 00421F05 mov eax, esi
    c.esi = Pop(c);  // 00421F07 pop esi
    c.ecx = Pop(c);  // 00421F08 pop ecx
    return Ret(c);  // 00421F09 ret
loc_00421F0A:
    c.esi = R32(c.esp + 0xCu);  // 00421F0A mov esi, [esp+0x0C]
    Push(c, 0x7F5454u);  // 00421F0E push 0x7F5454
    c.ecx = c.esi;  // 00421F13 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421F1A);  // 00421F15 call 0x0011EB50
    c.eax = c.esi;  // 00421F1A mov eax, esi
    c.esi = Pop(c);  // 00421F1C pop esi
    c.ecx = Pop(c);  // 00421F1D pop ecx
    return Ret(c);  // 00421F1E ret
loc_00421F1F:
    c.esi = R32(c.esp + 0xCu);  // 00421F1F mov esi, [esp+0x0C]
    Push(c, 0x7F5440u);  // 00421F23 push 0x7F5440
    c.ecx = c.esi;  // 00421F28 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421F2F);  // 00421F2A call 0x0011EB50
    c.eax = c.esi;  // 00421F2F mov eax, esi
    c.esi = Pop(c);  // 00421F31 pop esi
    c.ecx = Pop(c);  // 00421F32 pop ecx
    return Ret(c);  // 00421F33 ret
loc_00421F34:
    c.esi = R32(c.esp + 0xCu);  // 00421F34 mov esi, [esp+0x0C]
    Push(c, 0x7F542Cu);  // 00421F38 push 0x7F542C
    c.ecx = c.esi;  // 00421F3D mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421F44);  // 00421F3F call 0x0011EB50
    c.eax = c.esi;  // 00421F44 mov eax, esi
    c.esi = Pop(c);  // 00421F46 pop esi
    c.ecx = Pop(c);  // 00421F47 pop ecx
    return Ret(c);  // 00421F48 ret
loc_00421F49:
    c.esi = R32(c.esp + 0xCu);  // 00421F49 mov esi, [esp+0x0C]
    Push(c, 0x7F5418u);  // 00421F4D push 0x7F5418
    c.ecx = c.esi;  // 00421F52 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421F59);  // 00421F54 call 0x0011EB50
    c.eax = c.esi;  // 00421F59 mov eax, esi
    c.esi = Pop(c);  // 00421F5B pop esi
    c.ecx = Pop(c);  // 00421F5C pop ecx
    return Ret(c);  // 00421F5D ret
loc_00421F5E:
    c.esi = R32(c.esp + 0xCu);  // 00421F5E mov esi, [esp+0x0C]
    Push(c, 0x7F5404u);  // 00421F62 push 0x7F5404
    c.ecx = c.esi;  // 00421F67 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421F6E);  // 00421F69 call 0x0011EB50
    c.eax = c.esi;  // 00421F6E mov eax, esi
    c.esi = Pop(c);  // 00421F70 pop esi
    c.ecx = Pop(c);  // 00421F71 pop ecx
    return Ret(c);  // 00421F72 ret
loc_00421F73:
    c.esi = R32(c.esp + 0xCu);  // 00421F73 mov esi, [esp+0x0C]
    Push(c, 0x7F53F0u);  // 00421F77 push 0x7F53F0
    c.ecx = c.esi;  // 00421F7C mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421F83);  // 00421F7E call 0x0011EB50
    c.eax = c.esi;  // 00421F83 mov eax, esi
    c.esi = Pop(c);  // 00421F85 pop esi
    c.ecx = Pop(c);  // 00421F86 pop ecx
    return Ret(c);  // 00421F87 ret
loc_00421F88:
    c.esi = R32(c.esp + 0xCu);  // 00421F88 mov esi, [esp+0x0C]
    Push(c, 0x7F53DCu);  // 00421F8C push 0x7F53DC
    c.ecx = c.esi;  // 00421F91 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421F98);  // 00421F93 call 0x0011EB50
    c.eax = c.esi;  // 00421F98 mov eax, esi
    c.esi = Pop(c);  // 00421F9A pop esi
    c.ecx = Pop(c);  // 00421F9B pop ecx
    return Ret(c);  // 00421F9C ret
loc_00421F9D:
    c.esi = R32(c.esp + 0xCu);  // 00421F9D mov esi, [esp+0x0C]
    Push(c, 0x7F53C8u);  // 00421FA1 push 0x7F53C8
    c.ecx = c.esi;  // 00421FA6 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421FAD);  // 00421FA8 call 0x0011EB50
    c.eax = c.esi;  // 00421FAD mov eax, esi
    c.esi = Pop(c);  // 00421FAF pop esi
    c.ecx = Pop(c);  // 00421FB0 pop ecx
    return Ret(c);  // 00421FB1 ret
loc_00421FB2:
    c.esi = R32(c.esp + 0xCu);  // 00421FB2 mov esi, [esp+0x0C]
    Push(c, 0x7F53B4u);  // 00421FB6 push 0x7F53B4
    c.ecx = c.esi;  // 00421FBB mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421FC2);  // 00421FBD call 0x0011EB50
    c.eax = c.esi;  // 00421FC2 mov eax, esi
    c.esi = Pop(c);  // 00421FC4 pop esi
    c.ecx = Pop(c);  // 00421FC5 pop ecx
    return Ret(c);  // 00421FC6 ret
loc_00421FC7:
    c.esi = R32(c.esp + 0xCu);  // 00421FC7 mov esi, [esp+0x0C]
    Push(c, 0x7F53A0u);  // 00421FCB push 0x7F53A0
    c.ecx = c.esi;  // 00421FD0 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421FD7);  // 00421FD2 call 0x0011EB50
    c.eax = c.esi;  // 00421FD7 mov eax, esi
    c.esi = Pop(c);  // 00421FD9 pop esi
    c.ecx = Pop(c);  // 00421FDA pop ecx
    return Ret(c);  // 00421FDB ret
loc_00421FDC:
    c.esi = R32(c.esp + 0xCu);  // 00421FDC mov esi, [esp+0x0C]
    Push(c, 0x7F538Cu);  // 00421FE0 push 0x7F538C
    c.ecx = c.esi;  // 00421FE5 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00421FEC);  // 00421FE7 call 0x0011EB50
    c.eax = c.esi;  // 00421FEC mov eax, esi
    c.esi = Pop(c);  // 00421FEE pop esi
    c.ecx = Pop(c);  // 00421FEF pop ecx
    return Ret(c);  // 00421FF0 ret
loc_00421FF1:
    c.esi = R32(c.esp + 0xCu);  // 00421FF1 mov esi, [esp+0x0C]
    Push(c, 0x7F5378u);  // 00421FF5 push 0x7F5378
    c.ecx = c.esi;  // 00421FFA mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422001);  // 00421FFC call 0x0011EB50
    c.eax = c.esi;  // 00422001 mov eax, esi
    c.esi = Pop(c);  // 00422003 pop esi
    c.ecx = Pop(c);  // 00422004 pop ecx
    return Ret(c);  // 00422005 ret
loc_00422006:
    c.esi = R32(c.esp + 0xCu);  // 00422006 mov esi, [esp+0x0C]
    Push(c, 0x7F5364u);  // 0042200A push 0x7F5364
    c.ecx = c.esi;  // 0042200F mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422016);  // 00422011 call 0x0011EB50
    c.eax = c.esi;  // 00422016 mov eax, esi
    c.esi = Pop(c);  // 00422018 pop esi
    c.ecx = Pop(c);  // 00422019 pop ecx
    return Ret(c);  // 0042201A ret
loc_0042201B:
    c.esi = R32(c.esp + 0xCu);  // 0042201B mov esi, [esp+0x0C]
    Push(c, 0x7F5350u);  // 0042201F push 0x7F5350
    c.ecx = c.esi;  // 00422024 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x0042202B);  // 00422026 call 0x0011EB50
    c.eax = c.esi;  // 0042202B mov eax, esi
    c.esi = Pop(c);  // 0042202D pop esi
    c.ecx = Pop(c);  // 0042202E pop ecx
    return Ret(c);  // 0042202F ret
loc_00422030:
    c.esi = R32(c.esp + 0xCu);  // 00422030 mov esi, [esp+0x0C]
    Push(c, 0x7F533Cu);  // 00422034 push 0x7F533C
    c.ecx = c.esi;  // 00422039 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422040);  // 0042203B call 0x0011EB50
    c.eax = c.esi;  // 00422040 mov eax, esi
    c.esi = Pop(c);  // 00422042 pop esi
    c.ecx = Pop(c);  // 00422043 pop ecx
    return Ret(c);  // 00422044 ret
loc_00422045:
    c.esi = R32(c.esp + 0xCu);  // 00422045 mov esi, [esp+0x0C]
    Push(c, 0x7F5328u);  // 00422049 push 0x7F5328
    c.ecx = c.esi;  // 0042204E mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422055);  // 00422050 call 0x0011EB50
    c.eax = c.esi;  // 00422055 mov eax, esi
    c.esi = Pop(c);  // 00422057 pop esi
    c.ecx = Pop(c);  // 00422058 pop ecx
    return Ret(c);  // 00422059 ret
loc_0042205A:
    c.esi = R32(c.esp + 0xCu);  // 0042205A mov esi, [esp+0x0C]
    Push(c, 0x7F5314u);  // 0042205E push 0x7F5314
    c.ecx = c.esi;  // 00422063 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x0042206A);  // 00422065 call 0x0011EB50
    c.eax = c.esi;  // 0042206A mov eax, esi
    c.esi = Pop(c);  // 0042206C pop esi
    c.ecx = Pop(c);  // 0042206D pop ecx
    return Ret(c);  // 0042206E ret
loc_0042206F:
    c.esi = R32(c.esp + 0xCu);  // 0042206F mov esi, [esp+0x0C]
    Push(c, 0x7F52FCu);  // 00422073 push 0x7F52FC
    c.ecx = c.esi;  // 00422078 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x0042207F);  // 0042207A call 0x0011EB50
    c.eax = c.esi;  // 0042207F mov eax, esi
    c.esi = Pop(c);  // 00422081 pop esi
    c.ecx = Pop(c);  // 00422082 pop ecx
    return Ret(c);  // 00422083 ret
loc_00422084:
    c.esi = R32(c.esp + 0xCu);  // 00422084 mov esi, [esp+0x0C]
    Push(c, 0x7F52E4u);  // 00422088 push 0x7F52E4
    c.ecx = c.esi;  // 0042208D mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422094);  // 0042208F call 0x0011EB50
    c.eax = c.esi;  // 00422094 mov eax, esi
    c.esi = Pop(c);  // 00422096 pop esi
    c.ecx = Pop(c);  // 00422097 pop ecx
    return Ret(c);  // 00422098 ret
loc_00422099:
    c.esi = R32(c.esp + 0xCu);  // 00422099 mov esi, [esp+0x0C]
    Push(c, 0x7F52CCu);  // 0042209D push 0x7F52CC
    c.ecx = c.esi;  // 004220A2 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x004220A9);  // 004220A4 call 0x0011EB50
    c.eax = c.esi;  // 004220A9 mov eax, esi
    c.esi = Pop(c);  // 004220AB pop esi
    c.ecx = Pop(c);  // 004220AC pop ecx
    return Ret(c);  // 004220AD ret
loc_004220AE:
    c.esi = R32(c.esp + 0xCu);  // 004220AE mov esi, [esp+0x0C]
    Push(c, 0x7F52B4u);  // 004220B2 push 0x7F52B4
    c.ecx = c.esi;  // 004220B7 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x004220BE);  // 004220B9 call 0x0011EB50
    c.eax = c.esi;  // 004220BE mov eax, esi
    c.esi = Pop(c);  // 004220C0 pop esi
    c.ecx = Pop(c);  // 004220C1 pop ecx
    return Ret(c);  // 004220C2 ret
loc_004220C3:
    c.esi = R32(c.esp + 0xCu);  // 004220C3 mov esi, [esp+0x0C]
    Push(c, 0x7F529Cu);  // 004220C7 push 0x7F529C
    c.ecx = c.esi;  // 004220CC mov ecx, esi
    CallAt(c, 0x0011EB50, 0x004220D3);  // 004220CE call 0x0011EB50
    c.eax = c.esi;  // 004220D3 mov eax, esi
    c.esi = Pop(c);  // 004220D5 pop esi
    c.ecx = Pop(c);  // 004220D6 pop ecx
    return Ret(c);  // 004220D7 ret
loc_004220D8:
    c.esi = R32(c.esp + 0xCu);  // 004220D8 mov esi, [esp+0x0C]
    Push(c, 0x7F528Cu);  // 004220DC push 0x7F528C
    c.ecx = c.esi;  // 004220E1 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x004220E8);  // 004220E3 call 0x0011EB50
    c.eax = c.esi;  // 004220E8 mov eax, esi
    c.esi = Pop(c);  // 004220EA pop esi
    c.ecx = Pop(c);  // 004220EB pop ecx
    return Ret(c);  // 004220EC ret
loc_004220ED:
    c.esi = R32(c.esp + 0xCu);  // 004220ED mov esi, [esp+0x0C]
    Push(c, 0x7F527Cu);  // 004220F1 push 0x7F527C
    c.ecx = c.esi;  // 004220F6 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x004220FD);  // 004220F8 call 0x0011EB50
    c.eax = c.esi;  // 004220FD mov eax, esi
    c.esi = Pop(c);  // 004220FF pop esi
    c.ecx = Pop(c);  // 00422100 pop ecx
    return Ret(c);  // 00422101 ret
loc_00422102:
    c.esi = R32(c.esp + 0xCu);  // 00422102 mov esi, [esp+0x0C]
    Push(c, 0x7F526Cu);  // 00422106 push 0x7F526C
    c.ecx = c.esi;  // 0042210B mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422112);  // 0042210D call 0x0011EB50
    c.eax = c.esi;  // 00422112 mov eax, esi
    c.esi = Pop(c);  // 00422114 pop esi
    c.ecx = Pop(c);  // 00422115 pop ecx
    return Ret(c);  // 00422116 ret
loc_00422117:
    c.esi = R32(c.esp + 0xCu);  // 00422117 mov esi, [esp+0x0C]
    Push(c, 0x7F525Cu);  // 0042211B push 0x7F525C
    c.ecx = c.esi;  // 00422120 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422127);  // 00422122 call 0x0011EB50
    c.eax = c.esi;  // 00422127 mov eax, esi
    c.esi = Pop(c);  // 00422129 pop esi
    c.ecx = Pop(c);  // 0042212A pop ecx
    return Ret(c);  // 0042212B ret
loc_0042212C:
    c.esi = R32(c.esp + 0xCu);  // 0042212C mov esi, [esp+0x0C]
    Push(c, 0x7F524Cu);  // 00422130 push 0x7F524C
    c.ecx = c.esi;  // 00422135 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x0042213C);  // 00422137 call 0x0011EB50
    c.eax = c.esi;  // 0042213C mov eax, esi
    c.esi = Pop(c);  // 0042213E pop esi
    c.ecx = Pop(c);  // 0042213F pop ecx
    return Ret(c);  // 00422140 ret
loc_00422141:
    c.esi = R32(c.esp + 0xCu);  // 00422141 mov esi, [esp+0x0C]
    Push(c, 0x7F523Cu);  // 00422145 push 0x7F523C
    c.ecx = c.esi;  // 0042214A mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422151);  // 0042214C call 0x0011EB50
    c.eax = c.esi;  // 00422151 mov eax, esi
    c.esi = Pop(c);  // 00422153 pop esi
    c.ecx = Pop(c);  // 00422154 pop ecx
    return Ret(c);  // 00422155 ret
loc_00422156:
    if (c.esi != 0x6E31D43u) goto loc_0042217D;  // 0042215C jnz 0x0042217D
    c.esi = R32(c.esp + 0xCu);  // 0042215E mov esi, [esp+0x0C]
    Push(c, c.ecx);  // 00422162 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00422163 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 00422167 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00422169 mov [esp+0x1C], esp
    Push(c, c.esi);  // 0042216D push esi
    W32(c.eax, c.ecx);  // 0042216E mov [eax], ecx
    CallAt(c, 0x0041AA00, 0x00422175);  // 00422170 call 0x0041AA00
    c.esp = c.esp + 0x8u;  // 00422175 add esp, 0x08
    c.eax = c.esi;  // 00422178 mov eax, esi
    c.esi = Pop(c);  // 0042217A pop esi
    c.ecx = Pop(c);  // 0042217B pop ecx
    return Ret(c);  // 0042217C ret
loc_0042217D:
    c.esi = R32(c.esp + 0xCu);  // 0042217D mov esi, [esp+0x0C]
    Push(c, 0x922E90u);  // 00422181 push 0x922E90
    c.ecx = c.esi;  // 00422186 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x0042218D);  // 00422188 call 0x0011D5E0
    c.eax = c.esi;  // 0042218D mov eax, esi
    c.esi = Pop(c);  // 0042218F pop esi
    c.ecx = Pop(c);  // 00422190 pop ecx
    return Ret(c);  // 00422191 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00421CE0) { decomp::BroLvl_prologue_RedshirtCallLines(ctx); }
