// qcommon/save_device: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_000D0F60 (000D0F60): not in the symbol list
void Func_000D0F60(X86Context& c) {
    c.eax = c.esp - 0x24u;  // 000D0F60 lea eax, [esp-0x24]
    c.esp = c.esp - 0x24u;  // 000D0F64 sub esp, 0x24
    Push(c, c.eax);  // 000D0F67 push eax
    CallAt(c, 0x000D1440, 0x000D0F6D);  // 000D0F68 call 0x000D1440
    c.esp = c.esp + 0x4u;  // 000D0F6D add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_000D0F98;  // 000D0F72 jle 0x000D0F98
    c.ecx = R32(0x8C02D0u);  // 000D0F74 mov ecx, [0x008C02D0]
    if (c.ecx == R32(c.esp)) {  // 000D0F7D jnz 0x000D0F87
        c.eax = R32(c.esp + c.eax * 4 - 0x4u);  // 000D0F7F mov eax, [esp+eax*4-0x04]
        c.esp = c.esp + 0x24u;  // 000D0F83 add esp, 0x24
        return Ret(c);  // 000D0F86 ret
    }
    c.eax = c.eax - 1u;  // 000D0F87 dec eax
    if (int32_t(c.eax) < 0) goto loc_000D0F98;  // 000D0F88 js 0x000D0F98
    // 000D0F8A lea ebx, [ebx] (filler)
loc_000D0F90:
    if (int32_t(c.ecx) > int32_t(R32(c.esp + c.eax * 4))) goto loc_000D0F9F;  // 000D0F93 jnle 0x000D0F9F
    c.eax = c.eax - 1u;  // 000D0F95 dec eax
    if (int32_t(c.eax) >= 0) goto loc_000D0F90;  // 000D0F96 jns 0x000D0F90
loc_000D0F98:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000D0F98 or eax, 0xFFFFFFFF
    c.esp = c.esp + 0x24u;  // 000D0F9B add esp, 0x24
    return Ret(c);  // 000D0F9E ret
loc_000D0F9F:
    c.eax = R32(c.esp + c.eax * 4);  // 000D0F9F mov eax, [esp+eax*4]
    c.esp = c.esp + 0x24u;  // 000D0FA2 add esp, 0x24
    return Ret(c);  // 000D0FA5 ret
}

// Func_000D0FB0 (000D0FB0): not in the symbol list
void Func_000D0FB0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000D0FB0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000D0FB4 push eax
    CallAt(c, 0x000D2620, 0x000D0FBA);  // 000D0FB5 call 0x000D2620
    c.esp = c.esp + 0x4u;  // 000D0FBA add esp, 0x04
    if (c.eax != 0) goto loc_000D0FCA;  // 000D0FBF jnz 0x000D0FCA
loc_000D0FC1:
    CallAt(c, 0x000D24A0, 0x000D0FC6);  // 000D0FC1 call 0x000D24A0
    if ((c.eax & 0xFF) != 0) goto loc_000D0FC1;  // 000D0FC8 jnz 0x000D0FC1
loc_000D0FCA:
    c.eax = R32(0x920AA4u);  // 000D0FCA mov eax, [0x00920AA4]
    return Ret(c);  // 000D0FCF ret
}

// Func_000D0FD0 (000D0FD0): not in the symbol list
void Func_000D0FD0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000D0FD0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000D0FD4 push eax
    CallAt(c, 0x000D26F0, 0x000D0FDA);  // 000D0FD5 call 0x000D26F0
    c.esp = c.esp + 0x4u;  // 000D0FDA add esp, 0x04
    if (c.eax != 0) goto loc_000D0FEA;  // 000D0FDF jnz 0x000D0FEA
loc_000D0FE1:
    CallAt(c, 0x000D24A0, 0x000D0FE6);  // 000D0FE1 call 0x000D24A0
    if ((c.eax & 0xFF) != 0) goto loc_000D0FE1;  // 000D0FE8 jnz 0x000D0FE1
loc_000D0FEA:
    c.eax = R32(0x920AA4u);  // 000D0FEA mov eax, [0x00920AA4]
    return Ret(c);  // 000D0FEF ret
}

// Func_000D0FF0 (000D0FF0): not in the symbol list
void Func_000D0FF0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000D0FF0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000D0FF4 push eax
    CallAt(c, 0x000D1C40, 0x000D0FFA);  // 000D0FF5 call 0x000D1C40
    c.esp = c.esp + 0x4u;  // 000D0FFA add esp, 0x04
    if (c.eax != 0) goto loc_000D100A;  // 000D0FFF jnz 0x000D100A
loc_000D1001:
    CallAt(c, 0x000D24A0, 0x000D1006);  // 000D1001 call 0x000D24A0
    if ((c.eax & 0xFF) != 0) goto loc_000D1001;  // 000D1008 jnz 0x000D1001
loc_000D100A:
    c.eax = R32(0x920AA4u);  // 000D100A mov eax, [0x00920AA4]
    return Ret(c);  // 000D100F ret
}

// Func_000D1010 (000D1010): not in the symbol list
void Func_000D1010(X86Context& c) {
    CallAt(c, 0x000D13F0, 0x000D1015);  // 000D1010 call 0x000D13F0
    if (c.eax != 0) goto loc_000D1029;  // 000D1017 jnz 0x000D1029
    // 000D1019 lea esp, [esp] (filler)
loc_000D1020:
    CallAt(c, 0x000D24A0, 0x000D1025);  // 000D1020 call 0x000D24A0
    if ((c.eax & 0xFF) != 0) goto loc_000D1020;  // 000D1027 jnz 0x000D1020
loc_000D1029:
    c.eax = R32(0x920AA4u);  // 000D1029 mov eax, [0x00920AA4]
    return Ret(c);  // 000D102E ret
}

// Func_000D1030 (000D1030): not in the symbol list
void Func_000D1030(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000D1030 mov eax, [esp+0x04]
    c.eax = c.eax + 0x68u;  // 000D1034 add eax, 0x68
    if (c.eax > 0x68u) goto loc_000D10DE;  // 000D103A jnbe 0x000D10DE
    c.eax = uint32_t(R8(c.eax + 0xD1148u));  // 000D1040 movzx eax, byte ptr [eax+0xD1148]
    switch (R32(c.eax * 4 + 0xD10E4u)) {  // 000D1047 jmp [eax*4+0xD10E4]
    case 0xD10D8u: goto loc_000D10D8;
    case 0xD10D2u: goto loc_000D10D2;
    case 0xD10CCu: goto loc_000D10CC;
    case 0xD10C6u: goto loc_000D10C6;
    case 0xD10BAu: goto loc_000D10BA;
    case 0xD10B4u: goto loc_000D10B4;
    case 0xD10AEu: goto loc_000D10AE;
    case 0xD10A8u: goto loc_000D10A8;
    case 0xD10A2u: goto loc_000D10A2;
    case 0xD109Cu: goto loc_000D109C;
    case 0xD1096u: goto loc_000D1096;
    case 0xD1090u: goto loc_000D1090;
    case 0xD108Au: goto loc_000D108A;
    case 0xD1084u: goto loc_000D1084;
    case 0xD107Eu: goto loc_000D107E;
    case 0xD1078u: goto loc_000D1078;
    case 0xD1072u: goto loc_000D1072;
    case 0xD106Cu: goto loc_000D106C;
    case 0xD1066u: goto loc_000D1066;
    case 0xD1060u: goto loc_000D1060;
    case 0xD105Au: goto loc_000D105A;
    case 0xD1054u: goto loc_000D1054;
    case 0xD104Eu: goto loc_000D104E;
    case 0xD10DEu: goto loc_000D10DE;
    default: return Jump(c, R32(c.eax * 4 + 0xD10E4u));
    }
loc_000D104E:
    c.eax = 0x7CFA34u;  // 000D104E mov eax, 0x7CFA34
    return Ret(c);  // 000D1053 ret
loc_000D1054:
    c.eax = 0x7CFA24u;  // 000D1054 mov eax, 0x7CFA24
    return Ret(c);  // 000D1059 ret
loc_000D105A:
    c.eax = 0x7CFA10u;  // 000D105A mov eax, 0x7CFA10
    return Ret(c);  // 000D105F ret
loc_000D1060:
    c.eax = 0x7CFA04u;  // 000D1060 mov eax, 0x7CFA04
    return Ret(c);  // 000D1065 ret
loc_000D1066:
    c.eax = 0x7CF9ECu;  // 000D1066 mov eax, 0x7CF9EC
    return Ret(c);  // 000D106B ret
loc_000D106C:
    c.eax = 0x7CF9C8u;  // 000D106C mov eax, 0x7CF9C8
    return Ret(c);  // 000D1071 ret
loc_000D1072:
    c.eax = 0x7CF9A4u;  // 000D1072 mov eax, 0x7CF9A4
    return Ret(c);  // 000D1077 ret
loc_000D1078:
    c.eax = 0x7CF990u;  // 000D1078 mov eax, 0x7CF990
    return Ret(c);  // 000D107D ret
loc_000D107E:
    c.eax = 0x7CF97Cu;  // 000D107E mov eax, 0x7CF97C
    return Ret(c);  // 000D1083 ret
loc_000D1084:
    c.eax = 0x7CF968u;  // 000D1084 mov eax, 0x7CF968
    return Ret(c);  // 000D1089 ret
loc_000D108A:
    c.eax = 0x7CF95Cu;  // 000D108A mov eax, 0x7CF95C
    return Ret(c);  // 000D108F ret
loc_000D1090:
    c.eax = 0x7CF94Cu;  // 000D1090 mov eax, 0x7CF94C
    return Ret(c);  // 000D1095 ret
loc_000D1096:
    c.eax = 0x7CF940u;  // 000D1096 mov eax, 0x7CF940
    return Ret(c);  // 000D109B ret
loc_000D109C:
    c.eax = 0x7CF92Cu;  // 000D109C mov eax, 0x7CF92C
    return Ret(c);  // 000D10A1 ret
loc_000D10A2:
    c.eax = 0x7CF918u;  // 000D10A2 mov eax, 0x7CF918
    return Ret(c);  // 000D10A7 ret
loc_000D10A8:
    c.eax = 0x7CF900u;  // 000D10A8 mov eax, 0x7CF900
    return Ret(c);  // 000D10AD ret
loc_000D10AE:
    c.eax = 0x7CF8F0u;  // 000D10AE mov eax, 0x7CF8F0
    return Ret(c);  // 000D10B3 ret
loc_000D10B4:
    c.eax = 0x7CF8E4u;  // 000D10B4 mov eax, 0x7CF8E4
    return Ret(c);  // 000D10B9 ret
loc_000D10BA:
    c.eax = 0x7CF8D0u;  // 000D10BA mov eax, 0x7CF8D0
    return Ret(c);  // 000D10BF ret
loc_000D10C6:
    c.eax = 0x7CF8B4u;  // 000D10C6 mov eax, 0x7CF8B4
    return Ret(c);  // 000D10CB ret
loc_000D10CC:
    c.eax = 0x7CF8A0u;  // 000D10CC mov eax, 0x7CF8A0
    return Ret(c);  // 000D10D1 ret
loc_000D10D2:
    c.eax = 0x7CF88Cu;  // 000D10D2 mov eax, 0x7CF88C
    return Ret(c);  // 000D10D7 ret
loc_000D10D8:
    c.eax = 0x7CF874u;  // 000D10D8 mov eax, 0x7CF874
    return Ret(c);  // 000D10DD ret
loc_000D10DE:
    c.eax = 0x7CF864u;  // 000D10DE mov eax, 0x7CF864
    return Ret(c);  // 000D10E3 ret
}

// Func_000D10C0 (000D10C0): not in the symbol list
void Func_000D10C0(X86Context& c) {
    c.eax = 0x7CF8C4u;  // 000D10C0 mov eax, 0x7CF8C4
    return Ret(c);  // 000D10C5 ret
}

// Func_000D11C0 (000D11C0): not in the symbol list
void Func_000D11C0(X86Context& c) {
    c.eax = 0x700u;  // 000D11C0 mov eax, 0x700
    return Ret(c);  // 000D11C5 ret
}

// Func_000D1980 (000D1980): not in the symbol list
void Func_000D1980(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x8C02D4u)));  // 000D1980 mov al, byte ptr [0x008C02D4]
    Push(c, 0x8C02D8u);  // 000D1985 push 0x8C02D8
    W8(0x8C02D8u, uint8_t((c.eax & 0xFF)));  // 000D198A mov byte ptr [0x008C02D8], al
    CallAt(c, 0x001E9D67, 0x000D1994);  // 000D198F call 0x001E9D67
    return Ret(c);  // 000D1994 ret
}

// Func_000D19A0 (000D19A0): not in the symbol list
void Func_000D19A0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x8C02D4u)));  // 000D19A0 mov al, byte ptr [0x008C02D4]
    Push(c, 0x8C02D8u);  // 000D19A5 push 0x8C02D8
    W8(0x8C02D8u, uint8_t((c.eax & 0xFF)));  // 000D19AA mov byte ptr [0x008C02D8], al
    CallAt(c, 0x001E9CC8, 0x000D19B4);  // 000D19AF call 0x001E9CC8
    return Ret(c);  // 000D19B4 ret
}

// Func_000D19C0 (000D19C0): not in the symbol list
void Func_000D19C0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x8C02D4u)));  // 000D19C0 mov al, byte ptr [0x008C02D4]
    Push(c, 0x8C02D8u);  // 000D19C5 push 0x8C02D8
    W8(0x8C02D8u, uint8_t((c.eax & 0xFF)));  // 000D19CA mov byte ptr [0x008C02D8], al
    CallAt(c, 0x001E9D67, 0x000D19D4);  // 000D19CF call 0x001E9D67
    return Ret(c);  // 000D19D4 ret
}

// Func_000D1C40 (000D1C40): not in the symbol list
void Func_000D1C40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x920AF4u);  // 000D1C40 mov eax, [0x00920AF4]
    Push(c, c.esi);  // 000D1C45 push esi
    c.esi = 0u;  // 000D1C46 xor esi, esi
    if (c.eax != c.esi) {  // 000D1C4A jz 0x000D1C5C
        Push(c, 0xFFFFFFEFu);  // 000D1C4C push 0xFFFFFFEF
        CallAt(c, 0x000D0C50, 0x000D1C53);  // 000D1C4E call 0x000D0C50
        c.esp = c.esp + 0x4u;  // 000D1C53 add esp, 0x04
        c.esi = Pop(c);  // 000D1C56 pop esi
        return Jump(c, 0x000D0C40);  // 000D1C57 jmp 0x000D0C40
    }
    c.eax = R32(c.esp + 0x8u);  // 000D1C5C mov eax, [esp+0x08]
    Push(c, c.eax);  // 000D1C60 push eax
    c.ecx = 0x920B00u;  // 000D1C61 mov ecx, 0x920B00
    W32(0x920AF4u, 0x3u);  // 000D1C66 mov dword ptr [0x00920AF4], 0x03
    CallAt(c, 0x000D0D10, 0x000D1C75);  // 000D1C70 call 0x000D0D10
    CallAt(c, 0x000D16A0, 0x000D1C7A);  // 000D1C75 call 0x000D16A0
    Push(c, c.eax);  // 000D1C7A push eax
    CallAt(c, 0x000D0C50, 0x000D1C80);  // 000D1C7B call 0x000D0C50
    c.esp = c.esp + 0x4u;  // 000D1C80 add esp, 0x04
    CallAt(c, 0x000D0C40, 0x000D1C88);  // 000D1C83 call 0x000D0C40
    if (c.eax == 0) goto loc_000D1CC5;  // 000D1C8A jz 0x000D1CC5
    CallAt(c, 0x000D1730, 0x000D1C91);  // 000D1C8C call 0x000D1730
    CallAt(c, 0x000D1300, 0x000D1C96);  // 000D1C91 call 0x000D1300
    Push(c, 0x82DFEBu);  // 000D1C96 push 0x82DFEB
    c.ecx = 0x920B00u;  // 000D1C9B mov ecx, 0x920B00
    CallAt(c, 0x000D0D10, 0x000D1CA5);  // 000D1CA0 call 0x000D0D10
    c.ecx = R32(0x920AF0u);  // 000D1CA5 mov ecx, [0x00920AF0]
    ua = c.ecx; ub = c.esi;
    c.eax = R32(0x920AF4u);  // 000D1CAD mov eax, [0x00920AF4]
    W32(0x920AF4u, c.esi);  // 000D1CB2 mov [0x00920AF4], esi
    if (ua == ub) goto loc_000D1CBF;  // 000D1CB8 jz 0x000D1CBF
    c.edx = R32(c.ecx);  // 000D1CBA mov edx, [ecx]
    Push(c, c.eax);  // 000D1CBC push eax
    CallAt(c, R32(c.edx), 0x000D1CBF);  // 000D1CBD call [edx]
loc_000D1CBF:
    c.esi = Pop(c);  // 000D1CBF pop esi
    return Jump(c, 0x000D0C40);  // 000D1CC0 jmp 0x000D0C40
loc_000D1CC5:
    c.ecx = 0x920B00u;  // 000D1CC5 mov ecx, 0x920B00
    CallAt(c, 0x000D0E30, 0x000D1CCF);  // 000D1CCA call 0x000D0E30
    Push(c, c.eax);  // 000D1CCF push eax
    CallAt(c, 0x000D17B0, 0x000D1CD5);  // 000D1CD0 call 0x000D17B0
    Push(c, c.eax);  // 000D1CD5 push eax
    CallAt(c, 0x000D0C50, 0x000D1CDB);  // 000D1CD6 call 0x000D0C50
    c.esp = c.esp + 0x8u;  // 000D1CDB add esp, 0x08
    CallAt(c, 0x000D0C40, 0x000D1CE3);  // 000D1CDE call 0x000D0C40
    if (c.eax != 0) {  // 000D1CE5 jz 0x000D1D20
        CallAt(c, 0x000D1730, 0x000D1CEC);  // 000D1CE7 call 0x000D1730
        CallAt(c, 0x000D1300, 0x000D1CF1);  // 000D1CEC call 0x000D1300
        Push(c, 0x82DFEBu);  // 000D1CF1 push 0x82DFEB
        c.ecx = 0x920B00u;  // 000D1CF6 mov ecx, 0x920B00
        CallAt(c, 0x000D0D10, 0x000D1D00);  // 000D1CFB call 0x000D0D10
        c.ecx = R32(0x920AF0u);  // 000D1D00 mov ecx, [0x00920AF0]
        ua = c.ecx; ub = c.esi;
        c.eax = R32(0x920AF4u);  // 000D1D08 mov eax, [0x00920AF4]
        W32(0x920AF4u, c.esi);  // 000D1D0D mov [0x00920AF4], esi
        if (ua == ub) goto loc_000D1CBF;  // 000D1D13 jz 0x000D1CBF
        c.edx = R32(c.ecx);  // 000D1D15 mov edx, [ecx]
        Push(c, c.eax);  // 000D1D17 push eax
        CallAt(c, R32(c.edx), 0x000D1D1A);  // 000D1D18 call [edx]
        c.esi = Pop(c);  // 000D1D1A pop esi
        return Jump(c, 0x000D0C40);  // 000D1D1B jmp 0x000D0C40
    }
    c.ecx = 0x920B00u;  // 000D1D20 mov ecx, 0x920B00
    CallAt(c, 0x000D0E30, 0x000D1D2A);  // 000D1D25 call 0x000D0E30
    Push(c, c.eax);  // 000D1D2A push eax
    CallAt(c, 0x000D1850, 0x000D1D30);  // 000D1D2B call 0x000D1850
    Push(c, c.eax);  // 000D1D30 push eax
    CallAt(c, 0x000D0C50, 0x000D1D36);  // 000D1D31 call 0x000D0C50
    c.esp = c.esp + 0x8u;  // 000D1D36 add esp, 0x08
    CallAt(c, 0x000D0C40, 0x000D1D3E);  // 000D1D39 call 0x000D0C40
    if (c.eax != 0) {  // 000D1D40 jz 0x000D1D7F
        CallAt(c, 0x000D1730, 0x000D1D47);  // 000D1D42 call 0x000D1730
        CallAt(c, 0x000D1300, 0x000D1D4C);  // 000D1D47 call 0x000D1300
        Push(c, 0x82DFEBu);  // 000D1D4C push 0x82DFEB
        c.ecx = 0x920B00u;  // 000D1D51 mov ecx, 0x920B00
        CallAt(c, 0x000D0D10, 0x000D1D5B);  // 000D1D56 call 0x000D0D10
        c.ecx = R32(0x920AF0u);  // 000D1D5B mov ecx, [0x00920AF0]
        ua = c.ecx; ub = c.esi;
        c.eax = R32(0x920AF4u);  // 000D1D63 mov eax, [0x00920AF4]
        W32(0x920AF4u, c.esi);  // 000D1D68 mov [0x00920AF4], esi
        if (ua == ub) goto loc_000D1CBF;  // 000D1D6E jz 0x000D1CBF
        c.edx = R32(c.ecx);  // 000D1D74 mov edx, [ecx]
        Push(c, c.eax);  // 000D1D76 push eax
        CallAt(c, R32(c.edx), 0x000D1D79);  // 000D1D77 call [edx]
        c.esi = Pop(c);  // 000D1D79 pop esi
        return Jump(c, 0x000D0C40);  // 000D1D7A jmp 0x000D0C40
    }
    CallAt(c, 0x000D1730, 0x000D1D84);  // 000D1D7F call 0x000D1730
    Push(c, c.eax);  // 000D1D84 push eax
    CallAt(c, 0x000D0C50, 0x000D1D8A);  // 000D1D85 call 0x000D0C50
    c.esp = c.esp + 0x4u;  // 000D1D8A add esp, 0x04
    CallAt(c, 0x000D0C40, 0x000D1D92);  // 000D1D8D call 0x000D0C40
    if (c.eax != 0) {  // 000D1D94 jz 0x000D1DCE
        CallAt(c, 0x000D1300, 0x000D1D9B);  // 000D1D96 call 0x000D1300
        Push(c, 0x82DFEBu);  // 000D1D9B push 0x82DFEB
        c.ecx = 0x920B00u;  // 000D1DA0 mov ecx, 0x920B00
        CallAt(c, 0x000D0D10, 0x000D1DAA);  // 000D1DA5 call 0x000D0D10
        c.ecx = R32(0x920AF0u);  // 000D1DAA mov ecx, [0x00920AF0]
        ua = c.ecx; ub = c.esi;
        c.eax = R32(0x920AF4u);  // 000D1DB2 mov eax, [0x00920AF4]
        W32(0x920AF4u, c.esi);  // 000D1DB7 mov [0x00920AF4], esi
        if (ua == ub) goto loc_000D1CBF;  // 000D1DBD jz 0x000D1CBF
        c.edx = R32(c.ecx);  // 000D1DC3 mov edx, [ecx]
        Push(c, c.eax);  // 000D1DC5 push eax
        CallAt(c, R32(c.edx), 0x000D1DC8);  // 000D1DC6 call [edx]
        c.esi = Pop(c);  // 000D1DC8 pop esi
        return Jump(c, 0x000D0C40);  // 000D1DC9 jmp 0x000D0C40
    }
    CallAt(c, 0x000D1300, 0x000D1DD3);  // 000D1DCE call 0x000D1300
    Push(c, 0x82DFEBu);  // 000D1DD3 push 0x82DFEB
    c.ecx = 0x920B00u;  // 000D1DD8 mov ecx, 0x920B00
    CallAt(c, 0x000D0D10, 0x000D1DE2);  // 000D1DDD call 0x000D0D10
    c.ecx = R32(0x920AF0u);  // 000D1DE2 mov ecx, [0x00920AF0]
    ua = c.ecx; ub = c.esi;
    c.eax = R32(0x920AF4u);  // 000D1DEA mov eax, [0x00920AF4]
    W32(0x920AF4u, c.esi);  // 000D1DEF mov [0x00920AF4], esi
    if (ua != ub) {  // 000D1DF5 jz 0x000D1DFC
        c.edx = R32(c.ecx);  // 000D1DF7 mov edx, [ecx]
        Push(c, c.eax);  // 000D1DF9 push eax
        CallAt(c, R32(c.edx), 0x000D1DFC);  // 000D1DFA call [edx]
    }
    c.esi = Pop(c);  // 000D1DFC pop esi
    return Jump(c, 0x000D0C40);  // 000D1DFD jmp 0x000D0C40
}

// Func_000D1EA0 (000D1EA0): not in the symbol list
void Func_000D1EA0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x8C02D4u)));  // 000D1EA0 mov al, byte ptr [0x008C02D4]
    Push(c, 0x8C02D8u);  // 000D1EA5 push 0x8C02D8
    W8(0x8C02D8u, uint8_t((c.eax & 0xFF)));  // 000D1EAA mov byte ptr [0x008C02D8], al
    CallAt(c, 0x001E9CC8, 0x000D1EB4);  // 000D1EAF call 0x001E9CC8
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x4u)));  // 000D1EB4 imul eax, [esp+0x04]
    c.edx = 0u;  // 000D1EB9 xor edx, edx
    return Ret(c);  // 000D1EBB ret
}

// Func_000D1EF0 (000D1EF0): not in the symbol list
void Func_000D1EF0(X86Context& c) {
    Push(c, c.ecx);  // 000D1EF0 push ecx
    c.ecx = R32(0x920EACu);  // 000D1EF1 mov ecx, [0x00920EAC]
    Push(c, 0x0u);  // 000D1EF7 push 0x00
    c.eax = c.esp + 0x4u;  // 000D1EF9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 000D1EFD push eax
    Push(c, 0x920D90u);  // 000D1EFE push 0x920D90
    Push(c, c.ecx);  // 000D1F03 push ecx
    CallAt(c, 0x001E7CF1, 0x000D1F09);  // 000D1F04 call 0x001E7CF1
    if (c.eax == 0) {  // 000D1F0B jnz 0x000D1F23
        CallAt(c, 0x001E7C84, 0x000D1F12);  // 000D1F0D call 0x001E7C84
        c.eax = c.eax - 0x48Fu;  // 000D1F12 sub eax, 0x48F
        c.eax = 0u - c.eax;  // 000D1F17 neg eax
        c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 000D1F19 sbb eax, eax
        c.eax = c.eax & 0xFFFFFFF9u;  // 000D1F1B and eax, 0xFFFFFFF9
        c.eax = c.eax + 0xFFFFFFF6u;  // 000D1F1E add eax, 0xFFFFFFF6
        c.ecx = Pop(c);  // 000D1F21 pop ecx
        return Ret(c);  // 000D1F22 ret
    }
    c.eax = R32(0x920D98u);  // 000D1F23 mov eax, [0x00920D98]
    c.edx = R32(c.esp);  // 000D1F28 mov edx, [esp]
    c.eax = c.eax + c.edx;  // 000D1F2B add eax, edx
    W32(0x920D98u, c.eax);  // 000D1F2D mov [0x00920D98], eax
    CallAt(c, 0x000D0D00, 0x000D1F37);  // 000D1F32 call 0x000D0D00
    if (R32(0x920D98u) >= c.eax) {  // 000D1F3D jb 0x000D1F48
        CallAt(c, 0x000D12C0, 0x000D1F44);  // 000D1F3F call 0x000D12C0
        c.eax = 0u;  // 000D1F44 xor eax, eax
        c.ecx = Pop(c);  // 000D1F46 pop ecx
        return Ret(c);  // 000D1F47 ret
    }
    SetLow8(c.eax, uint32_t(R8(0x8C02D4u)));  // 000D1F48 mov al, byte ptr [0x008C02D4]
    Push(c, 0x920D90u);  // 000D1F4D push 0x920D90
    Push(c, 0x0u);  // 000D1F52 push 0x00
    Push(c, 0x8C02D8u);  // 000D1F54 push 0x8C02D8
    W8(0x8C02D8u, uint8_t((c.eax & 0xFF)));  // 000D1F59 mov byte ptr [0x008C02D8], al
    CallAt(c, 0x001E9D67, 0x000D1F63);  // 000D1F5E call 0x001E9D67
    Push(c, c.eax);  // 000D1F63 push eax
    CallAt(c, 0x000D0CF0, 0x000D1F69);  // 000D1F64 call 0x000D0CF0
    c.edx = R32(0x920D98u);  // 000D1F69 mov edx, [0x00920D98]
    c.ecx = R32(0x920EACu);  // 000D1F6F mov ecx, [0x00920EAC]
    c.eax = c.eax + c.edx;  // 000D1F75 add eax, edx
    Push(c, c.eax);  // 000D1F77 push eax
    Push(c, c.ecx);  // 000D1F78 push ecx
    CallAt(c, 0x001E8017, 0x000D1F7E);  // 000D1F79 call 0x001E8017
    c.eax = 0xFFFFFFEFu;  // 000D1F7E mov eax, 0xFFFFFFEF
    c.ecx = Pop(c);  // 000D1F83 pop ecx
    return Ret(c);  // 000D1F84 ret
}

// Func_000D1F90 (000D1F90): not in the symbol list
void Func_000D1F90(X86Context& c) {
    Push(c, c.ecx);  // 000D1F90 push ecx
    c.ecx = R32(0x920EACu);  // 000D1F91 mov ecx, [0x00920EAC]
    Push(c, c.esi);  // 000D1F97 push esi
    Push(c, 0x0u);  // 000D1F98 push 0x00
    c.eax = c.esp + 0x8u;  // 000D1F9A lea eax, [esp+0x08]
    Push(c, c.eax);  // 000D1F9E push eax
    Push(c, 0x920D90u);  // 000D1F9F push 0x920D90
    Push(c, c.ecx);  // 000D1FA4 push ecx
    CallAt(c, 0x001E7CF1, 0x000D1FAA);  // 000D1FA5 call 0x001E7CF1
    if (c.eax != 0) goto loc_000D1FC6;  // 000D1FAC jnz 0x000D1FC6
    CallAt(c, 0x001E7C84, 0x000D1FB3);  // 000D1FAE call 0x001E7C84
    if (c.eax != 0x26u) goto loc_000D2064;  // 000D1FB6 jnz 0x000D2064
loc_000D1FBC:
    CallAt(c, 0x000D12C0, 0x000D1FC1);  // 000D1FBC call 0x000D12C0
    c.eax = 0u;  // 000D1FC1 xor eax, eax
    c.esi = Pop(c);  // 000D1FC3 pop esi
    c.ecx = Pop(c);  // 000D1FC4 pop ecx
    return Ret(c);  // 000D1FC5 ret
loc_000D1FC6:
    c.eax = R32(0x920D98u);  // 000D1FC6 mov eax, [0x00920D98]
    c.edx = R32(c.esp + 0x4u);  // 000D1FCB mov edx, [esp+0x04]
    c.eax = c.eax + c.edx;  // 000D1FCF add eax, edx
    W32(0x920D98u, c.eax);  // 000D1FD1 mov [0x00920D98], eax
    c.eax = R32(0x920EACu);  // 000D1FD6 mov eax, [0x00920EAC]
    Push(c, 0x0u);  // 000D1FDB push 0x00
    Push(c, c.eax);  // 000D1FDD push eax
    CallAt(c, 0x001E84E1, 0x000D1FE3);  // 000D1FDE call 0x001E84E1
    c.esi = c.eax;  // 000D1FE3 mov esi, eax
    CallAt(c, 0x000D0D00, 0x000D1FEA);  // 000D1FE5 call 0x000D0D00
    if (c.esi != c.eax) goto loc_000D207D;  // 000D1FEC jnz 0x000D207D
    SetLow8(c.ecx, uint32_t(R8(0x8C02D4u)));  // 000D1FF2 mov cl, byte ptr [0x008C02D4]
    Push(c, 0x8C02D8u);  // 000D1FF8 push 0x8C02D8
    W8(0x8C02D8u, uint8_t((c.ecx & 0xFF)));  // 000D1FFD mov byte ptr [0x008C02D8], cl
    CallAt(c, 0x001E9D67, 0x000D2008);  // 000D2003 call 0x001E9D67
    c.edx = R32(0x920D98u);  // 000D2008 mov edx, [0x00920D98]
    c.esi = c.eax + c.edx * 1;  // 000D200E lea esi, [eax+edx*1]
    CallAt(c, 0x000D0D00, 0x000D2016);  // 000D2011 call 0x000D0D00
    if (c.esi > c.eax) goto loc_000D206C;  // 000D2018 jnbe 0x000D206C
    SetLow8(c.eax, uint32_t(R8(0x8C02D4u)));  // 000D201A mov al, byte ptr [0x008C02D4]
    Push(c, 0x8C02D8u);  // 000D201F push 0x8C02D8
    W8(0x8C02D8u, uint8_t((c.eax & 0xFF)));  // 000D2024 mov byte ptr [0x008C02D8], al
    CallAt(c, 0x001E9D67, 0x000D202E);  // 000D2029 call 0x001E9D67
    Push(c, 0x920D90u);  // 000D202E push 0x920D90
    Push(c, 0x0u);  // 000D2033 push 0x00
    Push(c, c.eax);  // 000D2035 push eax
    CallAt(c, 0x000D0CF0, 0x000D203B);  // 000D2036 call 0x000D0CF0
    c.eax = c.eax + R32(0x920D98u);  // 000D203B add eax, [0x00920D98]
    c.ecx = R32(0x920EACu);  // 000D2041 mov ecx, [0x00920EAC]
    Push(c, c.eax);  // 000D2047 push eax
    Push(c, c.ecx);  // 000D2048 push ecx
    CallAt(c, 0x001E7F2A, 0x000D204E);  // 000D2049 call 0x001E7F2A
    if (c.eax != 0) goto loc_000D1FBC;  // 000D2050 jnz 0x000D1FBC
    CallAt(c, 0x001E7C84, 0x000D205B);  // 000D2056 call 0x001E7C84
    if (c.eax == 0x26u) goto loc_000D1FBC;  // 000D205E jz 0x000D1FBC
loc_000D2064:
    c.eax = 0xFFFFFFEFu;  // 000D2064 mov eax, 0xFFFFFFEF
    c.esi = Pop(c);  // 000D2069 pop esi
    c.ecx = Pop(c);  // 000D206A pop ecx
    return Ret(c);  // 000D206B ret
loc_000D206C:
    CallAt(c, 0x000D0D00, 0x000D2071);  // 000D206C call 0x000D0D00
    if (R32(0x920D98u) == c.eax) goto loc_000D1FBC;  // 000D2077 jz 0x000D1FBC
loc_000D207D:
    CallAt(c, 0x000D12C0, 0x000D2082);  // 000D207D call 0x000D12C0
    c.eax = c.eax | 0xFFFFFFFFu;  // 000D2082 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 000D2085 pop esi
    c.ecx = Pop(c);  // 000D2086 pop ecx
    return Ret(c);  // 000D2087 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000D0F60) { decomp::exact::Func_000D0F60(ctx); }
DECOMP_FUNC(000D0FB0) { decomp::exact::Func_000D0FB0(ctx); }
DECOMP_FUNC(000D0FD0) { decomp::exact::Func_000D0FD0(ctx); }
DECOMP_FUNC(000D0FF0) { decomp::exact::Func_000D0FF0(ctx); }
DECOMP_FUNC(000D1010) { decomp::exact::Func_000D1010(ctx); }
DECOMP_FUNC(000D1030) { decomp::exact::Func_000D1030(ctx); }
DECOMP_FUNC(000D10C0) { decomp::exact::Func_000D10C0(ctx); }
DECOMP_FUNC(000D11C0) { decomp::exact::Func_000D11C0(ctx); }
DECOMP_FUNC(000D1980) { decomp::exact::Func_000D1980(ctx); }
DECOMP_FUNC(000D19A0) { decomp::exact::Func_000D19A0(ctx); }
DECOMP_FUNC(000D19C0) { decomp::exact::Func_000D19C0(ctx); }
DECOMP_FUNC(000D1C40) { decomp::exact::Func_000D1C40(ctx); }
DECOMP_FUNC(000D1EA0) { decomp::exact::Func_000D1EA0(ctx); }
DECOMP_FUNC(000D1EF0) { decomp::exact::Func_000D1EF0(ctx); }
DECOMP_FUNC(000D1F90) { decomp::exact::Func_000D1F90(ctx); }
