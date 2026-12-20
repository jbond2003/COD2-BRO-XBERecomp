// script / TROINA mission section, agent 1 round 81: troina level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_troina_e3_ev3_radio_damage_Wait_6660C0 (006660C0): a piece of Bro_troina_e3__ev3_radio_damage (+0x830); the texts targetname, event4_mortar_hawkins, event4_mortar_kelly, event4_mortar_bloomfield, event4_mortar_redshirt; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x9221CC, 0x922AC0, 0x922AB8, 0x9226F8, 0x922210, 0x9221A4; an SEH frame
void BroLvl_troina_e3_ev3_radio_damage_Wait_6660C0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006660C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006660C6 push 0xFFFFFFFF
    Push(c, 0x358E8Cu);  // 006660C8 push 0x358E8C
    Push(c, c.eax);  // 006660CD push eax
    c.eax = R32(0x921F4Cu);  // 006660CE mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 006660D3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 006660DA sub esp, 0x68
    ua = c.eax;
    Push(c, c.ebx);  // 006660DF push ebx
    Push(c, c.esi);  // 006660E0 push esi
    Push(c, c.edi);  // 006660E1 push edi
    if (ua != 0) {  // 006660E2 jz 0x006660E9
        c.eax = c.eax + 0x4u;  // 006660E4 add eax, 0x04
        goto loc_006660EB;  // 006660E7 jmp 0x006660EB
    }
    c.eax = 0u;  // 006660E9 xor eax, eax
loc_006660EB:
    c.eax = R32(c.eax);  // 006660EB mov eax, [eax]
    Push(c, 0xD6CD4B2Du);  // 006660ED push 0xD6CD4B2D
    Push(c, c.eax);  // 006660F2 push eax
    CallAt(c, R32(0x922188u), 0x006660F9);  // 006660F3 call [0x00922188]
    c.eax = R32(0x921F4Cu);  // 006660F9 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8E1u)));  // 006660FE mov cl, byte ptr [eax+0x8E1]
    c.esp = c.esp + 0x8u;  // 00666104 add esp, 0x08
    if ((c.ecx & 0xFF) == 0x1u) goto loc_00666484;  // 0066610A jz 0x00666484
    Push(c, 0x41700000u);  // 00666110 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x0066611A);  // 00666115 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0066611A add esp, 0x04
    Push(c, 0x82DDA8u);  // 0066611D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00666122 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066612B);  // 00666126 call 0x0011EB50
    Push(c, 0x813B10u);  // 0066612B push 0x813B10
    c.ecx = c.esp + 0x10u;  // 00666130 lea ecx, [esp+0x10]
    W32(c.esp + 0x80u, 0x0u);  // 00666134 mov dword ptr [esp+0x80], 0x00
    CallAt(c, 0x0011EB50, 0x00666144);  // 0066613F call 0x0011EB50
    Push(c, 0x0u);  // 00666144 push 0x00
    Push(c, 0x0u);  // 00666146 push 0x00
    c.ecx = c.esp + 0x18u;  // 00666148 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0066614C push ecx
    c.edx = c.esp + 0x18u;  // 0066614D lea edx, [esp+0x18]
    Push(c, c.edx);  // 00666151 push edx
    W8(c.esp + 0x8Cu, uint8_t(0x1u));  // 00666152 mov byte ptr [esp+0x8C], 0x01
    CallAt(c, R32(0x9221CCu), 0x00666160);  // 0066615A call [0x009221CC]
    c.esi = c.eax;  // 00666160 mov esi, eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 00666162 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00666165 add esp, 0x10
    if (c.esi == c.edi) {  // 0066616A jnz 0x0066616E
        c.esi = 0u;  // 0066616C xor esi, esi
    }
    c.ecx = c.esp + 0xCu;  // 0066616E lea ecx, [esp+0x0C]
    W8(c.esp + 0x7Cu, uint8_t(0x0u));  // 00666172 mov byte ptr [esp+0x7C], 0x00
    CallAt(c, 0x0011D640, 0x0066617C);  // 00666177 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0066617C lea ecx, [esp+0x10]
    W32(c.esp + 0x7Cu, c.edi);  // 00666180 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00666189);  // 00666184 call 0x0011D640
    c.eax = c.esp + 0x44u;  // 00666189 lea eax, [esp+0x44]
    Push(c, c.esi);  // 0066618D push esi
    Push(c, c.eax);  // 0066618E push eax
    CallAt(c, R32(0x922AC0u), 0x00666195);  // 0066618F call [0x00922AC0]
    c.ecx = R32(c.eax);  // 00666195 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00666197 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0066619B mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0066619E mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 006661A2 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x58u;  // 006661A5 lea ecx, [esp+0x58]
    Push(c, c.esi);  // 006661A9 push esi
    Push(c, c.ecx);  // 006661AA push ecx
    W32(c.esp + 0x2Cu, c.eax);  // 006661AB mov [esp+0x2C], eax
    CallAt(c, R32(0x922AB8u), 0x006661B5);  // 006661AF call [0x00922AB8]
    c.edx = R32(c.eax);  // 006661B5 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 006661B7 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 006661BB mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 006661BE mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 006661C2 mov edx, [eax+0x08]
    c.eax = R32(0x921F4Cu);  // 006661C5 mov eax, [0x00921F4C]
    Push(c, 0x1u);  // 006661CA push 0x01
    W32(c.esp + 0x3Cu, c.edx);  // 006661CC mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8E8u);  // 006661D0 mov eax, [eax+0x8E8]
    c.ecx = c.esp + 0x28u;  // 006661D6 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006661DA push ecx
    c.edx = c.esp + 0x38u;  // 006661DB lea edx, [esp+0x38]
    Push(c, c.edx);  // 006661DF push edx
    Push(c, c.eax);  // 006661E0 push eax
    CallAt(c, R32(0x9226F8u), 0x006661E7);  // 006661E1 call [0x009226F8]
    c.esp = c.esp + 0x20u;  // 006661E7 add esp, 0x20
    Push(c, 0x82DDA8u);  // 006661EA push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 006661EF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006661F8);  // 006661F3 call 0x0011EB50
    c.ebx = 0x2u;  // 006661F8 mov ebx, 0x02
    Push(c, 0x813AFCu);  // 006661FD push 0x813AFC
    c.ecx = c.esp + 0x14u;  // 00666202 lea ecx, [esp+0x14]
    W32(c.esp + 0x80u, c.ebx);  // 00666206 mov [esp+0x80], ebx
    CallAt(c, 0x0011EB50, 0x00666212);  // 0066620D call 0x0011EB50
    Push(c, 0x0u);  // 00666212 push 0x00
    Push(c, 0x0u);  // 00666214 push 0x00
    c.eax = c.esp + 0x14u;  // 00666216 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0066621A push eax
    c.ecx = c.esp + 0x1Cu;  // 0066621B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0066621F push ecx
    W8(c.esp + 0x8Cu, uint8_t(0x3u));  // 00666220 mov byte ptr [esp+0x8C], 0x03
    CallAt(c, R32(0x9221CCu), 0x0066622E);  // 00666228 call [0x009221CC]
    c.esi = c.eax;  // 0066622E mov esi, eax
    c.esp = c.esp + 0x10u;  // 00666230 add esp, 0x10
    if (c.esi == c.edi) {  // 00666235 jnz 0x00666239
        c.esi = 0u;  // 00666237 xor esi, esi
    }
    c.ecx = c.esp + 0x10u;  // 00666239 lea ecx, [esp+0x10]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 0066623D mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x00666246);  // 00666241 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00666246 lea ecx, [esp+0x0C]
    W32(c.esp + 0x7Cu, c.edi);  // 0066624A mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00666253);  // 0066624E call 0x0011D640
    c.edx = c.esp + 0x50u;  // 00666253 lea edx, [esp+0x50]
    Push(c, c.esi);  // 00666257 push esi
    Push(c, c.edx);  // 00666258 push edx
    CallAt(c, R32(0x922AC0u), 0x0066625F);  // 00666259 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0066625F mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00666261 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00666265 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 00666268 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0066626C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x4Cu;  // 0066626F lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 00666273 push esi
    Push(c, c.ecx);  // 00666274 push ecx
    W32(c.esp + 0x38u, c.eax);  // 00666275 mov [esp+0x38], eax
    CallAt(c, R32(0x922AB8u), 0x0066627F);  // 00666279 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0066627F mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 00666281 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 00666285 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 00666288 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 0066628C mov edx, [eax+0x08]
    c.eax = R32(0x921F4Cu);  // 0066628F mov eax, [0x00921F4C]
    Push(c, 0x1u);  // 00666294 push 0x01
    W32(c.esp + 0x30u, c.edx);  // 00666296 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x840u);  // 0066629A mov eax, [eax+0x840]
    c.ecx = c.esp + 0x34u;  // 006662A0 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006662A4 push ecx
    c.edx = c.esp + 0x2Cu;  // 006662A5 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006662A9 push edx
    Push(c, c.eax);  // 006662AA push eax
    CallAt(c, R32(0x9226F8u), 0x006662B1);  // 006662AB call [0x009226F8]
    c.esp = c.esp + 0x20u;  // 006662B1 add esp, 0x20
    Push(c, 0x82DDA8u);  // 006662B4 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 006662B9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006662C2);  // 006662BD call 0x0011EB50
    c.ebx = 0x4u;  // 006662C2 mov ebx, 0x04
    Push(c, 0x813AE0u);  // 006662C7 push 0x813AE0
    c.ecx = c.esp + 0x14u;  // 006662CC lea ecx, [esp+0x14]
    W32(c.esp + 0x80u, c.ebx);  // 006662D0 mov [esp+0x80], ebx
    CallAt(c, 0x0011EB50, 0x006662DC);  // 006662D7 call 0x0011EB50
    Push(c, 0x0u);  // 006662DC push 0x00
    Push(c, 0x0u);  // 006662DE push 0x00
    c.eax = c.esp + 0x14u;  // 006662E0 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006662E4 push eax
    c.ecx = c.esp + 0x1Cu;  // 006662E5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006662E9 push ecx
    W8(c.esp + 0x8Cu, uint8_t(0x5u));  // 006662EA mov byte ptr [esp+0x8C], 0x05
    CallAt(c, R32(0x9221CCu), 0x006662F8);  // 006662F2 call [0x009221CC]
    c.esi = c.eax;  // 006662F8 mov esi, eax
    c.esp = c.esp + 0x10u;  // 006662FA add esp, 0x10
    if (c.esi == c.edi) {  // 006662FF jnz 0x00666303
        c.esi = 0u;  // 00666301 xor esi, esi
    }
    c.ecx = c.esp + 0x10u;  // 00666303 lea ecx, [esp+0x10]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 00666307 mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D640, 0x00666310);  // 0066630B call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00666310 lea ecx, [esp+0x0C]
    W32(c.esp + 0x7Cu, c.edi);  // 00666314 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x0066631D);  // 00666318 call 0x0011D640
    c.edx = c.esp + 0x50u;  // 0066631D lea edx, [esp+0x50]
    Push(c, c.esi);  // 00666321 push esi
    Push(c, c.edx);  // 00666322 push edx
    CallAt(c, R32(0x922AC0u), 0x00666329);  // 00666323 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 00666329 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0066632B mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0066632F mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 00666332 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00666336 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x4Cu;  // 00666339 lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 0066633D push esi
    Push(c, c.ecx);  // 0066633E push ecx
    W32(c.esp + 0x38u, c.eax);  // 0066633F mov [esp+0x38], eax
    CallAt(c, R32(0x922AB8u), 0x00666349);  // 00666343 call [0x00922AB8]
    c.edx = R32(c.eax);  // 00666349 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 0066634B mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 0066634F mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 00666352 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 00666356 mov edx, [eax+0x08]
    c.eax = R32(0x921F4Cu);  // 00666359 mov eax, [0x00921F4C]
    Push(c, 0x1u);  // 0066635E push 0x01
    W32(c.esp + 0x30u, c.edx);  // 00666360 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x854u);  // 00666364 mov eax, [eax+0x854]
    c.ecx = c.esp + 0x34u;  // 0066636A lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0066636E push ecx
    c.edx = c.esp + 0x2Cu;  // 0066636F lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00666373 push edx
    Push(c, c.eax);  // 00666374 push eax
    CallAt(c, R32(0x9226F8u), 0x0066637B);  // 00666375 call [0x009226F8]
    c.eax = R32(0x921F4Cu);  // 0066637B mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 00666380 mov eax, [eax+0x900]
    Push(c, c.eax);  // 00666386 push eax
    CallAt(c, R32(0x922210u), 0x0066638D);  // 00666387 call [0x00922210]
    c.esp = c.esp + 0x24u;  // 0066638D add esp, 0x24
    if (c.eax != 0) {  // 00666392 jz 0x00666463
        Push(c, 0x82DDA8u);  // 00666398 push 0x82DDA8
        c.ecx = c.esp + 0x10u;  // 0066639D lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006663A6);  // 006663A1 call 0x0011EB50
        c.ebx = 0x6u;  // 006663A6 mov ebx, 0x06
        Push(c, 0x813AC8u);  // 006663AB push 0x813AC8
        c.ecx = c.esp + 0x14u;  // 006663B0 lea ecx, [esp+0x14]
        W32(c.esp + 0x80u, c.ebx);  // 006663B4 mov [esp+0x80], ebx
        CallAt(c, 0x0011EB50, 0x006663C0);  // 006663BB call 0x0011EB50
        Push(c, 0x0u);  // 006663C0 push 0x00
        Push(c, 0x0u);  // 006663C2 push 0x00
        c.ecx = c.esp + 0x14u;  // 006663C4 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006663C8 push ecx
        c.edx = c.esp + 0x1Cu;  // 006663C9 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 006663CD push edx
        W8(c.esp + 0x8Cu, uint8_t(0x7u));  // 006663CE mov byte ptr [esp+0x8C], 0x07
        CallAt(c, R32(0x9221CCu), 0x006663DC);  // 006663D6 call [0x009221CC]
        c.esi = c.eax;  // 006663DC mov esi, eax
        c.esp = c.esp + 0x10u;  // 006663DE add esp, 0x10
        if (c.esi == c.edi) {  // 006663E3 jnz 0x006663E7
            c.esi = 0u;  // 006663E5 xor esi, esi
        }
        c.ecx = c.esp + 0x10u;  // 006663E7 lea ecx, [esp+0x10]
        W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 006663EB mov byte ptr [esp+0x7C], bl
        CallAt(c, 0x0011D640, 0x006663F4);  // 006663EF call 0x0011D640
        c.ecx = c.esp + 0xCu;  // 006663F4 lea ecx, [esp+0x0C]
        W32(c.esp + 0x7Cu, c.edi);  // 006663F8 mov [esp+0x7C], edi
        CallAt(c, 0x0011D640, 0x00666401);  // 006663FC call 0x0011D640
        c.eax = c.esp + 0x5Cu;  // 00666401 lea eax, [esp+0x5C]
        Push(c, c.esi);  // 00666405 push esi
        Push(c, c.eax);  // 00666406 push eax
        CallAt(c, R32(0x922AC0u), 0x0066640D);  // 00666407 call [0x00922AC0]
        c.ecx = R32(c.eax);  // 0066640D mov ecx, [eax]
        W32(c.esp + 0x34u, c.ecx);  // 0066640F mov [esp+0x34], ecx
        c.edx = R32(c.eax + 0x4u);  // 00666413 mov edx, [eax+0x04]
        W32(c.esp + 0x38u, c.edx);  // 00666416 mov [esp+0x38], edx
        c.eax = R32(c.eax + 0x8u);  // 0066641A mov eax, [eax+0x08]
        c.ecx = c.esp + 0x70u;  // 0066641D lea ecx, [esp+0x70]
        Push(c, c.esi);  // 00666421 push esi
        Push(c, c.ecx);  // 00666422 push ecx
        W32(c.esp + 0x44u, c.eax);  // 00666423 mov [esp+0x44], eax
        CallAt(c, R32(0x922AB8u), 0x0066642D);  // 00666427 call [0x00922AB8]
        c.edx = R32(c.eax);  // 0066642D mov edx, [eax]
        W32(c.esp + 0x48u, c.edx);  // 0066642F mov [esp+0x48], edx
        c.ecx = R32(c.eax + 0x4u);  // 00666433 mov ecx, [eax+0x04]
        W32(c.esp + 0x4Cu, c.ecx);  // 00666436 mov [esp+0x4C], ecx
        c.edx = R32(c.eax + 0x8u);  // 0066643A mov edx, [eax+0x08]
        Push(c, 0x1u);  // 0066643D push 0x01
        W32(c.esp + 0x54u, c.edx);  // 0066643F mov [esp+0x54], edx
        c.edx = R32(0x921F4Cu);  // 00666443 mov edx, [0x00921F4C]
        c.eax = c.esp + 0x40u;  // 00666449 lea eax, [esp+0x40]
        Push(c, c.eax);  // 0066644D push eax
        c.eax = R32(c.edx + 0x900u);  // 0066644E mov eax, [edx+0x900]
        c.ecx = c.esp + 0x50u;  // 00666454 lea ecx, [esp+0x50]
        Push(c, c.ecx);  // 00666458 push ecx
        Push(c, c.eax);  // 00666459 push eax
        CallAt(c, R32(0x9226F8u), 0x00666460);  // 0066645A call [0x009226F8]
        c.esp = c.esp + 0x20u;  // 00666460 add esp, 0x20
    }
    c.eax = R32(0x921F4Cu);  // 00666463 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0066646A jz 0x00666471
        c.eax = c.eax + 0x4u;  // 0066646C add eax, 0x04
        goto loc_00666473;  // 0066646F jmp 0x00666473
    }
    c.eax = 0u;  // 00666471 xor eax, eax
loc_00666473:
    c.ecx = R32(c.eax);  // 00666473 mov ecx, [eax]
    Push(c, 0xD6CD4B2Du);  // 00666475 push 0xD6CD4B2D
    Push(c, c.ecx);  // 0066647A push ecx
    CallAt(c, R32(0x9221A4u), 0x00666481);  // 0066647B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00666481 add esp, 0x08
loc_00666484:
    c.ecx = R32(c.esp + 0x74u);  // 00666484 mov ecx, [esp+0x74]
    c.edi = Pop(c);  // 00666488 pop edi
    c.esi = Pop(c);  // 00666489 pop esi
    W32(c.fs_base, c.ecx);  // 0066648A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00666491 pop ebx
    c.esp = c.esp + 0x74u;  // 00666492 add esp, 0x74
    return Ret(c);  // 00666495 ret
}

// BroLvl_troina_HawkinsAfterCavein_WaitTill_6714A0 (006714A0): the texts targetname, hawkins_after_cavein, TRO_ADDL12_HAW_Youalrigh, TRO_ADDL13_HAW_Wehavealo; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x9221CC, 0x922688, 0x922BA0, 0x922B20, 0x9224C0, 0x922928, 0x92216C, 0x92220C, 0x9221A4, 0x922820, 0x922824, 0x9224C8; an SEH frame
void BroLvl_troina_HawkinsAfterCavein_WaitTill_6714A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006714A0 push 0xFFFFFFFF
    Push(c, 0x359A32u);  // 006714A2 push 0x359A32
    c.eax = R32(c.fs_base);  // 006714A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006714AD push eax
    W32(c.fs_base, c.esp);  // 006714AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 006714B5 sub esp, 0x40
    Push(c, c.esi);  // 006714B8 push esi
    Push(c, c.edi);  // 006714B9 push edi
    Push(c, 0x82DDA8u);  // 006714BA push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 006714BF lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 006714C3 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011EB50, 0x006714D0);  // 006714CB call 0x0011EB50
    Push(c, 0x814398u);  // 006714D0 push 0x814398
    c.ecx = c.esp + 0xCu;  // 006714D5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, 0x0u);  // 006714D9 mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011EB50, 0x006714E6);  // 006714E1 call 0x0011EB50
    Push(c, 0x0u);  // 006714E6 push 0x00
    Push(c, 0x0u);  // 006714E8 push 0x00
    c.eax = c.esp + 0x14u;  // 006714EA lea eax, [esp+0x14]
    Push(c, c.eax);  // 006714EE push eax
    c.ecx = c.esp + 0x14u;  // 006714EF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006714F3 push ecx
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 006714F4 mov byte ptr [esp+0x60], 0x01
    CallAt(c, R32(0x9221CCu), 0x006714FF);  // 006714F9 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006714FF add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 00671505 jnz 0x00671509
        c.eax = 0u;  // 00671507 xor eax, eax
    }
    c.ecx = c.esp + 0x8u;  // 00671509 lea ecx, [esp+0x08]
    W32(c.esp + 0x10u, c.eax);  // 0067150D mov [esp+0x10], eax
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 00671511 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x0067151B);  // 00671516 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0067151B lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 0067151F mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0067152C);  // 00671527 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 0067152C mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 00671532 mov eax, [edx+0x8E8]
    c.ecx = c.esp + 0x10u;  // 00671538 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0067153C push ecx
    Push(c, c.eax);  // 0067153D push eax
    CallAt(c, R32(0x922688u), 0x00671544);  // 0067153E call [0x00922688]
    c.edx = R32(0x921F4Cu);  // 00671544 mov edx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067154A add esp, 0x08
    c.eax = 0x32304Cu;  // 0067154D mov eax, 0x32304C
    Push(c, c.eax);  // 00671552 push eax
    Push(c, c.ecx);  // 00671553 push ecx
    c.ecx = R32(c.edx + 0x8E8u);  // 00671554 mov ecx, [edx+0x8E8]
    c.eax = c.esp;  // 0067155A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0067155C mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00671560 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00671567);  // 00671562 call 0x0011E570
    Push(c, 0x40400000u);  // 00671567 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00671571);  // 0067156C call 0x0011E4F0
    c.edx = R32(0x921F4Cu);  // 00671571 mov edx, [0x00921F4C]
    c.esi = R32(c.edx + 0x8E8u);  // 00671577 mov esi, [edx+0x8E8]
    c.edi = R32(0x8CA5E8u);  // 0067157D mov edi, [0x008CA5E8]
    c.eax = c.esp + 0x3Cu;  // 00671583 lea eax, [esp+0x3C]
    Push(c, c.esi);  // 00671587 push esi
    Push(c, c.eax);  // 00671588 push eax
    CallAt(c, R32(0x922BA0u), 0x0067158F);  // 00671589 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0067158F mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00671591 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00671595 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 00671598 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0067159C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x50u;  // 0067159F lea ecx, [esp+0x50]
    Push(c, c.esi);  // 006715A3 push esi
    Push(c, c.ecx);  // 006715A4 push ecx
    W32(c.esp + 0x3Cu, c.eax);  // 006715A5 mov [esp+0x3C], eax
    CallAt(c, R32(0x922B20u), 0x006715AF);  // 006715A9 call [0x00922B20]
    c.edx = R32(c.eax);  // 006715AF mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 006715B1 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 006715B5 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 006715B8 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 006715BC mov edx, [eax+0x08]
    Push(c, c.edi);  // 006715BF push edi
    c.eax = c.esp + 0x38u;  // 006715C0 lea eax, [esp+0x38]
    Push(c, c.eax);  // 006715C4 push eax
    c.ecx = c.esp + 0x48u;  // 006715C5 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006715C9 push ecx
    Push(c, 0xD8F46512u);  // 006715CA push 0xD8F46512
    Push(c, c.esi);  // 006715CF push esi
    W32(c.esp + 0x5Cu, c.edx);  // 006715D0 mov [esp+0x5C], edx
    CallAt(c, R32(0x9224C0u), 0x006715DA);  // 006715D4 call [0x009224C0]
    Push(c, 0xCu);  // 006715DA push 0x0C
    CallAt(c, R32(0x922928u), 0x006715E2);  // 006715DC call [0x00922928]
    c.esp = c.esp + 0x34u;  // 006715E2 add esp, 0x34
    if (c.eax != 0) {  // 006715E7 jz 0x006715FB
        W32(c.eax, 0x7F5BA0u);  // 006715E9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x663BB0u);  // 006715EF mov dword ptr [eax+0x04], 0x663BB0
        W32(c.eax + 0x8u, c.esi);  // 006715F6 mov [eax+0x08], esi
        goto loc_006715FD;  // 006715F9 jmp 0x006715FD
    }
    c.eax = 0u;  // 006715FB xor eax, eax
loc_006715FD:
    Push(c, 0x0u);  // 006715FD push 0x00
    Push(c, c.eax);  // 006715FF push eax
    Push(c, c.esi);  // 00671600 push esi
    Push(c, 0x0u);  // 00671601 push 0x00
    Push(c, 0x0u);  // 00671603 push 0x00
    Push(c, 0x0u);  // 00671605 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0067160D);  // 00671607 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0067160D add esp, 0x18
    Push(c, 0x81437Cu);  // 00671610 push 0x81437C
    c.ecx = c.esp + 0x10u;  // 00671615 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0067161E);  // 00671619 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0067161E mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 00671624 mov eax, [edx+0x8E8]
    Push(c, 0x0u);  // 0067162A push 0x00
    Push(c, 0x3A873F32u);  // 0067162C push 0x3A873F32
    c.ecx = c.esp + 0x14u;  // 00671631 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00671635 push ecx
    Push(c, c.eax);  // 00671636 push eax
    W32(c.esp + 0x60u, 0x2u);  // 00671637 mov dword ptr [esp+0x60], 0x02
    CallAt(c, R32(0x92220Cu), 0x00671645);  // 0067163F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00671645 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00671648 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 0067164C mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00671659);  // 00671654 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 00671659 mov edx, [0x00921F4C]
    c.eax = 0x3A873F32u;  // 0067165F mov eax, 0x3A873F32
    Push(c, c.eax);  // 00671664 push eax
    Push(c, c.ecx);  // 00671665 push ecx
    c.ecx = R32(c.edx + 0x8E8u);  // 00671666 mov ecx, [edx+0x8E8]
    c.eax = c.esp;  // 0067166C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0067166E mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00671672 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00671679);  // 00671674 call 0x0011E570
    c.eax = R32(0x921F4Cu);  // 00671679 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067167E add esp, 0x08
    if (c.eax != 0) {  // 00671683 jz 0x0067168A
        c.eax = c.eax + 0x4u;  // 00671685 add eax, 0x04
        goto loc_0067168C;  // 00671688 jmp 0x0067168C
    }
    c.eax = 0u;  // 0067168A xor eax, eax
loc_0067168C:
    c.eax = R32(c.eax);  // 0067168C mov eax, [eax]
    Push(c, 0xA2CE57Bu);  // 0067168E push 0xA2CE57B
    Push(c, c.eax);  // 00671693 push eax
    CallAt(c, R32(0x9221A4u), 0x0067169A);  // 00671694 call [0x009221A4]
    Push(c, 0x3F800000u);  // 0067169A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006716A4);  // 0067169F call 0x0011E4F0
    c.edx = R32(0x921F4Cu);  // 006716A4 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x7F8u);  // 006716AA mov eax, [edx+0x7F8]
    Push(c, 0x1u);  // 006716B0 push 0x01
    Push(c, c.eax);  // 006716B2 push eax
    CallAt(c, R32(0x922820u), 0x006716B9);  // 006716B3 call [0x00922820]
    c.eax = R32(0x921F4Cu);  // 006716B9 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x7F8u);  // 006716BE mov eax, [eax+0x7F8]
    Push(c, 0x1u);  // 006716C4 push 0x01
    Push(c, c.eax);  // 006716C6 push eax
    CallAt(c, R32(0x922824u), 0x006716CD);  // 006716C7 call [0x00922824]
    c.edi = R32(0x8CA5F4u);  // 006716CD mov edi, [0x008CA5F4]
    c.ecx = c.esp + 0x58u;  // 006716D3 lea ecx, [esp+0x58]
    Push(c, c.esi);  // 006716D7 push esi
    Push(c, c.ecx);  // 006716D8 push ecx
    CallAt(c, R32(0x922BA0u), 0x006716DF);  // 006716D9 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006716DF mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 006716E1 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 006716E5 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 006716E8 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006716EC mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 006716EF lea eax, [esp+0x54]
    Push(c, c.esi);  // 006716F3 push esi
    Push(c, c.eax);  // 006716F4 push eax
    W32(c.esp + 0x58u, c.edx);  // 006716F5 mov [esp+0x58], edx
    CallAt(c, R32(0x922B20u), 0x006716FF);  // 006716F9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006716FF mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 00671701 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 00671705 mov edx, [eax+0x04]
    Push(c, c.edi);  // 00671708 push edi
    W32(c.esp + 0x4Cu, c.edx);  // 00671709 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 0067170D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 00671710 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00671714 push ecx
    c.edx = c.esp + 0x4Cu;  // 00671715 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00671719 push edx
    Push(c, 0xD8F46512u);  // 0067171A push 0xD8F46512
    Push(c, c.esi);  // 0067171F push esi
    W32(c.esp + 0x60u, c.eax);  // 00671720 mov [esp+0x60], eax
    CallAt(c, R32(0x9224C0u), 0x0067172A);  // 00671724 call [0x009224C0]
    c.esp = c.esp + 0x40u;  // 0067172A add esp, 0x40
    Push(c, 0xCu);  // 0067172D push 0x0C
    CallAt(c, R32(0x922928u), 0x00671735);  // 0067172F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00671735 add esp, 0x04
    if (c.eax != 0) {  // 0067173A jz 0x0067174E
        W32(c.eax, 0x7F5BA0u);  // 0067173C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x663BB0u);  // 00671742 mov dword ptr [eax+0x04], 0x663BB0
        W32(c.eax + 0x8u, c.esi);  // 00671749 mov [eax+0x08], esi
        goto loc_00671750;  // 0067174C jmp 0x00671750
    }
    c.eax = 0u;  // 0067174E xor eax, eax
loc_00671750:
    Push(c, 0x0u);  // 00671750 push 0x00
    Push(c, c.eax);  // 00671752 push eax
    Push(c, c.esi);  // 00671753 push esi
    Push(c, 0x0u);  // 00671754 push 0x00
    Push(c, 0x0u);  // 00671756 push 0x00
    Push(c, 0x0u);  // 00671758 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00671760);  // 0067175A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00671760 add esp, 0x18
    Push(c, 0x814360u);  // 00671763 push 0x814360
    c.ecx = c.esp + 0x18u;  // 00671768 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00671771);  // 0067176C call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 00671771 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 00671776 mov eax, [eax+0x8E8]
    Push(c, 0x0u);  // 0067177C push 0x00
    Push(c, 0x3A873F32u);  // 0067177E push 0x3A873F32
    c.ecx = c.esp + 0x1Cu;  // 00671783 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00671787 push ecx
    Push(c, c.eax);  // 00671788 push eax
    W32(c.esp + 0x60u, 0x3u);  // 00671789 mov dword ptr [esp+0x60], 0x03
    CallAt(c, R32(0x92220Cu), 0x00671797);  // 00671791 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00671797 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067179A lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 0067179E mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006717AB);  // 006717A6 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 006717AB mov edx, [0x00921F4C]
    c.eax = 0x3A873F32u;  // 006717B1 mov eax, 0x3A873F32
    Push(c, c.eax);  // 006717B6 push eax
    Push(c, c.ecx);  // 006717B7 push ecx
    c.ecx = R32(c.edx + 0x8E8u);  // 006717B8 mov ecx, [edx+0x8E8]
    c.eax = c.esp;  // 006717BE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006717C0 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006717C4 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006717CB);  // 006717C6 call 0x0011E570
    c.edx = R32(0x921F4Cu);  // 006717CB mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 006717D1 mov eax, [edx+0x8E8]
    Push(c, c.eax);  // 006717D7 push eax
    CallAt(c, R32(0x9224C8u), 0x006717DE);  // 006717D8 call [0x009224C8]
    c.eax = R32(0x921F4Cu);  // 006717DE mov eax, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 006717E3 add esp, 0x0C
    if (c.eax != 0) {  // 006717E8 jz 0x006717EF
        c.eax = c.eax + 0x4u;  // 006717EA add eax, 0x04
        goto loc_006717F1;  // 006717ED jmp 0x006717F1
    }
    c.eax = 0u;  // 006717EF xor eax, eax
loc_006717F1:
    c.ecx = R32(c.eax);  // 006717F1 mov ecx, [eax]
    Push(c, 0xA2CE57Bu);  // 006717F3 push 0xA2CE57B
    Push(c, c.ecx);  // 006717F8 push ecx
    CallAt(c, R32(0x9221A4u), 0x006717FF);  // 006717F9 call [0x009221A4]
    c.edx = R32(0x921F4Cu);  // 006717FF mov edx, [0x00921F4C]
    W8(c.edx + 0x8B2u, uint8_t(0x1u));  // 00671805 mov byte ptr [edx+0x8B2], 0x01
    c.eax = R32(0x921F4Cu);  // 0067180C mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x4u);  // 00671811 mov ecx, [eax+0x04]
    Push(c, 0xCF2DF61Cu);  // 00671814 push 0xCF2DF61C
    Push(c, c.ecx);  // 00671819 push ecx
    CallAt(c, R32(0x9221A4u), 0x00671820);  // 0067181A call [0x009221A4]
    c.ecx = R32(c.esp + 0x58u);  // 00671820 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x10u;  // 00671824 add esp, 0x10
    c.edi = Pop(c);  // 00671827 pop edi
    W32(c.fs_base, c.ecx);  // 00671828 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0067182F pop esi
    c.esp = c.esp + 0x4Cu;  // 00671830 add esp, 0x4C
    return Ret(c);  // 00671833 ret
}

// BroLvl_troina_Event5Sherman_WaitLoop_671E58 (00671E58): a piece of BroLvl_troina_Event5Sherman (+0x618); the texts barrel_impact, e5_barrel_collision; calls DynArray_Resize, ScriptString_FromText, ScriptString_Release, Scr_GetArgStrings, BroScr_TriggerOff, Scr_Free, Scr_Wait, BroScr_KillSpawners, Anim_FillUnsetFloats, Scr_WaitTill; the script interface's 0x922568, 0x9221DC, 0x922214, 0x922530, 0x9228CC, 0x9228D4, 0x922B20, 0x922428, 0x9221A4, 0x922890, 0x922540; a loop
void BroLvl_troina_Event5Sherman_WaitLoop_671E58(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_00671E58;
loc_00671E14:
    if (c.ebp < c.ecx) {  // 00671E16 jnb 0x00671E21
        c.eax = R32(c.esp + 0x2Cu);  // 00671E18 mov eax, [esp+0x2C]
        c.eax = c.eax + c.ebp * 4;  // 00671E1C lea eax, [eax+ebp*4]
        goto loc_00671E39;  // 00671E1F jmp 0x00671E39
    }
    c.eax = c.ebp + 0x1u;  // 00671E21 lea eax, [ebp+0x01]
    c.ecx = c.eax + 0x3u;  // 00671E24 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00671E27 push ecx
    Push(c, c.eax);  // 00671E28 push eax
    c.ecx = c.esp + 0x34u;  // 00671E29 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00671E32);  // 00671E2D call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 00671E32 mov edx, [esp+0x2C]
    c.eax = c.edx + c.ebp * 4;  // 00671E36 lea eax, [edx+ebp*4]
loc_00671E39:
    c.eax = R32(c.eax);  // 00671E39 mov eax, [eax]
    Push(c, c.eax);  // 00671E3B push eax
    CallAt(c, R32(0x922568u), 0x00671E42);  // 00671E3C call [0x00922568]
    c.edx = R32(c.esp + 0x44u);  // 00671E42 mov edx, [esp+0x44]
    c.eax = 0u;  // 00671E46 xor eax, eax
    c.esp = c.esp + 0x4u;  // 00671E48 add esp, 0x04
    c.esi = 0u;  // 00671E4B xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00671E4F setnle al
    if (c.eax == c.ebx) goto loc_00671ECC;  // 00671E54 jz 0x00671ECC
    goto loc_00671E60;  // 00671E56 jmp 0x00671E60
loc_00671E58:
    c.esp = c.esp;  // 00671E58 lea esp, [esp]
loc_00671E60:
    Push(c, 0x7FD520u);  // 00671E60 push 0x7FD520
    c.ecx = c.esp + 0x1Cu;  // 00671E65 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00671E6E);  // 00671E69 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x40u);
    W8(c.esp + 0x70u, uint8_t(0x10u));  // 00671E72 mov byte ptr [esp+0x70], 0x10
    if (ua < ub) {  // 00671E77 jnb 0x00671E82
        c.eax = R32(c.esp + 0x38u);  // 00671E79 mov eax, [esp+0x38]
        c.eax = c.eax + c.esi * 4;  // 00671E7D lea eax, [eax+esi*4]
        goto loc_00671E9A;  // 00671E80 jmp 0x00671E9A
    }
    c.eax = c.esi + 0x1u;  // 00671E82 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00671E85 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00671E88 push ecx
    Push(c, c.eax);  // 00671E89 push eax
    c.ecx = c.esp + 0x40u;  // 00671E8A lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00671E93);  // 00671E8E call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 00671E93 mov edx, [esp+0x38]
    c.eax = c.edx + c.esi * 4;  // 00671E97 lea eax, [edx+esi*4]
loc_00671E9A:
    c.eax = R32(c.eax);  // 00671E9A mov eax, [eax]
    Push(c, c.ebx);  // 00671E9C push ebx
    Push(c, c.ebx);  // 00671E9D push ebx
    Push(c, c.ebx);  // 00671E9E push ebx
    c.ecx = c.esp + 0x24u;  // 00671E9F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00671EA3 push ecx
    Push(c, c.eax);  // 00671EA4 push eax
    CallAt(c, R32(0x9221DCu), 0x00671EAB);  // 00671EA5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00671EAB add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00671EAE lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0xDu));  // 00671EB2 mov byte ptr [esp+0x70], 0x0D
    CallAt(c, 0x0011D640, 0x00671EBC);  // 00671EB7 call 0x0011D640
    c.edx = R32(c.esp + 0x40u);  // 00671EBC mov edx, [esp+0x40]
    c.esi = c.esi + 1u;  // 00671EC0 inc esi
    c.eax = 0u;  // 00671EC1 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00671EC5 setl al
    if (c.eax != c.ebx) goto loc_00671E60;  // 00671ECA jnz 0x00671E60
loc_00671ECC:
    c.ecx = R32(c.esp + 0x34u);  // 00671ECC mov ecx, [esp+0x34]
    c.ebp = c.ebp + 1u;  // 00671ED0 inc ebp
    c.eax = 0u;  // 00671ED1 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.ecx)) ? 1u : 0u);  // 00671ED5 setl al
    if (c.eax != c.ebx) goto loc_00671E14;  // 00671EDA jnz 0x00671E14
    Push(c, 0x8143B0u);  // 00671EE0 push 0x8143B0
    c.ecx = c.esp + 0x1Cu;  // 00671EE5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00671EEE);  // 00671EE9 call 0x0011EB50
    Push(c, c.ebx);  // 00671EEE push ebx
    c.edx = c.esp + 0x30u;  // 00671EEF lea edx, [esp+0x30]
    Push(c, c.edx);  // 00671EF3 push edx
    c.eax = 0xD786B4Cu;  // 00671EF4 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00671EF9 push eax
    c.eax = c.esp + 0x24u;  // 00671EFA lea eax, [esp+0x24]
    Push(c, c.eax);  // 00671EFE push eax
    W8(c.esp + 0x80u, uint8_t(0x11u));  // 00671EFF mov byte ptr [esp+0x80], 0x11
    CallAt(c, 0x0011F5D0, 0x00671F0C);  // 00671F07 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00671F0C add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00671F0F lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0xDu));  // 00671F13 mov byte ptr [esp+0x70], 0x0D
    CallAt(c, 0x0011D640, 0x00671F1D);  // 00671F18 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 00671F1D mov ecx, [esp+0x34]
    c.eax = 0u;  // 00671F21 xor eax, eax
    c.esi = 0u;  // 00671F23 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00671F27 setnle al
    if (c.eax == c.ebx) goto loc_00671F78;  // 00671F2C jz 0x00671F78
    c.edi = c.edi;  // 00671F2E mov edi, edi
loc_00671F30:
    if (c.esi < c.ecx) {  // 00671F32 jnb 0x00671F3D
        c.ecx = R32(c.esp + 0x2Cu);  // 00671F34 mov ecx, [esp+0x2C]
        c.eax = c.ecx + c.esi * 4;  // 00671F38 lea eax, [ecx+esi*4]
        goto loc_00671F55;  // 00671F3B jmp 0x00671F55
    }
    c.eax = c.esi + 0x1u;  // 00671F3D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00671F40 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00671F43 push edx
    Push(c, c.eax);  // 00671F44 push eax
    c.ecx = c.esp + 0x34u;  // 00671F45 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00671F4E);  // 00671F49 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 00671F4E mov eax, [esp+0x2C]
    c.eax = c.eax + c.esi * 4;  // 00671F52 lea eax, [eax+esi*4]
loc_00671F55:
    c.edx = R32(c.eax);  // 00671F55 mov edx, [eax]
    Push(c, c.ecx);  // 00671F57 push ecx
    c.ecx = c.esp;  // 00671F58 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00671F5A mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 00671F5E mov [ecx], edx
    CallAt(c, 0x0019B830, 0x00671F65);  // 00671F60 call 0x0019B830
    c.ecx = R32(c.esp + 0x38u);  // 00671F65 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 00671F69 add esp, 0x04
    c.esi = c.esi + 1u;  // 00671F6C inc esi
    c.eax = 0u;  // 00671F6D xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00671F71 setl al
    if (c.eax != c.ebx) goto loc_00671F30;  // 00671F76 jnz 0x00671F30
loc_00671F78:
    c.eax = R32(c.esp + 0x38u);  // 00671F78 mov eax, [esp+0x38]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x70u, uint8_t(0xCu));  // 00671F7E mov byte ptr [esp+0x70], 0x0C
    if (ua != ub) {  // 00671F83 jz 0x00671F8E
        Push(c, c.eax);  // 00671F85 push eax
        CallAt(c, 0x002F5E10, 0x00671F8B);  // 00671F86 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00671F8B add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 00671F8E mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x70u, c.edi);  // 00671F94 mov [esp+0x70], edi
    if (ua != ub) {  // 00671F98 jz 0x00671FA3
        Push(c, c.eax);  // 00671F9A push eax
        CallAt(c, 0x002F5E10, 0x00671FA0);  // 00671F9B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00671FA0 add esp, 0x04
    }
    c.ebp = R32(c.esp + 0x14u);  // 00671FA3 mov ebp, [esp+0x14]
    Push(c, 0x40800000u);  // 00671FA7 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00671FB1);  // 00671FAC call 0x0011E4F0
    Push(c, c.ebp);  // 00671FB1 push ebp
    CallAt(c, R32(0x922214u), 0x00671FB8);  // 00671FB2 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 00671FB8 add esp, 0x08
    if (c.eax != 0) {  // 00671FBD jz 0x00671FDC
        c.eax = R32(0x921F4Cu);  // 00671FBF mov eax, [0x00921F4C]
        c.eax = R32(c.eax + 0x7F8u);  // 00671FC4 mov eax, [eax+0x7F8]
        Push(c, c.ebp);  // 00671FCA push ebp
        Push(c, c.eax);  // 00671FCB push eax
        CallAt(c, R32(0x922530u), 0x00671FD2);  // 00671FCC call [0x00922530]
        c.ecx = (c.eax & 0xFF);  // 00671FD2 movzx ecx, al
        c.esp = c.esp + 0x8u;  // 00671FD5 add esp, 0x08
        W32(c.esp + 0x10u, c.ecx);  // 00671FD8 mov [esp+0x10], ecx
    }
    if (R32(c.esp + 0x10u) == c.ebx) {  // 00671FE0 jnz 0x00672102
        c.xmm[0] = X86Xmm{};  // 00671FE6 xorps xmm0, xmm0
        c.edx = R32(0x921F4Cu);  // 00671FE9 mov edx, [0x00921F4C]
        c.esi = R32(c.esp + 0x20u);  // 00671FEF mov esi, [esp+0x20]
        c.ecx = c.esp + 0x44u;  // 00671FF3 lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 00671FF7 push ecx
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00671FF8 movss [esp+0x48], xmm0
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00671FFE movss [esp+0x4C], xmm0
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00672004 movss [esp+0x50], xmm0
        c.eax = R32(c.edx + 0x918u);  // 0067200A mov eax, [edx+0x918]
        Push(c, c.esi);  // 00672010 push esi
        Push(c, c.eax);  // 00672011 push eax
        CallAt(c, R32(0x9228CCu), 0x00672018);  // 00672012 call [0x009228CC]
        c.esp = c.esp + 0x8u;  // 00672018 add esp, 0x08
        c.eax = c.esp;  // 0067201B mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0067201D mov [esp+0x24], esp
        W32(c.eax, 0x1F4u);  // 00672021 mov dword ptr [eax], 0x1F4
        CallAt(c, 0x001A61F0, 0x0067202C);  // 00672027 call 0x001A61F0
        Push(c, 0x40000000u);  // 0067202C push 0x40000000
        CallAt(c, 0x0011E4F0, 0x00672036);  // 00672031 call 0x0011E4F0
        c.edx = R32(0x921F4Cu);  // 00672036 mov edx, [0x00921F4C]
        c.eax = R32(c.edx + 0x918u);  // 0067203C mov eax, [edx+0x918]
        Push(c, c.eax);  // 00672042 push eax
        CallAt(c, R32(0x9228D4u), 0x00672049);  // 00672043 call [0x009228D4]
        LoadSS(c, 0, R32(0x83F11Cu));  // 00672049 movss xmm0, dword ptr [0x0083F11C]
        LoadSS(c, 1, R32(0x83EC9Cu));  // 00672051 movss xmm1, dword ptr [0x0083EC9C]
        c.esp = c.esp + 0xCu;  // 00672059 add esp, 0x0C
        c.eax = 0x3046C4u;  // 0067205C mov eax, 0x3046C4
        Push(c, c.eax);  // 00672061 push eax
        Push(c, c.ecx);  // 00672062 push ecx
        c.eax = c.esp;  // 00672063 mov eax, esp
        W32(c.eax, c.xmm[0].u[0]);  // 00672065 movss [eax], xmm0
        W32(c.esp + 0x28u, c.esp);  // 00672069 mov [esp+0x28], esp
        Push(c, c.ecx);  // 0067206D push ecx
        c.eax = c.esp;  // 0067206E mov eax, esp
        W32(c.eax, c.xmm[1].u[0]);  // 00672070 movss [eax], xmm1
        LoadSS(c, 1, R32(0x83EB20u));  // 00672074 movss xmm1, dword ptr [0x0083EB20]
        W32(c.esp + 0x2Cu, c.esp);  // 0067207C mov [esp+0x2C], esp
        Push(c, c.ecx);  // 00672080 push ecx
        c.eax = c.esp;  // 00672081 mov eax, esp
        W32(c.eax, c.xmm[1].u[0]);  // 00672083 movss [eax], xmm1
        LoadSS(c, 1, R32(0x83EB9Cu));  // 00672087 movss xmm1, dword ptr [0x0083EB9C]
        W32(c.esp + 0x30u, c.esp);  // 0067208F mov [esp+0x30], esp
        Push(c, c.ecx);  // 00672093 push ecx
        c.eax = c.esp;  // 00672094 mov eax, esp
        W32(c.eax, c.xmm[1].u[0]);  // 00672096 movss [eax], xmm1
        W32(c.esp + 0x34u, c.esp);  // 0067209A mov [esp+0x34], esp
        Push(c, c.ecx);  // 0067209E push ecx
        c.eax = c.esp;  // 0067209F mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 006720A1 mov [esp+0x38], esp
        W32(c.eax, c.xmm[1].u[0]);  // 006720A5 movss [eax], xmm1
        Push(c, c.ecx);  // 006720A9 push ecx
        c.eax = c.esp;  // 006720AA mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 006720AC mov [esp+0x3C], esp
        Push(c, c.ecx);  // 006720B0 push ecx
        W32(c.eax, c.xmm[0].u[0]);  // 006720B1 movss [eax], xmm0
        c.eax = c.esp;  // 006720B5 mov eax, esp
        W32(c.esp + 0x40u, c.esp);  // 006720B7 mov [esp+0x40], esp
        W32(c.eax, c.esi);  // 006720BB mov [eax], esi
        CallAt(c, 0x0016FA40, 0x006720C2);  // 006720BD call 0x0016FA40
        c.eax = c.esp + 0x7Cu;  // 006720C2 lea eax, [esp+0x7C]
        Push(c, c.esi);  // 006720C6 push esi
        Push(c, c.eax);  // 006720C7 push eax
        CallAt(c, R32(0x922B20u), 0x006720CE);  // 006720C8 call [0x00922B20]
        c.ecx = R32(c.eax);  // 006720CE mov ecx, [eax]
        W32(c.esp + 0x6Cu, c.ecx);  // 006720D0 mov [esp+0x6C], ecx
        c.edx = R32(c.eax + 0x4u);  // 006720D4 mov edx, [eax+0x04]
        Push(c, 0x447A0000u);  // 006720D7 push 0x447A0000
        Push(c, 0x447A0000u);  // 006720DC push 0x447A0000
        W32(c.esp + 0x78u, c.edx);  // 006720E1 mov [esp+0x78], edx
        c.eax = R32(c.eax + 0x8u);  // 006720E5 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x74u;  // 006720E8 lea ecx, [esp+0x74]
        Push(c, 0x43C80000u);  // 006720EC push 0x43C80000
        Push(c, c.ecx);  // 006720F1 push ecx
        W32(c.esp + 0x84u, c.eax);  // 006720F2 mov [esp+0x84], eax
        CallAt(c, R32(0x922428u), 0x006720FF);  // 006720F9 call [0x00922428]
        c.esp = c.esp + 0x38u;  // 006720FF add esp, 0x38
    }
    Push(c, c.ecx);  // 00672102 push ecx
    c.eax = c.esp;  // 00672103 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00672105 mov [esp+0x24], esp
    W32(c.eax, 0x1F4u);  // 00672109 mov dword ptr [eax], 0x1F4
    CallAt(c, 0x001A61F0, 0x00672114);  // 0067210F call 0x001A61F0
    Push(c, 0x40400000u);  // 00672114 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0067211E);  // 00672119 call 0x0011E4F0
    c.edx = R32(0x921F4Cu);  // 0067211E mov edx, [0x00921F4C]
    W8(c.edx + 0x886u, uint8_t(0x1u));  // 00672124 mov byte ptr [edx+0x886], 0x01
    c.eax = R32(0x921F4Cu);  // 0067212B mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00672130 add esp, 0x08
    if (c.eax != c.ebx) {  // 00672135 jz 0x0067213C
        c.eax = c.eax + 0x4u;  // 00672137 add eax, 0x04
        goto loc_0067213E;  // 0067213A jmp 0x0067213E
    }
    c.eax = 0u;  // 0067213C xor eax, eax
loc_0067213E:
    c.eax = R32(c.eax);  // 0067213E mov eax, [eax]
    Push(c, 0x1FDD6F2Au);  // 00672140 push 0x1FDD6F2A
    Push(c, c.eax);  // 00672145 push eax
    CallAt(c, R32(0x9221A4u), 0x0067214C);  // 00672146 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0067214C mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00672151 add esp, 0x08
    if (c.eax != c.ebx) {  // 00672156 jz 0x0067215B
        c.ebx = c.eax + 0x4u;  // 00672158 lea ebx, [eax+0x04]
    }
    c.eax = R32(c.ebx);  // 0067215B mov eax, [ebx]
    Push(c, 0xC474D3B3u);  // 0067215D push 0xC474D3B3
    Push(c, c.eax);  // 00672162 push eax
    CallAt(c, R32(0x9221A4u), 0x00672169);  // 00672163 call [0x009221A4]
    c.xmm[0] = X86Xmm{};  // 00672169 xorps xmm0, xmm0
    c.eax = R32(0x921F4Cu);  // 0067216C mov eax, [0x00921F4C]
    c.edx = R32(c.esp + 0x2Cu);  // 00672171 mov edx, [esp+0x2C]
    c.ecx = c.esp + 0x58u;  // 00672175 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00672179 push ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0067217A movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00672180 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00672186 movss [esp+0x64], xmm0
    c.eax = R32(c.eax + 0x918u);  // 0067218C mov eax, [eax+0x918]
    Push(c, c.edx);  // 00672192 push edx
    Push(c, c.eax);  // 00672193 push eax
    CallAt(c, R32(0x9228CCu), 0x0067219A);  // 00672194 call [0x009228CC]
    Push(c, 0x40800000u);  // 0067219A push 0x40800000
    CallAt(c, 0x0011E4F0, 0x006721A4);  // 0067219F call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 006721A4 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x918u);  // 006721A9 mov eax, [eax+0x918]
    Push(c, 0x41C80000u);  // 006721AF push 0x41C80000
    Push(c, 0x40A00000u);  // 006721B4 push 0x40A00000
    Push(c, c.eax);  // 006721B9 push eax
    CallAt(c, R32(0x922890u), 0x006721C0);  // 006721BA call [0x00922890]
    c.esp = c.esp + 0x24u;  // 006721C0 add esp, 0x24
    c.eax = 0xE2A210CFu;  // 006721C3 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006721C8 push eax
    Push(c, c.ecx);  // 006721C9 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 006721CA mov ecx, [esp+0x30]
    c.eax = c.esp;  // 006721CE mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006721D0 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006721D4 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006721DB);  // 006721D6 call 0x0011E570
    c.edx = R32(0x921F4Cu);  // 006721DB mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x918u);  // 006721E1 mov eax, [edx+0x918]
    Push(c, c.eax);  // 006721E7 push eax
    CallAt(c, R32(0x922540u), 0x006721EE);  // 006721E8 call [0x00922540]
    c.ecx = R32(c.esp + 0x74u);  // 006721EE mov ecx, [esp+0x74]
    c.esp = c.esp + 0xCu;  // 006721F2 add esp, 0x0C
    c.edi = Pop(c);  // 006721F5 pop edi
    c.esi = Pop(c);  // 006721F6 pop esi
    c.ebp = Pop(c);  // 006721F7 pop ebp
    W32(c.fs_base, c.ecx);  // 006721F8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006721FF pop ebx
    c.esp = c.esp + 0x64u;  // 00672200 add esp, 0x64
    return Ret(c);  // 00672203 ret
}

// BroLvl_troina_WaitOnObject_689A90 (00689A90): a piece of FUN_006893d0 (+0x6C0); the texts event4_door, script_origin, kill_mortar_allies, stop magic bullet shield; calls Scr_WaitOnObject, Scr_WaitTill, ScriptString_FromText, ScriptString_Release, Scr_WaitFrames, Scr_HashName, BroLvl_troina_Event4DenleyDeath, Scr_Wait; the script interface's 0x9221C4, 0x922928, 0x922168, 0x92218C, 0x92216C, 0x922B20, 0x9222F0, 0x9224FC, 0x922848, 0x92284C, 0x9221A4, 0x92250C, 0x922540; an SEH frame
void BroLvl_troina_WaitOnObject_689A90(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00689A90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00689A96 push 0xFFFFFFFF
    Push(c, 0x35AFEDu);  // 00689A98 push 0x35AFED
    Push(c, c.eax);  // 00689A9D push eax
    c.eax = R32(0x921F4Cu);  // 00689A9E mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 00689AA3 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x90Cu);  // 00689AAA mov ecx, [eax+0x90C]
    c.esp = c.esp - 0x20u;  // 00689AB0 sub esp, 0x20
    Push(c, c.esi);  // 00689AB3 push esi
    Push(c, c.ecx);  // 00689AB4 push ecx
    CallAt(c, 0x0011E780, 0x00689ABA);  // 00689AB5 call 0x0011E780
    c.ecx = R32(0x921F4Cu);  // 00689ABA mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 00689AC0 add esp, 0x04
    if (c.ecx != 0) {  // 00689AC5 jz 0x00689ACC
        c.ecx = c.ecx + 0x4u;  // 00689AC7 add ecx, 0x04
        goto loc_00689ACE;  // 00689ACA jmp 0x00689ACE
    }
    c.ecx = 0u;  // 00689ACC xor ecx, ecx
loc_00689ACE:
    c.edx = R32(c.ecx);  // 00689ACE mov edx, [ecx]
    c.eax = 0x6382E6D1u;  // 00689AD0 mov eax, 0x6382E6D1
    Push(c, c.eax);  // 00689AD5 push eax
    Push(c, c.ecx);  // 00689AD6 push ecx
    c.eax = c.esp;  // 00689AD7 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00689AD9 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00689ADD mov [eax], edx
    CallAt(c, 0x0011E570, 0x00689AE4);  // 00689ADF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00689AE4 add esp, 0x08
    Push(c, 0x813B28u);  // 00689AE7 push 0x813B28
    c.ecx = c.esp + 0x8u;  // 00689AEC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00689AF5);  // 00689AF0 call 0x0011EB50
    Push(c, 0x0u);  // 00689AF5 push 0x00
    Push(c, 0x0u);  // 00689AF7 push 0x00
    Push(c, 0x0u);  // 00689AF9 push 0x00
    c.eax = c.esp + 0x10u;  // 00689AFB lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00689AFF push 0xD786B4C
    Push(c, c.eax);  // 00689B04 push eax
    W32(c.esp + 0x40u, 0x0u);  // 00689B05 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x00689B13);  // 00689B0D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00689B13 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00689B16 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00689B1A mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00689B27);  // 00689B22 call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 00689B27 mov ecx, [0x00921F4C]
    c.esi = R32(c.ecx + 0x7F8u);  // 00689B2D mov esi, [ecx+0x7F8]
    Push(c, 0xCu);  // 00689B33 push 0x0C
    CallAt(c, R32(0x922928u), 0x00689B3B);  // 00689B35 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00689B3B add esp, 0x04
    if (c.eax != 0) {  // 00689B40 jz 0x00689B54
        W32(c.eax, 0x7F5BA0u);  // 00689B42 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6664A0u);  // 00689B48 mov dword ptr [eax+0x04], 0x6664A0
        W32(c.eax + 0x8u, c.esi);  // 00689B4F mov [eax+0x08], esi
        goto loc_00689B56;  // 00689B52 jmp 0x00689B56
    }
    c.eax = 0u;  // 00689B54 xor eax, eax
loc_00689B56:
    Push(c, 0x0u);  // 00689B56 push 0x00
    Push(c, c.eax);  // 00689B58 push eax
    Push(c, c.esi);  // 00689B59 push esi
    Push(c, 0x0u);  // 00689B5A push 0x00
    Push(c, 0x0u);  // 00689B5C push 0x00
    Push(c, 0x0u);  // 00689B5E push 0x00
    CallAt(c, R32(0x922168u), 0x00689B66);  // 00689B60 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 00689B66 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x00689B6F);  // 00689B69 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 00689B71 jz 0x00689B7D
        Push(c, 0x0u);  // 00689B73 push 0x00
        CallAt(c, 0x0011E540, 0x00689B7A);  // 00689B75 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 00689B7A add esp, 0x04
    }
    c.eax = R32(0x921F4Cu);  // 00689B7D mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00689B84 jz 0x00689B8B
        c.eax = c.eax + 0x4u;  // 00689B86 add eax, 0x04
        goto loc_00689B8D;  // 00689B89 jmp 0x00689B8D
    }
    c.eax = 0u;  // 00689B8B xor eax, eax
loc_00689B8D:
    LoadSS(c, 0, R32(0x83EAF4u));  // 00689B8D movss xmm0, dword ptr [0x0083EAF4]
    c.esi = R32(c.eax);  // 00689B95 mov esi, [eax]
    Push(c, 0x14u);  // 00689B97 push 0x14
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00689B99 movss [esp+0x08], xmm0
    CallAt(c, R32(0x922928u), 0x00689BA5);  // 00689B9F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00689BA5 add esp, 0x04
    if (c.eax != 0) {  // 00689BAA jz 0x00689BC9
        c.edx = R32(c.esp + 0x4u);  // 00689BAC mov edx, [esp+0x04]
        W32(c.eax, 0x7F4BE4u);  // 00689BB0 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 00689BB6 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 00689BBD mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 00689BC0 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 00689BC3 mov byte ptr [eax+0x10], 0x01
        goto loc_00689BCB;  // 00689BC7 jmp 0x00689BCB
    }
    c.eax = 0u;  // 00689BC9 xor eax, eax
loc_00689BCB:
    Push(c, 0x0u);  // 00689BCB push 0x00
    Push(c, c.eax);  // 00689BCD push eax
    Push(c, c.esi);  // 00689BCE push esi
    Push(c, 0x0u);  // 00689BCF push 0x00
    Push(c, 0x0u);  // 00689BD1 push 0x00
    Push(c, 0x0u);  // 00689BD3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00689BDB);  // 00689BD5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00689BDB add esp, 0x18
    Push(c, 0x83AB88u);  // 00689BDE push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 00689BE3 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00689BEC);  // 00689BE7 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 00689BEC mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x7F8u);  // 00689BF1 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00689BF7 push ecx
    c.edx = c.esp + 0x1Cu;  // 00689BF8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00689BFC push edx
    W32(c.esp + 0x34u, 0x1u);  // 00689BFD mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x922B20u), 0x00689C0B);  // 00689C05 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00689C0B mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 00689C0D mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 00689C11 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 00689C14 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 00689C18 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00689C1B push 0x00
    c.ecx = c.esp + 0x18u;  // 00689C1D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00689C21 push ecx
    c.edx = c.esp + 0x14u;  // 00689C22 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00689C26 push edx
    W32(c.esp + 0x28u, c.eax);  // 00689C27 mov [esp+0x28], eax
    CallAt(c, R32(0x9222F0u), 0x00689C31);  // 00689C2B call [0x009222F0]
    c.esi = c.eax;  // 00689C31 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00689C33 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00689C36 lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, c.esi);  // 00689C3A mov [esp+0x08], esi
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00689C3E mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00689C4B);  // 00689C46 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00689C4B mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x7F8u);  // 00689C50 mov eax, [eax+0x7F8]
    Push(c, c.esi);  // 00689C56 push esi
    Push(c, c.eax);  // 00689C57 push eax
    CallAt(c, R32(0x9224FCu), 0x00689C5E);  // 00689C58 call [0x009224FC]
    Push(c, 0x1u);  // 00689C5E push 0x01
    CallAt(c, R32(0x922848u), 0x00689C66);  // 00689C60 call [0x00922848]
    c.esp = c.esp + 0xCu;  // 00689C66 add esp, 0x0C
    CallAt(c, R32(0x92284Cu), 0x00689C6F);  // 00689C69 call [0x0092284C]
    c.eax = R32(0x921F4Cu);  // 00689C6F mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00689C76 jz 0x00689C7D
        c.esi = c.eax + 0x4u;  // 00689C78 lea esi, [eax+0x04]
        goto loc_00689C7F;  // 00689C7B jmp 0x00689C7F
    }
    c.esi = 0u;  // 00689C7D xor esi, esi
loc_00689C7F:
    c.ecx = c.esp + 0x4u;  // 00689C7F lea ecx, [esp+0x04]
    Push(c, 0x8156ECu);  // 00689C83 push 0x8156EC
    Push(c, c.ecx);  // 00689C88 push ecx
    CallAt(c, 0x0011D890, 0x00689C8E);  // 00689C89 call 0x0011D890
    c.eax = R32(c.eax);  // 00689C8E mov eax, [eax]
    c.ecx = R32(c.esi);  // 00689C90 mov ecx, [esi]
    Push(c, c.eax);  // 00689C92 push eax
    Push(c, c.ecx);  // 00689C93 push ecx
    CallAt(c, R32(0x9221A4u), 0x00689C9A);  // 00689C94 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 00689C9A mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 00689C9F add esp, 0x10
    if (c.eax != 0) {  // 00689CA4 jz 0x00689CAB
        c.eax = c.eax + 0x4u;  // 00689CA6 add eax, 0x04
        goto loc_00689CAD;  // 00689CA9 jmp 0x00689CAD
    }
    c.eax = 0u;  // 00689CAB xor eax, eax
loc_00689CAD:
    c.esi = R32(c.eax);  // 00689CAD mov esi, [eax]
    Push(c, 0xCu);  // 00689CAF push 0x0C
    CallAt(c, R32(0x922928u), 0x00689CB7);  // 00689CB1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00689CB7 add esp, 0x04
    if (c.eax != 0) {  // 00689CBC jz 0x00689CD0
        W32(c.eax, 0x7F5BA0u);  // 00689CBE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6660C0u);  // 00689CC4 mov dword ptr [eax+0x04], 0x6660C0
        W32(c.eax + 0x8u, c.esi);  // 00689CCB mov [eax+0x08], esi
        goto loc_00689CD2;  // 00689CCE jmp 0x00689CD2
    }
    c.eax = 0u;  // 00689CD0 xor eax, eax
loc_00689CD2:
    Push(c, 0x0u);  // 00689CD2 push 0x00
    Push(c, c.eax);  // 00689CD4 push eax
    Push(c, c.esi);  // 00689CD5 push esi
    Push(c, 0x0u);  // 00689CD6 push 0x00
    Push(c, 0x0u);  // 00689CD8 push 0x00
    Push(c, 0x0u);  // 00689CDA push 0x00
    CallAt(c, R32(0x92216Cu), 0x00689CE2);  // 00689CDC call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 00689CE2 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8E1u)));  // 00689CE7 mov cl, byte ptr [eax+0x8E1]
    c.esp = c.esp + 0x18u;  // 00689CED add esp, 0x18
    if ((c.ecx & 0xFF) == 0) {  // 00689CF2 jnz 0x00689D13
        c.edx = R32(c.eax + 0x4u);  // 00689CF4 mov edx, [eax+0x04]
        c.ecx = 0xD6CD4B2Du;  // 00689CF7 mov ecx, 0xD6CD4B2D
        Push(c, c.ecx);  // 00689CFC push ecx
        Push(c, c.ecx);  // 00689CFD push ecx
        c.ecx = c.esp;  // 00689CFE mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 00689D00 mov [esp+0x0C], esp
        W32(c.ecx, c.edx);  // 00689D04 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x00689D0B);  // 00689D06 call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 00689D0B mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 00689D10 add esp, 0x08
    }
    c.esi = c.eax + 0x898u;  // 00689D13 lea esi, [eax+0x898]
    c.eax = c.esp + 0x4u;  // 00689D19 lea eax, [esp+0x04]
    Push(c, 0x7F64F4u);  // 00689D1D push 0x7F64F4
    Push(c, c.eax);  // 00689D22 push eax
    CallAt(c, 0x0011D890, 0x00689D28);  // 00689D23 call 0x0011D890
    c.ecx = R32(c.eax);  // 00689D28 mov ecx, [eax]
    c.edx = R32(c.esi);  // 00689D2A mov edx, [esi]
    Push(c, c.ecx);  // 00689D2C push ecx
    Push(c, c.edx);  // 00689D2D push edx
    CallAt(c, R32(0x9221A4u), 0x00689D34);  // 00689D2E call [0x009221A4]
    Push(c, 0x0u);  // 00689D34 push 0x00
    CallAt(c, 0x0011E540, 0x00689D3B);  // 00689D36 call 0x0011E540
    c.ecx = R32(0x921F4Cu);  // 00689D3B mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x14u;  // 00689D41 add esp, 0x14
    if (c.ecx != 0) {  // 00689D46 jz 0x00689D4D
        c.ecx = c.ecx + 0x4u;  // 00689D48 add ecx, 0x04
        goto loc_00689D4F;  // 00689D4B jmp 0x00689D4F
    }
    c.ecx = 0u;  // 00689D4D xor ecx, ecx
loc_00689D4F:
    Push(c, c.ecx);  // 00689D4F push ecx
    c.ecx = R32(c.ecx);  // 00689D50 mov ecx, [ecx]
    c.eax = c.esp;  // 00689D52 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00689D54 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 00689D58 mov [eax], ecx
    CallAt(c, 0x00677270, 0x00689D5F);  // 00689D5A call 0x00677270
    c.edx = R32(0x921F4Cu);  // 00689D5F mov edx, [0x00921F4C]
    W32(c.edx + 0x92Cu, 0x0u);  // 00689D65 mov dword ptr [edx+0x92C], 0x00
    c.eax = R32(0x921F4Cu);  // 00689D6F mov eax, [0x00921F4C]
    c.esi = R32(c.eax + 0x4u);  // 00689D74 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 00689D77 push 0x0C
    CallAt(c, R32(0x922928u), 0x00689D7F);  // 00689D79 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00689D7F add esp, 0x08
    if (c.eax != 0) {  // 00689D84 jz 0x00689D98
        W32(c.eax, 0x7F5BA0u);  // 00689D86 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x677E60u);  // 00689D8C mov dword ptr [eax+0x04], 0x677E60
        W32(c.eax + 0x8u, c.esi);  // 00689D93 mov [eax+0x08], esi
        goto loc_00689D9A;  // 00689D96 jmp 0x00689D9A
    }
    c.eax = 0u;  // 00689D98 xor eax, eax
loc_00689D9A:
    Push(c, 0x0u);  // 00689D9A push 0x00
    Push(c, c.eax);  // 00689D9C push eax
    Push(c, c.esi);  // 00689D9D push esi
    Push(c, 0x0u);  // 00689D9E push 0x00
    Push(c, 0x0u);  // 00689DA0 push 0x00
    Push(c, 0x0u);  // 00689DA2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00689DAA);  // 00689DA4 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 00689DAA mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00689DAF add esp, 0x18
    if (c.eax != 0) {  // 00689DB4 jz 0x00689DBB
        c.eax = c.eax + 0x4u;  // 00689DB6 add eax, 0x04
        goto loc_00689DBD;  // 00689DB9 jmp 0x00689DBD
    }
    c.eax = 0u;  // 00689DBB xor eax, eax
loc_00689DBD:
    c.esi = R32(c.eax);  // 00689DBD mov esi, [eax]
    Push(c, 0xCu);  // 00689DBF push 0x0C
    CallAt(c, R32(0x922928u), 0x00689DC7);  // 00689DC1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00689DC7 add esp, 0x04
    if (c.eax != 0) {  // 00689DCC jz 0x00689DE0
        W32(c.eax, 0x7F5BA0u);  // 00689DCE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6893A0u);  // 00689DD4 mov dword ptr [eax+0x04], 0x6893A0
        W32(c.eax + 0x8u, c.esi);  // 00689DDB mov [eax+0x08], esi
        goto loc_00689DE2;  // 00689DDE jmp 0x00689DE2
    }
    c.eax = 0u;  // 00689DE0 xor eax, eax
loc_00689DE2:
    Push(c, 0x0u);  // 00689DE2 push 0x00
    Push(c, c.eax);  // 00689DE4 push eax
    Push(c, c.esi);  // 00689DE5 push esi
    Push(c, 0x0u);  // 00689DE6 push 0x00
    Push(c, 0x0u);  // 00689DE8 push 0x00
    Push(c, 0x0u);  // 00689DEA push 0x00
    CallAt(c, R32(0x92216Cu), 0x00689DF2);  // 00689DEC call [0x0092216C]
    CallAt(c, R32(0x92284Cu), 0x00689DF8);  // 00689DF2 call [0x0092284C]
    Push(c, 0x0u);  // 00689DF8 push 0x00
    CallAt(c, R32(0x922848u), 0x00689E00);  // 00689DFA call [0x00922848]
    Push(c, 0x40000000u);  // 00689E00 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00689E0A);  // 00689E05 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 00689E0A mov eax, [0x00921F4C]
    c.esp = c.esp + 0x20u;  // 00689E0F add esp, 0x20
    if (c.eax != 0) {  // 00689E14 jz 0x00689E1B
        c.eax = c.eax + 0x4u;  // 00689E16 add eax, 0x04
        goto loc_00689E1D;  // 00689E19 jmp 0x00689E1D
    }
    c.eax = 0u;  // 00689E1B xor eax, eax
loc_00689E1D:
    LoadSS(c, 0, R32(0x83EAF4u));  // 00689E1D movss xmm0, dword ptr [0x0083EAF4]
    c.esi = R32(c.eax);  // 00689E25 mov esi, [eax]
    Push(c, 0x14u);  // 00689E27 push 0x14
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00689E29 movss [esp+0x08], xmm0
    CallAt(c, R32(0x922928u), 0x00689E35);  // 00689E2F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00689E35 add esp, 0x04
    if (c.eax != 0) {  // 00689E3A jz 0x00689E59
        c.ecx = R32(c.esp + 0x4u);  // 00689E3C mov ecx, [esp+0x04]
        W32(c.eax, 0x7F4BE4u);  // 00689E40 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 00689E46 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 00689E4D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00689E50 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00689E53 mov byte ptr [eax+0x10], 0x00
        goto loc_00689E5B;  // 00689E57 jmp 0x00689E5B
    }
    c.eax = 0u;  // 00689E59 xor eax, eax
loc_00689E5B:
    Push(c, 0x0u);  // 00689E5B push 0x00
    Push(c, c.eax);  // 00689E5D push eax
    Push(c, c.esi);  // 00689E5E push esi
    Push(c, 0x0u);  // 00689E5F push 0x00
    Push(c, 0x0u);  // 00689E61 push 0x00
    Push(c, 0x0u);  // 00689E63 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00689E6B);  // 00689E65 call [0x0092216C]
    c.edx = R32(0x921F4Cu);  // 00689E6B mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x7F8u);  // 00689E71 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00689E77 push eax
    CallAt(c, R32(0x92250Cu), 0x00689E7E);  // 00689E78 call [0x0092250C]
    c.ecx = R32(c.esp + 0x24u);  // 00689E7E mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 00689E82 push ecx
    CallAt(c, R32(0x922540u), 0x00689E89);  // 00689E83 call [0x00922540]
    c.edx = R32(0x921F4Cu);  // 00689E89 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x7F8u);  // 00689E8F mov eax, [edx+0x7F8]
    Push(c, 0xD439C2A1u);  // 00689E95 push 0xD439C2A1
    Push(c, c.eax);  // 00689E9A push eax
    CallAt(c, R32(0x9221A4u), 0x00689EA1);  // 00689E9B call [0x009221A4]
    c.ecx = R32(c.esp + 0x4Cu);  // 00689EA1 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x28u;  // 00689EA5 add esp, 0x28
    W32(c.fs_base, c.ecx);  // 00689EA8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00689EAF pop esi
    c.esp = c.esp + 0x2Cu;  // 00689EB0 add esp, 0x2C
    return Ret(c);  // 00689EB3 ret
}

// BroLvl_troina_HandleSkipto_Wait_68F9C0 (0068F9C0): the texts skipto, event1, event2, event3, event4, event4b, event8, event11, event12; calls Scr_Wait, ScrValue_GetString22D8, ScriptString_Equals, ScriptString_Release, Scr_AddThreadImport; the script interface's 0x922928, 0x92216C, 0x922324; an SEH frame
void BroLvl_troina_HandleSkipto_Wait_68F9C0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0068F9C0 push 0xFFFFFFFF
    Push(c, 0x35B47Du);  // 0068F9C2 push 0x35B47D
    c.eax = R32(c.fs_base);  // 0068F9C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0068F9CD push eax
    W32(c.fs_base, c.esp);  // 0068F9CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0068F9D5 sub esp, 0x08
    Push(c, c.ebx);  // 0068F9D8 push ebx
    Push(c, c.esi);  // 0068F9D9 push esi
    Push(c, c.edi);  // 0068F9DA push edi
    Push(c, 0x3F000000u);  // 0068F9DB push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0068F9E5);  // 0068F9E0 call 0x0011E4F0
    c.eax = c.esp + 0x10u;  // 0068F9E5 lea eax, [esp+0x10]
    Push(c, 0x7F4CCCu);  // 0068F9E9 push 0x7F4CCC
    Push(c, c.eax);  // 0068F9EE push eax
    CallAt(c, 0x0011A6B0, 0x0068F9F4);  // 0068F9EF call 0x0011A6B0
    Push(c, 0x7FC0E4u);  // 0068F9F4 push 0x7FC0E4
    Push(c, c.eax);  // 0068F9F9 push eax
    W32(c.esp + 0x30u, 0x0u);  // 0068F9FA mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D7C0, 0x0068FA07);  // 0068FA02 call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 0068FA07 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0068FA0A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0068FA0D lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0068FA11 mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 0068FA13 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0068FA1C);  // 0068FA17 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0068FA1E jz 0x0068FA5E
        c.ecx = R32(0x921F4Cu);  // 0068FA20 mov ecx, [0x00921F4C]
        W32(c.ecx + 0x95Cu, 0x1u);  // 0068FA26 mov dword ptr [ecx+0x95C], 0x01
        c.edx = R32(0x921F4Cu);  // 0068FA30 mov edx, [0x00921F4C]
        c.esi = R32(c.edx + 0x4u);  // 0068FA36 mov esi, [edx+0x04]
        Push(c, 0xCu);  // 0068FA39 push 0x0C
        CallAt(c, R32(0x922928u), 0x0068FA41);  // 0068FA3B call [0x00922928]
        c.esp = c.esp + 0x4u;  // 0068FA41 add esp, 0x04
        if (c.eax == 0) goto loc_0068FACD;  // 0068FA46 jz 0x0068FACD
        W32(c.eax, 0x7F5BA0u);  // 0068FA4C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x68F950u);  // 0068FA52 mov dword ptr [eax+0x04], 0x68F950
        W32(c.eax + 0x8u, c.esi);  // 0068FA59 mov [eax+0x08], esi
        goto loc_0068FACF;  // 0068FA5C jmp 0x0068FACF
    }
    c.eax = c.esp + 0xCu;  // 0068FA5E lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0068FA62 push 0x7F4CCC
    Push(c, c.eax);  // 0068FA67 push eax
    CallAt(c, 0x0011A6B0, 0x0068FA6D);  // 0068FA68 call 0x0011A6B0
    Push(c, 0x7F8A20u);  // 0068FA6D push 0x7F8A20
    c.edi = 0x1u;  // 0068FA72 mov edi, 0x01
    Push(c, c.eax);  // 0068FA77 push eax
    W32(c.esp + 0x2Cu, c.edi);  // 0068FA78 mov [esp+0x2C], edi
    CallAt(c, 0x0011D7C0, 0x0068FA81);  // 0068FA7C call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0068FA81 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0068FA84 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0068FA88 mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 0068FA8A mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0068FA93);  // 0068FA8E call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0068FAE4;  // 0068FA95 jz 0x0068FAE4
    c.ecx = R32(0x921F4Cu);  // 0068FA97 mov ecx, [0x00921F4C]
    W32(c.ecx + 0x95Cu, c.edi);  // 0068FA9D mov [ecx+0x95C], edi
    c.edx = R32(0x921F4Cu);  // 0068FAA3 mov edx, [0x00921F4C]
    c.esi = R32(c.edx + 0x4u);  // 0068FAA9 mov esi, [edx+0x04]
    Push(c, 0xCu);  // 0068FAAC push 0x0C
    CallAt(c, R32(0x922928u), 0x0068FAB4);  // 0068FAAE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068FAB4 add esp, 0x04
    if (c.eax == 0) goto loc_0068FACD;  // 0068FAB9 jz 0x0068FACD
    W32(c.eax, 0x7F5BA0u);  // 0068FABB mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x68DF50u);  // 0068FAC1 mov dword ptr [eax+0x04], 0x68DF50
    W32(c.eax + 0x8u, c.esi);  // 0068FAC8 mov [eax+0x08], esi
    goto loc_0068FACF;  // 0068FACB jmp 0x0068FACF
loc_0068FACD:
    c.eax = 0u;  // 0068FACD xor eax, eax
loc_0068FACF:
    Push(c, 0x0u);  // 0068FACF push 0x00
    Push(c, c.eax);  // 0068FAD1 push eax
    Push(c, c.esi);  // 0068FAD2 push esi
    Push(c, 0x0u);  // 0068FAD3 push 0x00
    Push(c, 0x0u);  // 0068FAD5 push 0x00
    Push(c, 0x0u);  // 0068FAD7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068FADF);  // 0068FAD9 call [0x0092216C]
    goto loc_0068FD17;  // 0068FADF jmp 0x0068FD17
loc_0068FAE4:
    c.eax = c.esp + 0xCu;  // 0068FAE4 lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0068FAE8 push 0x7F4CCC
    Push(c, c.eax);  // 0068FAED push eax
    CallAt(c, 0x0011A6B0, 0x0068FAF3);  // 0068FAEE call 0x0011A6B0
    Push(c, 0x7FCF48u);  // 0068FAF3 push 0x7FCF48
    Push(c, c.eax);  // 0068FAF8 push eax
    W32(c.esp + 0x2Cu, 0x2u);  // 0068FAF9 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D7C0, 0x0068FB06);  // 0068FB01 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0068FB06 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0068FB09 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0068FB0D mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 0068FB0F mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0068FB18);  // 0068FB13 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0068FB1A jz 0x0068FB44
        c.ecx = R32(0x921F4Cu);  // 0068FB1C mov ecx, [0x00921F4C]
        W32(c.ecx + 0x95Cu, c.edi);  // 0068FB22 mov [ecx+0x95C], edi
        c.edx = R32(0x921F4Cu);  // 0068FB28 mov edx, [0x00921F4C]
        Push(c, c.ecx);  // 0068FB2E push ecx
        c.ecx = R32(c.edx + 0x4u);  // 0068FB2F mov ecx, [edx+0x04]
        c.eax = c.esp;  // 0068FB32 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0068FB34 mov [esp+0x10], esp
        W32(c.eax, c.ecx);  // 0068FB38 mov [eax], ecx
        Push(c, 0x68D6B0u);  // 0068FB3A push 0x68D6B0
        goto loc_0068FD0A;  // 0068FB3F jmp 0x0068FD0A
    }
    c.edx = c.esp + 0xCu;  // 0068FB44 lea edx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0068FB48 push 0x7F4CCC
    Push(c, c.edx);  // 0068FB4D push edx
    CallAt(c, 0x0011A6B0, 0x0068FB53);  // 0068FB4E call 0x0011A6B0
    Push(c, 0x802230u);  // 0068FB53 push 0x802230
    Push(c, c.eax);  // 0068FB58 push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 0068FB59 mov dword ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011D7C0, 0x0068FB66);  // 0068FB61 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0068FB66 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0068FB69 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0068FB6D mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 0068FB6F mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0068FB78);  // 0068FB73 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0068FB7A jz 0x0068FB98
        c.eax = R32(0x921F4Cu);  // 0068FB7C mov eax, [0x00921F4C]
        Push(c, c.ecx);  // 0068FB81 push ecx
        W32(c.eax + 0x95Cu, c.edi);  // 0068FB82 mov [eax+0x95C], edi
        W32(c.esp + 0x10u, c.esp);  // 0068FB88 mov [esp+0x10], esp
        c.eax = c.esp;  // 0068FB8C mov eax, esp
        Push(c, 0x68A0B0u);  // 0068FB8E push 0x68A0B0
        goto loc_0068FCFF;  // 0068FB93 jmp 0x0068FCFF
    }
    c.eax = c.esp + 0xCu;  // 0068FB98 lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0068FB9C push 0x7F4CCC
    Push(c, c.eax);  // 0068FBA1 push eax
    CallAt(c, 0x0011A6B0, 0x0068FBA7);  // 0068FBA2 call 0x0011A6B0
    Push(c, 0x812840u);  // 0068FBA7 push 0x812840
    Push(c, c.eax);  // 0068FBAC push eax
    W32(c.esp + 0x2Cu, 0x4u);  // 0068FBAD mov dword ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D7C0, 0x0068FBBA);  // 0068FBB5 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0068FBBA add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0068FBBD lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0068FBC1 mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 0068FBC3 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0068FBCC);  // 0068FBC7 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0068FBCE jz 0x0068FBF8
        c.ecx = R32(0x921F4Cu);  // 0068FBD0 mov ecx, [0x00921F4C]
        W32(c.ecx + 0x95Cu, c.edi);  // 0068FBD6 mov [ecx+0x95C], edi
        c.edx = R32(0x921F4Cu);  // 0068FBDC mov edx, [0x00921F4C]
        Push(c, c.ecx);  // 0068FBE2 push ecx
        c.ecx = R32(c.edx + 0x4u);  // 0068FBE3 mov ecx, [edx+0x04]
        c.eax = c.esp;  // 0068FBE6 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0068FBE8 mov [esp+0x10], esp
        W32(c.eax, c.ecx);  // 0068FBEC mov [eax], ecx
        Push(c, 0x6893D0u);  // 0068FBEE push 0x6893D0
        goto loc_0068FD0A;  // 0068FBF3 jmp 0x0068FD0A
    }
    c.edx = c.esp + 0xCu;  // 0068FBF8 lea edx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0068FBFC push 0x7F4CCC
    Push(c, c.edx);  // 0068FC01 push edx
    CallAt(c, 0x0011A6B0, 0x0068FC07);  // 0068FC02 call 0x0011A6B0
    Push(c, 0x7FCF38u);  // 0068FC07 push 0x7FCF38
    Push(c, c.eax);  // 0068FC0C push eax
    W32(c.esp + 0x2Cu, 0x5u);  // 0068FC0D mov dword ptr [esp+0x2C], 0x05
    CallAt(c, 0x0011D7C0, 0x0068FC1A);  // 0068FC15 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0068FC1A add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0068FC1D lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0068FC21 mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 0068FC23 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0068FC2C);  // 0068FC27 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0068FC2E jz 0x0068FC4C
        c.eax = R32(0x921F4Cu);  // 0068FC30 mov eax, [0x00921F4C]
        Push(c, c.ecx);  // 0068FC35 push ecx
        W32(c.eax + 0x95Cu, c.edi);  // 0068FC36 mov [eax+0x95C], edi
        W32(c.esp + 0x10u, c.esp);  // 0068FC3C mov [esp+0x10], esp
        c.eax = c.esp;  // 0068FC40 mov eax, esp
        Push(c, 0x688C10u);  // 0068FC42 push 0x688C10
        goto loc_0068FCFF;  // 0068FC47 jmp 0x0068FCFF
    }
    c.eax = c.esp + 0xCu;  // 0068FC4C lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0068FC50 push 0x7F4CCC
    Push(c, c.eax);  // 0068FC55 push eax
    CallAt(c, 0x0011A6B0, 0x0068FC5B);  // 0068FC56 call 0x0011A6B0
    Push(c, 0x8159C4u);  // 0068FC5B push 0x8159C4
    Push(c, c.eax);  // 0068FC60 push eax
    W32(c.esp + 0x2Cu, 0x6u);  // 0068FC61 mov dword ptr [esp+0x2C], 0x06
    CallAt(c, 0x0011D7C0, 0x0068FC6E);  // 0068FC69 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0068FC6E add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0068FC71 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0068FC75 mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 0068FC77 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0068FC80);  // 0068FC7B call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0068FC82 jz 0x0068FCA9
        c.ecx = R32(0x921F4Cu);  // 0068FC84 mov ecx, [0x00921F4C]
        W32(c.ecx + 0x95Cu, c.edi);  // 0068FC8A mov [ecx+0x95C], edi
        c.edx = R32(0x921F4Cu);  // 0068FC90 mov edx, [0x00921F4C]
        Push(c, c.ecx);  // 0068FC96 push ecx
        c.ecx = R32(c.edx + 0x4u);  // 0068FC97 mov ecx, [edx+0x04]
        c.eax = c.esp;  // 0068FC9A mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0068FC9C mov [esp+0x10], esp
        W32(c.eax, c.ecx);  // 0068FCA0 mov [eax], ecx
        Push(c, 0x686D60u);  // 0068FCA2 push 0x686D60
        goto loc_0068FD0A;  // 0068FCA7 jmp 0x0068FD0A
    }
    c.edx = c.esp + 0x10u;  // 0068FCA9 lea edx, [esp+0x10]
    Push(c, 0x7F4CCCu);  // 0068FCAD push 0x7F4CCC
    Push(c, c.edx);  // 0068FCB2 push edx
    CallAt(c, 0x0011A6B0, 0x0068FCB8);  // 0068FCB3 call 0x0011A6B0
    Push(c, 0x8159BCu);  // 0068FCB8 push 0x8159BC
    Push(c, c.eax);  // 0068FCBD push eax
    W32(c.esp + 0x2Cu, 0x7u);  // 0068FCBE mov dword ptr [esp+0x2C], 0x07
    CallAt(c, 0x0011D7C0, 0x0068FCCB);  // 0068FCC6 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0068FCCB add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0068FCCE lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0068FCD2 mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 0068FCD4 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0068FCDD);  // 0068FCD8 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.eax = R32(0x921F4Cu);  // 0068FCDF mov eax, [0x00921F4C]
    Push(c, c.ecx);  // 0068FCE4 push ecx
    W32(c.eax + 0x95Cu, c.edi);  // 0068FCE5 mov [eax+0x95C], edi
    W32(c.esp + 0x10u, c.esp);  // 0068FCEB mov [esp+0x10], esp
    c.eax = c.esp;  // 0068FCEF mov eax, esp
    if (ua != 0) {  // 0068FCF1 jz 0x0068FCFA
        Push(c, 0x686230u);  // 0068FCF3 push 0x686230
        goto loc_0068FCFF;  // 0068FCF8 jmp 0x0068FCFF
    }
    Push(c, 0x68F950u);  // 0068FCFA push 0x68F950
loc_0068FCFF:
    c.ecx = R32(0x921F4Cu);  // 0068FCFF mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x4u);  // 0068FD05 mov edx, [ecx+0x04]
    W32(c.eax, c.edx);  // 0068FD08 mov [eax], edx
loc_0068FD0A:
    Push(c, 0x0u);  // 0068FD0A push 0x00
    Push(c, 0x0u);  // 0068FD0C push 0x00
    Push(c, 0x0u);  // 0068FD0E push 0x00
    Push(c, 0x0u);  // 0068FD10 push 0x00
    CallAt(c, 0x0011A910, 0x0068FD17);  // 0068FD12 call 0x0011A910
loc_0068FD17:
    c.eax = R32(0x921F4Cu);  // 0068FD17 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x849u)));  // 0068FD1C mov cl, byte ptr [eax+0x849]
    c.esp = c.esp + 0x18u;  // 0068FD22 add esp, 0x18
    if ((c.ecx & 0xFF) != 0) {  // 0068FD27 jz 0x0068FD2F
        CallAt(c, R32(0x922324u), 0x0068FD2F);  // 0068FD29 call [0x00922324]
    }
    c.ecx = R32(c.esp + 0x14u);  // 0068FD2F mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0068FD33 pop edi
    c.esi = Pop(c);  // 0068FD34 pop esi
    W32(c.fs_base, c.ecx);  // 0068FD35 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0068FD3C pop ebx
    c.esp = c.esp + 0x14u;  // 0068FD3D add esp, 0x14
    return Ret(c);  // 0068FD40 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006660C0) { decomp::BroLvl_troina_e3_ev3_radio_damage_Wait_6660C0(ctx); }
DECOMP_FUNC(006714A0) { decomp::BroLvl_troina_HawkinsAfterCavein_WaitTill_6714A0(ctx); }
DECOMP_FUNC(00671E58) { decomp::BroLvl_troina_Event5Sherman_WaitLoop_671E58(ctx); }
DECOMP_FUNC(00689A90) { decomp::BroLvl_troina_WaitOnObject_689A90(ctx); }
DECOMP_FUNC(0068F9C0) { decomp::BroLvl_troina_HandleSkipto_Wait_68F9C0(ctx); }
