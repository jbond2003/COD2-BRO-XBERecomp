// ui/ui_panel_n_x4: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_0032EED0 (0032EED0): not in the symbol list
void Func_0032EED0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0032EED0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0032EED1 mov ebx, [esp+0x08]
    if (c.ebx == 0) {  // 0032EED7 jnz 0x0032EEDF
        c.eax = 0u;  // 0032EED9 xor eax, eax
        c.ebx = Pop(c);  // 0032EEDB pop ebx
        return Ret(c, 0x4);  // 0032EEDC ret 0x04
    }
    Push(c, c.esi);  // 0032EEDF push esi
    Push(c, c.edi);  // 0032EEE0 push edi
    c.edi = 0x82D6DCu;  // 0032EEE1 mov edi, 0x82D6DC
    c.esi = c.ebx;  // 0032EEE6 mov esi, ebx
    c.ecx = 0x6u;  // 0032EEE8 mov ecx, 0x06
    c.eax = 0u;  // 0032EEED xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032EEF1 jnz 0x0032EEFD
        c.edi = 0x82DFC0u;  // 0032EEF3 mov edi, 0x82DFC0
        goto loc_0032EFE7;  // 0032EEF8 jmp 0x0032EFE7
    }
    c.edi = 0x82D6C0u;  // 0032EEFD mov edi, 0x82D6C0
    c.esi = c.ebx;  // 0032EF02 mov esi, ebx
    c.ecx = 0xBu;  // 0032EF04 mov ecx, 0x0B
    c.edx = 0u;  // 0032EF09 xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032EF0D jnz 0x0032EF19
        c.edi = 0x82DFC0u;  // 0032EF0F mov edi, 0x82DFC0
        goto loc_0032EFE7;  // 0032EF14 jmp 0x0032EFE7
    }
    c.edi = 0x82D6B4u;  // 0032EF19 mov edi, 0x82D6B4
    c.esi = c.ebx;  // 0032EF1E mov esi, ebx
    c.ecx = 0x9u;  // 0032EF20 mov ecx, 0x09
    c.eax = 0u;  // 0032EF25 xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032EF29 jnz 0x0032EF32
        c.edi = 0x82D6ACu;  // 0032EF2B mov edi, 0x82D6AC
        goto loc_0032EF58;  // 0032EF30 jmp 0x0032EF58
    }
    c.edi = 0x82D6A4u;  // 0032EF32 mov edi, 0x82D6A4
    c.esi = c.ebx;  // 0032EF37 mov esi, ebx
    c.ecx = 0x6u;  // 0032EF39 mov ecx, 0x06
    c.edx = 0u;  // 0032EF3E xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua != 0) goto loc_0032EF73;  // 0032EF42 jnz 0x0032EF73
    c.edi = 0x82DFA8u;  // 0032EF44 mov edi, 0x82DFA8
    CallAt(c, 0x002B3450, 0x0032EF4E);  // 0032EF49 call 0x002B3450
    if (c.eax != 0xFFFFFFFFu) goto loc_0032EF5D;  // 0032EF51 jnz 0x0032EF5D
loc_0032EF53:
    c.edi = 0x82DFB0u;  // 0032EF53 mov edi, 0x82DFB0
loc_0032EF58:
    CallAt(c, 0x002B3450, 0x0032EF5D);  // 0032EF58 call 0x002B3450
loc_0032EF5D:
    if (c.eax != 0xD4u) goto loc_0032F2AE;  // 0032EF62 jnz 0x0032F2AE
    c.edi = Pop(c);  // 0032EF68 pop edi
    c.esi = Pop(c);  // 0032EF69 pop esi
    c.eax = 0x82D7B4u;  // 0032EF6A mov eax, 0x82D7B4
    c.ebx = Pop(c);  // 0032EF6F pop ebx
    return Ret(c, 0x4);  // 0032EF70 ret 0x04
loc_0032EF73:
    c.edi = 0x82D69Cu;  // 0032EF73 mov edi, 0x82D69C
    c.esi = c.ebx;  // 0032EF78 mov esi, ebx
    c.ecx = 0x8u;  // 0032EF7A mov ecx, 0x08
    c.eax = 0u;  // 0032EF7F xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032EF83 jnz 0x0032EF8C
        c.edi = 0x82D694u;  // 0032EF85 mov edi, 0x82D694
        goto loc_0032EF58;  // 0032EF8A jmp 0x0032EF58
    }
    c.edi = 0x82D688u;  // 0032EF8C mov edi, 0x82D688
    c.esi = c.ebx;  // 0032EF91 mov esi, ebx
    c.ecx = 0xAu;  // 0032EF93 mov ecx, 0x0A
    c.edx = 0u;  // 0032EF98 xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032EF9C jnz 0x0032EFA5
        c.edi = 0x82D678u;  // 0032EF9E mov edi, 0x82D678
        goto loc_0032EF58;  // 0032EFA3 jmp 0x0032EF58
    }
    c.edi = 0x82D668u;  // 0032EFA5 mov edi, 0x82D668
    c.esi = c.ebx;  // 0032EFAA mov esi, ebx
    c.ecx = 0xDu;  // 0032EFAC mov ecx, 0x0D
    c.eax = 0u;  // 0032EFB1 xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) goto loc_0032EF53;  // 0032EFB5 jz 0x0032EF53
    c.edi = 0x82D65Cu;  // 0032EFB7 mov edi, 0x82D65C
    c.esi = c.ebx;  // 0032EFBC mov esi, ebx
    c.ecx = 0x9u;  // 0032EFBE mov ecx, 0x09
    c.edx = 0u;  // 0032EFC3 xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032EFC7 jnz 0x0032EFD0
        c.edi = 0x82D654u;  // 0032EFC9 mov edi, 0x82D654
        goto loc_0032EF58;  // 0032EFCE jmp 0x0032EF58
    }
    c.edi = 0x82D648u;  // 0032EFD0 mov edi, 0x82D648
    c.esi = c.ebx;  // 0032EFD5 mov esi, ebx
    c.ecx = 0x9u;  // 0032EFD7 mov ecx, 0x09
    c.eax = 0u;  // 0032EFDC xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua != 0) goto loc_0032EFFF;  // 0032EFE0 jnz 0x0032EFFF
    c.edi = 0x82D640u;  // 0032EFE2 mov edi, 0x82D640
loc_0032EFE7:
    CallAt(c, 0x002B3450, 0x0032EFEC);  // 0032EFE7 call 0x002B3450
    if (c.eax != 0xFFFFFFFFu) goto loc_0032EF5D;  // 0032EFEF jnz 0x0032EF5D
    c.edi = 0x82D6CCu;  // 0032EFF5 mov edi, 0x82D6CC
    goto loc_0032EF58;  // 0032EFFA jmp 0x0032EF58
loc_0032EFFF:
    c.edi = 0x82D634u;  // 0032EFFF mov edi, 0x82D634
    c.esi = c.ebx;  // 0032F004 mov esi, ebx
    c.ecx = 0xCu;  // 0032F006 mov ecx, 0x0C
    c.edx = 0u;  // 0032F00B xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F00F jnz 0x0032F01B
        c.edi = 0x82D62Cu;  // 0032F011 mov edi, 0x82D62C
        goto loc_0032EF58;  // 0032F016 jmp 0x0032EF58
    }
    c.edi = 0x82D61Cu;  // 0032F01B mov edi, 0x82D61C
    c.esi = c.ebx;  // 0032F020 mov esi, ebx
    c.ecx = 0xEu;  // 0032F022 mov ecx, 0x0E
    c.eax = 0u;  // 0032F027 xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F02B jnz 0x0032F037
        c.edi = 0x82D610u;  // 0032F02D mov edi, 0x82D610
        goto loc_0032EF58;  // 0032F032 jmp 0x0032EF58
    }
    c.edi = 0x82D600u;  // 0032F037 mov edi, 0x82D600
    c.esi = c.ebx;  // 0032F03C mov esi, ebx
    c.ecx = 0xEu;  // 0032F03E mov ecx, 0x0E
    c.edx = 0u;  // 0032F043 xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F047 jnz 0x0032F053
        c.edi = 0x82D5F4u;  // 0032F049 mov edi, 0x82D5F4
        goto loc_0032EF58;  // 0032F04E jmp 0x0032EF58
    }
    c.edi = 0x82D5E8u;  // 0032F053 mov edi, 0x82D5E8
    c.esi = c.ebx;  // 0032F058 mov esi, ebx
    c.ecx = 0xCu;  // 0032F05A mov ecx, 0x0C
    c.eax = 0u;  // 0032F05F xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F063 jnz 0x0032F06F
        c.edi = 0x82D5D4u;  // 0032F065 mov edi, 0x82D5D4
        goto loc_0032EF58;  // 0032F06A jmp 0x0032EF58
    }
    c.edi = 0x82D5C4u;  // 0032F06F mov edi, 0x82D5C4
    c.esi = c.ebx;  // 0032F074 mov esi, ebx
    c.ecx = 0xDu;  // 0032F076 mov ecx, 0x0D
    c.edx = 0u;  // 0032F07B xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F07F jnz 0x0032F08B
        c.edi = 0x82D5ACu;  // 0032F081 mov edi, 0x82D5AC
        goto loc_0032EF58;  // 0032F086 jmp 0x0032EF58
    }
    c.edi = 0x82D5A0u;  // 0032F08B mov edi, 0x82D5A0
    c.esi = c.ebx;  // 0032F090 mov esi, ebx
    c.ecx = 0x9u;  // 0032F092 mov ecx, 0x09
    c.eax = 0u;  // 0032F097 xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F09B jnz 0x0032F0A7
        c.edi = 0x82D594u;  // 0032F09D mov edi, 0x82D594
        goto loc_0032EF58;  // 0032F0A2 jmp 0x0032EF58
    }
    c.edi = 0x82D58Cu;  // 0032F0A7 mov edi, 0x82D58C
    c.esi = c.ebx;  // 0032F0AC mov esi, ebx
    c.ecx = 0x8u;  // 0032F0AE mov ecx, 0x08
    c.edx = 0u;  // 0032F0B3 xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F0B7 jnz 0x0032F0C3
        c.edi = 0x82D578u;  // 0032F0B9 mov edi, 0x82D578
        goto loc_0032EF58;  // 0032F0BE jmp 0x0032EF58
    }
    c.edi = 0x82D56Cu;  // 0032F0C3 mov edi, 0x82D56C
    c.esi = c.ebx;  // 0032F0C8 mov esi, ebx
    c.ecx = 0xCu;  // 0032F0CA mov ecx, 0x0C
    c.eax = 0u;  // 0032F0CF xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F0D3 jnz 0x0032F0DF
        c.edi = 0x82DFC0u;  // 0032F0D5 mov edi, 0x82DFC0
        goto loc_0032F1CE;  // 0032F0DA jmp 0x0032F1CE
    }
    c.edi = 0x82D558u;  // 0032F0DF mov edi, 0x82D558
    c.esi = c.ebx;  // 0032F0E4 mov esi, ebx
    c.ecx = 0x11u;  // 0032F0E6 mov ecx, 0x11
    c.edx = 0u;  // 0032F0EB xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F0EF jnz 0x0032F0FB
        c.edi = 0x82DFC0u;  // 0032F0F1 mov edi, 0x82DFC0
        goto loc_0032F1CE;  // 0032F0F6 jmp 0x0032F1CE
    }
    c.edi = 0x82D548u;  // 0032F0FB mov edi, 0x82D548
    c.esi = c.ebx;  // 0032F100 mov esi, ebx
    c.ecx = 0xFu;  // 0032F102 mov ecx, 0x0F
    c.eax = 0u;  // 0032F107 xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F10B jnz 0x0032F114
        c.edi = 0x82D6ACu;  // 0032F10D mov edi, 0x82D6AC
        goto loc_0032F13A;  // 0032F112 jmp 0x0032F13A
    }
    c.edi = 0x82D53Cu;  // 0032F114 mov edi, 0x82D53C
    c.esi = c.ebx;  // 0032F119 mov esi, ebx
    c.ecx = 0xCu;  // 0032F11B mov ecx, 0x0C
    c.edx = 0u;  // 0032F120 xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua != 0) goto loc_0032F15A;  // 0032F124 jnz 0x0032F15A
    c.edi = 0x82DFA8u;  // 0032F126 mov edi, 0x82DFA8
    CallAt(c, 0x002B3450, 0x0032F130);  // 0032F12B call 0x002B3450
    if (c.eax != 0xFFFFFFFFu) goto loc_0032F13F;  // 0032F133 jnz 0x0032F13F
loc_0032F135:
    c.edi = 0x82DFB0u;  // 0032F135 mov edi, 0x82DFB0
loc_0032F13A:
    CallAt(c, 0x002B3450, 0x0032F13F);  // 0032F13A call 0x002B3450
loc_0032F13F:
    if (c.eax != 0xD4u) goto loc_0032F3C6;  // 0032F144 jnz 0x0032F3C6
    c.esi = 0x82D3B0u;  // 0032F14A mov esi, 0x82D3B0
    CallAt(c, 0x0029D5F0, 0x0032F154);  // 0032F14F call 0x0029D5F0
    c.edi = Pop(c);  // 0032F154 pop edi
    c.esi = Pop(c);  // 0032F155 pop esi
    c.ebx = Pop(c);  // 0032F156 pop ebx
    return Ret(c, 0x4);  // 0032F157 ret 0x04
loc_0032F15A:
    c.edi = 0x82D52Cu;  // 0032F15A mov edi, 0x82D52C
    c.esi = c.ebx;  // 0032F15F mov esi, ebx
    c.ecx = 0xEu;  // 0032F161 mov ecx, 0x0E
    c.eax = 0u;  // 0032F166 xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F16A jnz 0x0032F173
        c.edi = 0x82D694u;  // 0032F16C mov edi, 0x82D694
        goto loc_0032F13A;  // 0032F171 jmp 0x0032F13A
    }
    c.edi = 0x82D51Cu;  // 0032F173 mov edi, 0x82D51C
    c.esi = c.ebx;  // 0032F178 mov esi, ebx
    c.ecx = 0x10u;  // 0032F17A mov ecx, 0x10
    c.edx = 0u;  // 0032F17F xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F183 jnz 0x0032F18C
        c.edi = 0x82D678u;  // 0032F185 mov edi, 0x82D678
        goto loc_0032F13A;  // 0032F18A jmp 0x0032F13A
    }
    c.edi = 0x82D508u;  // 0032F18C mov edi, 0x82D508
    c.esi = c.ebx;  // 0032F191 mov esi, ebx
    c.ecx = 0x13u;  // 0032F193 mov ecx, 0x13
    c.eax = 0u;  // 0032F198 xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) goto loc_0032F135;  // 0032F19C jz 0x0032F135
    c.edi = 0x82D4F8u;  // 0032F19E mov edi, 0x82D4F8
    c.esi = c.ebx;  // 0032F1A3 mov esi, ebx
    c.ecx = 0xFu;  // 0032F1A5 mov ecx, 0x0F
    c.edx = 0u;  // 0032F1AA xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F1AE jnz 0x0032F1B7
        c.edi = 0x82D654u;  // 0032F1B0 mov edi, 0x82D654
        goto loc_0032F13A;  // 0032F1B5 jmp 0x0032F13A
    }
    c.edi = 0x82D4E8u;  // 0032F1B7 mov edi, 0x82D4E8
    c.esi = c.ebx;  // 0032F1BC mov esi, ebx
    c.ecx = 0xFu;  // 0032F1BE mov ecx, 0x0F
    c.eax = 0u;  // 0032F1C3 xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua != 0) goto loc_0032F1E6;  // 0032F1C7 jnz 0x0032F1E6
    c.edi = 0x82D640u;  // 0032F1C9 mov edi, 0x82D640
loc_0032F1CE:
    CallAt(c, 0x002B3450, 0x0032F1D3);  // 0032F1CE call 0x002B3450
    if (c.eax != 0xFFFFFFFFu) goto loc_0032F13F;  // 0032F1D6 jnz 0x0032F13F
    c.edi = 0x82D6CCu;  // 0032F1DC mov edi, 0x82D6CC
    goto loc_0032F13A;  // 0032F1E1 jmp 0x0032F13A
loc_0032F1E6:
    c.edi = 0x82D4D4u;  // 0032F1E6 mov edi, 0x82D4D4
    c.esi = c.ebx;  // 0032F1EB mov esi, ebx
    c.ecx = 0x12u;  // 0032F1ED mov ecx, 0x12
    c.edx = 0u;  // 0032F1F2 xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F1F6 jnz 0x0032F202
        c.edi = 0x82D62Cu;  // 0032F1F8 mov edi, 0x82D62C
        goto loc_0032F13A;  // 0032F1FD jmp 0x0032F13A
    }
    c.edi = 0x82D4C0u;  // 0032F202 mov edi, 0x82D4C0
    c.esi = c.ebx;  // 0032F207 mov esi, ebx
    c.ecx = 0x14u;  // 0032F209 mov ecx, 0x14
    c.eax = 0u;  // 0032F20E xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F212 jnz 0x0032F21E
        c.edi = 0x82D610u;  // 0032F214 mov edi, 0x82D610
        goto loc_0032F13A;  // 0032F219 jmp 0x0032F13A
    }
    c.edi = 0x82D4ACu;  // 0032F21E mov edi, 0x82D4AC
    c.esi = c.ebx;  // 0032F223 mov esi, ebx
    c.ecx = 0x14u;  // 0032F225 mov ecx, 0x14
    c.edx = 0u;  // 0032F22A xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F22E jnz 0x0032F23A
        c.edi = 0x82D5F4u;  // 0032F230 mov edi, 0x82D5F4
        goto loc_0032F13A;  // 0032F235 jmp 0x0032F13A
    }
    c.edi = 0x82D498u;  // 0032F23A mov edi, 0x82D498
    c.esi = c.ebx;  // 0032F23F mov esi, ebx
    c.ecx = 0x12u;  // 0032F241 mov ecx, 0x12
    c.eax = 0u;  // 0032F246 xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F24A jnz 0x0032F256
        c.edi = 0x82D5D4u;  // 0032F24C mov edi, 0x82D5D4
        goto loc_0032F13A;  // 0032F251 jmp 0x0032F13A
    }
    c.edi = 0x82D484u;  // 0032F256 mov edi, 0x82D484
    c.esi = c.ebx;  // 0032F25B mov esi, ebx
    c.ecx = 0x13u;  // 0032F25D mov ecx, 0x13
    c.edx = 0u;  // 0032F262 xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F266 jnz 0x0032F272
        c.edi = 0x82D5ACu;  // 0032F268 mov edi, 0x82D5AC
        goto loc_0032F13A;  // 0032F26D jmp 0x0032F13A
    }
    c.edi = 0x82D474u;  // 0032F272 mov edi, 0x82D474
    c.esi = c.ebx;  // 0032F277 mov esi, ebx
    c.ecx = 0xFu;  // 0032F279 mov ecx, 0x0F
    c.eax = 0u;  // 0032F27E xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F282 jnz 0x0032F28E
        c.edi = 0x82D594u;  // 0032F284 mov edi, 0x82D594
        goto loc_0032F13A;  // 0032F289 jmp 0x0032F13A
    }
    c.edi = 0x82D464u;  // 0032F28E mov edi, 0x82D464
    c.esi = c.ebx;  // 0032F293 mov esi, ebx
    c.ecx = 0xEu;  // 0032F295 mov ecx, 0x0E
    c.edx = 0u;  // 0032F29A xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua != 0) goto loc_0032F51F;  // 0032F29E jnz 0x0032F51F
    c.edi = 0x82D578u;  // 0032F2A4 mov edi, 0x82D578
    goto loc_0032F13A;  // 0032F2A9 jmp 0x0032F13A
loc_0032F2AE:
    if (c.eax == 0xD5u) {  // 0032F2B3 jnz 0x0032F2C0
        c.edi = Pop(c);  // 0032F2B5 pop edi
        c.esi = Pop(c);  // 0032F2B6 pop esi
        c.eax = 0x82D7A8u;  // 0032F2B7 mov eax, 0x82D7A8
        c.ebx = Pop(c);  // 0032F2BC pop ebx
        return Ret(c, 0x4);  // 0032F2BD ret 0x04
    }
    if (c.eax == 0xD3u) {  // 0032F2C5 jnz 0x0032F2D2
        c.edi = Pop(c);  // 0032F2C7 pop edi
        c.esi = Pop(c);  // 0032F2C8 pop esi
        c.eax = 0x82D79Cu;  // 0032F2C9 mov eax, 0x82D79C
        c.ebx = Pop(c);  // 0032F2CE pop ebx
        return Ret(c, 0x4);  // 0032F2CF ret 0x04
    }
    if (c.eax == 0xD6u) {  // 0032F2D7 jnz 0x0032F2E4
        c.edi = Pop(c);  // 0032F2D9 pop edi
        c.esi = Pop(c);  // 0032F2DA pop esi
        c.eax = 0x82D78Cu;  // 0032F2DB mov eax, 0x82D78C
        c.ebx = Pop(c);  // 0032F2E0 pop ebx
        return Ret(c, 0x4);  // 0032F2E1 ret 0x04
    }
    if (c.eax == 0xD7u) {  // 0032F2E9 jnz 0x0032F2F6
        c.edi = Pop(c);  // 0032F2EB pop edi
        c.esi = Pop(c);  // 0032F2EC pop esi
        c.eax = 0x82D760u;  // 0032F2ED mov eax, 0x82D760
        c.ebx = Pop(c);  // 0032F2F2 pop ebx
        return Ret(c, 0x4);  // 0032F2F3 ret 0x04
    }
    if (c.eax == 0xD9u) {  // 0032F2FB jnz 0x0032F308
        c.edi = Pop(c);  // 0032F2FD pop edi
        c.esi = Pop(c);  // 0032F2FE pop esi
        c.eax = 0x82D77Cu;  // 0032F2FF mov eax, 0x82D77C
        c.ebx = Pop(c);  // 0032F304 pop ebx
        return Ret(c, 0x4);  // 0032F305 ret 0x04
    }
    if (c.eax == 0xDBu) {  // 0032F30D jnz 0x0032F31F
        c.esi = 0x82D3D0u;  // 0032F30F mov esi, 0x82D3D0
        CallAt(c, 0x0029D5F0, 0x0032F319);  // 0032F314 call 0x0029D5F0
        c.edi = Pop(c);  // 0032F319 pop edi
        c.esi = Pop(c);  // 0032F31A pop esi
        c.ebx = Pop(c);  // 0032F31B pop ebx
        return Ret(c, 0x4);  // 0032F31C ret 0x04
    }
    if (c.eax == 0xD8u) {  // 0032F324 jnz 0x0032F331
        c.edi = Pop(c);  // 0032F326 pop edi
        c.esi = Pop(c);  // 0032F327 pop esi
        c.eax = 0x82D758u;  // 0032F328 mov eax, 0x82D758
        c.ebx = Pop(c);  // 0032F32D pop ebx
        return Ret(c, 0x4);  // 0032F32E ret 0x04
    }
    if (c.eax == 0xDAu) {  // 0032F336 jnz 0x0032F343
        c.edi = Pop(c);  // 0032F338 pop edi
        c.esi = Pop(c);  // 0032F339 pop esi
        c.eax = 0x82D774u;  // 0032F33A mov eax, 0x82D774
        c.ebx = Pop(c);  // 0032F33F pop ebx
        return Ret(c, 0x4);  // 0032F340 ret 0x04
    }
    if (c.eax == 0xDCu) {  // 0032F348 jnz 0x0032F35A
        c.esi = 0x82D3C4u;  // 0032F34A mov esi, 0x82D3C4
        CallAt(c, 0x0029D5F0, 0x0032F354);  // 0032F34F call 0x0029D5F0
        c.edi = Pop(c);  // 0032F354 pop edi
        c.esi = Pop(c);  // 0032F355 pop esi
        c.ebx = Pop(c);  // 0032F356 pop ebx
        return Ret(c, 0x4);  // 0032F357 ret 0x04
    }
    if (c.eax == 0xDu) {  // 0032F35D jnz 0x0032F36A
        c.edi = Pop(c);  // 0032F35F pop edi
        c.esi = Pop(c);  // 0032F360 pop esi
        c.eax = 0x82D718u;  // 0032F361 mov eax, 0x82D718
        c.ebx = Pop(c);  // 0032F366 pop ebx
        return Ret(c, 0x4);  // 0032F367 ret 0x04
    }
    if (c.eax == 0x1Bu) {  // 0032F36D jnz 0x0032F37A
        c.edi = Pop(c);  // 0032F36F pop edi
        c.esi = Pop(c);  // 0032F370 pop esi
        c.eax = 0x82D710u;  // 0032F371 mov eax, 0x82D710
        c.ebx = Pop(c);  // 0032F376 pop ebx
        return Ret(c, 0x4);  // 0032F377 ret 0x04
    }
    if (c.eax == 0x9Au) {  // 0032F37F jnz 0x0032F38C
        c.edi = Pop(c);  // 0032F381 pop edi
        c.esi = Pop(c);  // 0032F382 pop esi
        c.eax = 0x82D730u;  // 0032F383 mov eax, 0x82D730
        c.ebx = Pop(c);  // 0032F388 pop ebx
        return Ret(c, 0x4);  // 0032F389 ret 0x04
    }
    if (c.eax == 0x9Bu) {  // 0032F391 jnz 0x0032F39E
        c.edi = Pop(c);  // 0032F393 pop edi
        c.esi = Pop(c);  // 0032F394 pop esi
        c.eax = 0x82D740u;  // 0032F395 mov eax, 0x82D740
        c.ebx = Pop(c);  // 0032F39A pop ebx
        return Ret(c, 0x4);  // 0032F39B ret 0x04
    }
    if (c.eax == 0x9Cu) {  // 0032F3A3 jnz 0x0032F3B0
        c.edi = Pop(c);  // 0032F3A5 pop edi
        c.esi = Pop(c);  // 0032F3A6 pop esi
        c.eax = 0x82D724u;  // 0032F3A7 mov eax, 0x82D724
        c.ebx = Pop(c);  // 0032F3AC pop ebx
        return Ret(c, 0x4);  // 0032F3AD ret 0x04
    }
    if (c.eax != 0x9Du) goto loc_0032F5A7;  // 0032F3B5 jnz 0x0032F5A7
    c.edi = Pop(c);  // 0032F3BB pop edi
    c.esi = Pop(c);  // 0032F3BC pop esi
    c.eax = 0x82D74Cu;  // 0032F3BD mov eax, 0x82D74C
    c.ebx = Pop(c);  // 0032F3C2 pop ebx
    return Ret(c, 0x4);  // 0032F3C3 ret 0x04
loc_0032F3C6:
    if (c.eax == 0xD5u) {  // 0032F3CB jnz 0x0032F3DD
        c.esi = 0x82D39Cu;  // 0032F3CD mov esi, 0x82D39C
        CallAt(c, 0x0029D5F0, 0x0032F3D7);  // 0032F3D2 call 0x0029D5F0
        c.edi = Pop(c);  // 0032F3D7 pop edi
        c.esi = Pop(c);  // 0032F3D8 pop esi
        c.ebx = Pop(c);  // 0032F3D9 pop ebx
        return Ret(c, 0x4);  // 0032F3DA ret 0x04
    }
    if (c.eax == 0xD3u) {  // 0032F3E2 jnz 0x0032F3F4
        c.esi = 0x82D388u;  // 0032F3E4 mov esi, 0x82D388
        CallAt(c, 0x0029D5F0, 0x0032F3EE);  // 0032F3E9 call 0x0029D5F0
        c.edi = Pop(c);  // 0032F3EE pop edi
        c.esi = Pop(c);  // 0032F3EF pop esi
        c.ebx = Pop(c);  // 0032F3F0 pop ebx
        return Ret(c, 0x4);  // 0032F3F1 ret 0x04
    }
    if (c.eax == 0xD6u) {  // 0032F3F9 jnz 0x0032F40B
        c.esi = 0x82D370u;  // 0032F3FB mov esi, 0x82D370
        CallAt(c, 0x0029D5F0, 0x0032F405);  // 0032F400 call 0x0029D5F0
        c.edi = Pop(c);  // 0032F405 pop edi
        c.esi = Pop(c);  // 0032F406 pop esi
        c.ebx = Pop(c);  // 0032F407 pop ebx
        return Ret(c, 0x4);  // 0032F408 ret 0x04
    }
    if (c.eax == 0xD7u) {  // 0032F410 jnz 0x0032F422
        c.esi = 0x82D360u;  // 0032F412 mov esi, 0x82D360
        CallAt(c, 0x0029D5F0, 0x0032F41C);  // 0032F417 call 0x0029D5F0
        c.edi = Pop(c);  // 0032F41C pop edi
        c.esi = Pop(c);  // 0032F41D pop esi
        c.ebx = Pop(c);  // 0032F41E pop ebx
        return Ret(c, 0x4);  // 0032F41F ret 0x04
    }
    if (c.eax == 0xD9u) {  // 0032F427 jnz 0x0032F439
        c.esi = 0x82D350u;  // 0032F429 mov esi, 0x82D350
        CallAt(c, 0x0029D5F0, 0x0032F433);  // 0032F42E call 0x0029D5F0
        c.edi = Pop(c);  // 0032F433 pop edi
        c.esi = Pop(c);  // 0032F434 pop esi
        c.ebx = Pop(c);  // 0032F435 pop ebx
        return Ret(c, 0x4);  // 0032F436 ret 0x04
    }
    if (c.eax == 0xDBu) {  // 0032F43E jnz 0x0032F450
        c.esi = 0x82D33Cu;  // 0032F440 mov esi, 0x82D33C
        CallAt(c, 0x0029D5F0, 0x0032F44A);  // 0032F445 call 0x0029D5F0
        c.edi = Pop(c);  // 0032F44A pop edi
        c.esi = Pop(c);  // 0032F44B pop esi
        c.ebx = Pop(c);  // 0032F44C pop ebx
        return Ret(c, 0x4);  // 0032F44D ret 0x04
    }
    if (c.eax == 0xD8u) {  // 0032F455 jnz 0x0032F467
        c.esi = 0x82D32Cu;  // 0032F457 mov esi, 0x82D32C
        CallAt(c, 0x0029D5F0, 0x0032F461);  // 0032F45C call 0x0029D5F0
        c.edi = Pop(c);  // 0032F461 pop edi
        c.esi = Pop(c);  // 0032F462 pop esi
        c.ebx = Pop(c);  // 0032F463 pop ebx
        return Ret(c, 0x4);  // 0032F464 ret 0x04
    }
    if (c.eax == 0xDAu) {  // 0032F46C jnz 0x0032F47E
        c.esi = 0x82D31Cu;  // 0032F46E mov esi, 0x82D31C
        CallAt(c, 0x0029D5F0, 0x0032F478);  // 0032F473 call 0x0029D5F0
        c.edi = Pop(c);  // 0032F478 pop edi
        c.esi = Pop(c);  // 0032F479 pop esi
        c.ebx = Pop(c);  // 0032F47A pop ebx
        return Ret(c, 0x4);  // 0032F47B ret 0x04
    }
    if (c.eax == 0xDCu) {  // 0032F483 jnz 0x0032F495
        c.esi = 0x82D308u;  // 0032F485 mov esi, 0x82D308
        CallAt(c, 0x0029D5F0, 0x0032F48F);  // 0032F48A call 0x0029D5F0
        c.edi = Pop(c);  // 0032F48F pop edi
        c.esi = Pop(c);  // 0032F490 pop esi
        c.ebx = Pop(c);  // 0032F491 pop ebx
        return Ret(c, 0x4);  // 0032F492 ret 0x04
    }
    if (c.eax == 0xDu) {  // 0032F498 jnz 0x0032F4AA
        c.esi = 0x82D2F4u;  // 0032F49A mov esi, 0x82D2F4
        CallAt(c, 0x0029D5F0, 0x0032F4A4);  // 0032F49F call 0x0029D5F0
        c.edi = Pop(c);  // 0032F4A4 pop edi
        c.esi = Pop(c);  // 0032F4A5 pop esi
        c.ebx = Pop(c);  // 0032F4A6 pop ebx
        return Ret(c, 0x4);  // 0032F4A7 ret 0x04
    }
    if (c.eax == 0x1Bu) {  // 0032F4AD jnz 0x0032F4BF
        c.esi = 0x82D2E0u;  // 0032F4AF mov esi, 0x82D2E0
        CallAt(c, 0x0029D5F0, 0x0032F4B9);  // 0032F4B4 call 0x0029D5F0
        c.edi = Pop(c);  // 0032F4B9 pop edi
        c.esi = Pop(c);  // 0032F4BA pop esi
        c.ebx = Pop(c);  // 0032F4BB pop ebx
        return Ret(c, 0x4);  // 0032F4BC ret 0x04
    }
    if (c.eax == 0x9Au) {  // 0032F4C4 jnz 0x0032F4D6
        c.esi = 0x82D2C8u;  // 0032F4C6 mov esi, 0x82D2C8
        CallAt(c, 0x0029D5F0, 0x0032F4D0);  // 0032F4CB call 0x0029D5F0
        c.edi = Pop(c);  // 0032F4D0 pop edi
        c.esi = Pop(c);  // 0032F4D1 pop esi
        c.ebx = Pop(c);  // 0032F4D2 pop ebx
        return Ret(c, 0x4);  // 0032F4D3 ret 0x04
    }
    if (c.eax == 0x9Bu) {  // 0032F4DB jnz 0x0032F4ED
        c.esi = 0x82D2B4u;  // 0032F4DD mov esi, 0x82D2B4
        CallAt(c, 0x0029D5F0, 0x0032F4E7);  // 0032F4E2 call 0x0029D5F0
        c.edi = Pop(c);  // 0032F4E7 pop edi
        c.esi = Pop(c);  // 0032F4E8 pop esi
        c.ebx = Pop(c);  // 0032F4E9 pop ebx
        return Ret(c, 0x4);  // 0032F4EA ret 0x04
    }
    if (c.eax == 0x9Cu) {  // 0032F4F2 jnz 0x0032F504
        c.esi = 0x82D2A0u;  // 0032F4F4 mov esi, 0x82D2A0
        CallAt(c, 0x0029D5F0, 0x0032F4FE);  // 0032F4F9 call 0x0029D5F0
        c.edi = Pop(c);  // 0032F4FE pop edi
        c.esi = Pop(c);  // 0032F4FF pop esi
        c.ebx = Pop(c);  // 0032F500 pop ebx
        return Ret(c, 0x4);  // 0032F501 ret 0x04
    }
    if (c.eax != 0x9Du) goto loc_0032F5A7;  // 0032F509 jnz 0x0032F5A7
    c.esi = 0x82D28Cu;  // 0032F50F mov esi, 0x82D28C
    CallAt(c, 0x0029D5F0, 0x0032F519);  // 0032F514 call 0x0029D5F0
    c.edi = Pop(c);  // 0032F519 pop edi
    c.esi = Pop(c);  // 0032F51A pop esi
    c.ebx = Pop(c);  // 0032F51B pop ebx
    return Ret(c, 0x4);  // 0032F51C ret 0x04
loc_0032F51F:
    c.edi = 0x82D450u;  // 0032F51F mov edi, 0x82D450
    c.esi = c.ebx;  // 0032F524 mov esi, ebx
    c.ecx = 0x11u;  // 0032F526 mov ecx, 0x11
    c.eax = 0u;  // 0032F52B xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F52F jnz 0x0032F541
        c.esi = 0x82D434u;  // 0032F531 mov esi, 0x82D434
        CallAt(c, 0x0029D5F0, 0x0032F53B);  // 0032F536 call 0x0029D5F0
        c.edi = Pop(c);  // 0032F53B pop edi
        c.esi = Pop(c);  // 0032F53C pop esi
        c.ebx = Pop(c);  // 0032F53D pop ebx
        return Ret(c, 0x4);  // 0032F53E ret 0x04
    }
    c.edi = 0x82D420u;  // 0032F541 mov edi, 0x82D420
    c.esi = c.ebx;  // 0032F546 mov esi, ebx
    c.ecx = 0x12u;  // 0032F548 mov ecx, 0x12
    c.edx = 0u;  // 0032F54D xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F551 jnz 0x0032F563
        c.esi = 0x82D404u;  // 0032F553 mov esi, 0x82D404
        CallAt(c, 0x0029D5F0, 0x0032F55D);  // 0032F558 call 0x0029D5F0
        c.edi = Pop(c);  // 0032F55D pop edi
        c.esi = Pop(c);  // 0032F55E pop esi
        c.ebx = Pop(c);  // 0032F55F pop ebx
        return Ret(c, 0x4);  // 0032F560 ret 0x04
    }
    c.edi = 0x82D400u;  // 0032F563 mov edi, 0x82D400
    c.esi = c.ebx;  // 0032F568 mov esi, ebx
    c.ecx = 0x4u;  // 0032F56A mov ecx, 0x04
    c.eax = 0u;  // 0032F56F xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 0032F573 jnz 0x0032F585
        c.esi = 0x82D3F0u;  // 0032F575 mov esi, 0x82D3F0
        CallAt(c, 0x0029D5F0, 0x0032F57F);  // 0032F57A call 0x0029D5F0
        c.edi = Pop(c);  // 0032F57F pop edi
        c.esi = Pop(c);  // 0032F580 pop esi
        c.ebx = Pop(c);  // 0032F581 pop ebx
        return Ret(c, 0x4);  // 0032F582 ret 0x04
    }
    c.edi = 0x82D3ECu;  // 0032F585 mov edi, 0x82D3EC
    c.esi = c.ebx;  // 0032F58A mov esi, ebx
    c.ecx = 0x4u;  // 0032F58C mov ecx, 0x04
    c.edx = 0u;  // 0032F591 xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua != 0) goto loc_0032F5A7;  // 0032F595 jnz 0x0032F5A7
    c.esi = 0x82D3DCu;  // 0032F597 mov esi, 0x82D3DC
    CallAt(c, 0x0029D5F0, 0x0032F5A1);  // 0032F59C call 0x0029D5F0
    c.edi = Pop(c);  // 0032F5A1 pop edi
    c.esi = Pop(c);  // 0032F5A2 pop esi
    c.ebx = Pop(c);  // 0032F5A3 pop ebx
    return Ret(c, 0x4);  // 0032F5A4 ret 0x04
loc_0032F5A7:
    c.edi = Pop(c);  // 0032F5A7 pop edi
    c.esi = Pop(c);  // 0032F5A8 pop esi
    c.eax = c.ebx;  // 0032F5A9 mov eax, ebx
    c.ebx = Pop(c);  // 0032F5AB pop ebx
    return Ret(c, 0x4);  // 0032F5AC ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0032EED0) { decomp::exact::Func_0032EED0(ctx); }
