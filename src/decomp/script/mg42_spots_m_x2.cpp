// script/mg42_spots: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// BroScr_InitMg42CoverSpots (001E2A60)
void BroScr_InitMg42CoverSpots(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001E2A60 push 0xFFFFFFFF
    Push(c, 0x3720F6u);  // 001E2A62 push 0x3720F6
    c.eax = R32(c.fs_base);  // 001E2A67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E2A6D push eax
    W32(c.fs_base, c.esp);  // 001E2A6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 001E2A75 sub esp, 0x20
    Push(c, c.ebx);  // 001E2A78 push ebx
    Push(c, c.ebp);  // 001E2A79 push ebp
    Push(c, c.esi);  // 001E2A7A push esi
    Push(c, c.edi);  // 001E2A7B push edi
    c.eax = c.esp + 0x10u;  // 001E2A7C lea eax, [esp+0x10]
    Push(c, 0x7F49A8u);  // 001E2A80 push 0x7F49A8
    Push(c, c.eax);  // 001E2A85 push eax
    CallAt(c, 0x0011A6B0, 0x001E2A8B);  // 001E2A86 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 001E2A8B push 0x82DFEB
    c.ebp = 0u;  // 001E2A90 xor ebp, ebp
    Push(c, c.eax);  // 001E2A92 push eax
    W32(c.esp + 0x48u, c.ebp);  // 001E2A93 mov [esp+0x48], ebp
    CallAt(c, 0x0011D7C0, 0x001E2A9C);  // 001E2A97 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 001E2A9C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 001E2A9F lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001E2AA3 mov bl, al
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 001E2AA5 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001E2AB2);  // 001E2AAD call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 001E2AB4 jz 0x001E2AC9
        Push(c, 0x80DA58u);  // 001E2AB6 push 0x80DA58
        Push(c, 0x7F49A8u);  // 001E2ABB push 0x7F49A8
        CallAt(c, R32(0x9222E4u), 0x001E2AC6);  // 001E2AC0 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 001E2AC6 add esp, 0x08
    }
    W32(c.esp + 0x24u, c.ebp);  // 001E2AC9 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 001E2ACD mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 001E2AD1 mov [esp+0x2C], ebp
    Push(c, 0x7F49A8u);  // 001E2AD5 push 0x7F49A8
    c.ecx = c.esp + 0x14u;  // 001E2ADA lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, 0x1u);  // 001E2ADE mov dword ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011EB50, 0x001E2AEB);  // 001E2AE6 call 0x0011EB50
    Push(c, c.ebp);  // 001E2AEB push ebp
    c.ecx = c.esp + 0x28u;  // 001E2AEC lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 001E2AF0 push ecx
    c.eax = 0xD786B4Cu;  // 001E2AF1 mov eax, 0xD786B4C
    Push(c, c.eax);  // 001E2AF6 push eax
    c.edx = c.esp + 0x1Cu;  // 001E2AF7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001E2AFB push edx
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 001E2AFC mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011F5D0, 0x001E2B06);  // 001E2B01 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001E2B06 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 001E2B09 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 001E2B0D mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x001E2B17);  // 001E2B12 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 001E2B17 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 001E2B1B xor eax, eax
    c.esi = 0u;  // 001E2B1D xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 001E2B21 setnle al
    if (c.eax == c.ebp) goto loc_001E2B95;  // 001E2B26 jz 0x001E2B95
    c.ebx = 0x1E2010u;  // 001E2B28 mov ebx, 0x1E2010
    // 001E2B2D lea ecx, [ecx] (filler)
loc_001E2B30:
    if (c.esi < c.ecx) {  // 001E2B32 jnb 0x001E2B3D
        c.eax = R32(c.esp + 0x24u);  // 001E2B34 mov eax, [esp+0x24]
        c.eax = c.eax + c.esi * 4;  // 001E2B38 lea eax, [eax+esi*4]
        goto loc_001E2B55;  // 001E2B3B jmp 0x001E2B55
    }
    c.eax = c.esi + 0x1u;  // 001E2B3D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 001E2B40 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 001E2B43 push ecx
    Push(c, c.eax);  // 001E2B44 push eax
    c.ecx = c.esp + 0x2Cu;  // 001E2B45 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x001E2B4E);  // 001E2B49 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 001E2B4E mov edx, [esp+0x24]
    c.eax = c.edx + c.esi * 4;  // 001E2B52 lea eax, [edx+esi*4]
loc_001E2B55:
    c.edi = R32(c.eax);  // 001E2B55 mov edi, [eax]
    Push(c, 0xCu);  // 001E2B57 push 0x0C
    CallAt(c, R32(0x922928u), 0x001E2B5F);  // 001E2B59 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001E2B5F add esp, 0x04
    if (c.eax != c.ebp) {  // 001E2B64 jz 0x001E2B74
        W32(c.eax, 0x7F5BA0u);  // 001E2B66 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 001E2B6C mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 001E2B6F mov [eax+0x08], edi
        goto loc_001E2B76;  // 001E2B72 jmp 0x001E2B76
    }
    c.eax = 0u;  // 001E2B74 xor eax, eax
loc_001E2B76:
    Push(c, c.ebp);  // 001E2B76 push ebp
    Push(c, c.eax);  // 001E2B77 push eax
    Push(c, c.edi);  // 001E2B78 push edi
    Push(c, c.ebp);  // 001E2B79 push ebp
    Push(c, c.ebp);  // 001E2B7A push ebp
    Push(c, c.ebp);  // 001E2B7B push ebp
    CallAt(c, R32(0x92216Cu), 0x001E2B82);  // 001E2B7C call [0x0092216C]
    c.ecx = R32(c.esp + 0x44u);  // 001E2B82 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 001E2B86 add esp, 0x18
    c.esi = c.esi + 1u;  // 001E2B89 inc esi
    c.eax = 0u;  // 001E2B8A xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 001E2B8E setl al
    if (c.eax != c.ebp) goto loc_001E2B30;  // 001E2B93 jnz 0x001E2B30
loc_001E2B95:
    W32(c.esp + 0x18u, c.ebp);  // 001E2B95 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 001E2B99 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 001E2B9D mov [esp+0x20], ebp
    Push(c, 0x826EF4u);  // 001E2BA1 push 0x826EF4
    c.ecx = c.esp + 0x14u;  // 001E2BA6 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 001E2BAA mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011EB50, 0x001E2BB4);  // 001E2BAF call 0x0011EB50
    Push(c, c.ebp);  // 001E2BB4 push ebp
    c.ecx = c.esp + 0x1Cu;  // 001E2BB5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001E2BB9 push ecx
    c.eax = 0xD786B4Cu;  // 001E2BBA mov eax, 0xD786B4C
    Push(c, c.eax);  // 001E2BBF push eax
    c.edx = c.esp + 0x1Cu;  // 001E2BC0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001E2BC4 push edx
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 001E2BC5 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011F5D0, 0x001E2BCF);  // 001E2BCA call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001E2BCF add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 001E2BD2 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 001E2BD6 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x001E2BE0);  // 001E2BDB call 0x0011D640
    c.edx = R32(c.esp + 0x20u);  // 001E2BE0 mov edx, [esp+0x20]
    c.eax = 0u;  // 001E2BE4 xor eax, eax
    c.edi = 0u;  // 001E2BE6 xor edi, edi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 001E2BEA setnle al
    if (c.eax == c.ebp) goto loc_001E2CB1;  // 001E2BEF jz 0x001E2CB1
    goto loc_001E2C00;  // 001E2BF5 jmp 0x001E2C00
loc_001E2C00:
    Push(c, 0x826EECu);  // 001E2C00 push 0x826EEC
    c.ecx = c.esp + 0x14u;  // 001E2C05 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001E2C0E);  // 001E2C09 call 0x0011EB50
    c.ebx = c.eax;  // 001E2C0E mov ebx, eax
    ua = c.edi; ub = R32(c.esp + 0x20u);
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 001E2C14 mov byte ptr [esp+0x38], 0x05
    if (ua < ub) {  // 001E2C19 jnb 0x001E2C24
        c.eax = R32(c.esp + 0x18u);  // 001E2C1B mov eax, [esp+0x18]
        c.eax = c.eax + c.edi * 4;  // 001E2C1F lea eax, [eax+edi*4]
        goto loc_001E2C3C;  // 001E2C22 jmp 0x001E2C3C
    }
    c.eax = c.edi + 0x1u;  // 001E2C24 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 001E2C27 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 001E2C2A push ecx
    Push(c, c.eax);  // 001E2C2B push eax
    c.ecx = c.esp + 0x20u;  // 001E2C2C lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x001E2C35);  // 001E2C30 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 001E2C35 mov edx, [esp+0x18]
    c.eax = c.edx + c.edi * 4;  // 001E2C39 lea eax, [edx+edi*4]
loc_001E2C3C:
    c.ebp = R32(c.eax);  // 001E2C3C mov ebp, [eax]
    Push(c, 0x10u);  // 001E2C3E push 0x10
    CallAt(c, R32(0x922928u), 0x001E2C46);  // 001E2C40 call [0x00922928]
    c.esi = c.eax;  // 001E2C46 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001E2C48 add esp, 0x04
    W32(c.esp + 0x14u, c.esi);  // 001E2C4B mov [esp+0x14], esi
    if (c.esi != 0) {  // 001E2C51 jz 0x001E2C73
        W32(c.esi, 0x7F4A40u);  // 001E2C53 mov dword ptr [esi], 0x7F4A40
        W32(c.esi + 0x4u, 0x181700u);  // 001E2C59 mov dword ptr [esi+0x04], 0x181700
        Push(c, c.ebx);  // 001E2C60 push ebx
        c.ecx = c.esi + 0xCu;  // 001E2C61 lea ecx, [esi+0x0C]
        W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 001E2C64 mov byte ptr [esp+0x3C], 0x07
        W32(c.esi + 0x8u, c.ebp);  // 001E2C69 mov [esi+0x08], ebp
        CallAt(c, 0x0011D5E0, 0x001E2C71);  // 001E2C6C call 0x0011D5E0
        goto loc_001E2C75;  // 001E2C71 jmp 0x001E2C75
    }
    c.esi = 0u;  // 001E2C73 xor esi, esi
loc_001E2C75:
    Push(c, 0x0u);  // 001E2C75 push 0x00
    Push(c, c.esi);  // 001E2C77 push esi
    Push(c, c.ebp);  // 001E2C78 push ebp
    Push(c, 0x0u);  // 001E2C79 push 0x00
    Push(c, 0x0u);  // 001E2C7B push 0x00
    Push(c, 0x0u);  // 001E2C7D push 0x00
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 001E2C7F mov byte ptr [esp+0x50], 0x05
    CallAt(c, R32(0x92216Cu), 0x001E2C8A);  // 001E2C84 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001E2C8A add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 001E2C8D lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 001E2C91 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x001E2C9B);  // 001E2C96 call 0x0011D640
    c.edx = R32(c.esp + 0x20u);  // 001E2C9B mov edx, [esp+0x20]
    c.edi = c.edi + 1u;  // 001E2C9F inc edi
    c.eax = 0u;  // 001E2CA0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 001E2CA4 setl al
    if (c.eax != 0) goto loc_001E2C00;  // 001E2CA9 jnz 0x001E2C00
    c.ebp = 0u;  // 001E2CAF xor ebp, ebp
loc_001E2CB1:
    Push(c, 0x826EDCu);  // 001E2CB1 push 0x826EDC
    c.ecx = c.esp + 0x14u;  // 001E2CB6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001E2CBF);  // 001E2CBA call 0x0011EB50
    Push(c, c.ebp);  // 001E2CBF push ebp
    c.ecx = c.esp + 0x1Cu;  // 001E2CC0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001E2CC4 push ecx
    c.eax = 0xD786B4Cu;  // 001E2CC5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 001E2CCA push eax
    c.edx = c.esp + 0x1Cu;  // 001E2CCB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001E2CCF push edx
    W8(c.esp + 0x48u, uint8_t(0x8u));  // 001E2CD0 mov byte ptr [esp+0x48], 0x08
    CallAt(c, 0x0011F5D0, 0x001E2CDA);  // 001E2CD5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001E2CDA add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 001E2CDD lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 001E2CE1 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x001E2CEB);  // 001E2CE6 call 0x0011D640
    c.edx = R32(c.esp + 0x20u);  // 001E2CEB mov edx, [esp+0x20]
    c.eax = 0u;  // 001E2CEF xor eax, eax
    c.edi = 0u;  // 001E2CF1 xor edi, edi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 001E2CF5 setnle al
    if (c.eax == c.ebp) goto loc_001E2DB1;  // 001E2CFA jz 0x001E2DB1
loc_001E2D00:
    Push(c, 0x825C70u);  // 001E2D00 push 0x825C70
    c.ecx = c.esp + 0x18u;  // 001E2D05 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x001E2D0E);  // 001E2D09 call 0x0011EB50
    c.ebx = c.eax;  // 001E2D0E mov ebx, eax
    ua = c.edi; ub = R32(c.esp + 0x20u);
    W8(c.esp + 0x38u, uint8_t(0x9u));  // 001E2D14 mov byte ptr [esp+0x38], 0x09
    if (ua < ub) {  // 001E2D19 jnb 0x001E2D24
        c.eax = R32(c.esp + 0x18u);  // 001E2D1B mov eax, [esp+0x18]
        c.eax = c.eax + c.edi * 4;  // 001E2D1F lea eax, [eax+edi*4]
        goto loc_001E2D3C;  // 001E2D22 jmp 0x001E2D3C
    }
    c.eax = c.edi + 0x1u;  // 001E2D24 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 001E2D27 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 001E2D2A push ecx
    Push(c, c.eax);  // 001E2D2B push eax
    c.ecx = c.esp + 0x20u;  // 001E2D2C lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x001E2D35);  // 001E2D30 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 001E2D35 mov edx, [esp+0x18]
    c.eax = c.edx + c.edi * 4;  // 001E2D39 lea eax, [edx+edi*4]
loc_001E2D3C:
    c.ebp = R32(c.eax);  // 001E2D3C mov ebp, [eax]
    Push(c, 0x10u);  // 001E2D3E push 0x10
    CallAt(c, R32(0x922928u), 0x001E2D46);  // 001E2D40 call [0x00922928]
    c.esi = c.eax;  // 001E2D46 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001E2D48 add esp, 0x04
    W32(c.esp + 0x10u, c.esi);  // 001E2D4B mov [esp+0x10], esi
    if (c.esi != 0) {  // 001E2D51 jz 0x001E2D73
        W32(c.esi, 0x7F4A40u);  // 001E2D53 mov dword ptr [esi], 0x7F4A40
        W32(c.esi + 0x4u, 0x181700u);  // 001E2D59 mov dword ptr [esi+0x04], 0x181700
        Push(c, c.ebx);  // 001E2D60 push ebx
        c.ecx = c.esi + 0xCu;  // 001E2D61 lea ecx, [esi+0x0C]
        W8(c.esp + 0x3Cu, uint8_t(0xBu));  // 001E2D64 mov byte ptr [esp+0x3C], 0x0B
        W32(c.esi + 0x8u, c.ebp);  // 001E2D69 mov [esi+0x08], ebp
        CallAt(c, 0x0011D5E0, 0x001E2D71);  // 001E2D6C call 0x0011D5E0
        goto loc_001E2D75;  // 001E2D71 jmp 0x001E2D75
    }
    c.esi = 0u;  // 001E2D73 xor esi, esi
loc_001E2D75:
    Push(c, 0x0u);  // 001E2D75 push 0x00
    Push(c, c.esi);  // 001E2D77 push esi
    Push(c, c.ebp);  // 001E2D78 push ebp
    Push(c, 0x0u);  // 001E2D79 push 0x00
    Push(c, 0x0u);  // 001E2D7B push 0x00
    Push(c, 0x0u);  // 001E2D7D push 0x00
    W8(c.esp + 0x50u, uint8_t(0x9u));  // 001E2D7F mov byte ptr [esp+0x50], 0x09
    CallAt(c, R32(0x92216Cu), 0x001E2D8A);  // 001E2D84 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001E2D8A add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 001E2D8D lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 001E2D91 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x001E2D9B);  // 001E2D96 call 0x0011D640
    c.edx = R32(c.esp + 0x20u);  // 001E2D9B mov edx, [esp+0x20]
    c.edi = c.edi + 1u;  // 001E2D9F inc edi
    c.eax = 0u;  // 001E2DA0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 001E2DA4 setl al
    if (c.eax != 0) goto loc_001E2D00;  // 001E2DA9 jnz 0x001E2D00
    c.ebp = 0u;  // 001E2DAF xor ebp, ebp
loc_001E2DB1:
    c.eax = R32(0x922EF8u);  // 001E2DB1 mov eax, [0x00922EF8]
    LoadSS(c, 0, R32(0x83EF04u));  // 001E2DB6 movss xmm0, dword ptr [0x0083EF04]
    W32(c.eax + 0x14Cu, c.xmm[0].u[0]);  // 001E2DBE movss [eax+0x14C], xmm0
    c.eax = R32(c.esp + 0x18u);  // 001E2DC6 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 001E2DCC mov byte ptr [esp+0x38], 0x01
    if (ua != ub) {  // 001E2DD1 jz 0x001E2DDC
        Push(c, c.eax);  // 001E2DD3 push eax
        CallAt(c, 0x002F5E10, 0x001E2DD9);  // 001E2DD4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001E2DD9 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 001E2DDC mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 001E2DE2 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 001E2DEA jz 0x001E2DF5
        Push(c, c.eax);  // 001E2DEC push eax
        CallAt(c, 0x002F5E10, 0x001E2DF2);  // 001E2DED call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001E2DF2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 001E2DF5 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 001E2DF9 pop edi
    c.esi = Pop(c);  // 001E2DFA pop esi
    c.ebp = Pop(c);  // 001E2DFB pop ebp
    W32(c.fs_base, c.ecx);  // 001E2DFC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001E2E03 pop ebx
    c.esp = c.esp + 0x2Cu;  // 001E2E04 add esp, 0x2C
    return Ret(c);  // 001E2E07 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(001E2A60) { decomp::exact::BroScr_InitMg42CoverSpots(ctx); }
