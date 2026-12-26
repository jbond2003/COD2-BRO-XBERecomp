// ui/ui_menu: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// UIRoot_InitChapterTable (00312F60)
// UIRoot_InitChapterTable: the chapter table (eax, 14 rows of 0x48 bytes) cleared, then each chapter's start values
// set. ecx 1, edx 2
void UIRoot_InitChapterTable(X86Context& c) {
    Push(c, c.esi);  // 00312F60 push esi
    c.ecx = c.eax + 0x8u;  // 00312F61 lea ecx, [eax+0x08]
    c.esi = 0xEu;  // 00312F64 mov esi, 0x0E
    c.edx = 0u;  // 00312F69 xor edx, edx
    goto loc_00312F70;  // 00312F6B jmp 0x00312F70
loc_00312F70:
    W32(c.ecx - 0x8u, c.edx);  // 00312F70 mov [ecx-0x08], edx
    W32(c.ecx - 0x4u, c.edx);  // 00312F73 mov [ecx-0x04], edx
    W32(c.ecx, c.edx);  // 00312F76 mov [ecx], edx
    W32(c.ecx + 0x4u, c.edx);  // 00312F78 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.edx);  // 00312F7B mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.edx);  // 00312F7E mov [ecx+0x0C], edx
    W32(c.ecx + 0x10u, c.edx);  // 00312F81 mov [ecx+0x10], edx
    W32(c.ecx + 0x14u, c.edx);  // 00312F84 mov [ecx+0x14], edx
    W32(c.ecx + 0x18u, c.edx);  // 00312F87 mov [ecx+0x18], edx
    W32(c.ecx + 0x1Cu, c.edx);  // 00312F8A mov [ecx+0x1C], edx
    W32(c.ecx + 0x20u, c.edx);  // 00312F8D mov [ecx+0x20], edx
    W32(c.ecx + 0x24u, c.edx);  // 00312F90 mov [ecx+0x24], edx
    W32(c.ecx + 0x28u, c.edx);  // 00312F93 mov [ecx+0x28], edx
    W32(c.ecx + 0x2Cu, c.edx);  // 00312F96 mov [ecx+0x2C], edx
    W32(c.ecx + 0x30u, c.edx);  // 00312F99 mov [ecx+0x30], edx
    W32(c.ecx + 0x34u, c.edx);  // 00312F9C mov [ecx+0x34], edx
    W32(c.ecx + 0x38u, c.edx);  // 00312F9F mov [ecx+0x38], edx
    W32(c.ecx + 0x3Cu, c.edx);  // 00312FA2 mov [ecx+0x3C], edx
    c.ecx = c.ecx + 0x48u;  // 00312FA5 add ecx, 0x48
    c.esi = c.esi - 1u;  // 00312FA8 dec esi
    if (c.esi != 0) goto loc_00312F70;  // 00312FA9 jnz 0x00312F70
    c.ecx = 0x1u;  // 00312FAB mov ecx, 0x01
    c.edx = 0x2u;  // 00312FB0 mov edx, 0x02
    c.esi = 0x3u;  // 00312FB5 mov esi, 0x03
    W32(c.eax + 0xB8u, c.esi);  // 00312FBA mov [eax+0xB8], esi
    W32(c.eax + 0x148u, c.esi);  // 00312FC0 mov [eax+0x148], esi
    W32(c.eax + 0x48u, c.edx);  // 00312FC6 mov [eax+0x48], edx
    W32(c.eax + 0x4Cu, c.edx);  // 00312FC9 mov [eax+0x4C], edx
    W32(c.eax + 0x54u, c.ecx);  // 00312FCC mov [eax+0x54], ecx
    W32(c.eax + 0x58u, c.edx);  // 00312FCF mov [eax+0x58], edx
    W32(c.eax + 0x5Cu, c.ecx);  // 00312FD2 mov [eax+0x5C], ecx
    W32(c.eax + 0x60u, c.ecx);  // 00312FD5 mov [eax+0x60], ecx
    W32(c.eax + 0x64u, c.edx);  // 00312FD8 mov [eax+0x64], edx
    W32(c.eax + 0x70u, c.edx);  // 00312FDB mov [eax+0x70], edx
    W32(c.eax + 0x74u, c.edx);  // 00312FDE mov [eax+0x74], edx
    W32(c.eax + 0x78u, c.ecx);  // 00312FE1 mov [eax+0x78], ecx
    W32(c.eax + 0x88u, 0x4u);  // 00312FE4 mov dword ptr [eax+0x88], 0x04
    W32(c.eax + 0x8Cu, c.edx);  // 00312FEE mov [eax+0x8C], edx
    W32(c.eax + 0xBCu, c.ecx);  // 00312FF4 mov [eax+0xBC], ecx
    W32(c.eax + 0xC4u, c.ecx);  // 00312FFA mov [eax+0xC4], ecx
    W32(c.eax + 0xD4u, c.edx);  // 00313000 mov [eax+0xD4], edx
    W32(c.eax + 0xD8u, c.ecx);  // 00313006 mov [eax+0xD8], ecx
    W32(c.eax + 0xECu, c.ecx);  // 0031300C mov [eax+0xEC], ecx
    W32(c.eax + 0xF0u, c.ecx);  // 00313012 mov [eax+0xF0], ecx
    W32(c.eax + 0xF4u, c.ecx);  // 00313018 mov [eax+0xF4], ecx
    W32(c.eax + 0x100u, 0x6u);  // 0031301E mov dword ptr [eax+0x100], 0x06
    W32(c.eax + 0x11Cu, c.edx);  // 00313028 mov [eax+0x11C], edx
    W32(c.eax + 0x164u, c.edx);  // 0031302E mov [eax+0x164], edx
    W32(c.eax + 0x174u, c.ecx);  // 00313034 mov [eax+0x174], ecx
    W32(c.eax + 0x194u, 0x4u);  // 0031303A mov dword ptr [eax+0x194], 0x04
    W32(c.eax + 0x1ACu, c.edx);  // 00313044 mov [eax+0x1AC], edx
    W32(c.eax + 0x1B0u, c.ecx);  // 0031304A mov [eax+0x1B0], ecx
    W32(c.eax + 0x1B4u, c.ecx);  // 00313050 mov [eax+0x1B4], ecx
    W32(c.eax + 0x1B8u, c.ecx);  // 00313056 mov [eax+0x1B8], ecx
    W32(c.eax + 0x1D0u, c.ecx);  // 0031305C mov [eax+0x1D0], ecx
    W32(c.eax + 0x1D8u, c.ecx);  // 00313062 mov [eax+0x1D8], ecx
    W32(c.eax + 0x1DCu, c.edx);  // 00313068 mov [eax+0x1DC], edx
    W32(c.eax + 0x1E8u, c.edx);  // 0031306E mov [eax+0x1E8], edx
    W32(c.eax + 0x1F4u, c.edx);  // 00313074 mov [eax+0x1F4], edx
    W32(c.eax + 0x1FCu, c.ecx);  // 0031307A mov [eax+0x1FC], ecx
    W32(c.eax + 0x20Cu, c.ecx);  // 00313080 mov [eax+0x20C], ecx
    W32(c.eax + 0x220u, c.ecx);  // 00313086 mov [eax+0x220], ecx
    W32(c.eax + 0x23Cu, c.edx);  // 0031308C mov [eax+0x23C], edx
    W32(c.eax + 0x248u, c.ecx);  // 00313092 mov [eax+0x248], ecx
    W32(c.eax + 0x24Cu, c.ecx);  // 00313098 mov [eax+0x24C], ecx
    W32(c.eax + 0x264u, c.ecx);  // 0031309E mov [eax+0x264], ecx
    W32(c.eax + 0x268u, c.ecx);  // 003130A4 mov [eax+0x268], ecx
    W32(c.eax + 0x284u, c.edx);  // 003130AA mov [eax+0x284], edx
    W32(c.eax + 0x29Cu, c.ecx);  // 003130B0 mov [eax+0x29C], ecx
    W32(c.eax + 0x2A8u, c.ecx);  // 003130B6 mov [eax+0x2A8], ecx
    W32(c.eax + 0x2B0u, c.ecx);  // 003130BC mov [eax+0x2B0], ecx
    W32(c.eax + 0x2C0u, c.ecx);  // 003130C2 mov [eax+0x2C0], ecx
    W32(c.eax + 0x2C8u, c.ecx);  // 003130C8 mov [eax+0x2C8], ecx
    W32(c.eax + 0x2CCu, c.edx);  // 003130CE mov [eax+0x2CC], edx
    W32(c.eax + 0x2FCu, c.ecx);  // 003130D4 mov [eax+0x2FC], ecx
    W32(c.eax + 0x310u, c.ecx);  // 003130DA mov [eax+0x310], ecx
    W32(c.eax + 0x314u, c.edx);  // 003130E0 mov [eax+0x314], edx
    W32(c.eax + 0x31Cu, c.ecx);  // 003130E6 mov [eax+0x31C], ecx
    W32(c.eax + 0x338u, c.ecx);  // 003130EC mov [eax+0x338], ecx
    W32(c.eax + 0x35Cu, c.edx);  // 003130F2 mov [eax+0x35C], edx
    W32(c.eax + 0x3A0u, c.ecx);  // 003130F8 mov [eax+0x3A0], ecx
    W32(c.eax + 0x3A4u, c.edx);  // 003130FE mov [eax+0x3A4], edx
    W32(c.eax + 0x3CCu, c.ecx);  // 00313104 mov [eax+0x3CC], ecx
    W32(c.eax + 0x3E4u, c.ecx);  // 0031310A mov [eax+0x3E4], ecx
    W32(c.eax + 0x3ECu, c.edx);  // 00313110 mov [eax+0x3EC], edx
    c.esi = Pop(c);  // 00313116 pop esi
    return Ret(c);  // 00313117 ret
}

// LoadMenu_ShowMissions (00313120)
// a loading screen's missions up to first (eax, from 0) shown (alpha 1 through +0x7c) and, with bl, given the
// screen's color (+0x70: the 4 bytes before flag, set to 0x40 0x40 0x40 0xff once, bit 0 of flag); its chapter
// pictures shown from their chapters and, with bl, colored from the next one past. edi the menu; eax the last call's,
// the chapter or as given
void LoadMenu_ShowMissions(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.edx, uint32_t(R8(0x98B810u)));  // 00313120 mov dl, byte ptr [0x0098B810]
    c.ecx = 0x1u;  // 00313126 mov ecx, 0x01
    if (((c.ecx & 0xFF) & (c.edx & 0xFF)) == 0) {  // 0031312D jnz 0x00313158
        c.edx = R32(0x98B810u);  // 0031312F mov edx, [0x0098B810]
        c.edx = c.edx | c.ecx;  // 00313135 or edx, ecx
        SetLow8(c.ecx, 0x40u);  // 00313137 mov cl, 0x40
        W32(0x98B810u, c.edx);  // 00313139 mov [0x0098B810], edx
        W8(0x98B80Cu, uint8_t((c.ecx & 0xFF)));  // 0031313F mov byte ptr [0x0098B80C], cl
        W8(0x98B80Du, uint8_t((c.ecx & 0xFF)));  // 00313145 mov byte ptr [0x0098B80D], cl
        W8(0x98B80Eu, uint8_t((c.ecx & 0xFF)));  // 0031314B mov byte ptr [0x0098B80E], cl
        W8(0x98B80Fu, uint8_t(0xFFu));  // 00313151 mov byte ptr [0x0098B80F], 0xFF
    }
    ua = c.eax;
    Push(c, c.ebp);  // 0031315A push ebp
    Push(c, c.esi);  // 0031315B push esi
    if (int32_t(ua) < 0) goto loc_00313187;  // 0031315C jl 0x00313187
    c.esi = c.edi + 0x48u;  // 0031315E lea esi, [edi+0x48]
    c.ebp = c.eax + 0x1u;  // 00313161 lea ebp, [eax+0x01]
loc_00313164:
    c.ecx = R32(c.esi);  // 00313164 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 00313166 mov eax, [ecx]
    Push(c, 0x3F800000u);  // 00313168 push 0x3F800000
    CallAt(c, R32(c.eax + 0x7Cu), 0x00313170);  // 0031316D call [eax+0x7C]
    if ((c.ebx & 0xFF) != 0) {  // 00313172 jz 0x00313181
        c.ecx = R32(c.esi);  // 00313174 mov ecx, [esi]
        c.eax = R32(0x98B80Cu);  // 00313176 mov eax, [0x0098B80C]
        c.edx = R32(c.ecx);  // 0031317B mov edx, [ecx]
        Push(c, c.eax);  // 0031317D push eax
        CallAt(c, R32(c.edx + 0x70u), 0x00313181);  // 0031317E call [edx+0x70]
    }
    c.esi = c.esi + 0x4u;  // 00313181 add esi, 0x04
    c.ebp = c.ebp - 1u;  // 00313184 dec ebp
    if (c.ebp != 0) goto loc_00313164;  // 00313185 jnz 0x00313164
loc_00313187:
    if (int32_t(R32(0x8DCE48u)) >= int32_t(0x6u)) {  // 0031318E jl 0x003131A0
        c.ecx = R32(c.edi + 0x98u);  // 00313190 mov ecx, [edi+0x98]
        c.edx = R32(c.ecx);  // 00313196 mov edx, [ecx]
        Push(c, 0x3F800000u);  // 00313198 push 0x3F800000
        CallAt(c, R32(c.edx + 0x7Cu), 0x003131A0);  // 0031319D call [edx+0x7C]
    }
    c.eax = R32(0x8DCE48u);  // 003131A0 mov eax, [0x008DCE48]
    c.ebp = 0x7u;  // 003131A5 mov ebp, 0x07
    if (int32_t(c.eax) >= int32_t(c.ebp)) {  // 003131AC jl 0x003131BE
        c.ecx = R32(c.edi + 0x9Cu);  // 003131AE mov ecx, [edi+0x9C]
        c.eax = R32(c.ecx);  // 003131B4 mov eax, [ecx]
        Push(c, 0x3F800000u);  // 003131B6 push 0x3F800000
        CallAt(c, R32(c.eax + 0x7Cu), 0x003131BE);  // 003131BB call [eax+0x7C]
    }
    c.eax = R32(0x8DCE48u);  // 003131BE mov eax, [0x008DCE48]
    c.esi = 0x8u;  // 003131C3 mov esi, 0x08
    if (int32_t(c.eax) >= int32_t(c.esi)) {  // 003131CA jl 0x003131DC
        c.ecx = R32(c.edi + 0xA0u);  // 003131CC mov ecx, [edi+0xA0]
        c.edx = R32(c.ecx);  // 003131D2 mov edx, [ecx]
        Push(c, 0x3F800000u);  // 003131D4 push 0x3F800000
        CallAt(c, R32(c.edx + 0x7Cu), 0x003131DC);  // 003131D9 call [edx+0x7C]
    }
    if ((c.ebx & 0xFF) == 0) goto loc_0031322F;  // 003131DE jz 0x0031322F
    if (int32_t(R32(0x8DCE48u)) > int32_t(c.ebp)) {  // 003131E6 jle 0x003131FA
        c.ecx = R32(c.edi + 0x98u);  // 003131E8 mov ecx, [edi+0x98]
        c.edx = R32(0x98B80Cu);  // 003131EE mov edx, [0x0098B80C]
        c.eax = R32(c.ecx);  // 003131F4 mov eax, [ecx]
        Push(c, c.edx);  // 003131F6 push edx
        CallAt(c, R32(c.eax + 0x70u), 0x003131FA);  // 003131F7 call [eax+0x70]
    }
    if (int32_t(R32(0x8DCE48u)) > int32_t(c.esi)) {  // 00313200 jle 0x00313214
        c.ecx = R32(c.edi + 0x9Cu);  // 00313202 mov ecx, [edi+0x9C]
        c.edx = R32(0x98B80Cu);  // 00313208 mov edx, [0x0098B80C]
        c.eax = R32(c.ecx);  // 0031320E mov eax, [ecx]
        Push(c, c.edx);  // 00313210 push edx
        CallAt(c, R32(c.eax + 0x70u), 0x00313214);  // 00313211 call [eax+0x70]
    }
    if (int32_t(R32(0x8DCE48u)) <= int32_t(0x9u)) goto loc_0031322F;  // 0031321B jle 0x0031322F
    c.ecx = R32(c.edi + 0xA0u);  // 0031321D mov ecx, [edi+0xA0]
    c.edx = R32(0x98B80Cu);  // 00313223 mov edx, [0x0098B80C]
    c.eax = R32(c.ecx);  // 00313229 mov eax, [ecx]
    Push(c, c.edx);  // 0031322B push edx
    CallAt(c, R32(c.eax + 0x70u), 0x0031322F);  // 0031322C call [eax+0x70]
loc_0031322F:
    c.esi = Pop(c);  // 0031322F pop esi
    c.ebp = Pop(c);  // 00313230 pop ebp
    return Ret(c);  // 00313231 ret
}

// LoadMenu_ShowMissions_00313360 (00313360)
// a loading screen's missions up to first (eax, from 0) shown (alpha 1 through +0x7c) and, with bl, given the
// screen's color (+0x70: the 4 bytes before flag, set to 0x40 0x40 0x40 0xff once, bit 0 of flag); its chapter
// pictures shown from their chapters and, with bl, colored from the next one past. edi the menu; eax the last call's,
// the chapter or as given
void LoadMenu_ShowMissions_00313360(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x98B820u)) & 0x1u) == 0) {  // 00313367 jnz 0x0031338B
        W32(0x98B820u, R32(0x98B820u) | 0x1u);  // 00313369 or dword ptr [0x0098B820], 0x01
        SetLow8(c.ecx, 0x40u);  // 00313370 mov cl, 0x40
        W8(0x98B81Cu, uint8_t((c.ecx & 0xFF)));  // 00313372 mov byte ptr [0x0098B81C], cl
        W8(0x98B81Du, uint8_t((c.ecx & 0xFF)));  // 00313378 mov byte ptr [0x0098B81D], cl
        W8(0x98B81Eu, uint8_t((c.ecx & 0xFF)));  // 0031337E mov byte ptr [0x0098B81E], cl
        W8(0x98B81Fu, uint8_t(0xFFu));  // 00313384 mov byte ptr [0x0098B81F], 0xFF
    }
    ua = c.eax;
    Push(c, c.ebp);  // 0031338D push ebp
    Push(c, c.esi);  // 0031338E push esi
    if (int32_t(ua) < 0) goto loc_003133BA;  // 0031338F jl 0x003133BA
    c.esi = c.edi + 0x48u;  // 00313391 lea esi, [edi+0x48]
    c.ebp = c.eax + 0x1u;  // 00313394 lea ebp, [eax+0x01]
loc_00313397:
    c.ecx = R32(c.esi);  // 00313397 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 00313399 mov eax, [ecx]
    Push(c, 0x3F800000u);  // 0031339B push 0x3F800000
    CallAt(c, R32(c.eax + 0x7Cu), 0x003133A3);  // 003133A0 call [eax+0x7C]
    if ((c.ebx & 0xFF) != 0) {  // 003133A5 jz 0x003133B4
        c.ecx = R32(c.esi);  // 003133A7 mov ecx, [esi]
        c.eax = R32(0x98B81Cu);  // 003133A9 mov eax, [0x0098B81C]
        c.edx = R32(c.ecx);  // 003133AE mov edx, [ecx]
        Push(c, c.eax);  // 003133B0 push eax
        CallAt(c, R32(c.edx + 0x70u), 0x003133B4);  // 003133B1 call [edx+0x70]
    }
    c.esi = c.esi + 0x4u;  // 003133B4 add esi, 0x04
    c.ebp = c.ebp - 1u;  // 003133B7 dec ebp
    if (c.ebp != 0) goto loc_00313397;  // 003133B8 jnz 0x00313397
loc_003133BA:
    if (int32_t(R32(0x8DCE48u)) >= int32_t(0x1u)) {  // 003133C1 jl 0x003133D3
        c.ecx = R32(c.edi + 0x10Cu);  // 003133C3 mov ecx, [edi+0x10C]
        c.edx = R32(c.ecx);  // 003133C9 mov edx, [ecx]
        Push(c, 0x3F800000u);  // 003133CB push 0x3F800000
        CallAt(c, R32(c.edx + 0x7Cu), 0x003133D3);  // 003133D0 call [edx+0x7C]
    }
    if (int32_t(R32(0x8DCE48u)) >= int32_t(0x2u)) {  // 003133DA jl 0x003133EC
        c.ecx = R32(c.edi + 0x110u);  // 003133DC mov ecx, [edi+0x110]
        c.eax = R32(c.ecx);  // 003133E2 mov eax, [ecx]
        Push(c, 0x3F800000u);  // 003133E4 push 0x3F800000
        CallAt(c, R32(c.eax + 0x7Cu), 0x003133EC);  // 003133E9 call [eax+0x7C]
    }
    c.eax = R32(0x8DCE48u);  // 003133EC mov eax, [0x008DCE48]
    c.ebp = 0x3u;  // 003133F1 mov ebp, 0x03
    if (int32_t(c.eax) >= int32_t(c.ebp)) {  // 003133F8 jl 0x0031340A
        c.ecx = R32(c.edi + 0x114u);  // 003133FA mov ecx, [edi+0x114]
        c.edx = R32(c.ecx);  // 00313400 mov edx, [ecx]
        Push(c, 0x3F800000u);  // 00313402 push 0x3F800000
        CallAt(c, R32(c.edx + 0x7Cu), 0x0031340A);  // 00313407 call [edx+0x7C]
    }
    if (int32_t(R32(0x8DCE48u)) >= int32_t(0x4u)) {  // 00313411 jl 0x00313423
        c.ecx = R32(c.edi + 0x118u);  // 00313413 mov ecx, [edi+0x118]
        c.eax = R32(c.ecx);  // 00313419 mov eax, [ecx]
        Push(c, 0x3F800000u);  // 0031341B push 0x3F800000
        CallAt(c, R32(c.eax + 0x7Cu), 0x00313423);  // 00313420 call [eax+0x7C]
    }
    c.eax = R32(0x8DCE48u);  // 00313423 mov eax, [0x008DCE48]
    c.esi = 0x5u;  // 00313428 mov esi, 0x05
    if (int32_t(c.eax) >= int32_t(c.esi)) {  // 0031342F jl 0x00313441
        c.ecx = R32(c.edi + 0x11Cu);  // 00313431 mov ecx, [edi+0x11C]
        c.edx = R32(c.ecx);  // 00313437 mov edx, [ecx]
        Push(c, 0x3F800000u);  // 00313439 push 0x3F800000
        CallAt(c, R32(c.edx + 0x7Cu), 0x00313441);  // 0031343E call [edx+0x7C]
    }
    if ((c.ebx & 0xFF) == 0) goto loc_003134CE;  // 00313443 jz 0x003134CE
    if (int32_t(R32(0x8DCE48u)) > int32_t(0x2u)) {  // 00313450 jle 0x00313464
        c.ecx = R32(c.edi + 0x10Cu);  // 00313452 mov ecx, [edi+0x10C]
        c.edx = R32(0x98B81Cu);  // 00313458 mov edx, [0x0098B81C]
        c.eax = R32(c.ecx);  // 0031345E mov eax, [ecx]
        Push(c, c.edx);  // 00313460 push edx
        CallAt(c, R32(c.eax + 0x70u), 0x00313464);  // 00313461 call [eax+0x70]
    }
    if (int32_t(R32(0x8DCE48u)) > int32_t(c.ebp)) {  // 0031346A jle 0x0031347E
        c.ecx = R32(c.edi + 0x110u);  // 0031346C mov ecx, [edi+0x110]
        c.edx = R32(0x98B81Cu);  // 00313472 mov edx, [0x0098B81C]
        c.eax = R32(c.ecx);  // 00313478 mov eax, [ecx]
        Push(c, c.edx);  // 0031347A push edx
        CallAt(c, R32(c.eax + 0x70u), 0x0031347E);  // 0031347B call [eax+0x70]
    }
    if (int32_t(R32(0x8DCE48u)) > int32_t(0x4u)) {  // 00313485 jle 0x00313499
        c.ecx = R32(c.edi + 0x114u);  // 00313487 mov ecx, [edi+0x114]
        c.edx = R32(0x98B81Cu);  // 0031348D mov edx, [0x0098B81C]
        c.eax = R32(c.ecx);  // 00313493 mov eax, [ecx]
        Push(c, c.edx);  // 00313495 push edx
        CallAt(c, R32(c.eax + 0x70u), 0x00313499);  // 00313496 call [eax+0x70]
    }
    if (int32_t(R32(0x8DCE48u)) > int32_t(c.esi)) {  // 0031349F jle 0x003134B3
        c.ecx = R32(c.edi + 0x118u);  // 003134A1 mov ecx, [edi+0x118]
        c.edx = R32(0x98B81Cu);  // 003134A7 mov edx, [0x0098B81C]
        c.eax = R32(c.ecx);  // 003134AD mov eax, [ecx]
        Push(c, c.edx);  // 003134AF push edx
        CallAt(c, R32(c.eax + 0x70u), 0x003134B3);  // 003134B0 call [eax+0x70]
    }
    if (int32_t(R32(0x8DCE48u)) <= int32_t(0x6u)) goto loc_003134CE;  // 003134BA jle 0x003134CE
    c.ecx = R32(c.edi + 0x11Cu);  // 003134BC mov ecx, [edi+0x11C]
    c.edx = R32(0x98B81Cu);  // 003134C2 mov edx, [0x0098B81C]
    c.eax = R32(c.ecx);  // 003134C8 mov eax, [ecx]
    Push(c, c.edx);  // 003134CA push edx
    CallAt(c, R32(c.eax + 0x70u), 0x003134CE);  // 003134CB call [eax+0x70]
loc_003134CE:
    c.esi = Pop(c);  // 003134CE pop esi
    c.ebp = Pop(c);  // 003134CF pop ebp
    return Ret(c);  // 003134D0 ret
}

// DialogMgr_DrawBackground (003141C0)
// DialogMgr_DrawBackground: a dialog's backdrop: over a game (0x95F8F8) its frame (+0x30) has +0x18 = -1 and only
// its own picture (+0x10, alpha 1; +0x14 hidden) is drawn; else the picture hidden and either the two wide pictures
// (+0x1c, +0x20; with +0x45) or the normal one (+0x14) shown and drawn; then the border (+0x18) and, while the top
// screen of the dialog manager has items (+0x34), the title text (+0x24)
void DialogMgr_DrawBackground(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 003141C0 push ecx
    Push(c, 0x0u);  // 003141C1 push 0x00
    CallAt(c, 0x00062FC0, 0x003141C8);  // 003141C3 call 0x00062FC0
    Push(c, 0x0u);  // 003141C8 push 0x00
    CallAt(c, 0x0005E430, 0x003141CF);  // 003141CA call 0x0005E430
    Push(c, 0x0u);  // 003141CF push 0x00
    CallAt(c, 0x0005E4B0, 0x003141D6);  // 003141D1 call 0x0005E4B0
    Push(c, 0x0u);  // 003141D6 push 0x00
    CallAt(c, 0x0005E490, 0x003141DD);  // 003141D8 call 0x0005E490
    c.eax = R32(0x95F8F8u);  // 003141DD mov eax, [0x0095F8F8]
    c.esp = c.esp + 0x10u;  // 003141E2 add esp, 0x10
    ua = c.eax;
    c.eax = R32(c.esi + 0x30u);  // 003141E7 mov eax, [esi+0x30]
    if (ua != 0) {  // 003141EA jz 0x00314223
        W32(c.eax + 0x18u, 0xFFFFFFFFu);  // 003141EC mov dword ptr [eax+0x18], 0xFFFFFFFF
        c.eax = R32(c.esi + 0x10u);  // 003141F3 mov eax, [esi+0x10]
        if (c.eax != 0) {  // 003141F8 jz 0x00314206
            c.ecx = c.eax;  // 003141FA mov ecx, eax
            c.edx = R32(c.ecx);  // 003141FC mov edx, [ecx]
            Push(c, 0x3F800000u);  // 003141FE push 0x3F800000
            CallAt(c, R32(c.edx + 0x7Cu), 0x00314206);  // 00314203 call [edx+0x7C]
        }
        c.eax = R32(c.esi + 0x14u);  // 00314206 mov eax, [esi+0x14]
        if (c.eax != 0) {  // 0031420B jz 0x00314216
            c.ecx = c.eax;  // 0031420D mov ecx, eax
            c.eax = R32(c.ecx);  // 0031420F mov eax, [ecx]
            Push(c, 0x0u);  // 00314211 push 0x00
            CallAt(c, R32(c.eax + 0x7Cu), 0x00314216);  // 00314213 call [eax+0x7C]
        }
        c.ecx = R32(c.esi + 0x10u);  // 00314216 mov ecx, [esi+0x10]
        c.edx = R32(c.ecx);  // 00314219 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x44u), 0x0031421E);  // 0031421B call [edx+0x44]
        goto loc_003142D9;  // 0031421E jmp 0x003142D9
    }
    W32(c.eax + 0x18u, 0x0u);  // 00314223 mov dword ptr [eax+0x18], 0x00
    c.eax = R32(c.esi + 0x10u);  // 0031422A mov eax, [esi+0x10]
    if (c.eax != 0) {  // 0031422F jz 0x0031423A
        c.ecx = c.eax;  // 00314231 mov ecx, eax
        c.edx = R32(c.ecx);  // 00314233 mov edx, [ecx]
        Push(c, 0x0u);  // 00314235 push 0x00
        CallAt(c, R32(c.edx + 0x7Cu), 0x0031423A);  // 00314237 call [edx+0x7C]
    }
    c.eax = R32(c.esi + 0x14u);  // 0031423A mov eax, [esi+0x14]
    if (c.eax != 0) {  // 0031423F jz 0x00314264
        SetLow8(c.eax, uint32_t(R8(c.esi + 0x45u)));  // 00314241 mov al, byte ptr [esi+0x45]
        ua = (c.eax & 0xFF);
        c.xmm[0] = X86Xmm{};  // 00314246 xorps xmm0, xmm0
        if (ua == 0) {  // 00314249 jnz 0x00314253
            LoadSS(c, 0, R32(0x83EB20u));  // 0031424B movss xmm0, dword ptr [0x0083EB20]
        }
        c.ecx = R32(c.esi + 0x14u);  // 00314253 mov ecx, [esi+0x14]
        c.eax = R32(c.ecx);  // 00314256 mov eax, [ecx]
        W32(c.esp, c.xmm[0].u[0]);  // 00314258 movss [esp], xmm0
        c.edx = R32(c.esp);  // 0031425D mov edx, [esp]
        Push(c, c.edx);  // 00314260 push edx
        CallAt(c, R32(c.eax + 0x7Cu), 0x00314264);  // 00314261 call [eax+0x7C]
    }
    c.eax = R32(c.esi + 0x1Cu);  // 00314264 mov eax, [esi+0x1C]
    if (c.eax != 0) {  // 00314269 jz 0x0031428E
        SetLow8(c.eax, uint32_t(R8(c.esi + 0x45u)));  // 0031426B mov al, byte ptr [esi+0x45]
        ua = (c.eax & 0xFF);
        LoadSS(c, 0, R32(0x83EB20u));  // 00314270 movss xmm0, dword ptr [0x0083EB20]
        if (ua == 0) {  // 00314278 jnz 0x0031427D
            c.xmm[0] = X86Xmm{};  // 0031427A xorps xmm0, xmm0
        }
        c.ecx = R32(c.esi + 0x1Cu);  // 0031427D mov ecx, [esi+0x1C]
        c.eax = R32(c.ecx);  // 00314280 mov eax, [ecx]
        W32(c.esp, c.xmm[0].u[0]);  // 00314282 movss [esp], xmm0
        c.edx = R32(c.esp);  // 00314287 mov edx, [esp]
        Push(c, c.edx);  // 0031428A push edx
        CallAt(c, R32(c.eax + 0x7Cu), 0x0031428E);  // 0031428B call [eax+0x7C]
    }
    c.eax = R32(c.esi + 0x20u);  // 0031428E mov eax, [esi+0x20]
    if (c.eax != 0) {  // 00314293 jz 0x003142B8
        SetLow8(c.eax, uint32_t(R8(c.esi + 0x45u)));  // 00314295 mov al, byte ptr [esi+0x45]
        ua = (c.eax & 0xFF);
        LoadSS(c, 0, R32(0x83EB20u));  // 0031429A movss xmm0, dword ptr [0x0083EB20]
        if (ua == 0) {  // 003142A2 jnz 0x003142A7
            c.xmm[0] = X86Xmm{};  // 003142A4 xorps xmm0, xmm0
        }
        c.ecx = R32(c.esi + 0x20u);  // 003142A7 mov ecx, [esi+0x20]
        c.eax = R32(c.ecx);  // 003142AA mov eax, [ecx]
        W32(c.esp, c.xmm[0].u[0]);  // 003142AC movss [esp], xmm0
        c.edx = R32(c.esp);  // 003142B1 mov edx, [esp]
        Push(c, c.edx);  // 003142B4 push edx
        CallAt(c, R32(c.eax + 0x7Cu), 0x003142B8);  // 003142B5 call [eax+0x7C]
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x45u)));  // 003142B8 mov al, byte ptr [esi+0x45]
    if ((c.eax & 0xFF) != 0) {  // 003142BD jz 0x003142D1
        c.ecx = R32(c.esi + 0x1Cu);  // 003142BF mov ecx, [esi+0x1C]
        c.eax = R32(c.ecx);  // 003142C2 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x44u), 0x003142C7);  // 003142C4 call [eax+0x44]
        c.ecx = R32(c.esi + 0x20u);  // 003142C7 mov ecx, [esi+0x20]
        c.edx = R32(c.ecx);  // 003142CA mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x44u), 0x003142CF);  // 003142CC call [edx+0x44]
        goto loc_003142D9;  // 003142CF jmp 0x003142D9
    }
    c.ecx = R32(c.esi + 0x14u);  // 003142D1 mov ecx, [esi+0x14]
    c.eax = R32(c.ecx);  // 003142D4 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x44u), 0x003142D9);  // 003142D6 call [eax+0x44]
loc_003142D9:
    c.ecx = R32(c.esi + 0x18u);  // 003142D9 mov ecx, [esi+0x18]
    c.edx = R32(c.ecx);  // 003142DC mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x003142E1);  // 003142DE call [edx+0x44]
    CallAt(c, 0x0005E730, 0x003142E6);  // 003142E1 call 0x0005E730
    c.eax = R32(0x95F900u);  // 003142E6 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003142EB mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003142EE xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003142F2 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003142F5 setnz cl
    c.eax = R32(c.edx + c.ecx * 4);  // 003142F8 mov eax, [edx+ecx*4]
    c.ecx = R32(c.eax + 0x34u);  // 003142FB mov ecx, [eax+0x34]
    if (int32_t(c.ecx) > 0) {  // 00314300 jle 0x00314331
        Push(c, 0x0u);  // 00314302 push 0x00
        CallAt(c, 0x00062FC0, 0x00314309);  // 00314304 call 0x00062FC0
        Push(c, 0x0u);  // 00314309 push 0x00
        CallAt(c, 0x0005E430, 0x00314310);  // 0031430B call 0x0005E430
        Push(c, 0x0u);  // 00314310 push 0x00
        CallAt(c, 0x0005E4B0, 0x00314317);  // 00314312 call 0x0005E4B0
        Push(c, 0x0u);  // 00314317 push 0x00
        CallAt(c, 0x0005E490, 0x0031431E);  // 00314319 call 0x0005E490
        c.ecx = R32(c.esi + 0x24u);  // 0031431E mov ecx, [esi+0x24]
        c.edx = R32(c.ecx);  // 00314321 mov edx, [ecx]
        c.esp = c.esp + 0x10u;  // 00314323 add esp, 0x10
        CallAt(c, R32(c.edx + 0x3Cu), 0x00314329);  // 00314326 call [edx+0x3C]
        c.esp = c.esp + 0x4u;  // 00314329 add esp, 0x04
        return Jump(c, 0x0005E730);  // 0031432C jmp 0x0005E730
    }
    c.ecx = Pop(c);  // 00314331 pop ecx
    return Ret(c);  // 00314332 ret
}

// UIScreenMgr_ReadStickDirections (00314750)
// the stick's UI directions (bits 4 to 32) read into the manager's held bits (+0x18, a short); eax the last read's,
// or the last bit's mask
void UIScreenMgr_ReadStickDirections(X86Context& c) {
    Push(c, c.esi);  // 00314750 push esi
    Push(c, c.edi);  // 00314751 push edi
    c.edi = c.ecx;  // 00314752 mov edi, ecx
    c.esi = 0x4u;  // 00314754 mov esi, 0x04
    // 00314759 lea esp, [esp] (filler)
loc_00314760:
    Push(c, c.esi);  // 00314760 push esi
    CallAt(c, 0x0030EA00, 0x00314766);  // 00314761 call 0x0030EA00
    c.esp = c.esp + 0x4u;  // 00314766 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 0031476B jz 0x00314773
        W16(c.edi + 0x18u, uint16_t(uint32_t(R16(c.edi + 0x18u)) | (c.esi & 0xFFFF)));  // 0031476D or word ptr [edi+0x18], si
        goto loc_0031477B;  // 00314771 jmp 0x0031477B
    }
    c.eax = c.esi;  // 00314773 mov eax, esi
    c.eax = ~c.eax;  // 00314775 not eax
    W16(c.edi + 0x18u, uint16_t(uint32_t(R16(c.edi + 0x18u)) & (c.eax & 0xFFFF)));  // 00314777 and word ptr [edi+0x18], ax
loc_0031477B:
    c.esi = c.esi << 1u;  // 0031477B shl esi, 0x01
    if (int32_t(c.esi) <= int32_t(0x20u)) goto loc_00314760;  // 00314780 jle 0x00314760
    c.edi = Pop(c);  // 00314782 pop edi
    c.esi = Pop(c);  // 00314783 pop esi
    return Ret(c);  // 00314784 ret
}

// UIScreenMgr_Dtor (00314790)
// a screen manager: its screens deleted (all but slot 0x10) and their array freed
void UIScreenMgr_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00314790 push esi
    Push(c, c.edi);  // 00314791 push edi
    c.edi = c.ecx;  // 00314792 mov edi, ecx
    c.eax = R32(c.edi + 0x14u);  // 00314794 mov eax, [edi+0x14]
    c.esi = 0u;  // 00314797 xor esi, esi
    ua = c.eax;
    W32(c.edi, 0x82A5F8u);  // 0031479B mov dword ptr [edi], 0x82A5F8
    if (int32_t(ua) <= 0) goto loc_003147C0;  // 003147A1 jle 0x003147C0
loc_003147A3:
    if (c.esi == 0x10u) goto loc_003147B8;  // 003147A6 jz 0x003147B8
    c.eax = R32(c.edi + 0x4u);  // 003147A8 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + c.esi * 4);  // 003147AB mov ecx, [eax+esi*4]
    if (c.ecx == 0) goto loc_003147B8;  // 003147B0 jz 0x003147B8
    c.edx = R32(c.ecx);  // 003147B2 mov edx, [ecx]
    Push(c, 0x1u);  // 003147B4 push 0x01
    CallAt(c, R32(c.edx), 0x003147B8);  // 003147B6 call [edx]
loc_003147B8:
    c.eax = R32(c.edi + 0x14u);  // 003147B8 mov eax, [edi+0x14]
    c.esi = c.esi + 1u;  // 003147BB inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_003147A3;  // 003147BE jl 0x003147A3
loc_003147C0:
    c.eax = R32(c.edi + 0x4u);  // 003147C0 mov eax, [edi+0x04]
    Push(c, c.eax);  // 003147C3 push eax
    CallAt(c, 0x000428D0, 0x003147C9);  // 003147C4 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 003147C9 add esp, 0x04
    c.edi = Pop(c);  // 003147CC pop edi
    c.esi = Pop(c);  // 003147CD pop esi
    return Ret(c);  // 003147CE ret
}

// UIScreenMgr_Init (003147D0)
// UIScreenMgr_Init: a screen manager (vtable 0x0082a5f8) with room for count screens, its +0x08, no screen active
// (+0x0c -1); its +0x18 method adds the screens, then each screen's +0x1c method runs
void UIScreenMgr_Init(X86Context& c) {
    W32(c.esi + 0x10u, c.eax);  // 003147D0 mov [esi+0x10], eax
    c.eax = c.eax << 2u;  // 003147D3 shl eax, 0x02
    Push(c, c.edi);  // 003147D6 push edi
    Push(c, c.eax);  // 003147D7 push eax
    W32(c.esi, 0x82A5F8u);  // 003147D8 mov dword ptr [esi], 0x82A5F8
    CallAt(c, 0x00042C30, 0x003147E3);  // 003147DE call 0x00042C30
    c.edx = R32(c.esi);  // 003147E3 mov edx, [esi]
    W32(c.esi + 0x4u, c.eax);  // 003147E5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0xCu);  // 003147E8 mov eax, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 003147EC add esp, 0x04
    c.ecx = c.esi;  // 003147EF mov ecx, esi
    W32(c.esi + 0x14u, 0x0u);  // 003147F1 mov dword ptr [esi+0x14], 0x00
    W32(c.esi + 0x8u, c.eax);  // 003147F8 mov [esi+0x08], eax
    W32(c.esi + 0xCu, 0xFFFFFFFFu);  // 003147FB mov dword ptr [esi+0x0C], 0xFFFFFFFF
    W8(c.esi + 0x1Au, uint8_t(0x0u));  // 00314802 mov byte ptr [esi+0x1A], 0x00
    CallAt(c, R32(c.edx + 0x18u), 0x00314809);  // 00314806 call [edx+0x18]
    c.eax = R32(c.esi + 0x14u);  // 00314809 mov eax, [esi+0x14]
    c.edi = 0u;  // 0031480C xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_00314825;  // 00314810 jle 0x00314825
loc_00314812:
    c.eax = R32(c.esi + 0x4u);  // 00314812 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + c.edi * 4);  // 00314815 mov ecx, [eax+edi*4]
    c.edx = R32(c.ecx);  // 00314818 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x1Cu), 0x0031481D);  // 0031481A call [edx+0x1C]
    c.eax = R32(c.esi + 0x14u);  // 0031481D mov eax, [esi+0x14]
    c.edi = c.edi + 1u;  // 00314820 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00314812;  // 00314823 jl 0x00314812
loc_00314825:
    c.eax = c.esi;  // 00314825 mov eax, esi
    c.edi = Pop(c);  // 00314827 pop edi
    return Ret(c, 0x4);  // 00314828 ret 0x04
}

// UIMenu_RestoreSelection (00314B20)
// the selection put back: the fallback (+0x24) when there is none; a selection whose item takes it is selected again
// (+0x88 with the index, 0), else the menu's +0x34; +0x32 reset; then by the flags (+0x2a) bit 0 the menu's +0x8c with
// the index, or bit 6 a jmp to its +0x1c. eax the last call's, or the caller's with the selection in ax
void UIMenu_RestoreSelection(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00314B20 push esi
    c.esi = c.ecx;  // 00314B21 mov esi, ecx
    if (uint32_t(R16(c.esi + 0x22u)) == 0xFFFFu) {  // 00314B28 jnz 0x00314B32
        SetLow16(c.eax, uint32_t(R16(c.esi + 0x24u)));  // 00314B2A mov ax, word ptr [esi+0x24]
        W16(c.esi + 0x22u, uint16_t((c.eax & 0xFFFF)));  // 00314B2E mov word ptr [esi+0x22], ax
    }
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x22u)));  // 00314B32 mov ax, word ptr [esi+0x22]
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_00314B61;  // 00314B3A jz 0x00314B61
    c.edx = R32(c.esi + 0x4u);  // 00314B3C mov edx, [esi+0x04]
    c.ecx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00314B3F movsx ecx, ax
    c.ecx = R32(c.edx + c.ecx * 4);  // 00314B42 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00314B45 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x24u), 0x00314B4A);  // 00314B47 call [eax+0x24]
    if ((c.eax & 0xFF) != 0) goto loc_00314B61;  // 00314B4C jnz 0x00314B61
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00314B4E movsx eax, word ptr [esi+0x22]
    c.edx = R32(c.esi);  // 00314B52 mov edx, [esi]
    Push(c, 0x0u);  // 00314B54 push 0x00
    Push(c, c.eax);  // 00314B56 push eax
    c.ecx = c.esi;  // 00314B57 mov ecx, esi
    CallAt(c, R32(c.edx + 0x88u), 0x00314B5F);  // 00314B59 call [edx+0x88]
    goto loc_00314B68;  // 00314B5F jmp 0x00314B68
loc_00314B61:
    c.edx = R32(c.esi);  // 00314B61 mov edx, [esi]
    c.ecx = c.esi;  // 00314B63 mov ecx, esi
    CallAt(c, R32(c.edx + 0x34u), 0x00314B68);  // 00314B65 call [edx+0x34]
loc_00314B68:
    ua = uint32_t(R8(c.esi + 0x2Au)); ub = 0x1u;
    W8(c.esi + 0x32u, uint8_t(0xFFu));  // 00314B6C mov byte ptr [esi+0x32], 0xFF
    if ((ua & ub) == 0) goto loc_00314B83;  // 00314B70 jz 0x00314B83
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00314B72 movsx ecx, word ptr [esi+0x22]
    c.eax = R32(c.esi);  // 00314B76 mov eax, [esi]
    Push(c, c.ecx);  // 00314B78 push ecx
    c.ecx = c.esi;  // 00314B79 mov ecx, esi
    CallAt(c, R32(c.eax + 0x8Cu), 0x00314B81);  // 00314B7B call [eax+0x8C]
loc_00314B81:
    c.esi = Pop(c);  // 00314B81 pop esi
    return Ret(c);  // 00314B82 ret
loc_00314B83:
    c.edx = 0u;  // 00314B83 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x2Au)));  // 00314B85 mov dl, byte ptr [esi+0x2A]
    c.edx = c.edx >> 6u;  // 00314B88 shr edx, 0x06
    if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_00314B81;  // 00314B8E jz 0x00314B81
    c.eax = R32(c.esi);  // 00314B90 mov eax, [esi]
    c.ecx = c.esi;  // 00314B92 mov ecx, esi
    c.esi = Pop(c);  // 00314B94 pop esi
    return Jump(c, R32(c.eax + 0x1Cu));  // 00314B95 jmp [eax+0x1C]
}

// UIMenu_Update (00314BA0)
// a menu's update (the time on the stack): when its timer runs (flag bit 7, +0x32 not 0xff) the time is taken off it,
// and once it is used up (0 or less) the menu's timer method (+0xc0) runs and the timer starts again (0x83ebf8, or
// 0x83edd0 with flag bit 8); then every item updated (+0x10, the time). xmm0 and eax as the game's code leaves them
void UIMenu_Update(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.esi);  // 00314BA0 push esi
    c.eax = 0u;  // 00314BA1 xor eax, eax
    c.esi = c.ecx;  // 00314BA3 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x2Au)));  // 00314BA5 mov al, byte ptr [esi+0x2A]
    Push(c, c.edi);  // 00314BA8 push edi
    c.eax = c.eax >> 7u;  // 00314BA9 shr eax, 0x07
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_00314BFD;  // 00314BAE jz 0x00314BFD
    if (uint32_t(R8(c.esi + 0x32u)) == 0xFFu) goto loc_00314BFD;  // 00314BB4 jz 0x00314BFD
    LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 00314BB6 movss xmm0, dword ptr [esi+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xCu);  // 00314BBB subss xmm0, [esp+0x0C]
    c.xmm[1] = X86Xmm{};  // 00314BC1 xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 00314BC7 movss [esi+0x1C], xmm0
    if (!(fa >= fb)) goto loc_00314BFD;  // 00314BCC jb 0x00314BFD
    c.edx = R32(c.esi);  // 00314BCE mov edx, [esi]
    CallAt(c, R32(c.edx + 0xC0u), 0x00314BD6);  // 00314BD0 call [edx+0xC0]
    LoadSS(c, 0, R32(0x83EBF8u));  // 00314BD6 movss xmm0, dword ptr [0x0083EBF8]
    c.eax = 0u;  // 00314BDE xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x2Au)));  // 00314BE0 mov ax, word ptr [esi+0x2A]
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 00314BE4 movss [esi+0x1C], xmm0
    c.eax = c.eax >> 8u;  // 00314BE9 shr eax, 0x08
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_00314BFD;  // 00314BEE jz 0x00314BFD
    LoadSS(c, 0, R32(0x83EDD0u));  // 00314BF0 movss xmm0, dword ptr [0x0083EDD0]
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 00314BF8 movss [esi+0x1C], xmm0
loc_00314BFD:
    c.edi = 0u;  // 00314BFD xor edi, edi
    if (int16_t(uint32_t(R16(c.esi + 0x26u))) <= int16_t((c.edi & 0xFFFF))) goto loc_00314C26;  // 00314C03 jle 0x00314C26
    Push(c, c.ebx);  // 00314C05 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00314C06 mov ebx, [esp+0x10]
    // 00314C0A lea ebx, [ebx] (filler)
loc_00314C10:
    c.ecx = R32(c.esi + 0x4u);  // 00314C10 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.edi * 4);  // 00314C13 mov ecx, [ecx+edi*4]
    c.edx = R32(c.ecx);  // 00314C16 mov edx, [ecx]
    Push(c, c.ebx);  // 00314C18 push ebx
    CallAt(c, R32(c.edx + 0x10u), 0x00314C1C);  // 00314C19 call [edx+0x10]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 00314C1C movsx eax, word ptr [esi+0x26]
    c.edi = c.edi + 1u;  // 00314C20 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00314C10;  // 00314C23 jl 0x00314C10
    c.ebx = Pop(c);  // 00314C25 pop ebx
loc_00314C26:
    c.edi = Pop(c);  // 00314C26 pop edi
    c.esi = Pop(c);  // 00314C27 pop esi
    return Ret(c, 0x4);  // 00314C28 ret 0x04
}

// UIMenu_Draw (00314C30)
// a menu's items drawn (+0xc). All of them, those hidden (+0x24) skipped when flag bit 6 is set; with a scrolling
// window (bit 0) as many as are shown (+0x28) from the first shown (+0x20) on, hidden ones skipped (bit 6), past the
// last back to the first when the window wraps (bit 1; without, the index past the last is drawn as the game's code
// does). eax as the game's code leaves it
void UIMenu_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00314C30 push esi
    c.esi = c.ecx;  // 00314C31 mov esi, ecx
    ua = uint32_t(R8(c.esi + 0x2Au)); ub = 0x1u;
    Push(c, c.edi);  // 00314C37 push edi
    if ((ua & ub) != 0) goto loc_00314C78;  // 00314C38 jnz 0x00314C78
    c.edi = 0u;  // 00314C3A xor edi, edi
    if (int16_t(uint32_t(R16(c.esi + 0x26u))) <= int16_t((c.edi & 0xFFFF))) goto loc_00314CD8;  // 00314C40 jle 0x00314CD8
loc_00314C46:
    c.eax = 0u;  // 00314C46 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x2Au)));  // 00314C48 mov al, byte ptr [esi+0x2A]
    c.eax = c.eax >> 6u;  // 00314C4B shr eax, 0x06
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00314C50 jz 0x00314C61
        c.ecx = R32(c.esi + 0x4u);  // 00314C52 mov ecx, [esi+0x04]
        c.ecx = R32(c.ecx + c.edi * 4);  // 00314C55 mov ecx, [ecx+edi*4]
        c.edx = R32(c.ecx);  // 00314C58 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x24u), 0x00314C5D);  // 00314C5A call [edx+0x24]
        if ((c.eax & 0xFF) != 0) goto loc_00314C6C;  // 00314C5F jnz 0x00314C6C
    }
    c.eax = R32(c.esi + 0x4u);  // 00314C61 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + c.edi * 4);  // 00314C64 mov ecx, [eax+edi*4]
    c.edx = R32(c.ecx);  // 00314C67 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x00314C6C);  // 00314C69 call [edx+0x0C]
loc_00314C6C:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 00314C6C movsx eax, word ptr [esi+0x26]
    c.edi = c.edi + 1u;  // 00314C70 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00314C46;  // 00314C73 jl 0x00314C46
    c.edi = Pop(c);  // 00314C75 pop edi
    c.esi = Pop(c);  // 00314C76 pop esi
    return Ret(c);  // 00314C77 ret
loc_00314C78:
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x20u)))));  // 00314C78 movsx edi, word ptr [esi+0x20]
    Push(c, c.ebx);  // 00314C7C push ebx
    c.ebx = 0u;  // 00314C7D xor ebx, ebx
    if (int16_t(uint32_t(R16(c.esi + 0x28u))) <= int16_t((c.ebx & 0xFFFF))) goto loc_00314CD7;  // 00314C83 jle 0x00314CD7
loc_00314C85:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 00314C85 movsx ecx, word ptr [esi+0x26]
    if (int32_t(c.edi) < int32_t(c.ecx)) {  // 00314C8B jnl 0x00314CA9
        c.edx = 0u;  // 00314C8D xor edx, edx
        SetLow8(c.edx, uint32_t(R8(c.esi + 0x2Au)));  // 00314C8F mov dl, byte ptr [esi+0x2A]
        c.edx = c.edx >> 6u;  // 00314C92 shr edx, 0x06
        if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_00314CC2;  // 00314C98 jz 0x00314CC2
        c.eax = R32(c.esi + 0x4u);  // 00314C9A mov eax, [esi+0x04]
        c.ecx = R32(c.eax + c.edi * 4);  // 00314C9D mov ecx, [eax+edi*4]
        c.edx = R32(c.ecx);  // 00314CA0 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x24u), 0x00314CA5);  // 00314CA2 call [edx+0x24]
        if ((c.eax & 0xFF) == 0) goto loc_00314CC2;  // 00314CA7 jz 0x00314CC2
    }
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 00314CA9 movsx eax, word ptr [esi+0x26]
    c.edi = c.edi + 1u;  // 00314CAD inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00314C85;  // 00314CB0 jl 0x00314C85
    c.ecx = 0u;  // 00314CB2 xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x2Au)));  // 00314CB4 mov cl, byte ptr [esi+0x2A]
    c.ecx = c.ecx >> 1u;  // 00314CB7 shr ecx, 0x01
    if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_00314CC2;  // 00314CBC jz 0x00314CC2
    c.edi = 0u;  // 00314CBE xor edi, edi
    goto loc_00314C85;  // 00314CC0 jmp 0x00314C85
loc_00314CC2:
    c.edx = R32(c.esi + 0x4u);  // 00314CC2 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.edi * 4);  // 00314CC5 mov ecx, [edx+edi*4]
    c.eax = R32(c.ecx);  // 00314CC8 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xCu), 0x00314CCD);  // 00314CCA call [eax+0x0C]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x28u)))));  // 00314CCD movsx ecx, word ptr [esi+0x28]
    c.ebx = c.ebx + 1u;  // 00314CD1 inc ebx
    c.edi = c.edi + 1u;  // 00314CD2 inc edi
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_00314C85;  // 00314CD5 jl 0x00314C85
loc_00314CD7:
    c.ebx = Pop(c);  // 00314CD7 pop ebx
loc_00314CD8:
    c.edi = Pop(c);  // 00314CD8 pop edi
    c.esi = Pop(c);  // 00314CD9 pop esi
    return Ret(c);  // 00314CDA ret
}

// FrontEndMenu_Construct (00336AD0)
// FrontEndMenu_Construct: the front end's screen manager (vtable 0x0082905c, room for 21 screens) and its screens: a
// blank menu (vtable 0x008297f0), the two main menus, an options menu (0x00829348), the gameplay, controller, screen,
// sound, bonus, profile and chapter menus, a grid menu (0x00828c50), the special and live menus, each added in turn;
// two full-screen quads (the left and right halves of 640 by 480) at depth 300, its fields cleared, its +0x18 method
// run, then each screen's +0x1c method
void FrontEndMenu_Construct(X86Context& c) {
    Push(c, c.ebx);  // 00336AD0 push ebx
    Push(c, c.ebp);  // 00336AD1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00336AD2 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00336AD6 push esi
    Push(c, c.edi);  // 00336AD7 push edi
    c.ebx = 0u;  // 00336AD8 xor ebx, ebx
    Push(c, c.ebx);  // 00336ADA push ebx
    c.eax = 0x15u;  // 00336ADB mov eax, 0x15
    c.esi = c.ebp;  // 00336AE0 mov esi, ebp
    CallAt(c, 0x003147D0, 0x00336AE7);  // 00336AE2 call 0x003147D0
    Push(c, 0x44u);  // 00336AE7 push 0x44
    W32(c.ebp, 0x82905Cu);  // 00336AE9 mov dword ptr [ebp], 0x82905C
    CallAt(c, 0x00042C10, 0x00336AF5);  // 00336AF0 call 0x00042C10
    c.esi = c.eax;  // 00336AF5 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00336AF7 add esp, 0x04
    if (c.esi != c.ebx) {  // 00336AFC jz 0x00336B33
        Push(c, c.ebx);  // 00336AFE push ebx
        Push(c, 0x8u);  // 00336AFF push 0x08
        Push(c, 0xF0u);  // 00336B01 push 0xF0
        Push(c, 0x140u);  // 00336B06 push 0x140
        Push(c, c.ebp);  // 00336B0B push ebp
        c.edi = 0u;  // 00336B0C xor edi, edi
        CallAt(c, 0x00315210, 0x00336B13);  // 00336B0E call 0x00315210
        c.xmm[0] = X86Xmm{};  // 00336B13 xorps xmm0, xmm0
        W8(c.esi + 0x2Au, uint8_t(uint32_t(R8(c.esi + 0x2Au)) | 0x40u));  // 00336B16 or byte ptr [esi+0x2A], 0x40
        W32(c.esi, 0x8297F0u);  // 00336B1A mov dword ptr [esi], 0x8297F0
        W8(c.esi + 0x33u, uint8_t((c.ebx & 0xFF)));  // 00336B20 mov byte ptr [esi+0x33], bl
        W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 00336B23 movss [esi+0x38], xmm0
        W8(c.esi + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00336B28 mov byte ptr [esi+0x3C], bl
        W32(c.esi + 0x40u, c.ebx);  // 00336B2B mov [esi+0x40], ebx
        W32(c.esi + 0x34u, c.ebx);  // 00336B2E mov [esi+0x34], ebx
        goto loc_00336B35;  // 00336B31 jmp 0x00336B35
    }
    c.esi = 0u;  // 00336B33 xor esi, esi
loc_00336B35:
    c.eax = R32(c.ebp + 0x14u);  // 00336B35 mov eax, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x4u);  // 00336B38 mov ecx, [ebp+0x04]
    W32(c.ecx + c.eax * 4, c.esi);  // 00336B3B mov [ecx+eax*4], esi
    c.esi = R32(c.ebp + 0x14u);  // 00336B3E mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336B41 inc esi
    Push(c, 0x4Cu);  // 00336B42 push 0x4C
    W32(c.ebp + 0x14u, c.esi);  // 00336B44 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336B4C);  // 00336B47 call 0x00042C10
    c.ecx = c.eax;  // 00336B4C mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336B4E add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336B53 jz 0x00336B5E
        c.eax = c.ebp;  // 00336B55 mov eax, ebp
        CallAt(c, 0x003312F0, 0x00336B5C);  // 00336B57 call 0x003312F0
        goto loc_00336B60;  // 00336B5C jmp 0x00336B60
    }
    c.eax = 0u;  // 00336B5E xor eax, eax
loc_00336B60:
    c.edx = R32(c.ebp + 0x14u);  // 00336B60 mov edx, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x4u);  // 00336B63 mov ecx, [ebp+0x04]
    W32(c.ecx + c.edx * 4, c.eax);  // 00336B66 mov [ecx+edx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00336B69 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336B6C inc esi
    Push(c, 0x4Cu);  // 00336B6D push 0x4C
    W32(c.ebp + 0x14u, c.esi);  // 00336B6F mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336B77);  // 00336B72 call 0x00042C10
    c.ecx = c.eax;  // 00336B77 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336B79 add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336B7E jz 0x00336B89
        c.eax = c.ebp;  // 00336B80 mov eax, ebp
        CallAt(c, 0x00331210, 0x00336B87);  // 00336B82 call 0x00331210
        goto loc_00336B8B;  // 00336B87 jmp 0x00336B8B
    }
    c.eax = 0u;  // 00336B89 xor eax, eax
loc_00336B8B:
    c.edx = R32(c.ebp + 0x14u);  // 00336B8B mov edx, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x4u);  // 00336B8E mov ecx, [ebp+0x04]
    W32(c.ecx + c.edx * 4, c.eax);  // 00336B91 mov [ecx+edx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00336B94 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336B97 inc esi
    Push(c, 0x40u);  // 00336B98 push 0x40
    W32(c.ebp + 0x14u, c.esi);  // 00336B9A mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336BA2);  // 00336B9D call 0x00042C10
    c.esi = c.eax;  // 00336BA2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00336BA4 add esp, 0x04
    if (c.esi != c.ebx) {  // 00336BA9 jz 0x00336BDC
        Push(c, c.ebx);  // 00336BAB push ebx
        Push(c, 0x8u);  // 00336BAC push 0x08
        Push(c, 0xF0u);  // 00336BAE push 0xF0
        Push(c, 0x140u);  // 00336BB3 push 0x140
        Push(c, c.ebp);  // 00336BB8 push ebp
        c.edi = 0x3u;  // 00336BB9 mov edi, 0x03
        CallAt(c, 0x00315210, 0x00336BC3);  // 00336BBE call 0x00315210
        W8(c.esi + 0x2Au, uint8_t(uint32_t(R8(c.esi + 0x2Au)) | 0x80u));  // 00336BC3 or byte ptr [esi+0x2A], 0x80
        W32(c.esi, 0x829348u);  // 00336BC7 mov dword ptr [esi], 0x829348
        W8(c.esi + 0x33u, uint8_t(0x7u));  // 00336BCD mov byte ptr [esi+0x33], 0x07
        W32(c.esi + 0x34u, c.ebx);  // 00336BD1 mov [esi+0x34], ebx
        W32(c.esi + 0x38u, c.ebx);  // 00336BD4 mov [esi+0x38], ebx
        W32(c.esi + 0x3Cu, c.ebx);  // 00336BD7 mov [esi+0x3C], ebx
        goto loc_00336BDE;  // 00336BDA jmp 0x00336BDE
    }
    c.esi = 0u;  // 00336BDC xor esi, esi
loc_00336BDE:
    c.edx = R32(c.ebp + 0x14u);  // 00336BDE mov edx, [ebp+0x14]
    c.eax = R32(c.ebp + 0x4u);  // 00336BE1 mov eax, [ebp+0x04]
    W32(c.eax + c.edx * 4, c.esi);  // 00336BE4 mov [eax+edx*4], esi
    c.esi = R32(c.ebp + 0x14u);  // 00336BE7 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336BEA inc esi
    Push(c, 0x8Cu);  // 00336BEB push 0x8C
    W32(c.ebp + 0x14u, c.esi);  // 00336BF0 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336BF8);  // 00336BF3 call 0x00042C10
    c.ecx = c.eax;  // 00336BF8 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336BFA add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336BFF jz 0x00336C0A
        c.eax = c.ebp;  // 00336C01 mov eax, ebp
        CallAt(c, 0x00331150, 0x00336C08);  // 00336C03 call 0x00331150
        goto loc_00336C0C;  // 00336C08 jmp 0x00336C0C
    }
    c.eax = 0u;  // 00336C0A xor eax, eax
loc_00336C0C:
    c.ecx = R32(c.ebp + 0x14u);  // 00336C0C mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x4u);  // 00336C0F mov edx, [ebp+0x04]
    W32(c.edx + c.ecx * 4, c.eax);  // 00336C12 mov [edx+ecx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00336C15 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336C18 inc esi
    Push(c, 0xD8u);  // 00336C19 push 0xD8
    W32(c.ebp + 0x14u, c.esi);  // 00336C1E mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336C26);  // 00336C21 call 0x00042C10
    c.ecx = c.eax;  // 00336C26 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336C28 add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336C2D jz 0x00336C38
        c.eax = c.ebp;  // 00336C2F mov eax, ebp
        CallAt(c, 0x003310D0, 0x00336C36);  // 00336C31 call 0x003310D0
        goto loc_00336C3A;  // 00336C36 jmp 0x00336C3A
    }
    c.eax = 0u;  // 00336C38 xor eax, eax
loc_00336C3A:
    c.ecx = R32(c.ebp + 0x14u);  // 00336C3A mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x4u);  // 00336C3D mov edx, [ebp+0x04]
    W32(c.edx + c.ecx * 4, c.eax);  // 00336C40 mov [edx+ecx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00336C43 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336C46 inc esi
    Push(c, 0x5Cu);  // 00336C47 push 0x5C
    W32(c.ebp + 0x14u, c.esi);  // 00336C49 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336C51);  // 00336C4C call 0x00042C10
    c.ecx = c.eax;  // 00336C51 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336C53 add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336C58 jz 0x00336C63
        c.eax = c.ebp;  // 00336C5A mov eax, ebp
        CallAt(c, 0x00330FD0, 0x00336C61);  // 00336C5C call 0x00330FD0
        goto loc_00336C65;  // 00336C61 jmp 0x00336C65
    }
    c.eax = 0u;  // 00336C63 xor eax, eax
loc_00336C65:
    c.ecx = R32(c.ebp + 0x14u);  // 00336C65 mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x4u);  // 00336C68 mov edx, [ebp+0x04]
    W32(c.edx + c.ecx * 4, c.eax);  // 00336C6B mov [edx+ecx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00336C6E mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336C71 inc esi
    Push(c, 0x44u);  // 00336C72 push 0x44
    W32(c.ebp + 0x14u, c.esi);  // 00336C74 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336C7C);  // 00336C77 call 0x00042C10
    c.ecx = c.eax;  // 00336C7C mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336C7E add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336C83 jz 0x00336C8E
        c.eax = c.ebp;  // 00336C85 mov eax, ebp
        CallAt(c, 0x00330F80, 0x00336C8C);  // 00336C87 call 0x00330F80
        goto loc_00336C90;  // 00336C8C jmp 0x00336C90
    }
    c.eax = 0u;  // 00336C8E xor eax, eax
loc_00336C90:
    c.ecx = R32(c.ebp + 0x14u);  // 00336C90 mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x4u);  // 00336C93 mov edx, [ebp+0x04]
    W32(c.edx + c.ecx * 4, c.eax);  // 00336C96 mov [edx+ecx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00336C99 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336C9C inc esi
    Push(c, 0x108u);  // 00336C9D push 0x108
    W32(c.ebp + 0x14u, c.esi);  // 00336CA2 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336CAA);  // 00336CA5 call 0x00042C10
    c.ecx = c.eax;  // 00336CAA mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336CAC add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336CB1 jz 0x00336CBC
        c.eax = c.ebp;  // 00336CB3 mov eax, ebp
        CallAt(c, 0x00330DE0, 0x00336CBA);  // 00336CB5 call 0x00330DE0
        goto loc_00336CBE;  // 00336CBA jmp 0x00336CBE
    }
    c.eax = 0u;  // 00336CBC xor eax, eax
loc_00336CBE:
    c.ecx = R32(c.ebp + 0x14u);  // 00336CBE mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x4u);  // 00336CC1 mov edx, [ebp+0x04]
    W32(c.edx + c.ecx * 4, c.eax);  // 00336CC4 mov [edx+ecx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00336CC7 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336CCA inc esi
    Push(c, 0xF4u);  // 00336CCB push 0xF4
    W32(c.ebp + 0x14u, c.esi);  // 00336CD0 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336CD8);  // 00336CD3 call 0x00042C10
    c.ecx = c.eax;  // 00336CD8 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336CDA add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336CDF jz 0x00336CEA
        c.eax = c.ebp;  // 00336CE1 mov eax, ebp
        CallAt(c, 0x00330D60, 0x00336CE8);  // 00336CE3 call 0x00330D60
        goto loc_00336CEC;  // 00336CE8 jmp 0x00336CEC
    }
    c.eax = 0u;  // 00336CEA xor eax, eax
loc_00336CEC:
    c.ecx = R32(c.ebp + 0x14u);  // 00336CEC mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x4u);  // 00336CEF mov edx, [ebp+0x04]
    W32(c.edx + c.ecx * 4, c.eax);  // 00336CF2 mov [edx+ecx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00336CF5 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336CF8 inc esi
    Push(c, 0x194u);  // 00336CF9 push 0x194
    W32(c.ebp + 0x14u, c.esi);  // 00336CFE mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336D06);  // 00336D01 call 0x00042C10
    c.ecx = c.eax;  // 00336D06 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336D08 add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336D0D jz 0x00336D18
        c.eax = c.ebp;  // 00336D0F mov eax, ebp
        CallAt(c, 0x00330C40, 0x00336D16);  // 00336D11 call 0x00330C40
        goto loc_00336D1A;  // 00336D16 jmp 0x00336D1A
    }
    c.eax = 0u;  // 00336D18 xor eax, eax
loc_00336D1A:
    c.ecx = R32(c.ebp + 0x14u);  // 00336D1A mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x4u);  // 00336D1D mov edx, [ebp+0x04]
    W32(c.edx + c.ecx * 4, c.eax);  // 00336D20 mov [edx+ecx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00336D23 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336D26 inc esi
    Push(c, 0x1D4u);  // 00336D27 push 0x1D4
    W32(c.ebp + 0x14u, c.esi);  // 00336D2C mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336D34);  // 00336D2F call 0x00042C10
    c.ecx = c.eax;  // 00336D34 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336D36 add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336D3B jz 0x00336D46
        c.eax = c.ebp;  // 00336D3D mov eax, ebp
        CallAt(c, 0x00330BB0, 0x00336D44);  // 00336D3F call 0x00330BB0
        goto loc_00336D48;  // 00336D44 jmp 0x00336D48
    }
    c.eax = 0u;  // 00336D46 xor eax, eax
loc_00336D48:
    c.ecx = R32(c.ebp + 0x14u);  // 00336D48 mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x4u);  // 00336D4B mov edx, [ebp+0x04]
    W32(c.edx + c.ecx * 4, c.eax);  // 00336D4E mov [edx+ecx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00336D51 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336D54 inc esi
    Push(c, 0x20Cu);  // 00336D55 push 0x20C
    W32(c.ebp + 0x14u, c.esi);  // 00336D5A mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336D62);  // 00336D5D call 0x00042C10
    c.ecx = c.eax;  // 00336D62 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336D64 add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336D69 jz 0x00336D74
        c.eax = c.ebp;  // 00336D6B mov eax, ebp
        CallAt(c, 0x00330AB0, 0x00336D72);  // 00336D6D call 0x00330AB0
        goto loc_00336D76;  // 00336D72 jmp 0x00336D76
    }
    c.eax = 0u;  // 00336D74 xor eax, eax
loc_00336D76:
    c.ecx = R32(c.ebp + 0x14u);  // 00336D76 mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x4u);  // 00336D79 mov edx, [ebp+0x04]
    W32(c.edx + c.ecx * 4, c.eax);  // 00336D7C mov [edx+ecx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00336D7F mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336D82 inc esi
    Push(c, 0x54u);  // 00336D83 push 0x54
    W32(c.ebp + 0x14u, c.esi);  // 00336D85 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336D8D);  // 00336D88 call 0x00042C10
    c.esi = c.eax;  // 00336D8D mov esi, eax
    c.esp = c.esp + 0x4u;  // 00336D8F add esp, 0x04
    if (c.esi != c.ebx) {  // 00336D94 jz 0x00336DC1
        Push(c, c.ebx);  // 00336D96 push ebx
        Push(c, c.ebp);  // 00336D97 push ebp
        c.edi = 0x3u;  // 00336D98 mov edi, 0x03
        CallAt(c, 0x00331DC0, 0x00336DA2);  // 00336D9D call 0x00331DC0
        W32(c.esi, 0x828C50u);  // 00336DA2 mov dword ptr [esi], 0x828C50
        W8(c.esi + 0x33u, uint8_t((c.ebx & 0xFF)));  // 00336DA8 mov byte ptr [esi+0x33], bl
        W32(c.esi + 0x34u, c.ebx);  // 00336DAB mov [esi+0x34], ebx
        W32(c.esi + 0x38u, c.ebx);  // 00336DAE mov [esi+0x38], ebx
        W32(c.esi + 0x48u, 0xFFFFFFFFu);  // 00336DB1 mov dword ptr [esi+0x48], 0xFFFFFFFF
        W32(c.esi + 0x50u, 0x1u);  // 00336DB8 mov dword ptr [esi+0x50], 0x01
        goto loc_00336DC3;  // 00336DBF jmp 0x00336DC3
    }
    c.esi = 0u;  // 00336DC1 xor esi, esi
loc_00336DC3:
    c.eax = R32(c.ebp + 0x14u);  // 00336DC3 mov eax, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x4u);  // 00336DC6 mov ecx, [ebp+0x04]
    W32(c.ecx + c.eax * 4, c.esi);  // 00336DC9 mov [ecx+eax*4], esi
    c.esi = R32(c.ebp + 0x14u);  // 00336DCC mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336DCF inc esi
    Push(c, 0x1B4u);  // 00336DD0 push 0x1B4
    W32(c.ebp + 0x14u, c.esi);  // 00336DD5 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336DDD);  // 00336DD8 call 0x00042C10
    c.ecx = c.eax;  // 00336DDD mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336DDF add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336DE4 jz 0x00336DEF
        c.eax = c.ebp;  // 00336DE6 mov eax, ebp
        CallAt(c, 0x00335570, 0x00336DED);  // 00336DE8 call 0x00335570
        goto loc_00336DF1;  // 00336DED jmp 0x00336DF1
    }
    c.eax = 0u;  // 00336DEF xor eax, eax
loc_00336DF1:
    c.edx = R32(c.ebp + 0x14u);  // 00336DF1 mov edx, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x4u);  // 00336DF4 mov ecx, [ebp+0x04]
    W32(c.ecx + c.edx * 4, c.eax);  // 00336DF7 mov [ecx+edx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00336DFA mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336DFD inc esi
    Push(c, 0x9Cu);  // 00336DFE push 0x9C
    W32(c.ebp + 0x14u, c.esi);  // 00336E03 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336E0B);  // 00336E06 call 0x00042C10
    c.ecx = c.eax;  // 00336E0B mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336E0D add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336E12 jz 0x00336E1D
        c.eax = c.ebp;  // 00336E14 mov eax, ebp
        CallAt(c, 0x003308F0, 0x00336E1B);  // 00336E16 call 0x003308F0
        goto loc_00336E1F;  // 00336E1B jmp 0x00336E1F
    }
    c.eax = 0u;  // 00336E1D xor eax, eax
loc_00336E1F:
    c.edx = R32(c.ebp + 0x14u);  // 00336E1F mov edx, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x4u);  // 00336E22 mov ecx, [ebp+0x04]
    W32(c.ecx + c.edx * 4, c.eax);  // 00336E25 mov [ecx+edx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00336E28 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336E2B inc esi
    Push(c, 0x44u);  // 00336E2C push 0x44
    W32(c.ebp + 0x14u, c.esi);  // 00336E2E mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336E36);  // 00336E31 call 0x00042C10
    c.ecx = c.eax;  // 00336E36 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336E38 add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336E3D jz 0x00336E48
        c.eax = c.ebp;  // 00336E3F mov eax, ebp
        CallAt(c, 0x003308A0, 0x00336E46);  // 00336E41 call 0x003308A0
        goto loc_00336E4A;  // 00336E46 jmp 0x00336E4A
    }
    c.eax = 0u;  // 00336E48 xor eax, eax
loc_00336E4A:
    c.edx = R32(c.ebp + 0x14u);  // 00336E4A mov edx, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x4u);  // 00336E4D mov ecx, [ebp+0x04]
    W32(c.ecx + c.edx * 4, c.eax);  // 00336E50 mov [ecx+edx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00336E53 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336E56 inc esi
    Push(c, 0x1B8u);  // 00336E57 push 0x1B8
    W32(c.ebp + 0x14u, c.esi);  // 00336E5C mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336E64);  // 00336E5F call 0x00042C10
    c.ecx = c.eax;  // 00336E64 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336E66 add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336E6B jz 0x00336E76
        c.eax = c.ebp;  // 00336E6D mov eax, ebp
        CallAt(c, 0x00333380, 0x00336E74);  // 00336E6F call 0x00333380
        goto loc_00336E78;  // 00336E74 jmp 0x00336E78
    }
    c.eax = 0u;  // 00336E76 xor eax, eax
loc_00336E78:
    c.edx = R32(c.ebp + 0x14u);  // 00336E78 mov edx, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x4u);  // 00336E7B mov ecx, [ebp+0x04]
    W32(c.ecx + c.edx * 4, c.eax);  // 00336E7E mov [ecx+edx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00336E81 mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336E84 inc esi
    Push(c, 0xDCu);  // 00336E85 push 0xDC
    W32(c.ebp + 0x14u, c.esi);  // 00336E8A mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336E92);  // 00336E8D call 0x00042C10
    c.ecx = c.eax;  // 00336E92 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336E94 add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336E99 jz 0x00336EA4
        c.eax = c.ebp;  // 00336E9B mov eax, ebp
        CallAt(c, 0x003305E0, 0x00336EA2);  // 00336E9D call 0x003305E0
        goto loc_00336EA6;  // 00336EA2 jmp 0x00336EA6
    }
    c.eax = 0u;  // 00336EA4 xor eax, eax
loc_00336EA6:
    c.edx = R32(c.ebp + 0x14u);  // 00336EA6 mov edx, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x4u);  // 00336EA9 mov ecx, [ebp+0x04]
    W32(c.ecx + c.edx * 4, c.eax);  // 00336EAC mov [ecx+edx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00336EAF mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336EB2 inc esi
    Push(c, 0x148u);  // 00336EB3 push 0x148
    W32(c.ebp + 0x14u, c.esi);  // 00336EB8 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336EC0);  // 00336EBB call 0x00042C10
    c.ecx = c.eax;  // 00336EC0 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336EC2 add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336EC7 jz 0x00336ED2
        c.eax = c.ebp;  // 00336EC9 mov eax, ebp
        CallAt(c, 0x00330560, 0x00336ED0);  // 00336ECB call 0x00330560
        goto loc_00336ED4;  // 00336ED0 jmp 0x00336ED4
    }
    c.eax = 0u;  // 00336ED2 xor eax, eax
loc_00336ED4:
    c.edx = R32(c.ebp + 0x14u);  // 00336ED4 mov edx, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x4u);  // 00336ED7 mov ecx, [ebp+0x04]
    W32(c.ecx + c.edx * 4, c.eax);  // 00336EDA mov [ecx+edx*4], eax
    c.esi = R32(c.ebp + 0x14u);  // 00336EDD mov esi, [ebp+0x14]
    c.esi = c.esi + 1u;  // 00336EE0 inc esi
    Push(c, 0x4Cu);  // 00336EE1 push 0x4C
    W32(c.ebp + 0x14u, c.esi);  // 00336EE3 mov [ebp+0x14], esi
    CallAt(c, 0x00042C10, 0x00336EEB);  // 00336EE6 call 0x00042C10
    c.ecx = c.eax;  // 00336EEB mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00336EED add esp, 0x04
    if (c.ecx != c.ebx) {  // 00336EF2 jz 0x00336EFD
        c.eax = c.ebp;  // 00336EF4 mov eax, ebp
        CallAt(c, 0x00223ED0, 0x00336EFB);  // 00336EF6 call 0x00223ED0
        goto loc_00336EFF;  // 00336EFB jmp 0x00336EFF
    }
    c.eax = 0u;  // 00336EFD xor eax, eax
loc_00336EFF:
    c.edx = R32(c.ebp + 0x14u);  // 00336EFF mov edx, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x4u);  // 00336F02 mov ecx, [ebp+0x04]
    W32(c.ecx + c.edx * 4, c.eax);  // 00336F05 mov [ecx+edx*4], eax
    c.ecx = R32(c.ebp + 0x14u);  // 00336F08 mov ecx, [ebp+0x14]
    c.ecx = c.ecx + 1u;  // 00336F0B inc ecx
    c.esi = c.ebp + 0x20u;  // 00336F0C lea esi, [ebp+0x20]
    Push(c, c.esi);  // 00336F0F push esi
    W32(c.ebp + 0x14u, c.ecx);  // 00336F10 mov [ebp+0x14], ecx
    CallAt(c, 0x0005DDB0, 0x00336F18);  // 00336F13 call 0x0005DDB0
    c.edi = c.ebp + 0x84u;  // 00336F18 lea edi, [ebp+0x84]
    Push(c, c.edi);  // 00336F1E push edi
    CallAt(c, 0x0005DDB0, 0x00336F24);  // 00336F1F call 0x0005DDB0
    Push(c, 0x43A00000u);  // 00336F24 push 0x43A00000
    Push(c, 0x44200000u);  // 00336F29 push 0x44200000
    Push(c, c.ebx);  // 00336F2E push ebx
    Push(c, c.ebx);  // 00336F2F push ebx
    Push(c, c.esi);  // 00336F30 push esi
    CallAt(c, 0x0005DED0, 0x00336F36);  // 00336F31 call 0x0005DED0
    Push(c, 0x43F00000u);  // 00336F36 push 0x43F00000
    Push(c, 0x44200000u);  // 00336F3B push 0x44200000
    Push(c, 0x43A00000u);  // 00336F40 push 0x43A00000
    Push(c, c.ebx);  // 00336F45 push ebx
    Push(c, c.edi);  // 00336F46 push edi
    CallAt(c, 0x0005DED0, 0x00336F4C);  // 00336F47 call 0x0005DED0
    c.edx = R32(c.ebp);  // 00336F4C mov edx, [ebp]
    c.esp = c.esp + 0x30u;  // 00336F4F add esp, 0x30
    c.ecx = c.ebp;  // 00336F52 mov ecx, ebp
    W8(c.ebp + 0xE8u, uint8_t((c.ebx & 0xFF)));  // 00336F54 mov byte ptr [ebp+0xE8], bl
    W8(c.ebp + 0xF5u, uint8_t(0x1u));  // 00336F5A mov byte ptr [ebp+0xF5], 0x01
    W8(c.ebp + 0xF4u, uint8_t((c.ebx & 0xFF)));  // 00336F61 mov byte ptr [ebp+0xF4], bl
    W32(c.ebp + 0xF0u, c.ebx);  // 00336F67 mov [ebp+0xF0], ebx
    W32(c.ebp + 0xECu, c.ebx);  // 00336F6D mov [ebp+0xEC], ebx
    W32(c.ebp + 0x1Cu, c.ebx);  // 00336F73 mov [ebp+0x1C], ebx
    W32(c.ebp + 0xCu, 0xFFFFFFFFu);  // 00336F76 mov dword ptr [ebp+0x0C], 0xFFFFFFFF
    CallAt(c, R32(c.edx + 0x18u), 0x00336F80);  // 00336F7D call [edx+0x18]
    if (int32_t(R32(c.ebp + 0x14u)) <= int32_t(c.ebx)) goto loc_00336F98;  // 00336F83 jle 0x00336F98
loc_00336F85:
    c.eax = R32(c.ebp + 0x4u);  // 00336F85 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + c.ebx * 4);  // 00336F88 mov ecx, [eax+ebx*4]
    c.edx = R32(c.ecx);  // 00336F8B mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x1Cu), 0x00336F90);  // 00336F8D call [edx+0x1C]
    c.eax = R32(c.ebp + 0x14u);  // 00336F90 mov eax, [ebp+0x14]
    c.ebx = c.ebx + 1u;  // 00336F93 inc ebx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00336F85;  // 00336F96 jl 0x00336F85
loc_00336F98:
    Push(c, 0x43960000u);  // 00336F98 push 0x43960000
    Push(c, c.esi);  // 00336F9D push esi
    CallAt(c, 0x0005DF20, 0x00336FA3);  // 00336F9E call 0x0005DF20
    Push(c, 0x43960000u);  // 00336FA3 push 0x43960000
    Push(c, c.edi);  // 00336FA8 push edi
    CallAt(c, 0x0005DF20, 0x00336FAE);  // 00336FA9 call 0x0005DF20
    c.esp = c.esp + 0x10u;  // 00336FAE add esp, 0x10
    c.edi = Pop(c);  // 00336FB1 pop edi
    c.esi = Pop(c);  // 00336FB2 pop esi
    c.eax = c.ebp;  // 00336FB3 mov eax, ebp
    c.ebp = Pop(c);  // 00336FB5 pop ebp
    c.ebx = Pop(c);  // 00336FB6 pop ebx
    return Ret(c, 0x4);  // 00336FB7 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00312F60) { decomp::exact::UIRoot_InitChapterTable(ctx); }
DECOMP_FUNC(00313120) { decomp::exact::LoadMenu_ShowMissions(ctx); }
DECOMP_FUNC(00313360) { decomp::exact::LoadMenu_ShowMissions_00313360(ctx); }
DECOMP_FUNC(003141C0) { decomp::exact::DialogMgr_DrawBackground(ctx); }
DECOMP_FUNC(00314750) { decomp::exact::UIScreenMgr_ReadStickDirections(ctx); }
DECOMP_FUNC(00314790) { decomp::exact::UIScreenMgr_Dtor(ctx); }
DECOMP_FUNC(003147D0) { decomp::exact::UIScreenMgr_Init(ctx); }
DECOMP_FUNC(00314B20) { decomp::exact::UIMenu_RestoreSelection(ctx); }
DECOMP_FUNC(00314BA0) { decomp::exact::UIMenu_Update(ctx); }
DECOMP_FUNC(00314C30) { decomp::exact::UIMenu_Draw(ctx); }
DECOMP_FUNC(00336AD0) { decomp::exact::FrontEndMenu_Construct(ctx); }
