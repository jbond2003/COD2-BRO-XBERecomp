// game/mission_end: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// G_CheckMissionEnd (00252C10)
void G_CheckMissionEnd(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x985EB0u);  // 00252C10 mov eax, [0x00985EB0]
    c.esp = c.esp - 0x84u;  // 00252C15 sub esp, 0x84
    Push(c, c.ebx);  // 00252C1B push ebx
    Push(c, c.ebp);  // 00252C1C push ebp
    c.ebx = 0u;  // 00252C1D xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 00252C21 push esi
    Push(c, c.edi);  // 00252C22 push edi
    if (ua != ub) {  // 00252C23 jz 0x00252C30
        W32(0x985EB0u, c.ebx);  // 00252C25 mov [0x00985EB0], ebx
        CallAt(c, 0x002512D0, 0x00252C30);  // 00252C2B call 0x002512D0
    }
    c.ecx = R32(0x95BF9Cu);  // 00252C30 mov ecx, [0x0095BF9C]
    if (c.ecx == c.ebx) goto loc_00253081;  // 00252C38 jz 0x00253081
    c.eax = R32(0x985E28u);  // 00252C3E mov eax, [0x00985E28]
    if (c.eax == c.ebx) goto loc_00253081;  // 00252C45 jz 0x00253081
    if (int32_t(c.eax) >= int32_t(R32(0x98540Cu))) goto loc_00253081;  // 00252C51 jnl 0x00253081
    if (uint32_t(R8(0x95F67Cu)) != (c.ebx & 0xFF)) {  // 00252C5D jz 0x00252CEB
        ua = R32(0x985EB8u); ub = c.ebx;
        W8(0x95F67Cu, uint8_t((c.ebx & 0xFF)));  // 00252C69 mov byte ptr [0x0095F67C], bl
        if (ua == ub) goto loc_00252F9D;  // 00252C6F jz 0x00252F9D
        c.ebx = R32(0x95F4C4u);  // 00252C75 mov ebx, [0x0095F4C4]
        CallAt(c, 0x002C8D60, 0x00252C80);  // 00252C7B call 0x002C8D60
        c.eax = R32(0x95F5C4u);  // 00252C80 mov eax, [0x0095F5C4]
        CallAt(c, 0x00298B20, 0x00252C8A);  // 00252C85 call 0x00298B20
        Push(c, 0x1u);  // 00252C8A push 0x01
        Push(c, 0x82E058u);  // 00252C8C push 0x82E058
        Push(c, 0x82CA00u);  // 00252C91 push 0x82CA00
        CallAt(c, 0x0029C030, 0x00252C9B);  // 00252C96 call 0x0029C030
        c.eax = R32(0x95F8FCu);  // 00252C9B mov eax, [0x0095F8FC]
        W8(0x95F919u, uint8_t(0x1u));  // 00252CA0 mov byte ptr [0x0095F919], 0x01
        c.ecx = R32(c.eax + 0x4u);  // 00252CA7 mov ecx, [eax+0x04]
        c.edx = R32(c.ecx + 0x18u);  // 00252CAA mov edx, [ecx+0x18]
        W32(c.edx + 0x58u, 0x0u);  // 00252CAD mov dword ptr [edx+0x58], 0x00
        c.eax = R32(0x95F8FCu);  // 00252CB4 mov eax, [0x0095F8FC]
        c.ecx = R32(c.eax + 0x4u);  // 00252CB9 mov ecx, [eax+0x04]
        c.esi = R32(c.ecx + 0x18u);  // 00252CBC mov esi, [ecx+0x18]
        c.esp = c.esp + 0xCu;  // 00252CBF add esp, 0x0C
        CallAt(c, 0x0030CFB0, 0x00252CC7);  // 00252CC2 call 0x0030CFB0
        c.ecx = R32(0x95F8FCu);  // 00252CC7 mov ecx, [0x0095F8FC]
        c.edx = R32(c.ecx);  // 00252CCD mov edx, [ecx]
        Push(c, 0x6u);  // 00252CCF push 0x06
        CallAt(c, R32(c.edx + 0xCu), 0x00252CD4);  // 00252CD1 call [edx+0x0C]
        c.eax = R32(0x95F5DCu);  // 00252CD4 mov eax, [0x0095F5DC]
        c.eax = c.eax - 1u;  // 00252CD9 dec eax
        ua = c.eax; ub = 0x3u;
        c.ecx = 0x82D014u;  // 00252CDD mov ecx, 0x82D014
        if (ua > ub) goto loc_00252D3B;  // 00252CE2 jnbe 0x00252D3B
        switch (R32(c.eax * 4 + 0x25308Cu)) {  // 00252CE4 jmp [eax*4+0x25308C]
        case 0x252D21u: goto loc_00252D21;
        case 0x252D2Fu: goto loc_00252D2F;
        case 0x252D36u: goto loc_00252D36;
        case 0x252D28u: goto loc_00252D28;
        default: return Jump(c, R32(c.eax * 4 + 0x25308Cu));
        }
    }
    Push(c, 0x8DD1D8u);  // 00252CEB push 0x8DD1D8
    CallAt(c, 0x002FC2A0, 0x00252CF5);  // 00252CF0 call 0x002FC2A0
    c.ebx = R32(0x95F4C4u);  // 00252CF5 mov ebx, [0x0095F4C4]
    CallAt(c, 0x002C8D60, 0x00252D00);  // 00252CFB call 0x002C8D60
    c.eax = R32(0x95F5C4u);  // 00252D00 mov eax, [0x0095F5C4]
    CallAt(c, 0x00298B20, 0x00252D0A);  // 00252D05 call 0x00298B20
    SetLow8(c.eax, 0x1u);  // 00252D0A mov al, 0x01
    W8(0x95F509u, uint8_t((c.eax & 0xFF)));  // 00252D0C mov byte ptr [0x0095F509], al
    W8(0x95F67Cu, uint8_t((c.eax & 0xFF)));  // 00252D11 mov byte ptr [0x0095F67C], al
    c.edi = Pop(c);  // 00252D16 pop edi
    c.esi = Pop(c);  // 00252D17 pop esi
    c.ebp = Pop(c);  // 00252D18 pop ebp
    c.ebx = Pop(c);  // 00252D19 pop ebx
    c.esp = c.esp + 0x84u;  // 00252D1A add esp, 0x84
    return Ret(c);  // 00252D20 ret
loc_00252D21:
    c.ecx = 0x82D010u;  // 00252D21 mov ecx, 0x82D010
    goto loc_00252D3B;  // 00252D26 jmp 0x00252D3B
loc_00252D28:
    c.ecx = 0x82D00Cu;  // 00252D28 mov ecx, 0x82D00C
    goto loc_00252D3B;  // 00252D2D jmp 0x00252D3B
loc_00252D2F:
    c.ecx = 0x82D008u;  // 00252D2F mov ecx, 0x82D008
    goto loc_00252D3B;  // 00252D34 jmp 0x00252D3B
loc_00252D36:
    c.ecx = 0x82D004u;  // 00252D36 mov ecx, 0x82D004
loc_00252D3B:
    c.eax = R32(0x8DCE48u);  // 00252D3B mov eax, [0x008DCE48]
    if (int32_t(c.eax) <= int32_t(0x1u)) goto loc_00252D77;  // 00252D43 jle 0x00252D77
    if (int32_t(c.eax) >= int32_t(0xAu)) goto loc_00252D77;  // 00252D48 jnl 0x00252D77
    ua = c.eax; ub = 0x6u;
    Push(c, c.ecx);  // 00252D4D push ecx
    if (int32_t(ua) <= int32_t(ub)) {  // 00252D4E jnle 0x00252D63
        Push(c, 0x83B34Cu);  // 00252D50 push 0x83B34C
        CallAt(c, 0x002A93D0, 0x00252D5A);  // 00252D55 call 0x002A93D0
        Push(c, c.eax);  // 00252D5A push eax
        c.eax = R32(0x95F6F4u);  // 00252D5B mov eax, [0x0095F6F4]
        Push(c, c.eax);  // 00252D60 push eax
        goto loc_00252D8A;  // 00252D61 jmp 0x00252D8A
    }
    Push(c, 0x83B334u);  // 00252D63 push 0x83B334
    CallAt(c, 0x002A93D0, 0x00252D6D);  // 00252D68 call 0x002A93D0
    c.ecx = R32(0x95F6F4u);  // 00252D6D mov ecx, [0x0095F6F4]
    Push(c, c.eax);  // 00252D73 push eax
    Push(c, c.ecx);  // 00252D74 push ecx
    goto loc_00252D8A;  // 00252D75 jmp 0x00252D8A
loc_00252D77:
    Push(c, c.ecx);  // 00252D77 push ecx
    Push(c, 0x83B364u);  // 00252D78 push 0x83B364
    CallAt(c, 0x002A93D0, 0x00252D82);  // 00252D7D call 0x002A93D0
    c.edx = R32(0x95F6F4u);  // 00252D82 mov edx, [0x0095F6F4]
    Push(c, c.eax);  // 00252D88 push eax
    Push(c, c.edx);  // 00252D89 push edx
loc_00252D8A:
    CallAt(c, 0x000C9D40, 0x00252D8F);  // 00252D8A call 0x000C9D40
    c.ebx = c.eax;  // 00252D8F mov ebx, eax
    c.esp = c.esp + 0x10u;  // 00252D91 add esp, 0x10
    Push(c, c.ebx);  // 00252D94 push ebx
    CallAt(c, 0x000C9D10, 0x00252D9A);  // 00252D95 call 0x000C9D10
    c.edi = c.eax;  // 00252D9A mov edi, eax
    Push(c, 0x30000u);  // 00252D9C push 0x30000
    c.esi = c.edi + 0x7FFFu;  // 00252DA1 lea esi, [edi+0x7FFF]
    c.esi = c.esi & 0xFFFF8000u;  // 00252DA7 and esi, 0xFFFF8000
    Push(c, 0x80u);  // 00252DAD push 0x80
    Push(c, c.esi);  // 00252DB2 push esi
    CallAt(c, 0x00093950, 0x00252DB8);  // 00252DB3 call 0x00093950
    Push(c, c.esi);  // 00252DB8 push esi
    c.ebp = c.eax;  // 00252DB9 mov ebp, eax
    Push(c, c.ebp);  // 00252DBB push ebp
    Push(c, 0x0u);  // 00252DBC push 0x00
    Push(c, c.ebx);  // 00252DBE push ebx
    CallAt(c, 0x000CAFF0, 0x00252DC4);  // 00252DBF call 0x000CAFF0
    c.esp = c.esp + 0x20u;  // 00252DC4 add esp, 0x20
    Push(c, 0x83B32Cu);  // 00252DC7 push 0x83B32C
    c.ecx = c.esp + 0x14u;  // 00252DCC lea ecx, [esp+0x14]
    CallAt(c, 0x00011060, 0x00252DD5);  // 00252DD0 call 0x00011060
    Push(c, c.edi);  // 00252DD5 push edi
    Push(c, c.ebp);  // 00252DD6 push ebp
    c.eax = c.esp + 0x18u;  // 00252DD7 lea eax, [esp+0x18]
    Push(c, 0x0u);  // 00252DDB push 0x00
    Push(c, c.eax);  // 00252DDD push eax
    CallAt(c, 0x000635A0, 0x00252DE3);  // 00252DDE call 0x000635A0
    c.ecx = c.esp + 0x40u;  // 00252DE3 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00252DE7 push ecx
    c.esi = c.eax;  // 00252DE8 mov esi, eax
    CallAt(c, 0x0005DDB0, 0x00252DEF);  // 00252DEA call 0x0005DDB0
    Push(c, 0x43F00000u);  // 00252DEF push 0x43F00000
    Push(c, 0x44200000u);  // 00252DF4 push 0x44200000
    Push(c, 0x0u);  // 00252DF9 push 0x00
    c.edx = c.esp + 0x50u;  // 00252DFB lea edx, [esp+0x50]
    Push(c, 0x0u);  // 00252DFF push 0x00
    Push(c, c.edx);  // 00252E01 push edx
    CallAt(c, 0x0005DED0, 0x00252E07);  // 00252E02 call 0x0005DED0
    c.eax = c.esp + 0x58u;  // 00252E07 lea eax, [esp+0x58]
    Push(c, c.esi);  // 00252E0B push esi
    Push(c, c.eax);  // 00252E0C push eax
    CallAt(c, 0x0005DE20, 0x00252E12);  // 00252E0D call 0x0005DE20
    c.ecx = c.esp + 0x60u;  // 00252E12 lea ecx, [esp+0x60]
    Push(c, 0x43960000u);  // 00252E16 push 0x43960000
    Push(c, c.ecx);  // 00252E1B push ecx
    CallAt(c, 0x0005DF20, 0x00252E21);  // 00252E1C call 0x0005DF20
    c.esp = c.esp + 0x38u;  // 00252E21 add esp, 0x38
loc_00252E24:
    CallAt(c, 0x000CA690, 0x00252E29);  // 00252E24 call 0x000CA690
    CallAt(c, 0x00055E40, 0x00252E2E);  // 00252E29 call 0x00055E40
    c.ecx = c.eax;  // 00252E2E mov ecx, eax
    CallAt(c, 0x00055E70, 0x00252E35);  // 00252E30 call 0x00055E70
    c.edx = R32(0x8D50D8u);  // 00252E35 mov edx, [0x008D50D8]
    Push(c, c.edx);  // 00252E3B push edx
    CallAt(c, 0x00055E40, 0x00252E41);  // 00252E3C call 0x00055E40
    c.ecx = c.eax;  // 00252E41 mov ecx, eax
    CallAt(c, 0x000560E0, 0x00252E48);  // 00252E43 call 0x000560E0
    if ((c.eax & 0xFF) == 0) {  // 00252E4A jnz 0x00252EB6
        W8(0x8D50DCu, uint8_t((c.eax & 0xFF)));  // 00252E4C mov byte ptr [0x008D50DC], al
        c.eax = R32(0x95F8F4u);  // 00252E51 mov eax, [0x0095F8F4]
        if (c.eax == 0) goto loc_00252E24;  // 00252E58 jz 0x00252E24
        SetLow8(c.eax, uint32_t(R8(0x95F538u)));  // 00252E5A mov al, byte ptr [0x0095F538]
        if ((c.eax & 0xFF) != 0) goto loc_00252E24;  // 00252E61 jnz 0x00252E24
        c.eax = R32(0x95F4C4u);  // 00252E63 mov eax, [0x0095F4C4]
        CallAt(c, 0x002B6BE0, 0x00252E6D);  // 00252E68 call 0x002B6BE0
        c.eax = R32(0x95F4C0u);  // 00252E6D mov eax, [0x0095F4C0]
        Push(c, c.eax);  // 00252E72 push eax
        CallAt(c, 0x002C8F60, 0x00252E78);  // 00252E73 call 0x002C8F60
        c.ecx = R32(0x93FCD8u);  // 00252E78 mov ecx, [0x0093FCD8]
        c.edi = R32(c.ecx + 0x20u);  // 00252E7E mov edi, [ecx+0x20]
        Push(c, 0x1u);  // 00252E81 push 0x01
        SetLow8(c.edx, (c.edi != 0) ? 1u : 0u);  // 00252E85 setnz dl
        Push(c, 0x82E058u);  // 00252E88 push 0x82E058
        Push(c, 0x82CA00u);  // 00252E8D push 0x82CA00
        W8(0x95F539u, uint8_t((c.edx & 0xFF)));  // 00252E92 mov byte ptr [0x0095F539], dl
        CallAt(c, 0x0029C030, 0x00252E9D);  // 00252E98 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 00252E9D add esp, 0x0C
        c.esi = 0x95F8D0u;  // 00252EA0 mov esi, 0x95F8D0
        CallAt(c, 0x0030F190, 0x00252EAA);  // 00252EA5 call 0x0030F190
        W8(0x95F538u, uint8_t(0x1u));  // 00252EAA mov byte ptr [0x0095F538], 0x01
        goto loc_00252E24;  // 00252EB1 jmp 0x00252E24
    }
    SetLow8(c.eax, uint32_t(R8(0x95F538u)));  // 00252EB6 mov al, byte ptr [0x0095F538]
    ua = (c.eax & 0xFF);
    W8(0x8D50DCu, uint8_t(0x1u));  // 00252EBD mov byte ptr [0x008D50DC], 0x01
    if (ua == 0) goto loc_00252F29;  // 00252EC4 jz 0x00252F29
    c.eax = R32(0x8D50D8u);  // 00252EC6 mov eax, [0x008D50D8]
    Push(c, 0xEu);  // 00252ECB push 0x0E
    Push(c, c.eax);  // 00252ECD push eax
    CallAt(c, 0x00055E40, 0x00252ED3);  // 00252ECE call 0x00055E40
    c.ecx = c.eax;  // 00252ED3 mov ecx, eax
    CallAt(c, 0x00056580, 0x00252EDA);  // 00252ED5 call 0x00056580
    if ((c.eax & 0xFF) == 0) goto loc_00252E24;  // 00252EDC jz 0x00252E24
    c.eax = R32(0x95F4C4u);  // 00252EE2 mov eax, [0x0095F4C4]
    CallAt(c, 0x002B6BA0, 0x00252EEC);  // 00252EE7 call 0x002B6BA0
    SetLow8(c.eax, uint32_t(R8(0x95F539u)));  // 00252EEC mov al, byte ptr [0x0095F539]
    ua = (c.eax & 0xFF);
    Push(c, 0x1u);  // 00252EF3 push 0x01
    if (ua != 0) {  // 00252EF5 jz 0x00252EFE
        Push(c, 0x82E058u);  // 00252EF7 push 0x82E058
        goto loc_00252F03;  // 00252EFC jmp 0x00252F03
    }
    Push(c, 0x82E098u);  // 00252EFE push 0x82E098
loc_00252F03:
    Push(c, 0x82CA00u);  // 00252F03 push 0x82CA00
    CallAt(c, 0x0029C030, 0x00252F0D);  // 00252F08 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 00252F0D add esp, 0x0C
    W8(0x95F538u, uint8_t(0x0u));  // 00252F10 mov byte ptr [0x0095F538], 0x00
    CallAt(c, 0x00055E40, 0x00252F1C);  // 00252F17 call 0x00055E40
    c.edi = R32(0x8D50D8u);  // 00252F1C mov edi, [0x008D50D8]
    c.ebx = c.eax;  // 00252F22 mov ebx, eax
    CallAt(c, 0x00011B80, 0x00252F29);  // 00252F24 call 0x00011B80
loc_00252F29:
    CallAt(c, 0x00064690, 0x00252F2E);  // 00252F29 call 0x00064690
    Push(c, 0x0u);  // 00252F2E push 0x00
    CallAt(c, 0x00062FC0, 0x00252F35);  // 00252F30 call 0x00062FC0
    Push(c, 0x0u);  // 00252F35 push 0x00
    CallAt(c, 0x0005E430, 0x00252F3C);  // 00252F37 call 0x0005E430
    Push(c, 0x0u);  // 00252F3C push 0x00
    CallAt(c, 0x0005E4B0, 0x00252F43);  // 00252F3E call 0x0005E4B0
    Push(c, 0x0u);  // 00252F43 push 0x00
    CallAt(c, 0x0005E490, 0x00252F4A);  // 00252F45 call 0x0005E490
    c.ecx = c.esp + 0x40u;  // 00252F4A lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00252F4E push ecx
    CallAt(c, 0x0005E270, 0x00252F54);  // 00252F4F call 0x0005E270
    CallAt(c, 0x0005E730, 0x00252F59);  // 00252F54 call 0x0005E730
    Push(c, 0x0u);  // 00252F59 push 0x00
    CallAt(c, 0x00062FC0, 0x00252F60);  // 00252F5B call 0x00062FC0
    Push(c, 0x0u);  // 00252F60 push 0x00
    CallAt(c, 0x0005E430, 0x00252F67);  // 00252F62 call 0x0005E430
    Push(c, 0x0u);  // 00252F67 push 0x00
    CallAt(c, 0x0005E4B0, 0x00252F6E);  // 00252F69 call 0x0005E4B0
    Push(c, 0x0u);  // 00252F6E push 0x00
    CallAt(c, 0x0005E490, 0x00252F75);  // 00252F70 call 0x0005E490
    c.esp = c.esp + 0x24u;  // 00252F75 add esp, 0x24
    c.esi = 0x95F8D0u;  // 00252F78 mov esi, 0x95F8D0
    CallAt(c, 0x003153D0, 0x00252F82);  // 00252F7D call 0x003153D0
    CallAt(c, 0x0005E730, 0x00252F87);  // 00252F82 call 0x0005E730
    CallAt(c, 0x00064EC0, 0x00252F8C);  // 00252F87 call 0x00064EC0
    c.edx = R32(0x8DDAA0u);  // 00252F8C mov edx, [0x008DDAA0]
    Push(c, c.edx);  // 00252F92 push edx
    CallAt(c, 0x00315520, 0x00252F98);  // 00252F93 call 0x00315520
    goto loc_00252E24;  // 00252F98 jmp 0x00252E24
loc_00252F9D:
    if (R32(0x985EBCu) == c.ebx) goto loc_0025302E;  // 00252FA3 jz 0x0025302E
    c.esi = R32(0x95F5B4u);  // 00252FA9 mov esi, [0x0095F5B4]
    CallAt(c, 0x0029B860, 0x00252FB4);  // 00252FAF call 0x0029B860
    c.ebx = R32(0x95F4C4u);  // 00252FB4 mov ebx, [0x0095F4C4]
    CallAt(c, 0x002C8D60, 0x00252FBF);  // 00252FBA call 0x002C8D60
    c.eax = R32(0x95F5C4u);  // 00252FBF mov eax, [0x0095F5C4]
    CallAt(c, 0x00298B20, 0x00252FC9);  // 00252FC4 call 0x00298B20
    c.ebx = 0x1u;  // 00252FC9 mov ebx, 0x01
    Push(c, c.ebx);  // 00252FCE push ebx
    Push(c, 0x82E058u);  // 00252FCF push 0x82E058
    Push(c, 0x82CA00u);  // 00252FD4 push 0x82CA00
    CallAt(c, 0x0029C030, 0x00252FDE);  // 00252FD9 call 0x0029C030
    c.eax = R32(0x95F8FCu);  // 00252FDE mov eax, [0x0095F8FC]
    W8(0x95F919u, uint8_t((c.ebx & 0xFF)));  // 00252FE3 mov byte ptr [0x0095F919], bl
    c.ecx = R32(c.eax + 0x4u);  // 00252FE9 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x18u);  // 00252FEC mov edx, [ecx+0x18]
    W32(c.edx + 0x58u, c.ebx);  // 00252FEF mov [edx+0x58], ebx
    c.eax = R32(0x985EC0u);  // 00252FF2 mov eax, [0x00985EC0]
    c.esp = c.esp + 0xCu;  // 00252FF7 add esp, 0x0C
    if (c.eax != 0) {  // 00252FFC jz 0x00253003
        c.eax = c.eax + 0x6u;  // 00252FFE add eax, 0x06
        goto loc_00253005;  // 00253001 jmp 0x00253005
    }
    c.eax = 0u;  // 00253003 xor eax, eax
loc_00253005:
    Push(c, c.eax);  // 00253005 push eax
    c.eax = R32(0x95F8FCu);  // 00253006 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0025300B mov ecx, [eax+0x04]
    c.esi = R32(c.ecx + 0x18u);  // 0025300E mov esi, [ecx+0x18]
    CallAt(c, 0x0030CFD0, 0x00253016);  // 00253011 call 0x0030CFD0
    c.ecx = R32(0x95F8FCu);  // 00253016 mov ecx, [0x0095F8FC]
    c.edx = R32(c.ecx);  // 0025301C mov edx, [ecx]
    Push(c, 0x6u);  // 0025301E push 0x06
    CallAt(c, R32(c.edx + 0xCu), 0x00253023);  // 00253020 call [edx+0x0C]
    c.edi = Pop(c);  // 00253023 pop edi
    c.esi = Pop(c);  // 00253024 pop esi
    c.ebp = Pop(c);  // 00253025 pop ebp
    c.ebx = Pop(c);  // 00253026 pop ebx
    c.esp = c.esp + 0x84u;  // 00253027 add esp, 0x84
    return Ret(c);  // 0025302D ret
loc_0025302E:
    if (c.ecx == 0x4u) {  // 00253031 jnz 0x0025304E
        c.eax = 0x82C894u;  // 00253033 mov eax, 0x82C894
        CallAt(c, 0x002B1EB0, 0x0025303D);  // 00253038 call 0x002B1EB0
        W32(0x985E28u, c.ebx);  // 0025303D mov [0x00985E28], ebx
        c.edi = Pop(c);  // 00253043 pop edi
        c.esi = Pop(c);  // 00253044 pop esi
        c.ebp = Pop(c);  // 00253045 pop ebp
        c.ebx = Pop(c);  // 00253046 pop ebx
        c.esp = c.esp + 0x84u;  // 00253047 add esp, 0x84
        return Ret(c);  // 0025304D ret
    }
    if (c.ecx == 0x10u) {  // 00253051 jnz 0x00253069
        CallAt(c, 0x0024ACB0, 0x00253058);  // 00253053 call 0x0024ACB0
        W32(0x985E28u, c.ebx);  // 00253058 mov [0x00985E28], ebx
        c.edi = Pop(c);  // 0025305E pop edi
        c.esi = Pop(c);  // 0025305F pop esi
        c.ebp = Pop(c);  // 00253060 pop ebp
        c.ebx = Pop(c);  // 00253061 pop ebx
        c.esp = c.esp + 0x84u;  // 00253062 add esp, 0x84
        return Ret(c);  // 00253068 ret
    }
    Push(c, c.ecx);  // 00253069 push ecx
    c.ecx = c.esp;  // 0025306A mov ecx, esp
    c.eax = 0x838C14u;  // 0025306C mov eax, 0x838C14
    W32(c.ecx, c.ebx);  // 00253071 mov [ecx], ebx
    CallAt(c, 0x002BFFD0, 0x00253078);  // 00253073 call 0x002BFFD0
    c.esp = c.esp + 0x4u;  // 00253078 add esp, 0x04
    W32(0x985E28u, c.ebx);  // 0025307B mov [0x00985E28], ebx
loc_00253081:
    c.edi = Pop(c);  // 00253081 pop edi
    c.esi = Pop(c);  // 00253082 pop esi
    c.ebp = Pop(c);  // 00253083 pop ebp
    c.ebx = Pop(c);  // 00253084 pop ebx
    c.esp = c.esp + 0x84u;  // 00253085 add esp, 0x84
    return Ret(c);  // 0025308B ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00252C10) { decomp::exact::G_CheckMissionEnd(ctx); }
