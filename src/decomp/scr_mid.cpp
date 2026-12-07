// Middle-sized script functions: the script system's destructors and registrations, entity field updates for
// tracking, sounds, vehicles and turrets, key array maps, and the CRT's strcat and strstr.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// ScrLevelData_Dtor: a script level data object (vtable 0x7f8af8) destroyed: its maps, arrays and script strings released in turn, under its SEH frame
void ScrLevelData_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011AB50 push 0xFFFFFFFF
    Push(c, 0x33EEC7u);  // 0011AB52 push 0x33EEC7
    c.eax = R32(c.fs_base);  // 0011AB57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011AB5D push eax
    W32(c.fs_base, c.esp);  // 0011AB5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011AB65 push ecx
    Push(c, c.esi);  // 0011AB66 push esi
    c.esi = c.ecx;  // 0011AB67 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011AB69 mov [esp+0x04], esi
    W32(c.esi, 0x7F8AF8u);  // 0011AB6D mov dword ptr [esi], 0x7F8AF8
    c.ecx = c.esi + 0x1D8u;  // 0011AB73 lea ecx, [esi+0x1D8]
    W32(c.esp + 0x10u, 0x11u);  // 0011AB79 mov dword ptr [esp+0x10], 0x11
    CallAt(c, 0x00461B50, 0x0011AB86);  // 0011AB81 call 0x00461B50
    c.ecx = c.esi + 0x1C8u;  // 0011AB86 lea ecx, [esi+0x1C8]
    W8(c.esp + 0x10u, uint8_t(0x10u));  // 0011AB8C mov byte ptr [esp+0x10], 0x10
    CallAt(c, 0x0011D640, 0x0011AB96);  // 0011AB91 call 0x0011D640
    c.ecx = c.esi + 0x1C4u;  // 0011AB96 lea ecx, [esi+0x1C4]
    W8(c.esp + 0x10u, uint8_t(0xFu));  // 0011AB9C mov byte ptr [esp+0x10], 0x0F
    CallAt(c, 0x0011D640, 0x0011ABA6);  // 0011ABA1 call 0x0011D640
    c.ecx = c.esi + 0x19Cu;  // 0011ABA6 lea ecx, [esi+0x19C]
    W8(c.esp + 0x10u, uint8_t(0xEu));  // 0011ABAC mov byte ptr [esp+0x10], 0x0E
    CallAt(c, 0x00461B50, 0x0011ABB6);  // 0011ABB1 call 0x00461B50
    c.ecx = c.esi + 0x160u;  // 0011ABB6 lea ecx, [esi+0x160]
    W8(c.esp + 0x10u, uint8_t(0xDu));  // 0011ABBC mov byte ptr [esp+0x10], 0x0D
    CallAt(c, 0x00465720, 0x0011ABC6);  // 0011ABC1 call 0x00465720
    c.ecx = c.esi + 0x124u;  // 0011ABC6 lea ecx, [esi+0x124]
    W8(c.esp + 0x10u, uint8_t(0xCu));  // 0011ABCC mov byte ptr [esp+0x10], 0x0C
    CallAt(c, 0x00461AE0, 0x0011ABD6);  // 0011ABD1 call 0x00461AE0
    c.ecx = c.esi + 0xFCu;  // 0011ABD6 lea ecx, [esi+0xFC]
    W8(c.esp + 0x10u, uint8_t(0xBu));  // 0011ABDC mov byte ptr [esp+0x10], 0x0B
    CallAt(c, 0x0045EC50, 0x0011ABE6);  // 0011ABE1 call 0x0045EC50
    c.eax = R32(c.esi + 0xE4u);  // 0011ABE6 mov eax, [esi+0xE4]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0xAu));  // 0011ABEE mov byte ptr [esp+0x10], 0x0A
    if (ua != 0) {  // 0011ABF3 jz 0x0011ABFE
        Push(c, c.eax);  // 0011ABF5 push eax
        CallAt(c, 0x002F5E10, 0x0011ABFB);  // 0011ABF6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011ABFB add esp, 0x04
    }
    c.eax = R32(c.esi + 0xD0u);  // 0011ABFE mov eax, [esi+0xD0]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x9u));  // 0011AC06 mov byte ptr [esp+0x10], 0x09
    if (ua != 0) {  // 0011AC0B jz 0x0011AC16
        Push(c, c.eax);  // 0011AC0D push eax
        CallAt(c, 0x002F5E10, 0x0011AC13);  // 0011AC0E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AC13 add esp, 0x04
    }
    c.ecx = c.esi + 0xA4u;  // 0011AC16 lea ecx, [esi+0xA4]
    W8(c.esp + 0x10u, uint8_t(0x8u));  // 0011AC1C mov byte ptr [esp+0x10], 0x08
    CallAt(c, 0x00460F10, 0x0011AC26);  // 0011AC21 call 0x00460F10
    c.eax = R32(c.esi + 0x98u);  // 0011AC26 mov eax, [esi+0x98]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x7u));  // 0011AC2E mov byte ptr [esp+0x10], 0x07
    if (ua != 0) {  // 0011AC33 jz 0x0011AC3E
        Push(c, c.eax);  // 0011AC35 push eax
        CallAt(c, 0x002F5E10, 0x0011AC3B);  // 0011AC36 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AC3B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x8Cu);  // 0011AC3E mov eax, [esi+0x8C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x6u));  // 0011AC46 mov byte ptr [esp+0x10], 0x06
    if (ua != 0) {  // 0011AC4B jz 0x0011AC56
        Push(c, c.eax);  // 0011AC4D push eax
        CallAt(c, 0x002F5E10, 0x0011AC53);  // 0011AC4E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AC53 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x78u);  // 0011AC56 mov eax, [esi+0x78]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x5u));  // 0011AC5B mov byte ptr [esp+0x10], 0x05
    if (ua != 0) {  // 0011AC60 jz 0x0011AC6B
        Push(c, c.eax);  // 0011AC62 push eax
        CallAt(c, 0x002F5E10, 0x0011AC68);  // 0011AC63 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AC68 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x6Cu);  // 0011AC6B mov eax, [esi+0x6C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x4u));  // 0011AC70 mov byte ptr [esp+0x10], 0x04
    if (ua != 0) {  // 0011AC75 jz 0x0011AC80
        Push(c, c.eax);  // 0011AC77 push eax
        CallAt(c, 0x002F5E10, 0x0011AC7D);  // 0011AC78 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AC7D add esp, 0x04
    }
    c.ecx = c.esi + 0x64u;  // 0011AC80 lea ecx, [esi+0x64]
    W8(c.esp + 0x10u, uint8_t(0x3u));  // 0011AC83 mov byte ptr [esp+0x10], 0x03
    CallAt(c, 0x0011D640, 0x0011AC8D);  // 0011AC88 call 0x0011D640
    c.eax = R32(c.esi + 0x50u);  // 0011AC8D mov eax, [esi+0x50]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0011AC92 mov byte ptr [esp+0x10], 0x02
    if (ua != 0) {  // 0011AC97 jz 0x0011ACA2
        Push(c, c.eax);  // 0011AC99 push eax
        CallAt(c, 0x002F5E10, 0x0011AC9F);  // 0011AC9A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AC9F add esp, 0x04
    }
    Push(c, c.edi);  // 0011ACA2 push edi
    c.ecx = c.esi + 0x28u;  // 0011ACA3 lea ecx, [esi+0x28]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0011ACA6 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0045EBE0, 0x0011ACB0);  // 0011ACAB call 0x0045EBE0
    c.edi = R32(c.esi + 0x18u);  // 0011ACB0 mov edi, [esi+0x18]
    ua = c.edi;
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011ACB5 mov byte ptr [esp+0x14], 0x00
    if (ua == 0) goto loc_0011ACE2;  // 0011ACBA jz 0x0011ACE2
    c.eax = R32(c.esi + 0x20u);  // 0011ACBC mov eax, [esi+0x20]
    Push(c, c.ebx);  // 0011ACBF push ebx
    c.ebx = c.edi + c.eax * 4;  // 0011ACC0 lea ebx, [edi+eax*4]
    if (c.edi == c.ebx) goto loc_0011ACD5;  // 0011ACC5 jz 0x0011ACD5
loc_0011ACC7:
    c.ecx = c.edi;  // 0011ACC7 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0011ACCE);  // 0011ACC9 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0011ACCE add edi, 0x04
    if (c.edi != c.ebx) goto loc_0011ACC7;  // 0011ACD3 jnz 0x0011ACC7
loc_0011ACD5:
    c.ecx = R32(c.esi + 0x18u);  // 0011ACD5 mov ecx, [esi+0x18]
    Push(c, c.ecx);  // 0011ACD8 push ecx
    CallAt(c, 0x002F5E10, 0x0011ACDE);  // 0011ACD9 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011ACDE add esp, 0x04
    c.ebx = Pop(c);  // 0011ACE1 pop ebx
loc_0011ACE2:
    c.esi = R32(c.esi + 0xCu);  // 0011ACE2 mov esi, [esi+0x0C]
    ua = c.esi;
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0011ACE7 mov dword ptr [esp+0x14], 0xFFFFFFFF
    c.edi = Pop(c);  // 0011ACEF pop edi
    if (ua != 0) {  // 0011ACF0 jz 0x0011ACFB
        Push(c, c.esi);  // 0011ACF2 push esi
        CallAt(c, 0x002F5E10, 0x0011ACF8);  // 0011ACF3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011ACF8 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 0011ACFB mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011ACFF pop esi
    W32(c.fs_base, c.ecx);  // 0011AD00 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011AD07 add esp, 0x10
    return Ret(c);  // 0011AD0A ret
}

// ScrSystemBase_Dtor: the script system's base (vtable 0x7f8b00) destroyed: its maps, arrays and script strings released in turn, under its SEH frame
void ScrSystemBase_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011AD40 push 0xFFFFFFFF
    Push(c, 0x33F188u);  // 0011AD42 push 0x33F188
    c.eax = R32(c.fs_base);  // 0011AD47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011AD4D push eax
    W32(c.fs_base, c.esp);  // 0011AD4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011AD55 push ecx
    Push(c, c.esi);  // 0011AD56 push esi
    c.esi = c.ecx;  // 0011AD57 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011AD59 mov [esp+0x04], esi
    W32(c.esi, 0x7F8B00u);  // 0011AD5D mov dword ptr [esi], 0x7F8B00
    c.ecx = c.esi + 0x814u;  // 0011AD63 lea ecx, [esi+0x814]
    W32(c.esp + 0x10u, 0x30u);  // 0011AD69 mov dword ptr [esp+0x10], 0x30
    CallAt(c, 0x00461BC0, 0x0011AD76);  // 0011AD71 call 0x00461BC0
    c.ecx = c.esi + 0x810u;  // 0011AD76 lea ecx, [esi+0x810]
    W8(c.esp + 0x10u, uint8_t(0x2Fu));  // 0011AD7C mov byte ptr [esp+0x10], 0x2F
    CallAt(c, 0x0011D640, 0x0011AD86);  // 0011AD81 call 0x0011D640
    c.eax = R32(c.esi + 0x7FCu);  // 0011AD86 mov eax, [esi+0x7FC]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x2Eu));  // 0011AD8E mov byte ptr [esp+0x10], 0x2E
    if (ua != 0) {  // 0011AD93 jz 0x0011AD9E
        Push(c, c.eax);  // 0011AD95 push eax
        CallAt(c, 0x002F5E10, 0x0011AD9B);  // 0011AD96 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AD9B add esp, 0x04
    }
    c.ecx = c.esi + 0x7C8u;  // 0011AD9E lea ecx, [esi+0x7C8]
    W8(c.esp + 0x10u, uint8_t(0x2Du));  // 0011ADA4 mov byte ptr [esp+0x10], 0x2D
    CallAt(c, 0x0045EC50, 0x0011ADAE);  // 0011ADA9 call 0x0045EC50
    c.ecx = c.esi + 0x7A0u;  // 0011ADAE lea ecx, [esi+0x7A0]
    W8(c.esp + 0x10u, uint8_t(0x2Cu));  // 0011ADB4 mov byte ptr [esp+0x10], 0x2C
    CallAt(c, 0x0045EC50, 0x0011ADBE);  // 0011ADB9 call 0x0045EC50
    c.eax = R32(c.esi + 0x790u);  // 0011ADBE mov eax, [esi+0x790]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x2Bu));  // 0011ADC6 mov byte ptr [esp+0x10], 0x2B
    if (ua != 0) {  // 0011ADCB jz 0x0011ADD6
        Push(c, c.eax);  // 0011ADCD push eax
        CallAt(c, 0x002F5E10, 0x0011ADD3);  // 0011ADCE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011ADD3 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x784u);  // 0011ADD6 mov eax, [esi+0x784]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x2Au));  // 0011ADDE mov byte ptr [esp+0x10], 0x2A
    if (ua != 0) {  // 0011ADE3 jz 0x0011ADEE
        Push(c, c.eax);  // 0011ADE5 push eax
        CallAt(c, 0x002F5E10, 0x0011ADEB);  // 0011ADE6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011ADEB add esp, 0x04
    }
    c.eax = R32(c.esi + 0x770u);  // 0011ADEE mov eax, [esi+0x770]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x29u));  // 0011ADF6 mov byte ptr [esp+0x10], 0x29
    if (ua != 0) {  // 0011ADFB jz 0x0011AE06
        Push(c, c.eax);  // 0011ADFD push eax
        CallAt(c, 0x002F5E10, 0x0011AE03);  // 0011ADFE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AE03 add esp, 0x04
    }
    c.ecx = c.esi + 0x744u;  // 0011AE06 lea ecx, [esi+0x744]
    W8(c.esp + 0x10u, uint8_t(0x28u));  // 0011AE0C mov byte ptr [esp+0x10], 0x28
    CallAt(c, 0x00463200, 0x0011AE16);  // 0011AE11 call 0x00463200
    c.ecx = c.esi + 0x71Cu;  // 0011AE16 lea ecx, [esi+0x71C]
    W8(c.esp + 0x10u, uint8_t(0x27u));  // 0011AE1C mov byte ptr [esp+0x10], 0x27
    CallAt(c, 0x0045EC50, 0x0011AE26);  // 0011AE21 call 0x0045EC50
    c.ecx = c.esi + 0x6F0u;  // 0011AE26 lea ecx, [esi+0x6F0]
    W8(c.esp + 0x10u, uint8_t(0x26u));  // 0011AE2C mov byte ptr [esp+0x10], 0x26
    CallAt(c, 0x00465830, 0x0011AE36);  // 0011AE31 call 0x00465830
    c.ecx = c.esi + 0x6E8u;  // 0011AE36 lea ecx, [esi+0x6E8]
    W8(c.esp + 0x10u, uint8_t(0x25u));  // 0011AE3C mov byte ptr [esp+0x10], 0x25
    CallAt(c, 0x0011D640, 0x0011AE46);  // 0011AE41 call 0x0011D640
    c.ecx = c.esi + 0x6BCu;  // 0011AE46 lea ecx, [esi+0x6BC]
    W8(c.esp + 0x10u, uint8_t(0x24u));  // 0011AE4C mov byte ptr [esp+0x10], 0x24
    CallAt(c, 0x0045EBE0, 0x0011AE56);  // 0011AE51 call 0x0045EBE0
    c.ecx = c.esi + 0x6B8u;  // 0011AE56 lea ecx, [esi+0x6B8]
    W8(c.esp + 0x10u, uint8_t(0x23u));  // 0011AE5C mov byte ptr [esp+0x10], 0x23
    CallAt(c, 0x0011D640, 0x0011AE66);  // 0011AE61 call 0x0011D640
    c.ecx = c.esi + 0x690u;  // 0011AE66 lea ecx, [esi+0x690]
    W8(c.esp + 0x10u, uint8_t(0x22u));  // 0011AE6C mov byte ptr [esp+0x10], 0x22
    CallAt(c, 0x0045EC50, 0x0011AE76);  // 0011AE71 call 0x0045EC50
    c.eax = R32(c.esi + 0x684u);  // 0011AE76 mov eax, [esi+0x684]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x21u));  // 0011AE7E mov byte ptr [esp+0x10], 0x21
    if (ua != 0) {  // 0011AE83 jz 0x0011AE8E
        Push(c, c.eax);  // 0011AE85 push eax
        CallAt(c, 0x002F5E10, 0x0011AE8B);  // 0011AE86 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AE8B add esp, 0x04
    }
    c.ecx = c.esi + 0x65Cu;  // 0011AE8E lea ecx, [esi+0x65C]
    W8(c.esp + 0x10u, uint8_t(0x20u));  // 0011AE94 mov byte ptr [esp+0x10], 0x20
    CallAt(c, 0x0045EC50, 0x0011AE9E);  // 0011AE99 call 0x0045EC50
    c.ecx = c.esi + 0x634u;  // 0011AE9E lea ecx, [esi+0x634]
    W8(c.esp + 0x10u, uint8_t(0x1Fu));  // 0011AEA4 mov byte ptr [esp+0x10], 0x1F
    CallAt(c, 0x00464B70, 0x0011AEAE);  // 0011AEA9 call 0x00464B70
    c.ecx = c.esi + 0x604u;  // 0011AEAE lea ecx, [esi+0x604]
    W8(c.esp + 0x10u, uint8_t(0x1Eu));  // 0011AEB4 mov byte ptr [esp+0x10], 0x1E
    CallAt(c, 0x0045EBE0, 0x0011AEBE);  // 0011AEB9 call 0x0045EBE0
    c.ecx = c.esi + 0x5DCu;  // 0011AEBE lea ecx, [esi+0x5DC]
    W8(c.esp + 0x10u, uint8_t(0x1Du));  // 0011AEC4 mov byte ptr [esp+0x10], 0x1D
    CallAt(c, 0x00464B00, 0x0011AECE);  // 0011AEC9 call 0x00464B00
    c.ecx = c.esi + 0x5B0u;  // 0011AECE lea ecx, [esi+0x5B0]
    W8(c.esp + 0x10u, uint8_t(0x1Cu));  // 0011AED4 mov byte ptr [esp+0x10], 0x1C
    CallAt(c, 0x00463200, 0x0011AEDE);  // 0011AED9 call 0x00463200
    c.ecx = c.esi + 0x57Cu;  // 0011AEDE lea ecx, [esi+0x57C]
    W8(c.esp + 0x10u, uint8_t(0x1Bu));  // 0011AEE4 mov byte ptr [esp+0x10], 0x1B
    CallAt(c, 0x0045EBE0, 0x0011AEEE);  // 0011AEE9 call 0x0045EBE0
    c.ecx = c.esi + 0x554u;  // 0011AEEE lea ecx, [esi+0x554]
    W8(c.esp + 0x10u, uint8_t(0x1Au));  // 0011AEF4 mov byte ptr [esp+0x10], 0x1A
    CallAt(c, 0x0045EC50, 0x0011AEFE);  // 0011AEF9 call 0x0045EC50
    c.eax = R32(c.esi + 0x548u);  // 0011AEFE mov eax, [esi+0x548]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x19u));  // 0011AF06 mov byte ptr [esp+0x10], 0x19
    if (ua != 0) {  // 0011AF0B jz 0x0011AF16
        Push(c, c.eax);  // 0011AF0D push eax
        CallAt(c, 0x002F5E10, 0x0011AF13);  // 0011AF0E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AF13 add esp, 0x04
    }
    c.ecx = c.esi + 0x51Cu;  // 0011AF16 lea ecx, [esi+0x51C]
    W8(c.esp + 0x10u, uint8_t(0x18u));  // 0011AF1C mov byte ptr [esp+0x10], 0x18
    CallAt(c, 0x0045EC50, 0x0011AF26);  // 0011AF21 call 0x0045EC50
    c.eax = R32(c.esi + 0x50Cu);  // 0011AF26 mov eax, [esi+0x50C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x17u));  // 0011AF2E mov byte ptr [esp+0x10], 0x17
    if (ua != 0) {  // 0011AF33 jz 0x0011AF3E
        Push(c, c.eax);  // 0011AF35 push eax
        CallAt(c, 0x002F5E10, 0x0011AF3B);  // 0011AF36 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AF3B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x4F8u);  // 0011AF3E mov eax, [esi+0x4F8]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x16u));  // 0011AF46 mov byte ptr [esp+0x10], 0x16
    if (ua != 0) {  // 0011AF4B jz 0x0011AF56
        Push(c, c.eax);  // 0011AF4D push eax
        CallAt(c, 0x002F5E10, 0x0011AF53);  // 0011AF4E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AF53 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x4ECu);  // 0011AF56 mov eax, [esi+0x4EC]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x15u));  // 0011AF5E mov byte ptr [esp+0x10], 0x15
    if (ua != 0) {  // 0011AF63 jz 0x0011AF6E
        Push(c, c.eax);  // 0011AF65 push eax
        CallAt(c, 0x002F5E10, 0x0011AF6B);  // 0011AF66 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AF6B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x4E0u);  // 0011AF6E mov eax, [esi+0x4E0]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x14u));  // 0011AF76 mov byte ptr [esp+0x10], 0x14
    if (ua != 0) {  // 0011AF7B jz 0x0011AF86
        Push(c, c.eax);  // 0011AF7D push eax
        CallAt(c, 0x002F5E10, 0x0011AF83);  // 0011AF7E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AF83 add esp, 0x04
    }
    c.ecx = c.esi + 0x4B4u;  // 0011AF86 lea ecx, [esi+0x4B4]
    W8(c.esp + 0x10u, uint8_t(0x13u));  // 0011AF8C mov byte ptr [esp+0x10], 0x13
    CallAt(c, 0x0045EC50, 0x0011AF96);  // 0011AF91 call 0x0045EC50
    c.ecx = c.esi + 0x4B0u;  // 0011AF96 lea ecx, [esi+0x4B0]
    W8(c.esp + 0x10u, uint8_t(0x12u));  // 0011AF9C mov byte ptr [esp+0x10], 0x12
    CallAt(c, 0x0011D640, 0x0011AFA6);  // 0011AFA1 call 0x0011D640
    c.ecx = c.esi + 0x488u;  // 0011AFA6 lea ecx, [esi+0x488]
    W8(c.esp + 0x10u, uint8_t(0x11u));  // 0011AFAC mov byte ptr [esp+0x10], 0x11
    CallAt(c, 0x0045EBE0, 0x0011AFB6);  // 0011AFB1 call 0x0045EBE0
    c.ecx = c.esi + 0x480u;  // 0011AFB6 lea ecx, [esi+0x480]
    W8(c.esp + 0x10u, uint8_t(0x10u));  // 0011AFBC mov byte ptr [esp+0x10], 0x10
    CallAt(c, 0x0011D640, 0x0011AFC6);  // 0011AFC1 call 0x0011D640
    c.ecx = c.esi + 0x458u;  // 0011AFC6 lea ecx, [esi+0x458]
    W8(c.esp + 0x10u, uint8_t(0xFu));  // 0011AFCC mov byte ptr [esp+0x10], 0x0F
    CallAt(c, 0x0045EBE0, 0x0011AFD6);  // 0011AFD1 call 0x0045EBE0
    c.ecx = c.esi + 0x430u;  // 0011AFD6 lea ecx, [esi+0x430]
    W8(c.esp + 0x10u, uint8_t(0xEu));  // 0011AFDC mov byte ptr [esp+0x10], 0x0E
    CallAt(c, 0x0045EC50, 0x0011AFE6);  // 0011AFE1 call 0x0045EC50
    c.ecx = c.esi + 0x408u;  // 0011AFE6 lea ecx, [esi+0x408]
    W8(c.esp + 0x10u, uint8_t(0xDu));  // 0011AFEC mov byte ptr [esp+0x10], 0x0D
    CallAt(c, 0x00462320, 0x0011AFF6);  // 0011AFF1 call 0x00462320
    c.ecx = c.esi + 0x3E0u;  // 0011AFF6 lea ecx, [esi+0x3E0]
    W8(c.esp + 0x10u, uint8_t(0xCu));  // 0011AFFC mov byte ptr [esp+0x10], 0x0C
    CallAt(c, 0x0045EC50, 0x0011B006);  // 0011B001 call 0x0045EC50
    c.ecx = c.esi + 0x3B4u;  // 0011B006 lea ecx, [esi+0x3B4]
    W8(c.esp + 0x10u, uint8_t(0xBu));  // 0011B00C mov byte ptr [esp+0x10], 0x0B
    CallAt(c, 0x0045EC50, 0x0011B016);  // 0011B011 call 0x0045EC50
    c.ecx = c.esi + 0x388u;  // 0011B016 lea ecx, [esi+0x388]
    W8(c.esp + 0x10u, uint8_t(0xAu));  // 0011B01C mov byte ptr [esp+0x10], 0x0A
    CallAt(c, 0x0045EBE0, 0x0011B026);  // 0011B021 call 0x0045EBE0
    c.ecx = c.esi + 0x35Cu;  // 0011B026 lea ecx, [esi+0x35C]
    W8(c.esp + 0x10u, uint8_t(0x9u));  // 0011B02C mov byte ptr [esp+0x10], 0x09
    CallAt(c, 0x0045EC50, 0x0011B036);  // 0011B031 call 0x0045EC50
    c.ecx = c.esi + 0x358u;  // 0011B036 lea ecx, [esi+0x358]
    W8(c.esp + 0x10u, uint8_t(0x8u));  // 0011B03C mov byte ptr [esp+0x10], 0x08
    CallAt(c, 0x0011D640, 0x0011B046);  // 0011B041 call 0x0011D640
    c.ecx = c.esi + 0x32Cu;  // 0011B046 lea ecx, [esi+0x32C]
    W8(c.esp + 0x10u, uint8_t(0x7u));  // 0011B04C mov byte ptr [esp+0x10], 0x07
    CallAt(c, 0x0045EC50, 0x0011B056);  // 0011B051 call 0x0045EC50
    c.ecx = c.esi + 0x2E8u;  // 0011B056 lea ecx, [esi+0x2E8]
    W8(c.esp + 0x10u, uint8_t(0x6u));  // 0011B05C mov byte ptr [esp+0x10], 0x06
    CallAt(c, 0x0045EC50, 0x0011B066);  // 0011B061 call 0x0045EC50
    c.eax = R32(c.esi + 0x2D4u);  // 0011B066 mov eax, [esi+0x2D4]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x5u));  // 0011B06E mov byte ptr [esp+0x10], 0x05
    if (ua != 0) {  // 0011B073 jz 0x0011B07E
        Push(c, c.eax);  // 0011B075 push eax
        CallAt(c, 0x002F5E10, 0x0011B07B);  // 0011B076 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B07B add esp, 0x04
    }
    c.ecx = c.esi + 0x2A8u;  // 0011B07E lea ecx, [esi+0x2A8]
    W8(c.esp + 0x10u, uint8_t(0x4u));  // 0011B084 mov byte ptr [esp+0x10], 0x04
    CallAt(c, 0x004652A0, 0x0011B08E);  // 0011B089 call 0x004652A0
    c.ecx = c.esi + 0x274u;  // 0011B08E lea ecx, [esi+0x274]
    W8(c.esp + 0x10u, uint8_t(0x3u));  // 0011B094 mov byte ptr [esp+0x10], 0x03
    CallAt(c, 0x00461BC0, 0x0011B09E);  // 0011B099 call 0x00461BC0
    c.ecx = c.esi + 0x264u;  // 0011B09E lea ecx, [esi+0x264]
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0011B0A4 mov byte ptr [esp+0x10], 0x02
    CallAt(c, 0x0011D640, 0x0011B0AE);  // 0011B0A9 call 0x0011D640
    c.ecx = c.esi + 0x238u;  // 0011B0AE lea ecx, [esi+0x238]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0011B0B4 mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0045EBE0, 0x0011B0BE);  // 0011B0B9 call 0x0045EBE0
    c.ecx = c.esi + 0x208u;  // 0011B0BE lea ecx, [esi+0x208]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011B0C4 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0045EC50, 0x0011B0CE);  // 0011B0C9 call 0x0045EC50
    c.ecx = c.esi;  // 0011B0CE mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011B0D0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AB50, 0x0011B0DD);  // 0011B0D8 call 0x0011AB50
    c.ecx = R32(c.esp + 0x8u);  // 0011B0DD mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011B0E1 pop esi
    W32(c.fs_base, c.ecx);  // 0011B0E2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011B0E9 add esp, 0x10
    return Ret(c);  // 0011B0EC ret
}

// Scr_RegisterGlobals: the script globals registered (import 0x9222e4: names and defaults from 0x837c3c..0x83c35c) and the level's set-up imports run, under its SEH frame
void Scr_RegisterGlobals(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00120B80 push 0xFFFFFFFF
    Push(c, 0x36B226u);  // 00120B82 push 0x36B226
    c.eax = R32(c.fs_base);  // 00120B87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00120B8D push eax
    W32(c.fs_base, c.esp);  // 00120B8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00120B95 sub esp, 0x08
    Push(c, c.ebx);  // 00120B98 push ebx
    Push(c, c.esi);  // 00120B99 push esi
    Push(c, 0x82E058u);  // 00120B9A push 0x82E058
    Push(c, 0x837C3Cu);  // 00120B9F push 0x837C3C
    CallAt(c, R32(0x9222E4u), 0x00120BAA);  // 00120BA4 call [0x009222E4]
    Push(c, 0x82E058u);  // 00120BAA push 0x82E058
    Push(c, 0x8235B0u);  // 00120BAF push 0x8235B0
    CallAt(c, R32(0x9222E4u), 0x00120BBA);  // 00120BB4 call [0x009222E4]
    Push(c, 0x82E058u);  // 00120BBA push 0x82E058
    Push(c, 0x8235A4u);  // 00120BBF push 0x8235A4
    CallAt(c, R32(0x9222E4u), 0x00120BCA);  // 00120BC4 call [0x009222E4]
    Push(c, 0x82E058u);  // 00120BCA push 0x82E058
    Push(c, 0x82358Cu);  // 00120BCF push 0x82358C
    CallAt(c, R32(0x9222E4u), 0x00120BDA);  // 00120BD4 call [0x009222E4]
    Push(c, 0x832C8Cu);  // 00120BDA push 0x832C8C
    Push(c, 0x823580u);  // 00120BDF push 0x823580
    CallAt(c, R32(0x9222E4u), 0x00120BEA);  // 00120BE4 call [0x009222E4]
    Push(c, 0x82357Cu);  // 00120BEA push 0x82357C
    Push(c, 0x82356Cu);  // 00120BEF push 0x82356C
    CallAt(c, R32(0x9222E4u), 0x00120BFA);  // 00120BF4 call [0x009222E4]
    Push(c, 0x82E098u);  // 00120BFA push 0x82E098
    Push(c, 0x8351CCu);  // 00120BFF push 0x8351CC
    CallAt(c, R32(0x9222E4u), 0x00120C0A);  // 00120C04 call [0x009222E4]
    Push(c, 0x8392B4u);  // 00120C0A push 0x8392B4
    Push(c, 0x8392B8u);  // 00120C0F push 0x8392B8
    CallAt(c, R32(0x9222E4u), 0x00120C1A);  // 00120C14 call [0x009222E4]
    c.esp = c.esp + 0x40u;  // 00120C1A add esp, 0x40
    Push(c, 0x83B608u);  // 00120C1D push 0x83B608
    Push(c, 0x83B60Cu);  // 00120C22 push 0x83B60C
    CallAt(c, R32(0x9222E4u), 0x00120C2D);  // 00120C27 call [0x009222E4]
    Push(c, 0x83C354u);  // 00120C2D push 0x83C354
    Push(c, 0x83C34Cu);  // 00120C32 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x00120C3D);  // 00120C37 call [0x009222E4]
    Push(c, 0x80D8E4u);  // 00120C3D push 0x80D8E4
    Push(c, 0x83C35Cu);  // 00120C42 push 0x83C35C
    CallAt(c, R32(0x9222E4u), 0x00120C4D);  // 00120C47 call [0x009222E4]
    Push(c, 0x1u);  // 00120C4D push 0x01
    CallAt(c, R32(0x9228E4u), 0x00120C55);  // 00120C4F call [0x009228E4]
    Push(c, 0x833668u);  // 00120C55 push 0x833668
    Push(c, 0x83365Cu);  // 00120C5A push 0x83365C
    CallAt(c, R32(0x9222E4u), 0x00120C65);  // 00120C5F call [0x009222E4]
    c.eax = c.esp + 0x2Cu;  // 00120C65 lea eax, [esp+0x2C]
    Push(c, 0x82C0E0u);  // 00120C69 push 0x82C0E0
    Push(c, c.eax);  // 00120C6E push eax
    CallAt(c, 0x0011A6B0, 0x00120C74);  // 00120C6F call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00120C74 push 0x82DFEB
    Push(c, c.eax);  // 00120C79 push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 00120C7A mov dword ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D7C0, 0x00120C87);  // 00120C82 call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 00120C87 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x34u;  // 00120C8A add esp, 0x34
    c.ecx = c.esp + 0x8u;  // 00120C8D lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00120C91 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 00120C93 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00120C9C);  // 00120C97 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00120C9E jz 0x00120CB3
        Push(c, 0x82C0E0u);  // 00120CA0 push 0x82C0E0
        Push(c, 0x82C0E0u);  // 00120CA5 push 0x82C0E0
        CallAt(c, R32(0x9222E4u), 0x00120CB0);  // 00120CAA call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00120CB0 add esp, 0x08
    }
    c.ecx = c.esp + 0x8u;  // 00120CB3 lea ecx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 00120CB7 push 0x7F4CCC
    Push(c, c.ecx);  // 00120CBC push ecx
    CallAt(c, 0x0011A6B0, 0x00120CC2);  // 00120CBD call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00120CC2 push 0x82DFEB
    Push(c, c.eax);  // 00120CC7 push eax
    W32(c.esp + 0x28u, 0x1u);  // 00120CC8 mov dword ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D7C0, 0x00120CD5);  // 00120CD0 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00120CD5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00120CD8 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00120CDC mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 00120CDE mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00120CE7);  // 00120CE2 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00120CE9 jz 0x00120CFE
        Push(c, 0x82E098u);  // 00120CEB push 0x82E098
        Push(c, 0x7F4CCCu);  // 00120CF0 push 0x7F4CCC
        CallAt(c, R32(0x9222E4u), 0x00120CFB);  // 00120CF5 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00120CFB add esp, 0x08
    }
    c.edx = c.esp + 0x8u;  // 00120CFE lea edx, [esp+0x08]
    Push(c, 0x823564u);  // 00120D02 push 0x823564
    Push(c, c.edx);  // 00120D07 push edx
    CallAt(c, 0x0011A6B0, 0x00120D0D);  // 00120D08 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00120D0D push 0x82DFEB
    Push(c, c.eax);  // 00120D12 push eax
    W32(c.esp + 0x28u, 0x2u);  // 00120D13 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D7C0, 0x00120D20);  // 00120D1B call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00120D20 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00120D23 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00120D27 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 00120D29 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00120D32);  // 00120D2D call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00120D34 jz 0x00120D49
        Push(c, 0x82E098u);  // 00120D36 push 0x82E098
        Push(c, 0x823564u);  // 00120D3B push 0x823564
        CallAt(c, R32(0x9222E4u), 0x00120D46);  // 00120D40 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00120D46 add esp, 0x08
    }
    c.eax = c.esp + 0x8u;  // 00120D49 lea eax, [esp+0x08]
    Push(c, 0x82355Cu);  // 00120D4D push 0x82355C
    Push(c, c.eax);  // 00120D52 push eax
    CallAt(c, 0x0011A6B0, 0x00120D58);  // 00120D53 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00120D58 push 0x82DFEB
    Push(c, c.eax);  // 00120D5D push eax
    W32(c.esp + 0x28u, 0x3u);  // 00120D5E mov dword ptr [esp+0x28], 0x03
    CallAt(c, 0x0011D7C0, 0x00120D6B);  // 00120D66 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00120D6B add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00120D6E lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00120D72 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 00120D74 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00120D7D);  // 00120D78 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00120D7F jz 0x00120D94
        Push(c, 0x82E098u);  // 00120D81 push 0x82E098
        Push(c, 0x82355Cu);  // 00120D86 push 0x82355C
        CallAt(c, R32(0x9222E4u), 0x00120D91);  // 00120D8B call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00120D91 add esp, 0x08
    }
    c.ecx = c.esp + 0x8u;  // 00120D94 lea ecx, [esp+0x08]
    Push(c, 0x823550u);  // 00120D98 push 0x823550
    Push(c, c.ecx);  // 00120D9D push ecx
    CallAt(c, 0x0011A6B0, 0x00120DA3);  // 00120D9E call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00120DA3 push 0x82DFEB
    Push(c, c.eax);  // 00120DA8 push eax
    W32(c.esp + 0x28u, 0x4u);  // 00120DA9 mov dword ptr [esp+0x28], 0x04
    CallAt(c, 0x0011D7C0, 0x00120DB6);  // 00120DB1 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00120DB6 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00120DB9 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00120DBD mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 00120DBF mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00120DC8);  // 00120DC3 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00120DCA jz 0x00120DDF
        Push(c, 0x82E098u);  // 00120DCC push 0x82E098
        Push(c, 0x823550u);  // 00120DD1 push 0x823550
        CallAt(c, R32(0x9222E4u), 0x00120DDC);  // 00120DD6 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00120DDC add esp, 0x08
    }
    c.edx = c.esp + 0xCu;  // 00120DDF lea edx, [esp+0x0C]
    Push(c, 0x818B94u);  // 00120DE3 push 0x818B94
    Push(c, c.edx);  // 00120DE8 push edx
    CallAt(c, 0x0011A6B0, 0x00120DEE);  // 00120DE9 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00120DEE push 0x82DFEB
    Push(c, c.eax);  // 00120DF3 push eax
    W32(c.esp + 0x28u, 0x5u);  // 00120DF4 mov dword ptr [esp+0x28], 0x05
    CallAt(c, 0x0011D7C0, 0x00120E01);  // 00120DFC call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00120E01 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00120E04 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00120E08 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 00120E0A mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00120E13);  // 00120E0E call 0x0011D640
    c.esi = Pop(c);  // 00120E13 pop esi
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 00120E16 pop ebx
    if (ua != 0) {  // 00120E17 jz 0x00120E2C
        Push(c, 0x82E098u);  // 00120E19 push 0x82E098
        Push(c, 0x818B94u);  // 00120E1E push 0x818B94
        CallAt(c, R32(0x9222E4u), 0x00120E29);  // 00120E23 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00120E29 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x8u);  // 00120E2C mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00120E30 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00120E37 add esp, 0x14
    return Ret(c);  // 00120E3A ret
}

// Scr_Dispatch18B090: the native 0x18b090 called with the script arguments and its result passed back
void Scr_Dispatch18B090(X86Context& c) {
    Push(c, c.ebx);  // 00124AB0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00124AB1 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 00124AB5 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00124AB6 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00124ABA push esi
    c.esi = R32(c.esp + 0x1Cu);  // 00124ABB mov esi, [esp+0x1C]
    Push(c, c.edi);  // 00124ABF push edi
    c.edi = R32(c.esp + 0x1Cu);  // 00124AC0 mov edi, [esp+0x1C]
    Push(c, c.esi);  // 00124AC4 push esi
    Push(c, c.edi);  // 00124AC5 push edi
    Push(c, c.ebx);  // 00124AC6 push ebx
    Push(c, c.ebp);  // 00124AC7 push ebp
    CallAt(c, 0x0018B090, 0x00124ACD);  // 00124AC8 call 0x0018B090
    c.esp = c.esp + 0x10u;  // 00124ACD add esp, 0x10
    if (c.eax != 0) {  // 00124AD2 jz 0x00124ADE
        c.edi = Pop(c);  // 00124AD4 pop edi
        c.esi = Pop(c);  // 00124AD5 pop esi
        c.ebp = Pop(c);  // 00124AD6 pop ebp
        c.eax = 0x1u;  // 00124AD7 mov eax, 0x01
        c.ebx = Pop(c);  // 00124ADC pop ebx
        return Ret(c);  // 00124ADD ret
    }
    if (c.ebp <= 0x9B9346CEu) {  // 00124AE4 jnbe 0x00124B59
        if (c.ebp != 0x9B9346CEu) {  // 00124AE6 jz 0x00124B4A
            if (c.ebp <= 0x3B8FE918u) {  // 00124AEE jnbe 0x00124B33
                if (c.ebp != 0x3B8FE918u) {  // 00124AF0 jz 0x00124B24
                    if (c.ebp != 0x70BD901u) {  // 00124AF8 jz 0x00124B15
                        if (c.ebp != 0x1EBFDDC7u) goto loc_00124BA8;  // 00124B00 jnz 0x00124BA8
                        c.ecx = c.edi;  // 00124B06 mov ecx, edi
                        c.edi = Pop(c);  // 00124B08 pop edi
                        c.edx = c.esi;  // 00124B09 mov edx, esi
                        c.esi = Pop(c);  // 00124B0B pop esi
                        c.ebp = Pop(c);  // 00124B0C pop ebp
                        c.eax = c.ebx;  // 00124B0D mov eax, ebx
                        c.ebx = Pop(c);  // 00124B0F pop ebx
                        return Jump(c, 0x00124A30);  // 00124B10 jmp 0x00124A30
                    }
                    c.eax = c.edi;  // 00124B15 mov eax, edi
                    c.edi = Pop(c);  // 00124B17 pop edi
                    c.edx = c.esi;  // 00124B18 mov edx, esi
                    c.esi = Pop(c);  // 00124B1A pop esi
                    c.ebp = Pop(c);  // 00124B1B pop ebp
                    c.ecx = c.ebx;  // 00124B1C mov ecx, ebx
                    c.ebx = Pop(c);  // 00124B1E pop ebx
                    return Jump(c, 0x001249B0);  // 00124B1F jmp 0x001249B0
                }
                c.ecx = c.edi;  // 00124B24 mov ecx, edi
                c.edi = Pop(c);  // 00124B26 pop edi
                c.edx = c.esi;  // 00124B27 mov edx, esi
                c.esi = Pop(c);  // 00124B29 pop esi
                c.ebp = Pop(c);  // 00124B2A pop ebp
                c.eax = c.ebx;  // 00124B2B mov eax, ebx
                c.ebx = Pop(c);  // 00124B2D pop ebx
                return Jump(c, 0x001240A0);  // 00124B2E jmp 0x001240A0
            }
            if (c.ebp != 0x8C1B319Du) goto loc_00124BA8;  // 00124B39 jnz 0x00124BA8
            c.eax = c.edi;  // 00124B3B mov eax, edi
            c.edi = Pop(c);  // 00124B3D pop edi
            c.edx = c.esi;  // 00124B3E mov edx, esi
            c.esi = Pop(c);  // 00124B40 pop esi
            c.ebp = Pop(c);  // 00124B41 pop ebp
            c.ecx = c.ebx;  // 00124B42 mov ecx, ebx
            c.ebx = Pop(c);  // 00124B44 pop ebx
            return Jump(c, 0x00124720);  // 00124B45 jmp 0x00124720
        }
        c.eax = c.edi;  // 00124B4A mov eax, edi
        c.edi = Pop(c);  // 00124B4C pop edi
        c.edx = c.esi;  // 00124B4D mov edx, esi
        c.esi = Pop(c);  // 00124B4F pop esi
        c.ebp = Pop(c);  // 00124B50 pop ebp
        c.ecx = c.ebx;  // 00124B51 mov ecx, ebx
        c.ebx = Pop(c);  // 00124B53 pop ebx
        return Jump(c, 0x00124960);  // 00124B54 jmp 0x00124960
    }
    if (c.ebp <= 0xCAF12B38u) {  // 00124B5F jnbe 0x00124BA0
        if (c.ebp != 0xCAF12B38u) {  // 00124B61 jz 0x00124B91
            if (c.ebp != 0xBFABE10Du) {  // 00124B69 jz 0x00124B82
                if (c.ebp != 0xBFFBF36Au) goto loc_00124BA8;  // 00124B71 jnz 0x00124BA8
                c.eax = c.edi;  // 00124B73 mov eax, edi
                c.edi = Pop(c);  // 00124B75 pop edi
                c.edx = c.esi;  // 00124B76 mov edx, esi
                c.esi = Pop(c);  // 00124B78 pop esi
                c.ebp = Pop(c);  // 00124B79 pop ebp
                c.ecx = c.ebx;  // 00124B7A mov ecx, ebx
                c.ebx = Pop(c);  // 00124B7C pop ebx
                return Jump(c, 0x00123FC0);  // 00124B7D jmp 0x00123FC0
            }
            c.eax = c.edi;  // 00124B82 mov eax, edi
            c.edi = Pop(c);  // 00124B84 pop edi
            c.edx = c.esi;  // 00124B85 mov edx, esi
            c.esi = Pop(c);  // 00124B87 pop esi
            c.ebp = Pop(c);  // 00124B88 pop ebp
            c.ecx = c.ebx;  // 00124B89 mov ecx, ebx
            c.ebx = Pop(c);  // 00124B8B pop ebx
            return Jump(c, 0x00124030);  // 00124B8C jmp 0x00124030
        }
        c.eax = c.edi;  // 00124B91 mov eax, edi
        c.edi = Pop(c);  // 00124B93 pop edi
        c.edx = c.esi;  // 00124B94 mov edx, esi
        c.esi = Pop(c);  // 00124B96 pop esi
        c.ebp = Pop(c);  // 00124B97 pop ebp
        c.ecx = c.ebx;  // 00124B98 mov ecx, ebx
        c.ebx = Pop(c);  // 00124B9A pop ebx
        return Jump(c, 0x00124790);  // 00124B9B jmp 0x00124790
    }
    if (c.ebp == 0xDFA4EC83u) goto loc_00124BAF;  // 00124BA6 jz 0x00124BAF
loc_00124BA8:
    c.edi = Pop(c);  // 00124BA8 pop edi
    c.esi = Pop(c);  // 00124BA9 pop esi
    c.ebp = Pop(c);  // 00124BAA pop ebp
    c.eax = 0u;  // 00124BAB xor eax, eax
    c.ebx = Pop(c);  // 00124BAD pop ebx
    return Ret(c);  // 00124BAE ret
loc_00124BAF:
    c.eax = c.edi;  // 00124BAF mov eax, edi
    c.edi = Pop(c);  // 00124BB1 pop edi
    c.edx = c.esi;  // 00124BB2 mov edx, esi
    c.esi = Pop(c);  // 00124BB4 pop esi
    c.ebp = Pop(c);  // 00124BB5 pop ebp
    c.ecx = c.ebx;  // 00124BB6 mov ecx, ebx
    c.ebx = Pop(c);  // 00124BB8 pop ebx
    return Jump(c, 0x00124A00);  // 00124BB9 jmp 0x00124A00
}

// ScrEnt_UpdateField30B1: an entity's string field 0x30b1c2 (0x1469f0) read and, by its int fields (0x129250, 0x129210), the entity list grown and updated (import 0x922540)
void ScrEnt_UpdateField30B1(X86Context& c) {
    Push(c, c.ecx);  // 0014B780 push ecx
    Push(c, c.ebx);  // 0014B781 push ebx
    Push(c, c.ebp);  // 0014B782 push ebp
    Push(c, c.esi);  // 0014B783 push esi
    c.esi = R32(c.esp + 0x14u);  // 0014B784 mov esi, [esp+0x14]
    Push(c, c.edi);  // 0014B788 push edi
    Push(c, c.ecx);  // 0014B789 push ecx
    c.eax = c.esp;  // 0014B78A mov eax, esp
    W32(c.eax, c.esi);  // 0014B78C mov [eax], esi
    c.eax = c.esp + 0x17u;  // 0014B78E lea eax, [esp+0x17]
    Push(c, c.eax);  // 0014B792 push eax
    CallAt(c, 0x001469F0, 0x0014B798);  // 0014B793 call 0x001469F0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0014B798 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0014B79A add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0014B92D;  // 0014B79F jz 0x0014B92D
    Push(c, c.esi);  // 0014B7A5 push esi
    CallAt(c, 0x0011DB20, 0x0014B7AB);  // 0014B7A6 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014B7AB add esp, 0x04
    if (c.eax == 0) {  // 0014B7B0 jnz 0x0014B7B7
        c.eax = 0x922E94u;  // 0014B7B2 mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014B7B7 push 0x30B1C2
    c.ecx = c.eax;  // 0014B7BC mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014B7C3);  // 0014B7BE call 0x0045CD50
    c.ecx = R32(c.eax + 0x8u);  // 0014B7C3 mov ecx, [eax+0x08]
    if (int32_t(c.ecx) <= 0) goto loc_0014B92D;  // 0014B7C8 jle 0x0014B92D
    c.ebp = 0u;  // 0014B7CE xor ebp, ebp
    c.edi = 0x1u;  // 0014B7D0 mov edi, 0x01
loc_0014B7D5:
    Push(c, c.esi);  // 0014B7D5 push esi
    CallAt(c, 0x0011DB20, 0x0014B7DB);  // 0014B7D6 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014B7DB add esp, 0x04
    if (c.eax == 0) {  // 0014B7E0 jnz 0x0014B7E7
        c.eax = 0x922E94u;  // 0014B7E2 mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014B7E7 push 0x30B1C2
    c.ecx = c.eax;  // 0014B7EC mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014B7F3);  // 0014B7EE call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 0014B7F3 mov eax, [eax+0x08]
    c.edx = 0u;  // 0014B7F6 xor edx, edx
    c.ecx = c.edi - 0x1u;  // 0014B7F8 lea ecx, [edi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0014B7FD setl dl
    c.eax = c.edx;  // 0014B800 mov eax, edx
    if (c.eax == 0) goto loc_0014B92D;  // 0014B804 jz 0x0014B92D
    Push(c, c.esi);  // 0014B80A push esi
    CallAt(c, 0x0011DB20, 0x0014B810);  // 0014B80B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014B810 add esp, 0x04
    if (c.eax == 0) {  // 0014B815 jnz 0x0014B81C
        c.eax = 0x922E94u;  // 0014B817 mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014B81C push 0x30B1C2
    c.ecx = c.eax;  // 0014B821 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014B828);  // 0014B823 call 0x0045CD50
    c.esi = c.eax;  // 0014B828 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0014B82A mov eax, [esi+0x08]
    c.ebx = c.edi - 0x1u;  // 0014B82D lea ebx, [edi-0x01]
    if (c.ebx >= c.eax) {  // 0014B832 jb 0x0014B840
        c.eax = c.edi + 0x3u;  // 0014B834 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0014B837 push eax
        Push(c, c.edi);  // 0014B838 push edi
        c.ecx = c.esi;  // 0014B839 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0014B840);  // 0014B83B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0014B840 mov eax, [esi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 0014B842 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 0014B845 add eax, ebp
    Push(c, c.ecx);  // 0014B847 push ecx
    CallAt(c, R32(0x922214u), 0x0014B84E);  // 0014B848 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0014B84E add esp, 0x04
    if (c.eax == 0) goto loc_0014B920;  // 0014B853 jz 0x0014B920
    c.edx = R32(c.esp + 0x18u);  // 0014B859 mov edx, [esp+0x18]
    Push(c, c.edx);  // 0014B85D push edx
    CallAt(c, 0x0011DB20, 0x0014B863);  // 0014B85E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014B863 add esp, 0x04
    if (c.eax == 0) {  // 0014B868 jnz 0x0014B86F
        c.eax = 0x922E94u;  // 0014B86A mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014B86F push 0x30B1C2
    c.ecx = c.eax;  // 0014B874 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014B87B);  // 0014B876 call 0x0045CD50
    c.esi = c.eax;  // 0014B87B mov esi, eax
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 0014B880 jb 0x0014B88E
        c.eax = c.edi + 0x3u;  // 0014B882 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0014B885 push eax
        Push(c, c.edi);  // 0014B886 push edi
        c.ecx = c.esi;  // 0014B887 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0014B88E);  // 0014B889 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0014B88E mov eax, [esi]
    c.edx = R32(c.eax + c.ebp * 1);  // 0014B890 mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 0014B893 add eax, ebp
    Push(c, c.ecx);  // 0014B895 push ecx
    c.ecx = c.esp;  // 0014B896 mov ecx, esp
    c.eax = c.esp + 0x17u;  // 0014B898 lea eax, [esp+0x17]
    Push(c, c.eax);  // 0014B89C push eax
    W32(c.ecx, c.edx);  // 0014B89D mov [ecx], edx
    CallAt(c, 0x00129250, 0x0014B8A4);  // 0014B89F call 0x00129250
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0014B8A4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0014B8A6 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0014B920;  // 0014B8AB jz 0x0014B920
    c.ecx = R32(c.esp + 0x18u);  // 0014B8AD mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 0014B8B1 push ecx
    CallAt(c, 0x0011DB20, 0x0014B8B7);  // 0014B8B2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014B8B7 add esp, 0x04
    if (c.eax == 0) {  // 0014B8BC jnz 0x0014B8C3
        c.eax = 0x922E94u;  // 0014B8BE mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014B8C3 push 0x30B1C2
    c.ecx = c.eax;  // 0014B8C8 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014B8CF);  // 0014B8CA call 0x0045CD50
    c.esi = c.eax;  // 0014B8CF mov esi, eax
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 0014B8D4 jb 0x0014B8E2
        c.edx = c.edi + 0x3u;  // 0014B8D6 lea edx, [edi+0x03]
        Push(c, c.edx);  // 0014B8D9 push edx
        Push(c, c.edi);  // 0014B8DA push edi
        c.ecx = c.esi;  // 0014B8DB mov ecx, esi
        CallAt(c, 0x00015A90, 0x0014B8E2);  // 0014B8DD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0014B8E2 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 0014B8E4 add eax, ebp
    c.eax = R32(c.eax);  // 0014B8E6 mov eax, [eax]
    Push(c, c.ecx);  // 0014B8E8 push ecx
    c.ecx = c.esp;  // 0014B8E9 mov ecx, esp
    W32(c.ecx, c.eax);  // 0014B8EB mov [ecx], eax
    CallAt(c, 0x00129210, 0x0014B8F2);  // 0014B8ED call 0x00129210
    c.ecx = R32(c.eax);  // 0014B8F2 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0014B8F4 add esp, 0x04
    if (c.ecx != 0) goto loc_0014B920;  // 0014B8F9 jnz 0x0014B920
    Push(c, c.ebx);  // 0014B8FB push ebx
    Push(c, c.ecx);  // 0014B8FC push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0014B8FD mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0014B901 mov eax, esp
    W32(c.eax, c.ecx);  // 0014B903 mov [eax], ecx
    CallAt(c, 0x001469C0, 0x0014B90A);  // 0014B905 call 0x001469C0
    c.esp = c.esp + 0x4u;  // 0014B90A add esp, 0x04
    c.ecx = c.eax;  // 0014B90D mov ecx, eax
    CallAt(c, 0x0045CB70, 0x0014B914);  // 0014B90F call 0x0045CB70
    c.edx = R32(c.eax);  // 0014B914 mov edx, [eax]
    Push(c, c.edx);  // 0014B916 push edx
    CallAt(c, R32(0x922540u), 0x0014B91D);  // 0014B917 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0014B91D add esp, 0x04
loc_0014B920:
    c.esi = R32(c.esp + 0x18u);  // 0014B920 mov esi, [esp+0x18]
    c.edi = c.edi + 1u;  // 0014B924 inc edi
    c.ebp = c.ebp + 0x4u;  // 0014B925 add ebp, 0x04
    goto loc_0014B7D5;  // 0014B928 jmp 0x0014B7D5
loc_0014B92D:
    c.edi = Pop(c);  // 0014B92D pop edi
    c.esi = Pop(c);  // 0014B92E pop esi
    c.ebp = Pop(c);  // 0014B92F pop ebp
    c.ebx = Pop(c);  // 0014B930 pop ebx
    c.ecx = Pop(c);  // 0014B931 pop ecx
    return Ret(c);  // 0014B932 ret
}

// PtrVector_InsertN2: the same for the second vector kind (0x45eb70, 0x45d6e0, 0x45e5d0)
void PtrVector_InsertN2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0017DE40 push ebp
    c.ebp = c.esp;  // 0017DE41 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017DE43 push 0xFFFFFFFF
    Push(c, 0x36F5E0u);  // 0017DE45 push 0x36F5E0
    c.eax = R32(c.fs_base);  // 0017DE4A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017DE50 push eax
    W32(c.fs_base, c.esp);  // 0017DE51 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017DE58 sub esp, 0x0C
    c.eax = R32(c.ebp + 0x10u);  // 0017DE5B mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 0017DE5E push ebx
    Push(c, c.esi);  // 0017DE5F push esi
    c.esi = c.ecx;  // 0017DE60 mov esi, ecx
    c.edx = R32(c.esi + 0x4u);  // 0017DE62 mov edx, [esi+0x04]
    ua = c.edx;
    c.ecx = R32(c.eax);  // 0017DE67 mov ecx, [eax]
    Push(c, c.edi);  // 0017DE69 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017DE6A mov [ebp-0x10], esp
    W32(c.ebp + 0x10u, c.ecx);  // 0017DE6D mov [ebp+0x10], ecx
    if (ua == 0) {  // 0017DE70 jnz 0x0017DE76
        c.eax = 0u;  // 0017DE72 xor eax, eax
        goto loc_0017DE7E;  // 0017DE74 jmp 0x0017DE7E
    }
    c.eax = R32(c.esi + 0xCu);  // 0017DE76 mov eax, [esi+0x0C]
    c.eax = c.eax - c.edx;  // 0017DE79 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DE7B sar eax, 0x02
loc_0017DE7E:
    c.ebx = R32(c.ebp + 0xCu);  // 0017DE7E mov ebx, [ebp+0x0C]
    if (c.ebx == 0) goto loc_0017E073;  // 0017DE83 jz 0x0017E073
    if (c.edx == 0) {  // 0017DE8B jnz 0x0017DE91
        c.ecx = 0u;  // 0017DE8D xor ecx, ecx
        goto loc_0017DE99;  // 0017DE8F jmp 0x0017DE99
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017DE91 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017DE94 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017DE96 sar ecx, 0x02
loc_0017DE99:
    c.edi = 0x3FFFFFFFu;  // 0017DE99 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0017DE9E sub edi, ecx
    if (c.edi < c.ebx) {  // 0017DEA2 jnb 0x0017DEAB
        c.ecx = c.esi;  // 0017DEA4 mov ecx, esi
        CallAt(c, 0x0045EB70, 0x0017DEAB);  // 0017DEA6 call 0x0045EB70
    }
    if (c.edx == 0) {  // 0017DEAD jnz 0x0017DEB3
        c.ecx = 0u;  // 0017DEAF xor ecx, ecx
        goto loc_0017DEBB;  // 0017DEB1 jmp 0x0017DEBB
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017DEB3 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017DEB6 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017DEB8 sar ecx, 0x02
loc_0017DEBB:
    c.ecx = c.ecx + c.ebx;  // 0017DEBB add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0017DFC6;  // 0017DEBF jnb 0x0017DFC6
    c.ecx = c.eax;  // 0017DEC5 mov ecx, eax
    c.ecx = c.ecx >> 1u;  // 0017DEC7 shr ecx, 0x01
    c.edi = 0x3FFFFFFFu;  // 0017DEC9 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0017DECE sub edi, ecx
    if (c.edi < c.eax) {  // 0017DED2 jnb 0x0017DED8
        c.eax = 0u;  // 0017DED4 xor eax, eax
        goto loc_0017DEDA;  // 0017DED6 jmp 0x0017DEDA
    }
    c.eax = c.eax + c.ecx;  // 0017DED8 add eax, ecx
loc_0017DEDA:
    if (c.edx == 0) {  // 0017DEDC jnz 0x0017DEE2
        c.ecx = 0u;  // 0017DEDE xor ecx, ecx
        goto loc_0017DEEA;  // 0017DEE0 jmp 0x0017DEEA
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017DEE2 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017DEE5 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017DEE7 sar ecx, 0x02
loc_0017DEEA:
    c.ecx = c.ecx + c.ebx;  // 0017DEEA add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0017DF02;  // 0017DEEE jnb 0x0017DF02
    if (c.edx == 0) {  // 0017DEF2 jnz 0x0017DEF8
        c.eax = 0u;  // 0017DEF4 xor eax, eax
        goto loc_0017DF00;  // 0017DEF6 jmp 0x0017DF00
    }
    c.eax = R32(c.esi + 0x8u);  // 0017DEF8 mov eax, [esi+0x08]
    c.eax = c.eax - c.edx;  // 0017DEFB sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DEFD sar eax, 0x02
loc_0017DF00:
    c.eax = c.eax + c.ebx;  // 0017DF00 add eax, ebx
loc_0017DF02:
    c.eax = c.eax << 2u;  // 0017DF02 shl eax, 0x02
    Push(c, 0x4u);  // 0017DF05 push 0x04
    Push(c, c.eax);  // 0017DF07 push eax
    W32(c.ebp - 0x14u, c.eax);  // 0017DF08 mov [ebp-0x14], eax
    CallAt(c, 0x002FB3D0, 0x0017DF10);  // 0017DF0B call 0x002FB3D0
    c.edx = R32(c.ebp + 0x8u);  // 0017DF10 mov edx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0x8u);  // 0017DF13 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 0017DF16 push edx
    c.edi = c.eax;  // 0017DF17 mov edi, eax
    c.eax = R32(c.esi + 0x4u);  // 0017DF19 mov eax, [esi+0x04]
    Push(c, c.esi);  // 0017DF1C push esi
    Push(c, c.edi);  // 0017DF1D push edi
    Push(c, c.ecx);  // 0017DF1E push ecx
    Push(c, c.eax);  // 0017DF1F push eax
    W32(c.ebp - 0x18u, c.edi);  // 0017DF20 mov [ebp-0x18], edi
    W32(c.ebp - 0x4u, 0x0u);  // 0017DF23 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0017BBB0, 0x0017DF2F);  // 0017DF2A call 0x0017BBB0
    c.edx = R32(c.ebp + 0x8u);  // 0017DF2F mov edx, [ebp+0x08]
    c.esp = c.esp + 0x1Cu;  // 0017DF32 add esp, 0x1C
    Push(c, c.edx);  // 0017DF35 push edx
    Push(c, c.esi);  // 0017DF36 push esi
    c.ecx = c.ebp + 0x10u;  // 0017DF37 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017DF3A push ecx
    Push(c, c.ebx);  // 0017DF3B push ebx
    Push(c, c.eax);  // 0017DF3C push eax
    W32(c.ebp + 0xCu, c.eax);  // 0017DF3D mov [ebp+0x0C], eax
    CallAt(c, 0x0045D6E0, 0x0017DF45);  // 0017DF40 call 0x0045D6E0
    c.edx = R32(c.ebp + 0xCu);  // 0017DF45 mov edx, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 0017DF48 mov ecx, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0017DF4B add esp, 0x14
    c.eax = c.edx + c.ebx * 4;  // 0017DF4E lea eax, [edx+ebx*4]
    c.edx = R32(c.ebp + 0x8u);  // 0017DF51 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017DF54 push edx
    Push(c, c.esi);  // 0017DF55 push esi
    Push(c, c.eax);  // 0017DF56 push eax
    c.eax = R32(c.ebp + 0x8u);  // 0017DF57 mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 0017DF5A push ecx
    Push(c, c.eax);  // 0017DF5B push eax
    CallAt(c, 0x0017BBB0, 0x0017DF61);  // 0017DF5C call 0x0017BBB0
    c.ecx = R32(c.esi + 0x4u);  // 0017DF61 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0017DF64 add esp, 0x14
    ua = c.ecx;
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0017DF69 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    if (ua == 0) {  // 0017DF70 jnz 0x0017DF76
        c.eax = 0u;  // 0017DF72 xor eax, eax
        goto loc_0017DF7E;  // 0017DF74 jmp 0x0017DF7E
    }
    c.eax = R32(c.esi + 0x8u);  // 0017DF76 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 0017DF79 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DF7B sar eax, 0x02
loc_0017DF7E:
    c.ebx = c.ebx + c.eax;  // 0017DF7E add ebx, eax
    if (c.ecx != 0) {  // 0017DF82 jz 0x0017DF8D
        Push(c, c.ecx);  // 0017DF84 push ecx
        CallAt(c, 0x002F5E10, 0x0017DF8A);  // 0017DF85 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017DF8A add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x14u);  // 0017DF8D mov ecx, [ebp-0x14]
    c.ecx = c.ecx + c.edi;  // 0017DF90 add ecx, edi
    c.edx = c.edi + c.ebx * 4;  // 0017DF92 lea edx, [edi+ebx*4]
    W32(c.esi + 0xCu, c.ecx);  // 0017DF95 mov [esi+0x0C], ecx
    W32(c.esi + 0x8u, c.edx);  // 0017DF98 mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.edi);  // 0017DF9B mov [esi+0x04], edi
    c.ecx = R32(c.ebp - 0xCu);  // 0017DF9E mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 0017DFA1 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0017DFA8 pop edi
    c.esi = Pop(c);  // 0017DFA9 pop esi
    c.ebx = Pop(c);  // 0017DFAA pop ebx
    c.esp = c.ebp;  // 0017DFAB mov esp, ebp
    c.ebp = Pop(c);  // 0017DFAD pop ebp
    return Ret(c, 0xC);  // 0017DFAE ret 0x0C
loc_0017DFC6:
    c.eax = R32(c.esi + 0x8u);  // 0017DFC6 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0017DFC9 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0017DFCC mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0017DFCE sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017DFD0 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0017DFD5 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0017DFDC mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0017DFDF mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017DFE2 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0017DFE3 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0017DFE6 push esi
    if (ua < ub) {  // 0017DFE7 jnb 0x0017E046
        c.ecx = c.ecx + c.edi;  // 0017DFE9 add ecx, edi
        Push(c, c.ecx);  // 0017DFEB push ecx
        Push(c, c.eax);  // 0017DFEC push eax
        Push(c, c.edi);  // 0017DFED push edi
        CallAt(c, 0x0017BBB0, 0x0017DFF3);  // 0017DFEE call 0x0017BBB0
        c.eax = R32(c.esi + 0x8u);  // 0017DFF3 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0017DFF6 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0017DFF8 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0017DFFB sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0017DFFD lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0017E000 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0017E001 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0017E004 sub ebx, edx
        Push(c, c.ebx);  // 0017E006 push ebx
        Push(c, c.eax);  // 0017E007 push eax
        c.ecx = c.esi;  // 0017E008 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0017E00A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x0017E016);  // 0017E011 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 0017E016 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0017E019 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0017E01C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0017E01E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0017E021 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0017E024 mov esi, ebx
        Push(c, c.ecx);  // 0017E026 push ecx
        c.esi = c.esi - c.eax;  // 0017E027 sub esi, eax
        Push(c, c.esi);  // 0017E029 push esi
        Push(c, c.edi);  // 0017E02A push edi
        CallAt(c, 0x0017B630, 0x0017E030);  // 0017E02B call 0x0017B630
        c.esp = c.esp + 0xCu;  // 0017E030 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0017E033 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0017E036 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0017E03D pop edi
        c.esi = Pop(c);  // 0017E03E pop esi
        c.ebx = Pop(c);  // 0017E03F pop ebx
        c.esp = c.ebp;  // 0017E040 mov esp, ebp
        c.ebp = Pop(c);  // 0017E042 pop ebp
        return Ret(c, 0xC);  // 0017E043 ret 0x0C
    }
    Push(c, c.eax);  // 0017E046 push eax
    c.ebx = c.eax;  // 0017E047 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0017E049 sub ebx, ecx
    Push(c, c.eax);  // 0017E04B push eax
    Push(c, c.ebx);  // 0017E04C push ebx
    CallAt(c, 0x0017BBB0, 0x0017E052);  // 0017E04D call 0x0017BBB0
    W32(c.esi + 0x8u, c.eax);  // 0017E052 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0017E055 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017E058 push eax
    Push(c, c.ebx);  // 0017E059 push ebx
    Push(c, c.edi);  // 0017E05A push edi
    CallAt(c, 0x0017B650, 0x0017E060);  // 0017E05B call 0x0017B650
    c.edx = R32(c.ebp + 0x8u);  // 0017E060 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0017E063 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017E066 push ecx
    c.edx = c.edx + c.edi;  // 0017E067 add edx, edi
    Push(c, c.edx);  // 0017E069 push edx
    Push(c, c.edi);  // 0017E06A push edi
    CallAt(c, 0x0017B630, 0x0017E070);  // 0017E06B call 0x0017B630
    c.esp = c.esp + 0x2Cu;  // 0017E070 add esp, 0x2C
loc_0017E073:
    c.ecx = R32(c.ebp - 0xCu);  // 0017E073 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017E076 pop edi
    c.esi = Pop(c);  // 0017E077 pop esi
    W32(c.fs_base, c.ecx);  // 0017E078 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017E07F pop ebx
    c.esp = c.ebp;  // 0017E080 mov esp, ebp
    c.ebp = Pop(c);  // 0017E082 pop ebp
    return Ret(c, 0xC);  // 0017E083 ret 0x0C
}

// ScrEnt_UpdateTimers: an entity's timers (0x1814c0, 0x11a860) updated from the game time (import 0x9223c4) and its key 0x900ed884 (0x198130)
void ScrEnt_UpdateTimers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 001A1290 mov eax, [esp+0x08]
    ua = c.eax; ub = 0x1894Du;
    Push(c, c.ebx);  // 001A1299 push ebx
    Push(c, c.esi);  // 001A129A push esi
    Push(c, c.edi);  // 001A129B push edi
    if (ua == ub) goto loc_001A141F;  // 001A129C jz 0x001A141F
    if (c.eax == 0xC0C70454u) goto loc_001A141F;  // 001A12A7 jz 0x001A141F
    if (c.eax == 0x705B194u) goto loc_001A141F;  // 001A12B2 jz 0x001A141F
    if (c.eax == 0x3124FE8Fu) goto loc_001A141F;  // 001A12BD jz 0x001A141F
    if (c.eax == 0xA1CB941Du) goto loc_001A141F;  // 001A12C8 jz 0x001A141F
    if (c.eax == 0x38B92491u) goto loc_001A141F;  // 001A12D3 jz 0x001A141F
    if (c.eax == 0x38948440u) goto loc_001A141F;  // 001A12DE jz 0x001A141F
    if (c.eax == 0x388A1C90u) goto loc_001A141F;  // 001A12E9 jz 0x001A141F
    if (c.eax == 0x2AA2FDB3u) goto loc_001A141F;  // 001A12F4 jz 0x001A141F
    if (c.eax == 0xD8651488u) goto loc_001A141F;  // 001A12FF jz 0x001A141F
    if (c.eax == 0x812B5B15u) goto loc_001A141F;  // 001A130A jz 0x001A141F
    if (c.eax == 0xD8562C89u) goto loc_001A141F;  // 001A1315 jz 0x001A141F
    if (c.eax == 0x9C8414FCu) goto loc_001A141F;  // 001A1320 jz 0x001A141F
    if (c.eax == 0x91649867u) goto loc_001A141F;  // 001A132B jz 0x001A141F
    if (c.eax == 0x689C5825u) goto loc_001A141F;  // 001A1336 jz 0x001A141F
    if (c.eax == 0x1C6CEu) goto loc_001A14BD;  // 001A1341 jz 0x001A14BD
    if (c.eax == 0x385D90u) goto loc_001A14BD;  // 001A134C jz 0x001A14BD
    if (c.eax == 0x3A09EBu) goto loc_001A14BD;  // 001A1357 jz 0x001A14BD
    if (c.eax == 0x35A8E5u) goto loc_001A14BD;  // 001A1362 jz 0x001A14BD
    if (c.eax == 0x39894Eu) goto loc_001A14BD;  // 001A136D jz 0x001A14BD
    if (c.eax == 0x6730AE8u) goto loc_001A14BD;  // 001A1378 jz 0x001A14BD
    if (c.eax == 0x22A9DF44u) goto loc_001A14BD;  // 001A1383 jz 0x001A14BD
    if (c.eax == 0x353554u) goto loc_001A14BD;  // 001A138E jz 0x001A14BD
    if (c.eax == 0xEF68C4D4u) goto loc_001A14BD;  // 001A1399 jz 0x001A14BD
    if (c.eax == 0xFE429DC3u) goto loc_001A14BD;  // 001A13A4 jz 0x001A14BD
    c.eax = c.esp + 0x14u;  // 001A13AA lea eax, [esp+0x14]
    Push(c, c.eax);  // 001A13AE push eax
    c.ecx = c.esp + 0x14u;  // 001A13AF lea ecx, [esp+0x14]
    CallAt(c, 0x001814C0, 0x001A13B8);  // 001A13B3 call 0x001814C0
    Push(c, c.eax);  // 001A13B8 push eax
    CallAt(c, 0x0011A860, 0x001A13BE);  // 001A13B9 call 0x0011A860
    c.esp = c.esp + 0x4u;  // 001A13BE add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_001A14BD;  // 001A13C3 jz 0x001A14BD
    c.ecx = R32(0x922EFCu);  // 001A13C9 mov ecx, [0x00922EFC]
    c.esi = R32(c.ecx + 0x8u);  // 001A13CF mov esi, [ecx+0x08]
    CallAt(c, R32(0x9223C4u), 0x001A13D8);  // 001A13D2 call [0x009223C4]
    c.edx = R32(0x922EFCu);  // 001A13D8 mov edx, [0x00922EFC]
    c.ecx = R32(c.edx + 0x18Cu);  // 001A13DE mov ecx, [edx+0x18C]
    Push(c, c.esi);  // 001A13E4 push esi
    c.edi = c.ecx + c.eax * 1;  // 001A13E5 lea edi, [ecx+eax*1]
    CallAt(c, R32(0x92222Cu), 0x001A13EE);  // 001A13E8 call [0x0092222C]
    c.esi = c.eax;  // 001A13EE mov esi, eax
    c.esi = c.esi + c.edi;  // 001A13F0 add esi, edi
    c.edi = R32(c.esp + 0x14u);  // 001A13F2 mov edi, [esp+0x14]
    c.eax = c.esp;  // 001A13F6 mov eax, esp
    W32(c.eax, c.edi);  // 001A13F8 mov [eax], edi
    CallAt(c, 0x00198130, 0x001A13FF);  // 001A13FA call 0x00198130
    c.ecx = R32(c.eax);  // 001A13FF mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001A1401 add esp, 0x04
    if (int32_t(c.esi) <= int32_t(c.ecx)) goto loc_001A14BD;  // 001A1406 jle 0x001A14BD
    Push(c, c.ecx);  // 001A140C push ecx
    c.eax = c.esp;  // 001A140D mov eax, esp
    W32(c.eax, c.edi);  // 001A140F mov [eax], edi
    CallAt(c, 0x00198130, 0x001A1416);  // 001A1411 call 0x00198130
    c.esp = c.esp + 0x4u;  // 001A1416 add esp, 0x04
    W32(c.eax, c.esi);  // 001A1419 mov [eax], esi
    c.edi = Pop(c);  // 001A141B pop edi
    c.esi = Pop(c);  // 001A141C pop esi
    c.ebx = Pop(c);  // 001A141D pop ebx
    return Ret(c);  // 001A141E ret
loc_001A141F:
    c.eax = R32(0x922EFCu);  // 001A141F mov eax, [0x00922EFC]
    c.esi = R32(c.eax + 0x8u);  // 001A1424 mov esi, [eax+0x08]
    CallAt(c, R32(0x9223C4u), 0x001A142D);  // 001A1427 call [0x009223C4]
    c.ecx = R32(0x922EFCu);  // 001A142D mov ecx, [0x00922EFC]
    c.ecx = R32(c.ecx + 0x18Cu);  // 001A1433 mov ecx, [ecx+0x18C]
    Push(c, c.esi);  // 001A1439 push esi
    c.ebx = c.ecx + c.eax * 1;  // 001A143A lea ebx, [ecx+eax*1]
    CallAt(c, R32(0x92222Cu), 0x001A1443);  // 001A143D call [0x0092222C]
    c.edi = c.eax;  // 001A1443 mov edi, eax
    c.edi = c.edi + c.ebx;  // 001A1445 add edi, ebx
    c.ebx = R32(c.esp + 0x14u);  // 001A1447 mov ebx, [esp+0x14]
    Push(c, c.ebx);  // 001A144B push ebx
    CallAt(c, 0x0011DB20, 0x001A1451);  // 001A144C call 0x0011DB20
    c.esi = c.eax;  // 001A1451 mov esi, eax
    c.esp = c.esp + 0x8u;  // 001A1453 add esp, 0x08
    if (c.esi == 0) {  // 001A1458 jnz 0x001A145F
        c.esi = 0x922E94u;  // 001A145A mov esi, 0x922E94
    }
    Push(c, 0x900ED884u);  // 001A145F push 0x900ED884
    c.ecx = c.esi;  // 001A1464 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A146B);  // 001A1466 call 0x0011DB70
    if (c.eax == 0) {  // 001A146D jnz 0x001A1481
        c.eax = R32(0x922EC0u);  // 001A146F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A1474 push eax
        Push(c, 0x900ED884u);  // 001A1475 push 0x900ED884
        c.ecx = c.esi;  // 001A147A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A1481);  // 001A147C call 0x0011EA10
    }
    if (int32_t(c.edi) <= int32_t(R32(c.eax))) goto loc_001A14BD;  // 001A1483 jle 0x001A14BD
    Push(c, c.ebx);  // 001A1485 push ebx
    CallAt(c, 0x0011DB20, 0x001A148B);  // 001A1486 call 0x0011DB20
    c.esi = c.eax;  // 001A148B mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A148D add esp, 0x04
    if (c.esi == 0) {  // 001A1492 jnz 0x001A1499
        c.esi = 0x922E94u;  // 001A1494 mov esi, 0x922E94
    }
    Push(c, 0x900ED884u);  // 001A1499 push 0x900ED884
    c.ecx = c.esi;  // 001A149E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A14A5);  // 001A14A0 call 0x0011DB70
    if (c.eax == 0) {  // 001A14A7 jnz 0x001A14BB
        c.eax = R32(0x922EC0u);  // 001A14A9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A14AE push eax
        Push(c, 0x900ED884u);  // 001A14AF push 0x900ED884
        c.ecx = c.esi;  // 001A14B4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A14BB);  // 001A14B6 call 0x0011EA10
    }
    W32(c.eax, c.edi);  // 001A14BB mov [eax], edi
loc_001A14BD:
    c.edi = Pop(c);  // 001A14BD pop edi
    c.esi = Pop(c);  // 001A14BE pop esi
    c.ebx = Pop(c);  // 001A14BF pop ebx
    return Ret(c);  // 001A14C0 ret
}

// ScrEnt_UpdateVehicleSpeed: an entity's vehicle speed updated: its move target (0x1a1600, 0x1a1680) and fields (0x1814e0, 0x119da0) read and its engine sound 0x8389c0 played (import 0x92261c), under its SEH frame
void ScrEnt_UpdateVehicleSpeed(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 001B2990 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001B2996 push 0xFFFFFFFF
    Push(c, 0x370CF4u);  // 001B2998 push 0x370CF4
    Push(c, c.eax);  // 001B299D push eax
    W32(c.fs_base, c.esp);  // 001B299E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 001B29A5 sub esp, 0x50
    Push(c, c.esi);  // 001B29A8 push esi
    c.esi = R32(c.esp + 0x68u);  // 001B29A9 mov esi, [esp+0x68]
    Push(c, c.edi);  // 001B29AD push edi
    c.eax = c.esp + 0xCu;  // 001B29AE lea eax, [esp+0x0C]
    Push(c, c.esi);  // 001B29B2 push esi
    Push(c, c.eax);  // 001B29B3 push eax
    CallAt(c, R32(0x922E00u), 0x001B29BA);  // 001B29B4 call [0x00922E00]
    c.eax = R32(c.eax);  // 001B29BA mov eax, [eax]
    Push(c, c.eax);  // 001B29BC push eax
    CallAt(c, R32(0x922214u), 0x001B29C3);  // 001B29BD call [0x00922214]
    c.edi = R32(c.esp + 0x88u);  // 001B29C3 mov edi, [esp+0x88]
    c.esp = c.esp + 0xCu;  // 001B29CA add esp, 0x0C
    if (c.eax == 0) {  // 001B29CF jnz 0x001B29E3
        Push(c, c.edi);  // 001B29D1 push edi
        CallAt(c, R32(0x922214u), 0x001B29D8);  // 001B29D2 call [0x00922214]
        c.esp = c.esp + 0x4u;  // 001B29D8 add esp, 0x04
        if (c.eax == 0) goto loc_001B2C15;  // 001B29DD jz 0x001B2C15
    }
    Push(c, c.ecx);  // 001B29E3 push ecx
    c.eax = c.esp;  // 001B29E4 mov eax, esp
    c.ecx = c.esp + 0xFu;  // 001B29E6 lea ecx, [esp+0x0F]
    W32(c.esp + 0x10u, c.esp);  // 001B29EA mov [esp+0x10], esp
    Push(c, c.ecx);  // 001B29EE push ecx
    W32(c.eax, c.esi);  // 001B29EF mov [eax], esi
    CallAt(c, 0x001A1600, 0x001B29F6);  // 001B29F1 call 0x001A1600
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001B29F6 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001B29F8 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001B2C15;  // 001B29FD jz 0x001B2C15
    LoadSS(c, 0, R32(0x922EB8u));  // 001B2A03 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 001B2A0B push edi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001B2A0C movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001B2A12 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001B2A18 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001B2A1E movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001B2A24 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001B2A2A movss [esp+0x28], xmm0
    CallAt(c, R32(0x922214u), 0x001B2A36);  // 001B2A30 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001B2A36 add esp, 0x04
    if (c.eax != 0) {  // 001B2A3B jz 0x001B2A8F
        Push(c, c.edi);  // 001B2A3D push edi
        CallAt(c, R32(0x922220u), 0x001B2A44);  // 001B2A3E call [0x00922220]
        c.esp = c.esp + 0x4u;  // 001B2A44 add esp, 0x04
        if (c.eax != 0) {  // 001B2A49 jz 0x001B2A5C
            c.edx = c.esp + 0x7Cu;  // 001B2A4B lea edx, [esp+0x7C]
            Push(c, c.edx);  // 001B2A4F push edx
            c.eax = c.esp + 0x44u;  // 001B2A50 lea eax, [esp+0x44]
            Push(c, c.eax);  // 001B2A54 push eax
            CallAt(c, 0x001814E0, 0x001B2A5A);  // 001B2A55 call 0x001814E0
            goto loc_001B2AA2;  // 001B2A5A jmp 0x001B2AA2
        }
        c.ecx = c.esp + 0x40u;  // 001B2A5C lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 001B2A60 push ecx
        c.ecx = c.esp + 0x80u;  // 001B2A61 lea ecx, [esp+0x80]
        CallAt(c, 0x00119DA0, 0x001B2A6D);  // 001B2A68 call 0x00119DA0
        c.ecx = R32(c.eax);  // 001B2A6D mov ecx, [eax]
        W32(c.esp + 0x10u, c.ecx);  // 001B2A6F mov [esp+0x10], ecx
        c.edx = R32(c.eax + 0x4u);  // 001B2A73 mov edx, [eax+0x04]
        W32(c.esp + 0x14u, c.edx);  // 001B2A76 mov [esp+0x14], edx
        c.eax = R32(c.eax + 0x8u);  // 001B2A7A mov eax, [eax+0x08]
        W32(c.esp + 0x18u, c.eax);  // 001B2A7D mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, c.ecx);  // 001B2A81 mov [esp+0x1C], ecx
        W32(c.esp + 0x20u, c.edx);  // 001B2A85 mov [esp+0x20], edx
        W32(c.esp + 0x24u, c.eax);  // 001B2A89 mov [esp+0x24], eax
        goto loc_001B2AE5;  // 001B2A8D jmp 0x001B2AE5
    }
    Push(c, c.ecx);  // 001B2A8F push ecx
    c.eax = c.esp;  // 001B2A90 mov eax, esp
    c.edx = c.esp + 0x44u;  // 001B2A92 lea edx, [esp+0x44]
    W32(c.esp + 0x10u, c.esp);  // 001B2A96 mov [esp+0x10], esp
    Push(c, c.edx);  // 001B2A9A push edx
    W32(c.eax, c.esi);  // 001B2A9B mov [eax], esi
    CallAt(c, 0x001A1680, 0x001B2AA2);  // 001B2A9D call 0x001A1680
loc_001B2AA2:
    c.ecx = R32(c.eax);  // 001B2AA2 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 001B2AA4 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 001B2AA8 mov edx, [eax+0x04]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 001B2AAB movss xmm0, dword ptr [esp+0x18]
    W32(c.esp + 0x1Cu, c.edx);  // 001B2AB1 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 001B2AB5 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001B2AB8 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 001B2ABE movss xmm0, dword ptr [esp+0x1C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001B2AC4 movss [esp+0x28], xmm0
    W32(c.esp + 0x20u, c.eax);  // 001B2ACA mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001B2ACE movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB5Cu);  // 001B2AD4 subss xmm0, [0x0083EB5C]
    c.esp = c.esp + 0x8u;  // 001B2ADC add esp, 0x08
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001B2ADF movss [esp+0x24], xmm0
loc_001B2AE5:
    LoadSS(c, 0, R32(0x922EB8u));  // 001B2AE5 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x8389C0u);  // 001B2AED push 0x8389C0
    c.ecx = c.esp + 0x10u;  // 001B2AF2 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001B2AF6 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001B2AFC movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001B2B02 movss [esp+0x40], xmm0
    CallAt(c, 0x0011EB50, 0x001B2B0D);  // 001B2B08 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 001B2B0D movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0xCu;  // 001B2B15 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 001B2B19 push ecx
    c.edx = c.esp + 0x2Cu;  // 001B2B1A lea edx, [esp+0x2C]
    Push(c, c.edx);  // 001B2B1E push edx
    Push(c, c.esi);  // 001B2B1F push esi
    W32(c.esp + 0x6Cu, 0x0u);  // 001B2B20 mov dword ptr [esp+0x6C], 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 001B2B28 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001B2B2E movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001B2B34 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x92261Cu), 0x001B2B40);  // 001B2B3A call [0x0092261C]
    c.ecx = R32(c.esp + 0x38u);  // 001B2B40 mov ecx, [esp+0x38]
    c.eax = R32(c.esp + 0x34u);  // 001B2B44 mov eax, [esp+0x34]
    c.edx = R32(c.esp + 0x3Cu);  // 001B2B48 mov edx, [esp+0x3C]
    W32(c.esp + 0x50u, c.ecx);  // 001B2B4C mov [esp+0x50], ecx
    c.esp = c.esp + 0xCu;  // 001B2B50 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 001B2B53 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.eax);  // 001B2B57 mov [esp+0x40], eax
    W32(c.esp + 0x48u, c.edx);  // 001B2B5B mov [esp+0x48], edx
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 001B2B5F mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001B2B6C);  // 001B2B67 call 0x0011D640
    c.eax = R32(c.esp + 0x80u);  // 001B2B6C mov eax, [esp+0x80]
    if (c.eax != R32(0x922EC0u)) {  // 001B2B79 jz 0x001B2B83
        if (c.eax == 0) goto loc_001B2C2D;  // 001B2B7D jz 0x001B2C2D
    }
    c.eax = c.esp + 0x6Cu;  // 001B2B83 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 001B2B87 push eax
    c.ecx = c.esp + 0x50u;  // 001B2B88 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 001B2B8C push ecx
    CallAt(c, 0x001814E0, 0x001B2B92);  // 001B2B8D call 0x001814E0
    c.edx = R32(c.eax);  // 001B2B92 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 001B2B94 mov ecx, [eax+0x04]
    LoadSS(c, 3, R32(c.esp + 0x78u));  // 001B2B97 movss xmm3, dword ptr [esp+0x78]
    W32(c.esp + 0x30u, c.edx);  // 001B2B9D mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 001B2BA1 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 001B2BA4 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);  // 001B2BAA subss xmm0, [esp+0x48]
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];  // 001B2BB0 addss xmm3, xmm0
    LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 001B2BB4 movss xmm0, dword ptr [esp+0x7C]
    W32(c.esp + 0x34u, c.ecx);  // 001B2BBA mov [esp+0x34], ecx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 001B2BBE movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x4Cu);  // 001B2BC4 subss xmm1, [esp+0x4C]
    c.eax = c.esp + 0x3Cu;  // 001B2BCA lea eax, [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 001B2BCE addss xmm0, xmm1
    Push(c, c.eax);  // 001B2BD2 push eax
    c.ecx = c.esp + 0x1Cu;  // 001B2BD3 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.edx);  // 001B2BD7 mov [esp+0x3C], edx
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 001B2BDB movss xmm2, dword ptr [esp+0x3C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x54u);  // 001B2BE1 subss xmm2, [esp+0x54]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001B2BE7 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 001B2BED movss xmm0, dword ptr [esp+0x84]
    Push(c, c.ecx);  // 001B2BF6 push ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 001B2BF7 addss xmm0, xmm2
    Push(c, c.esi);  // 001B2BFB push esi
    W32(c.esp + 0x48u, c.xmm[3].u[0]);  // 001B2BFC movss [esp+0x48], xmm3
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001B2C02 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9226D0u), 0x001B2C0E);  // 001B2C08 call [0x009226D0]
    c.esp = c.esp + 0x14u;  // 001B2C0E add esp, 0x14
    if (c.eax != 0) goto loc_001B2C2D;  // 001B2C13 jnz 0x001B2C2D
loc_001B2C15:
    c.eax = R32(c.esp + 0x68u);  // 001B2C15 mov eax, [esp+0x68]
    W8(c.eax, uint8_t(0x0u));  // 001B2C19 mov byte ptr [eax], 0x00
    c.ecx = R32(c.esp + 0x58u);  // 001B2C1C mov ecx, [esp+0x58]
    W32(c.fs_base, c.ecx);  // 001B2C20 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 001B2C27 pop edi
    c.esi = Pop(c);  // 001B2C28 pop esi
    c.esp = c.esp + 0x5Cu;  // 001B2C29 add esp, 0x5C
    return Ret(c);  // 001B2C2C ret
loc_001B2C2D:
    c.edx = c.esp + 0x70u;  // 001B2C2D lea edx, [esp+0x70]
    Push(c, c.edx);  // 001B2C31 push edx
    c.eax = c.esp + 0x14u;  // 001B2C32 lea eax, [esp+0x14]
    Push(c, c.eax);  // 001B2C36 push eax
    Push(c, c.esi);  // 001B2C37 push esi
    CallAt(c, R32(0x9226D0u), 0x001B2C3E);  // 001B2C38 call [0x009226D0]
    c.esp = c.esp + 0xCu;  // 001B2C3E add esp, 0x0C
    if (c.eax == 0) {  // 001B2C43 jnz 0x001B2C5D
        c.ecx = c.esp + 0x70u;  // 001B2C45 lea ecx, [esp+0x70]
        Push(c, c.ecx);  // 001B2C49 push ecx
        c.edx = c.esp + 0x20u;  // 001B2C4A lea edx, [esp+0x20]
        Push(c, c.edx);  // 001B2C4E push edx
        Push(c, c.esi);  // 001B2C4F push esi
        CallAt(c, R32(0x9226D0u), 0x001B2C56);  // 001B2C50 call [0x009226D0]
        c.esp = c.esp + 0xCu;  // 001B2C56 add esp, 0x0C
        if (c.eax == 0) goto loc_001B2C62;  // 001B2C5B jz 0x001B2C62
    }
    c.eax = 0x1u;  // 001B2C5D mov eax, 0x01
loc_001B2C62:
    ua = c.eax;
    c.eax = R32(c.esp + 0x68u);  // 001B2C64 mov eax, [esp+0x68]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001B2C68 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001B2C6B mov byte ptr [eax], cl
    c.ecx = R32(c.esp + 0x58u);  // 001B2C6D mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 001B2C71 pop edi
    W32(c.fs_base, c.ecx);  // 001B2C72 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001B2C79 pop esi
    c.esp = c.esp + 0x5Cu;  // 001B2C7A add esp, 0x5C
    return Ret(c);  // 001B2C7D ret
}

// CRT_strcat: strcat: the second string appended to the first, word at a time where aligned; the destination returned
void CRT_strcat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0xCu);  // 001EE960 mov ecx, [esp+0x0C]
    Push(c, c.edi);  // 001EE964 push edi
    if (c.ecx == 0) goto loc_001EEA24;  // 001EE967 jz 0x001EEA24
    c.edi = R32(c.esp + 0x8u);  // 001EE96D mov edi, [esp+0x08]
    Push(c, c.esi);  // 001EE971 push esi
    ua = c.edi; ub = 0x3u;
    Push(c, c.ebx);  // 001EE978 push ebx
    if ((ua & ub) == 0) goto loc_001EE98C;  // 001EE979 jz 0x001EE98C
loc_001EE97B:
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 001EE97B mov al, byte ptr [edi]
    c.edi = c.edi + 0x1u;  // 001EE97D add edi, 0x01
    if ((c.eax & 0xFF) == 0) goto loc_001EE9BD;  // 001EE982 jz 0x001EE9BD
    if ((c.edi & 0x3u) != 0) goto loc_001EE97B;  // 001EE98A jnz 0x001EE97B
loc_001EE98C:
    c.eax = R32(c.edi);  // 001EE98C mov eax, [edi]
    c.edx = 0x7EFEFEFFu;  // 001EE98E mov edx, 0x7EFEFEFF
    c.edx = c.edx + c.eax;  // 001EE993 add edx, eax
    c.eax = c.eax ^ 0xFFFFFFFFu;  // 001EE995 xor eax, 0xFFFFFFFF
    c.eax = c.eax ^ c.edx;  // 001EE998 xor eax, edx
    c.edi = c.edi + 0x4u;  // 001EE99A add edi, 0x04
    if ((c.eax & 0x81010100u) == 0) goto loc_001EE98C;  // 001EE9A2 jz 0x001EE98C
    c.eax = R32(c.edi - 0x4u);  // 001EE9A4 mov eax, [edi-0x04]
    if ((c.eax & 0xFF) == 0) goto loc_001EE9CC;  // 001EE9A9 jz 0x001EE9CC
    if (((c.eax >> 8) & 0xFF) == 0) goto loc_001EE9C7;  // 001EE9AD jz 0x001EE9C7
    if ((c.eax & 0xFF0000u) == 0) goto loc_001EE9C2;  // 001EE9B4 jz 0x001EE9C2
    if ((c.eax & 0xFF000000u) != 0) goto loc_001EE98C;  // 001EE9BB jnz 0x001EE98C
loc_001EE9BD:
    c.edi = c.edi - 0x1u;  // 001EE9BD sub edi, 0x01
    goto loc_001EE9CF;  // 001EE9C0 jmp 0x001EE9CF
loc_001EE9C2:
    c.edi = c.edi - 0x2u;  // 001EE9C2 sub edi, 0x02
    goto loc_001EE9CF;  // 001EE9C5 jmp 0x001EE9CF
loc_001EE9C7:
    c.edi = c.edi - 0x3u;  // 001EE9C7 sub edi, 0x03
    goto loc_001EE9CF;  // 001EE9CA jmp 0x001EE9CF
loc_001EE9CC:
    c.edi = c.edi - 0x4u;  // 001EE9CC sub edi, 0x04
loc_001EE9CF:
    c.esi = R32(c.esp + 0x14u);  // 001EE9CF mov esi, [esp+0x14]
    if ((c.esi & 0x3u) != 0) goto loc_001EE9E4;  // 001EE9D9 jnz 0x001EE9E4
    c.ebx = c.ecx;  // 001EE9DB mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 001EE9DD shr ecx, 0x02
    if (c.ecx != 0) goto loc_001EEA3E;  // 001EE9E0 jnz 0x001EEA3E
    goto loc_001EEA06;  // 001EE9E2 jmp 0x001EEA06
loc_001EE9E4:
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 001EE9E4 mov dl, byte ptr [esi]
    c.esi = c.esi + 0x1u;  // 001EE9E6 add esi, 0x01
    if ((c.edx & 0xFF) == 0) goto loc_001EEA2A;  // 001EE9EB jz 0x001EEA2A
    W8(c.edi, uint8_t((c.edx & 0xFF)));  // 001EE9ED mov byte ptr [edi], dl
    c.edi = c.edi + 0x1u;  // 001EE9EF add edi, 0x01
    ua = c.ecx; ub = 0x1u;
    c.ecx = c.ecx - 0x1u;  // 001EE9F2 sub ecx, 0x01
    if (ua == ub) goto loc_001EEA20;  // 001EE9F5 jz 0x001EEA20
    if ((c.esi & 0x3u) != 0) goto loc_001EE9E4;  // 001EE9FD jnz 0x001EE9E4
    c.ebx = c.ecx;  // 001EE9FF mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 001EEA01 shr ecx, 0x02
    if (c.ecx != 0) goto loc_001EEA3E;  // 001EEA04 jnz 0x001EEA3E
loc_001EEA06:
    c.ecx = c.ebx;  // 001EEA06 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 001EEA08 and ecx, 0x03
    if (c.ecx == 0) goto loc_001EEA20;  // 001EEA0B jz 0x001EEA20
loc_001EEA0D:
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 001EEA0D mov dl, byte ptr [esi]
    c.esi = c.esi + 0x1u;  // 001EEA0F add esi, 0x01
    W8(c.edi, uint8_t((c.edx & 0xFF)));  // 001EEA12 mov byte ptr [edi], dl
    c.edi = c.edi + 0x1u;  // 001EEA14 add edi, 0x01
    if ((c.edx & 0xFF) == 0) goto loc_001EEA22;  // 001EEA19 jz 0x001EEA22
    ua = c.ecx; ub = 0x1u;
    c.ecx = c.ecx - 0x1u;  // 001EEA1B sub ecx, 0x01
    if (ua != ub) goto loc_001EEA0D;  // 001EEA1E jnz 0x001EEA0D
loc_001EEA20:
    W8(c.edi, uint8_t((c.ecx & 0xFF)));  // 001EEA20 mov byte ptr [edi], cl
loc_001EEA22:
    c.ebx = Pop(c);  // 001EEA22 pop ebx
    c.esi = Pop(c);  // 001EEA23 pop esi
loc_001EEA24:
    c.eax = R32(c.esp + 0x8u);  // 001EEA24 mov eax, [esp+0x08]
    c.edi = Pop(c);  // 001EEA28 pop edi
    return Ret(c);  // 001EEA29 ret
loc_001EEA2A:
    W8(c.edi, uint8_t((c.edx & 0xFF)));  // 001EEA2A mov byte ptr [edi], dl
    c.eax = R32(c.esp + 0x10u);  // 001EEA2C mov eax, [esp+0x10]
    c.ebx = Pop(c);  // 001EEA30 pop ebx
    c.esi = Pop(c);  // 001EEA31 pop esi
    c.edi = Pop(c);  // 001EEA32 pop edi
    return Ret(c);  // 001EEA33 ret
loc_001EEA34:
    W32(c.edi, c.edx);  // 001EEA34 mov [edi], edx
    c.edi = c.edi + 0x4u;  // 001EEA36 add edi, 0x04
    ua = c.ecx; ub = 0x1u;
    c.ecx = c.ecx - 0x1u;  // 001EEA39 sub ecx, 0x01
    if (ua == ub) goto loc_001EEA06;  // 001EEA3C jz 0x001EEA06
loc_001EEA3E:
    c.edx = 0x7EFEFEFFu;  // 001EEA3E mov edx, 0x7EFEFEFF
    c.eax = R32(c.esi);  // 001EEA43 mov eax, [esi]
    c.edx = c.edx + c.eax;  // 001EEA45 add edx, eax
    c.eax = c.eax ^ 0xFFFFFFFFu;  // 001EEA47 xor eax, 0xFFFFFFFF
    c.eax = c.eax ^ c.edx;  // 001EEA4A xor eax, edx
    c.edx = R32(c.esi);  // 001EEA4C mov edx, [esi]
    c.esi = c.esi + 0x4u;  // 001EEA4E add esi, 0x04
    if ((c.eax & 0x81010100u) == 0) goto loc_001EEA34;  // 001EEA56 jz 0x001EEA34
    if ((c.edx & 0xFF) == 0) goto loc_001EEA2A;  // 001EEA5A jz 0x001EEA2A
    if (((c.edx >> 8) & 0xFF) != 0) {  // 001EEA5E jz 0x001EEA8A
        if ((c.edx & 0xFF0000u) != 0) {  // 001EEA66 jz 0x001EEA7A
            if ((c.edx & 0xFF000000u) != 0) goto loc_001EEA34;  // 001EEA6E jnz 0x001EEA34
            W32(c.edi, c.edx);  // 001EEA70 mov [edi], edx
            c.eax = R32(c.esp + 0x10u);  // 001EEA72 mov eax, [esp+0x10]
            c.ebx = Pop(c);  // 001EEA76 pop ebx
            c.esi = Pop(c);  // 001EEA77 pop esi
            c.edi = Pop(c);  // 001EEA78 pop edi
            return Ret(c);  // 001EEA79 ret
        }
        W16(c.edi, uint16_t((c.edx & 0xFFFF)));  // 001EEA7A mov word ptr [edi], dx
        c.edx = 0u;  // 001EEA7D xor edx, edx
        c.eax = R32(c.esp + 0x10u);  // 001EEA7F mov eax, [esp+0x10]
        W8(c.edi + 0x2u, uint8_t((c.edx & 0xFF)));  // 001EEA83 mov byte ptr [edi+0x02], dl
        c.ebx = Pop(c);  // 001EEA86 pop ebx
        c.esi = Pop(c);  // 001EEA87 pop esi
        c.edi = Pop(c);  // 001EEA88 pop edi
        return Ret(c);  // 001EEA89 ret
    }
    W16(c.edi, uint16_t((c.edx & 0xFFFF)));  // 001EEA8A mov word ptr [edi], dx
    c.eax = R32(c.esp + 0x10u);  // 001EEA8D mov eax, [esp+0x10]
    c.ebx = Pop(c);  // 001EEA91 pop ebx
    c.esi = Pop(c);  // 001EEA92 pop esi
    c.edi = Pop(c);  // 001EEA93 pop edi
    return Ret(c);  // 001EEA94 ret
}

// CRT_strstr: strstr: the first place the second string occurs in the first, word at a time while scanning; 0 when it does not
void CRT_strstr(X86Context& c) {
    goto loc_001EFB10;
loc_001EF5D0:
    c.eax = c.edx - 0x1u;  // 001EF5D0 lea eax, [edx-0x01]
    c.ebx = Pop(c);  // 001EF5D3 pop ebx
    return Ret(c);  // 001EF5D4 ret
loc_001EF5E6:
    Push(c, c.ebx);  // 001EF5E6 push ebx
    c.ebx = c.eax;  // 001EF5E7 mov ebx, eax
    c.eax = c.eax << 8u;  // 001EF5E9 shl eax, 0x08
    c.edx = R32(c.esp + 0x8u);  // 001EF5EC mov edx, [esp+0x08]
    if ((c.edx & 0x3u) == 0) goto loc_001EF60D;  // 001EF5F6 jz 0x001EF60D
loc_001EF5F8:
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 001EF5F8 mov cl, byte ptr [edx]
    c.edx = c.edx + 0x1u;  // 001EF5FA add edx, 0x01
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_001EF5D0;  // 001EF5FF jz 0x001EF5D0
    if ((c.ecx & 0xFF) == 0) goto loc_001EF656;  // 001EF603 jz 0x001EF656
    if ((c.edx & 0x3u) != 0) goto loc_001EF5F8;  // 001EF60B jnz 0x001EF5F8
loc_001EF60D:
    c.ebx = c.ebx | c.eax;  // 001EF60D or ebx, eax
    Push(c, c.edi);  // 001EF60F push edi
    c.eax = c.ebx;  // 001EF610 mov eax, ebx
    c.ebx = c.ebx << 16u;  // 001EF612 shl ebx, 0x10
    Push(c, c.esi);  // 001EF615 push esi
    c.ebx = c.ebx | c.eax;  // 001EF616 or ebx, eax
loc_001EF618:
    c.ecx = R32(c.edx);  // 001EF618 mov ecx, [edx]
    c.edi = 0x7EFEFEFFu;  // 001EF61A mov edi, 0x7EFEFEFF
    c.eax = c.ecx;  // 001EF61F mov eax, ecx
    c.esi = c.edi;  // 001EF621 mov esi, edi
    c.ecx = c.ecx ^ c.ebx;  // 001EF623 xor ecx, ebx
    c.esi = c.esi + c.eax;  // 001EF625 add esi, eax
    c.edi = c.edi + c.ecx;  // 001EF627 add edi, ecx
    c.ecx = c.ecx ^ 0xFFFFFFFFu;  // 001EF629 xor ecx, 0xFFFFFFFF
    c.eax = c.eax ^ 0xFFFFFFFFu;  // 001EF62C xor eax, 0xFFFFFFFF
    c.ecx = c.ecx ^ c.edi;  // 001EF62F xor ecx, edi
    c.eax = c.eax ^ c.esi;  // 001EF631 xor eax, esi
    c.edx = c.edx + 0x4u;  // 001EF633 add edx, 0x04
    c.ecx = c.ecx & 0x81010100u;  // 001EF636 and ecx, 0x81010100
    if (c.ecx != 0) goto loc_001EF65A;  // 001EF63C jnz 0x001EF65A
    c.eax = c.eax & 0x81010100u;  // 001EF63E and eax, 0x81010100
    if (c.eax == 0) goto loc_001EF618;  // 001EF643 jz 0x001EF618
    c.eax = c.eax & 0x1010100u;  // 001EF645 and eax, 0x1010100
    if (c.eax != 0) goto loc_001EF654;  // 001EF64A jnz 0x001EF654
    c.esi = c.esi & 0x80000000u;  // 001EF64C and esi, 0x80000000
    if (c.esi != 0) goto loc_001EF618;  // 001EF652 jnz 0x001EF618
loc_001EF654:
    c.esi = Pop(c);  // 001EF654 pop esi
    c.edi = Pop(c);  // 001EF655 pop edi
loc_001EF656:
    c.ebx = Pop(c);  // 001EF656 pop ebx
    c.eax = 0u;  // 001EF657 xor eax, eax
    return Ret(c);  // 001EF659 ret
loc_001EF65A:
    c.eax = R32(c.edx - 0x4u);  // 001EF65A mov eax, [edx-0x04]
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 001EF65F jz 0x001EF697
        if ((c.eax & 0xFF) == 0) goto loc_001EF654;  // 001EF663 jz 0x001EF654
        if (((c.eax >> 8) & 0xFF) != (c.ebx & 0xFF)) {  // 001EF667 jz 0x001EF690
            if (((c.eax >> 8) & 0xFF) == 0) goto loc_001EF654;  // 001EF66B jz 0x001EF654
            c.eax = c.eax >> 16u;  // 001EF66D shr eax, 0x10
            if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 001EF672 jz 0x001EF689
                if ((c.eax & 0xFF) == 0) goto loc_001EF654;  // 001EF676 jz 0x001EF654
                if (((c.eax >> 8) & 0xFF) != (c.ebx & 0xFF)) {  // 001EF67A jz 0x001EF682
                    if (((c.eax >> 8) & 0xFF) == 0) goto loc_001EF654;  // 001EF67E jz 0x001EF654
                    goto loc_001EF618;  // 001EF680 jmp 0x001EF618
                }
                c.esi = Pop(c);  // 001EF682 pop esi
                c.edi = Pop(c);  // 001EF683 pop edi
                c.eax = c.edx - 0x1u;  // 001EF684 lea eax, [edx-0x01]
                c.ebx = Pop(c);  // 001EF687 pop ebx
                return Ret(c);  // 001EF688 ret
            }
            c.eax = c.edx - 0x2u;  // 001EF689 lea eax, [edx-0x02]
            c.esi = Pop(c);  // 001EF68C pop esi
            c.edi = Pop(c);  // 001EF68D pop edi
            c.ebx = Pop(c);  // 001EF68E pop ebx
            return Ret(c);  // 001EF68F ret
        }
        c.eax = c.edx - 0x3u;  // 001EF690 lea eax, [edx-0x03]
        c.esi = Pop(c);  // 001EF693 pop esi
        c.edi = Pop(c);  // 001EF694 pop edi
        c.ebx = Pop(c);  // 001EF695 pop ebx
        return Ret(c);  // 001EF696 ret
    }
    c.eax = c.edx - 0x4u;  // 001EF697 lea eax, [edx-0x04]
    c.esi = Pop(c);  // 001EF69A pop esi
    c.edi = Pop(c);  // 001EF69B pop edi
    c.ebx = Pop(c);  // 001EF69C pop ebx
    return Ret(c);  // 001EF69D ret
loc_001EFB10:
    c.ecx = R32(c.esp + 0x8u);  // 001EFB10 mov ecx, [esp+0x08]
    Push(c, c.edi);  // 001EFB14 push edi
    Push(c, c.ebx);  // 001EFB15 push ebx
    Push(c, c.esi);  // 001EFB16 push esi
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 001EFB17 mov dl, byte ptr [ecx]
    c.edi = R32(c.esp + 0x10u);  // 001EFB19 mov edi, [esp+0x10]
    if ((c.edx & 0xFF) == 0) goto loc_001EFB90;  // 001EFB1F jz 0x001EFB90
    SetHigh8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 001EFB21 mov dh, byte ptr [ecx+0x01]
    if (((c.edx >> 8) & 0xFF) == 0) goto loc_001EFB7D;  // 001EFB26 jz 0x001EFB7D
loc_001EFB28:
    c.esi = c.edi;  // 001EFB28 mov esi, edi
    c.ecx = R32(c.esp + 0x14u);  // 001EFB2A mov ecx, [esp+0x14]
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 001EFB2E mov al, byte ptr [edi]
    c.esi = c.esi + 0x1u;  // 001EFB30 add esi, 0x01
    if ((c.eax & 0xFF) == (c.edx & 0xFF)) goto loc_001EFB4E;  // 001EFB35 jz 0x001EFB4E
    if ((c.eax & 0xFF) == 0) goto loc_001EFB48;  // 001EFB39 jz 0x001EFB48
loc_001EFB3B:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 001EFB3B mov al, byte ptr [esi]
    c.esi = c.esi + 0x1u;  // 001EFB3D add esi, 0x01
loc_001EFB40:
    if ((c.eax & 0xFF) == (c.edx & 0xFF)) goto loc_001EFB4E;  // 001EFB42 jz 0x001EFB4E
    if ((c.eax & 0xFF) != 0) goto loc_001EFB3B;  // 001EFB46 jnz 0x001EFB3B
loc_001EFB48:
    c.esi = Pop(c);  // 001EFB48 pop esi
    c.ebx = Pop(c);  // 001EFB49 pop ebx
    c.edi = Pop(c);  // 001EFB4A pop edi
    c.eax = 0u;  // 001EFB4B xor eax, eax
    return Ret(c);  // 001EFB4D ret
loc_001EFB4E:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 001EFB4E mov al, byte ptr [esi]
    c.esi = c.esi + 0x1u;  // 001EFB50 add esi, 0x01
    if ((c.eax & 0xFF) != ((c.edx >> 8) & 0xFF)) goto loc_001EFB40;  // 001EFB55 jnz 0x001EFB40
    c.edi = c.esi - 0x1u;  // 001EFB57 lea edi, [esi-0x01]
loc_001EFB5A:
    SetHigh8(c.eax, uint32_t(R8(c.ecx + 0x2u)));  // 001EFB5A mov ah, byte ptr [ecx+0x02]
    if (((c.eax >> 8) & 0xFF) == 0) goto loc_001EFB89;  // 001EFB5F jz 0x001EFB89
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 001EFB61 mov al, byte ptr [esi]
    c.esi = c.esi + 0x2u;  // 001EFB63 add esi, 0x02
    if ((c.eax & 0xFF) != ((c.eax >> 8) & 0xFF)) goto loc_001EFB28;  // 001EFB68 jnz 0x001EFB28
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x3u)));  // 001EFB6A mov al, byte ptr [ecx+0x03]
    if ((c.eax & 0xFF) == 0) goto loc_001EFB89;  // 001EFB6F jz 0x001EFB89
    SetHigh8(c.eax, uint32_t(R8(c.esi - 0x1u)));  // 001EFB71 mov ah, byte ptr [esi-0x01]
    c.ecx = c.ecx + 0x2u;  // 001EFB74 add ecx, 0x02
    if ((c.eax & 0xFF) == ((c.eax >> 8) & 0xFF)) goto loc_001EFB5A;  // 001EFB79 jz 0x001EFB5A
    goto loc_001EFB28;  // 001EFB7B jmp 0x001EFB28
loc_001EFB7D:
    c.eax = 0u;  // 001EFB7D xor eax, eax
    c.esi = Pop(c);  // 001EFB7F pop esi
    c.ebx = Pop(c);  // 001EFB80 pop ebx
    c.edi = Pop(c);  // 001EFB81 pop edi
    SetLow8(c.eax, (c.edx & 0xFF));  // 001EFB82 mov al, dl
    goto loc_001EF5E6;  // 001EFB84 jmp 0x001EF5E6
loc_001EFB89:
    c.eax = c.edi - 0x1u;  // 001EFB89 lea eax, [edi-0x01]
    c.esi = Pop(c);  // 001EFB8C pop esi
    c.ebx = Pop(c);  // 001EFB8D pop ebx
    c.edi = Pop(c);  // 001EFB8E pop edi
    return Ret(c);  // 001EFB8F ret
loc_001EFB90:
    c.eax = c.edi;  // 001EFB90 mov eax, edi
    c.esi = Pop(c);  // 001EFB92 pop esi
    c.ebx = Pop(c);  // 001EFB93 pop ebx
    c.edi = Pop(c);  // 001EFB94 pop edi
    return Ret(c);  // 001EFB95 ret
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(0011AB50) { ScrLevelData_Dtor(ctx); }
DECOMP_FUNC(0011AD40) { ScrSystemBase_Dtor(ctx); }
DECOMP_FUNC(00120B80) { Scr_RegisterGlobals(ctx); }
DECOMP_FUNC(00124AB0) { Scr_Dispatch18B090(ctx); }
DECOMP_FUNC(0014B780) { ScrEnt_UpdateField30B1(ctx); }
DECOMP_FUNC(0017DE40) { PtrVector_InsertN2(ctx); }
DECOMP_FUNC(001A1290) { ScrEnt_UpdateTimers(ctx); }
DECOMP_FUNC(001B2990) { ScrEnt_UpdateVehicleSpeed(ctx); }
DECOMP_FUNC(001EE960) { CRT_strcat(ctx); }
DECOMP_FUNC(001EFB10) { CRT_strstr(ctx); }
