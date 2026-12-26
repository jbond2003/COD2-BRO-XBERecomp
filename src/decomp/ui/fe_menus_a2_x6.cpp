// ui/fe_menus: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// LoadMaubeugeMenu_Draw (0031E000)
// the Maubeuge loading screen: the title's alpha 0 (+0x50), the panel, the items, the chapter text (+0x58), its three
// texts (+0x44..+0x4c)
void LoadMaubeugeMenu_Draw(X86Context& c) {
    Push(c, c.esi);  // 0031E000 push esi
    Push(c, c.edi);  // 0031E001 push edi
    c.edi = c.ecx;  // 0031E002 mov edi, ecx
    c.ecx = R32(c.edi + 0x50u);  // 0031E004 mov ecx, [edi+0x50]
    c.eax = R32(c.ecx);  // 0031E007 mov eax, [ecx]
    Push(c, 0x0u);  // 0031E009 push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0031E00E);  // 0031E00B call [eax+0x7C]
    c.esi = R32(c.edi + 0x34u);  // 0031E00E mov esi, [edi+0x34]
    if (c.esi != 0) {  // 0031E013 jz 0x0031E01A
        CallAt(c, 0x00310010, 0x0031E01A);  // 0031E015 call 0x00310010
    }
    c.ecx = c.edi;  // 0031E01A mov ecx, edi
    CallAt(c, 0x00314C30, 0x0031E021);  // 0031E01C call 0x00314C30
    c.ecx = R32(c.edi + 0x58u);  // 0031E021 mov ecx, [edi+0x58]
    c.edx = R32(c.ecx);  // 0031E024 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x3Cu), 0x0031E029);  // 0031E026 call [edx+0x3C]
    c.esi = c.edi + 0x44u;  // 0031E029 lea esi, [edi+0x44]
    c.edi = 0x3u;  // 0031E02C mov edi, 0x03
loc_0031E031:
    c.ecx = R32(c.esi);  // 0031E031 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 0031E033 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x44u), 0x0031E038);  // 0031E035 call [eax+0x44]
    c.esi = c.esi + 0x4u;  // 0031E038 add esi, 0x04
    c.edi = c.edi - 1u;  // 0031E03B dec edi
    if (c.edi != 0) goto loc_0031E031;  // 0031E03C jnz 0x0031E031
    c.edi = Pop(c);  // 0031E03E pop edi
    c.esi = Pop(c);  // 0031E03F pop esi
    return Ret(c);  // 0031E040 ret
}

// LoadMaubeugeMenu_RestoreSelection (0031E050)
// Maubeuge's loading screen shown again: the selection restored, its flag (+0x38) cleared, the mission text set, the
// first picture (+0x44) shown and the next two (+0x48, +0x4c) hidden, the mission (+0x3c) 0
void LoadMaubeugeMenu_RestoreSelection(X86Context& c) {
    Push(c, c.esi);  // 0031E050 push esi
    c.esi = c.ecx;  // 0031E051 mov esi, ecx
    CallAt(c, 0x00314B20, 0x0031E058);  // 0031E053 call 0x00314B20
    c.ecx = R32(c.esi + 0x58u);  // 0031E058 mov ecx, [esi+0x58]
    W8(c.esi + 0x38u, uint8_t(0x0u));  // 0031E05B mov byte ptr [esi+0x38], 0x00
    c.eax = R32(c.ecx);  // 0031E05F mov eax, [ecx]
    Push(c, 0x82BCF4u);  // 0031E061 push 0x82BCF4
    CallAt(c, R32(c.eax + 0x6Cu), 0x0031E069);  // 0031E066 call [eax+0x6C]
    c.ecx = R32(c.esi + 0x44u);  // 0031E069 mov ecx, [esi+0x44]
    c.edx = R32(c.ecx);  // 0031E06C mov edx, [ecx]
    Push(c, 0x3F800000u);  // 0031E06E push 0x3F800000
    CallAt(c, R32(c.edx + 0x7Cu), 0x0031E076);  // 0031E073 call [edx+0x7C]
    c.ecx = R32(c.esi + 0x48u);  // 0031E076 mov ecx, [esi+0x48]
    c.eax = R32(c.ecx);  // 0031E079 mov eax, [ecx]
    Push(c, 0x0u);  // 0031E07B push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0031E080);  // 0031E07D call [eax+0x7C]
    c.ecx = R32(c.esi + 0x4Cu);  // 0031E080 mov ecx, [esi+0x4C]
    c.edx = R32(c.ecx);  // 0031E083 mov edx, [ecx]
    Push(c, 0x0u);  // 0031E085 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x0031E08A);  // 0031E087 call [edx+0x7C]
    W32(c.esi + 0x3Cu, 0x0u);  // 0031E08A mov dword ptr [esi+0x3C], 0x00
    c.esi = Pop(c);  // 0031E091 pop esi
    return Ret(c);  // 0031E092 ret
}

// LoadingScreen_Draw (0031E100)
// a chapter loading screen drawn: the title's alpha 0 (+0x7c), the panel, the items, the chapter text (+0x3c), then
// the mission texts' text drawn once per mission (+0x44 on +0x4c) and the current chapter's once per chapter
void LoadingScreen_Draw(X86Context& c) {
    Push(c, c.esi);  // 0031E100 push esi
    Push(c, c.edi);  // 0031E101 push edi
    c.edi = c.ecx;  // 0031E102 mov edi, ecx
    c.ecx = R32(c.edi + 0x94u);  // 0031E104 mov ecx, [edi+0x94]
    c.eax = R32(c.ecx);  // 0031E10A mov eax, [ecx]
    Push(c, 0x0u);  // 0031E10C push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0031E111);  // 0031E10E call [eax+0x7C]
    c.esi = R32(c.edi + 0x34u);  // 0031E111 mov esi, [edi+0x34]
    if (c.esi != 0) {  // 0031E116 jz 0x0031E11D
        CallAt(c, 0x00310010, 0x0031E11D);  // 0031E118 call 0x00310010
    }
    c.ecx = c.edi;  // 0031E11D mov ecx, edi
    CallAt(c, 0x00314C30, 0x0031E124);  // 0031E11F call 0x00314C30
    c.ecx = R32(c.edi + 0xA8u);  // 0031E124 mov ecx, [edi+0xA8]
    c.edx = R32(c.ecx);  // 0031E12A mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x3Cu), 0x0031E12F);  // 0031E12C call [edx+0x3C]
    c.esi = 0x13u;  // 0031E12F mov esi, 0x13
loc_0031E134:
    c.ecx = R32(c.edi + 0x4Cu);  // 0031E134 mov ecx, [edi+0x4C]
    c.eax = R32(c.ecx);  // 0031E137 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x44u), 0x0031E13C);  // 0031E139 call [eax+0x44]
    c.esi = c.esi - 1u;  // 0031E13C dec esi
    if (c.esi != 0) goto loc_0031E134;  // 0031E13D jnz 0x0031E134
    c.esi = 0x3u;  // 0031E13F mov esi, 0x03
loc_0031E144:
    c.ecx = R32(c.edi + 0x9Cu);  // 0031E144 mov ecx, [edi+0x9C]
    c.edx = R32(c.ecx);  // 0031E14A mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x0031E14F);  // 0031E14C call [edx+0x44]
    c.esi = c.esi - 1u;  // 0031E14F dec esi
    if (c.esi != 0) goto loc_0031E144;  // 0031E150 jnz 0x0031E144
    c.edi = Pop(c);  // 0031E152 pop edi
    c.esi = Pop(c);  // 0031E153 pop esi
    return Ret(c);  // 0031E154 ret
}

// LoadingScreen_Draw_0031E210 (0031E210)
// a chapter loading screen drawn: the title's alpha 0 (+0x7c), the panel, the items, the chapter text (+0x3c), then
// the mission texts' text drawn once per mission (+0x44 on +0x4c) and the current chapter's once per chapter
void LoadingScreen_Draw_0031E210(X86Context& c) {
    Push(c, c.esi);  // 0031E210 push esi
    Push(c, c.edi);  // 0031E211 push edi
    c.edi = c.ecx;  // 0031E212 mov edi, ecx
    c.ecx = R32(c.edi + 0x108u);  // 0031E214 mov ecx, [edi+0x108]
    c.eax = R32(c.ecx);  // 0031E21A mov eax, [ecx]
    Push(c, 0x0u);  // 0031E21C push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0031E221);  // 0031E21E call [eax+0x7C]
    c.esi = R32(c.edi + 0x34u);  // 0031E221 mov esi, [edi+0x34]
    if (c.esi != 0) {  // 0031E226 jz 0x0031E22D
        CallAt(c, 0x00310010, 0x0031E22D);  // 0031E228 call 0x00310010
    }
    c.ecx = c.edi;  // 0031E22D mov ecx, edi
    CallAt(c, 0x00314C30, 0x0031E234);  // 0031E22F call 0x00314C30
    c.ecx = R32(c.edi + 0x124u);  // 0031E234 mov ecx, [edi+0x124]
    c.edx = R32(c.ecx);  // 0031E23A mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x3Cu), 0x0031E23F);  // 0031E23C call [edx+0x3C]
    c.esi = 0x30u;  // 0031E23F mov esi, 0x30
loc_0031E244:
    c.ecx = R32(c.edi + 0x4Cu);  // 0031E244 mov ecx, [edi+0x4C]
    c.eax = R32(c.ecx);  // 0031E247 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x44u), 0x0031E24C);  // 0031E249 call [eax+0x44]
    c.esi = c.esi - 1u;  // 0031E24C dec esi
    if (c.esi != 0) goto loc_0031E244;  // 0031E24D jnz 0x0031E244
    c.esi = 0x5u;  // 0031E24F mov esi, 0x05
loc_0031E254:
    c.ecx = R32(c.edi + 0x110u);  // 0031E254 mov ecx, [edi+0x110]
    c.edx = R32(c.ecx);  // 0031E25A mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x0031E25F);  // 0031E25C call [edx+0x44]
    c.esi = c.esi - 1u;  // 0031E25F dec esi
    if (c.esi != 0) goto loc_0031E254;  // 0031E260 jnz 0x0031E254
    c.edi = Pop(c);  // 0031E262 pop edi
    c.esi = Pop(c);  // 0031E263 pop esi
    return Ret(c);  // 0031E264 ret
}

// LoadingScreen_Draw_0031E320 (0031E320)
// a chapter loading screen drawn: the title's alpha 0 (+0x7c), the panel, the items, the chapter text (+0x3c), then
// the mission texts' text drawn once per mission (+0x44 on +0x4c) and the current chapter's once per chapter
void LoadingScreen_Draw_0031E320(X86Context& c) {
    Push(c, c.esi);  // 0031E320 push esi
    Push(c, c.edi);  // 0031E321 push edi
    c.edi = c.ecx;  // 0031E322 mov edi, ecx
    c.ecx = R32(c.edi + 0xF0u);  // 0031E324 mov ecx, [edi+0xF0]
    c.eax = R32(c.ecx);  // 0031E32A mov eax, [ecx]
    Push(c, 0x0u);  // 0031E32C push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0031E331);  // 0031E32E call [eax+0x7C]
    c.esi = R32(c.edi + 0x34u);  // 0031E331 mov esi, [edi+0x34]
    if (c.esi != 0) {  // 0031E336 jz 0x0031E33D
        CallAt(c, 0x00310010, 0x0031E33D);  // 0031E338 call 0x00310010
    }
    c.ecx = c.edi;  // 0031E33D mov ecx, edi
    CallAt(c, 0x00314C30, 0x0031E344);  // 0031E33F call 0x00314C30
    c.ecx = R32(c.edi + 0x10Cu);  // 0031E344 mov ecx, [edi+0x10C]
    c.edx = R32(c.ecx);  // 0031E34A mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x3Cu), 0x0031E34F);  // 0031E34C call [edx+0x3C]
    c.esi = 0x2Au;  // 0031E34F mov esi, 0x2A
loc_0031E354:
    c.ecx = R32(c.edi + 0x4Cu);  // 0031E354 mov ecx, [edi+0x4C]
    c.eax = R32(c.ecx);  // 0031E357 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x44u), 0x0031E35C);  // 0031E359 call [eax+0x44]
    c.esi = c.esi - 1u;  // 0031E35C dec esi
    if (c.esi != 0) goto loc_0031E354;  // 0031E35D jnz 0x0031E354
    c.esi = 0x5u;  // 0031E35F mov esi, 0x05
loc_0031E364:
    c.ecx = R32(c.edi + 0xF8u);  // 0031E364 mov ecx, [edi+0xF8]
    c.edx = R32(c.ecx);  // 0031E36A mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x0031E36F);  // 0031E36C call [edx+0x44]
    c.esi = c.esi - 1u;  // 0031E36F dec esi
    if (c.esi != 0) goto loc_0031E364;  // 0031E370 jnz 0x0031E364
    c.edi = Pop(c);  // 0031E372 pop edi
    c.esi = Pop(c);  // 0031E373 pop esi
    return Ret(c);  // 0031E374 ret
}

// LoadingMenu_RestoreSelection (0031E380)
// the last campaign's (LoadingMenu_ClearElements, text +0x10c, shown by 0x313610)
void LoadingMenu_RestoreSelection(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_0031E380;
loc_0031E2A0:
    c.ecx = R32(0x8DCE48u);  // 0031E2A0 mov ecx, [0x008DCE48]
    Push(c, c.edi);  // 0031E2A6 push edi
    c.edi = c.eax;  // 0031E2A7 mov edi, eax
    c.eax = 0u;  // 0031E2A9 xor eax, eax
    if (c.ecx == 0x9u) {  // 0031E2AE jnz 0x0031E2BA
        W32(c.edi + 0x3Cu, c.eax);  // 0031E2B0 mov [edi+0x3C], eax
        c.eax = 0xAu;  // 0031E2B3 mov eax, 0x0A
        goto loc_0031E304;  // 0031E2B8 jmp 0x0031E304
    }
    if (c.ecx == 0xAu) {  // 0031E2BD jnz 0x0031E2CD
        W32(c.edi + 0x3Cu, 0xBu);  // 0031E2BF mov dword ptr [edi+0x3C], 0x0B
        c.eax = 0x1Au;  // 0031E2C6 mov eax, 0x1A
        goto loc_0031E304;  // 0031E2CB jmp 0x0031E304
    }
    if (c.ecx == 0xBu) {  // 0031E2D0 jnz 0x0031E2E0
        W32(c.edi + 0x3Cu, 0x1Bu);  // 0031E2D2 mov dword ptr [edi+0x3C], 0x1B
        c.eax = 0x20u;  // 0031E2D9 mov eax, 0x20
        goto loc_0031E304;  // 0031E2DE jmp 0x0031E304
    }
    if (c.ecx == 0xCu) {  // 0031E2E3 jnz 0x0031E2F3
        W32(c.edi + 0x3Cu, 0x21u);  // 0031E2E5 mov dword ptr [edi+0x3C], 0x21
        c.eax = 0x26u;  // 0031E2EC mov eax, 0x26
        goto loc_0031E304;  // 0031E2F1 jmp 0x0031E304
    }
    if (int32_t(c.ecx) < int32_t(0xDu)) goto loc_0031E304;  // 0031E2F6 jl 0x0031E304
    W32(c.edi + 0x3Cu, 0x27u);  // 0031E2F8 mov dword ptr [edi+0x3C], 0x27
    c.eax = 0x29u;  // 0031E2FF mov eax, 0x29
loc_0031E304:
    c.ecx = R32(c.edi + 0x3Cu);  // 0031E304 mov ecx, [edi+0x3C]
    c.eax = c.eax - c.ecx;  // 0031E307 sub eax, ecx
    c.eax = c.eax + 1u;  // 0031E309 inc eax
    ua = c.ecx; ub = 0x1u;
    W32(c.edi + 0x40u, c.eax);  // 0031E30D mov [edi+0x40], eax
    if (int32_t(ua) >= int32_t(ub)) {  // 0031E310 jl 0x0031E31E
        Push(c, c.ebx);  // 0031E312 push ebx
        c.eax = c.ecx - 0x1u;  // 0031E313 lea eax, [ecx-0x01]
        SetLow8(c.ebx, 0x1u);  // 0031E316 mov bl, 0x01
        CallAt(c, 0x00313610, 0x0031E31D);  // 0031E318 call 0x00313610
        c.ebx = Pop(c);  // 0031E31D pop ebx
    }
    c.edi = Pop(c);  // 0031E31E pop edi
    return Ret(c);  // 0031E31F ret
loc_0031E380:
    Push(c, c.ebx);  // 0031E380 push ebx
    c.ebx = c.ecx;  // 0031E381 mov ebx, ecx
    CallAt(c, 0x00314B20, 0x0031E388);  // 0031E383 call 0x00314B20
    c.eax = 0u;  // 0031E388 xor eax, eax
    W8(c.ebx + 0x38u, uint8_t((c.eax & 0xFF)));  // 0031E38A mov byte ptr [ebx+0x38], al
    W32(c.ebx + 0x40u, c.eax);  // 0031E38D mov [ebx+0x40], eax
    W32(c.ebx + 0x3Cu, c.eax);  // 0031E390 mov [ebx+0x3C], eax
    CallAt(c, 0x0030DF00, 0x0031E398);  // 0031E393 call 0x0030DF00
    c.ecx = R32(c.ebx + 0x10Cu);  // 0031E398 mov ecx, [ebx+0x10C]
    c.eax = R32(c.ecx);  // 0031E39E mov eax, [ecx]
    Push(c, 0x82BCF4u);  // 0031E3A0 push 0x82BCF4
    CallAt(c, R32(c.eax + 0x6Cu), 0x0031E3A8);  // 0031E3A5 call [eax+0x6C]
    c.eax = c.ebx;  // 0031E3A8 mov eax, ebx
    c.ebx = Pop(c);  // 0031E3AA pop ebx
    goto loc_0031E2A0;  // 0031E3AB jmp 0x0031E2A0
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0031E000) { decomp::exact::LoadMaubeugeMenu_Draw(ctx); }
DECOMP_FUNC(0031E050) { decomp::exact::LoadMaubeugeMenu_RestoreSelection(ctx); }
DECOMP_FUNC(0031E100) { decomp::exact::LoadingScreen_Draw(ctx); }
DECOMP_FUNC(0031E210) { decomp::exact::LoadingScreen_Draw_0031E210(ctx); }
DECOMP_FUNC(0031E320) { decomp::exact::LoadingScreen_Draw_0031E320(ctx); }
DECOMP_FUNC(0031E380) { decomp::exact::LoadingMenu_RestoreSelection(ctx); }
