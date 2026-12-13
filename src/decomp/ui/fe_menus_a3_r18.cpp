// ui / fe_menus, agent 3 round 18: small functions (0x223F20, 0x224270, 0x2243C0).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// UI_LiveMenuSignal (00223F20): (ecx the menu; the button) the live menu's buttons handled
void UI_LiveMenuSignal(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00223F20 push ecx
    Push(c, c.esi);  // 00223F21 push esi
    c.esi = c.ecx;  // 00223F22 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x49u)));  // 00223F24 mov al, byte ptr [esi+0x49]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x4u, c.esi);  // 00223F29 mov [esp+0x04], esi
    if (ua != 0) goto loc_0022405B;  // 00223F2D jnz 0x0022405B
    c.eax = R32(c.esp + 0xCu);  // 00223F33 mov eax, [esp+0x0C]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 00223F37 sub eax, 0x00
    Push(c, c.ebp);  // 00223F3A push ebp
    c.ebp = R32(0x95F6FCu);  // 00223F3B mov ebp, [0x0095F6FC]
    Push(c, c.edi);  // 00223F41 push edi
    if (ua != ub) {  // 00223F42 jz 0x0022404C
        c.eax = c.eax - 1u;  // 00223F48 dec eax
        if (c.eax != 0) {  // 00223F49 jz 0x00223FF1
            c.eax = c.eax - 1u;  // 00223F4F dec eax
            if (c.eax != 0) goto loc_00224059;  // 00223F50 jnz 0x00224059
            if (R32(c.ebp + 0x4u) == 0x2u) {  // 00223F5A jnz 0x00223FD6
                c.eax = R32(0x95F900u);  // 00223F5C mov eax, [0x0095F900]
                Push(c, 0x1u);  // 00223F61 push 0x01
                Push(c, 0x82DFEBu);  // 00223F63 push 0x82DFEB
                Push(c, 0x0u);  // 00223F68 push 0x00
                Push(c, 0x0u);  // 00223F6A push 0x00
                Push(c, c.eax);  // 00223F6C push eax
                c.eax = 0x83CA0Cu;  // 00223F6D mov eax, 0x83CA0C
                CallAt(c, 0x003319E0, 0x00223F77);  // 00223F72 call 0x003319E0
                c.eax = R32(0x95F900u);  // 00223F77 mov eax, [0x0095F900]
                Push(c, 0x2239C0u);  // 00223F7C push 0x2239C0
                Push(c, 0x82C8B8u);  // 00223F81 push 0x82C8B8
                CallAt(c, 0x00012320, 0x00223F8B);  // 00223F86 call 0x00012320
                c.eax = R32(0x95F900u);  // 00223F8B mov eax, [0x0095F900]
                Push(c, 0x220D30u);  // 00223F90 push 0x220D30
                Push(c, 0x82C8A8u);  // 00223F95 push 0x82C8A8
                CallAt(c, 0x00012320, 0x00223F9F);  // 00223F9A call 0x00012320
                c.eax = R32(0x95F900u);  // 00223F9F mov eax, [0x0095F900]
                c.edx = R32(c.eax + 0xCu);  // 00223FA4 mov edx, [eax+0x0C]
                c.ecx = 0u;  // 00223FA7 xor ecx, ecx
                ua = c.edx;
                c.edx = R32(c.eax + 0x4u);  // 00223FAB mov edx, [eax+0x04]
                SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00223FAE setnz cl
                c.edi = Pop(c);  // 00223FB1 pop edi
                c.ebp = Pop(c);  // 00223FB2 pop ebp
                c.esi = Pop(c);  // 00223FB3 pop esi
                c.eax = R32(c.edx + c.ecx * 4);  // 00223FB4 mov eax, [edx+ecx*4]
                W16(c.eax + 0x22u, uint16_t(0x1u));  // 00223FB7 mov word ptr [eax+0x22], 0x01
                W8(c.eax + 0x5Au, uint8_t(0x1u));  // 00223FBD mov byte ptr [eax+0x5A], 0x01
                c.esp = c.esp + 0x4u;  // 00223FC1 add esp, 0x04
                W32(c.esp + 0x4u, 0x1u);  // 00223FC4 mov dword ptr [esp+0x04], 0x01
                c.eax = R32(0x95F900u);  // 00223FCC mov eax, [0x0095F900]
                return Jump(c, 0x00012390);  // 00223FD1 jmp 0x00012390
            }
            c.edi = 0x40140u;  // 00223FD6 mov edi, 0x40140
            c.esi = c.ebp;  // 00223FDB mov esi, ebp
            CallAt(c, 0x00221EB0, 0x00223FE2);  // 00223FDD call 0x00221EB0
            c.eax = R32(c.esp + 0xCu);  // 00223FE2 mov eax, [esp+0x0C]
            c.edi = Pop(c);  // 00223FE6 pop edi
            c.ebp = Pop(c);  // 00223FE7 pop ebp
            W8(c.eax + 0x49u, uint8_t(0x1u));  // 00223FE8 mov byte ptr [eax+0x49], 0x01
            c.esi = Pop(c);  // 00223FEC pop esi
            c.ecx = Pop(c);  // 00223FED pop ecx
            return Ret(c, 0x4);  // 00223FEE ret 0x04
        }
        c.eax = R32(c.ebp + 0x44D0u);  // 00223FF1 mov eax, [ebp+0x44D0]
        c.edx = c.ebp;  // 00223FF7 mov edx, ebp
        CallAt(c, 0x00221D50, 0x00223FFE);  // 00223FF9 call 0x00221D50
        ua = R32(c.ebp + 0x4470u); ub = 0x1u;
        c.eax = R32(c.ebp + 0x44D0u);  // 00224005 mov eax, [ebp+0x44D0]
        if (ua == ub) {  // 0022400B jnz 0x0022400F
            c.eax = 0u;  // 0022400D xor eax, eax
        }
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 0022400F imul eax, eax, 0xFE8
        ua = uint32_t(R8(c.eax + c.ebp * 1 + 0x6Cu)); ub = 0x1u;
        c.edi = Pop(c);  // 0022401A pop edi
        c.ebp = Pop(c);  // 0022401B pop ebp
        if ((ua & ub) != 0) {  // 0022401C jz 0x00224035
            c.ecx = R32(c.esi + 0x4u);  // 0022401E mov ecx, [esi+0x04]
            c.ecx = R32(c.ecx + 0x4u);  // 00224021 mov ecx, [ecx+0x04]
            c.edx = R32(c.ecx);  // 00224024 mov edx, [ecx]
            c.esi = Pop(c);  // 00224026 pop esi
            c.esp = c.esp + 0x4u;  // 00224027 add esp, 0x04
            W32(c.esp + 0x4u, 0x83CA34u);  // 0022402A mov dword ptr [esp+0x04], 0x83CA34
            return Jump(c, R32(c.edx + 0x30u));  // 00224032 jmp [edx+0x30]
        }
        c.eax = R32(c.esi + 0x4u);  // 00224035 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x4u);  // 00224038 mov ecx, [eax+0x04]
        c.edx = R32(c.ecx);  // 0022403B mov edx, [ecx]
        c.esi = Pop(c);  // 0022403D pop esi
        c.esp = c.esp + 0x4u;  // 0022403E add esp, 0x04
        W32(c.esp + 0x4u, 0x83CA1Cu);  // 00224041 mov dword ptr [esp+0x04], 0x83CA1C
        return Jump(c, R32(c.edx + 0x30u));  // 00224049 jmp [edx+0x30]
    }
    c.esi = R32(c.ebp + 0x44D0u);  // 0022404C mov esi, [ebp+0x44D0]
    c.edi = c.ebp;  // 00224052 mov edi, ebp
    CallAt(c, 0x00221E60, 0x00224059);  // 00224054 call 0x00221E60
loc_00224059:
    c.edi = Pop(c);  // 00224059 pop edi
    c.ebp = Pop(c);  // 0022405A pop ebp
loc_0022405B:
    c.esi = Pop(c);  // 0022405B pop esi
    c.ecx = Pop(c);  // 0022405C pop ecx
    return Ret(c, 0x4);  // 0022405D ret 0x04
}

// UI_LiveMenuSignal2 (00224270): (ecx the menu; the button) a second live menu's buttons handled
void UI_LiveMenuSignal2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00224270 push ecx
    Push(c, c.ebp);  // 00224271 push ebp
    c.ebp = R32(0x95F6FCu);  // 00224272 mov ebp, [0x0095F6FC]
    Push(c, c.esi);  // 00224278 push esi
    c.esi = c.ecx;  // 00224279 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x49u)));  // 0022427B mov al, byte ptr [esi+0x49]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x8u, c.esi);  // 00224280 mov [esp+0x08], esi
    if (ua != 0) goto loc_002243AB;  // 00224284 jnz 0x002243AB
    c.eax = R32(c.esp + 0x10u);  // 0022428A mov eax, [esp+0x10]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0022428E sub eax, 0x00
    Push(c, c.edi);  // 00224291 push edi
    if (ua != ub) {  // 00224292 jz 0x0022439D
        c.eax = c.eax - 1u;  // 00224298 dec eax
        if (c.eax != 0) {  // 00224299 jz 0x00224341
            c.eax = c.eax - 1u;  // 0022429F dec eax
            if (c.eax != 0) goto loc_002243AA;  // 002242A0 jnz 0x002243AA
            if (R32(c.ebp + 0x4u) == 0x2u) {  // 002242AA jnz 0x00224326
                c.eax = R32(0x95F900u);  // 002242AC mov eax, [0x0095F900]
                Push(c, 0x1u);  // 002242B1 push 0x01
                Push(c, 0x82DFEBu);  // 002242B3 push 0x82DFEB
                Push(c, 0x0u);  // 002242B8 push 0x00
                Push(c, 0x0u);  // 002242BA push 0x00
                Push(c, c.eax);  // 002242BC push eax
                c.eax = 0x83CA0Cu;  // 002242BD mov eax, 0x83CA0C
                CallAt(c, 0x003319E0, 0x002242C7);  // 002242C2 call 0x003319E0
                c.eax = R32(0x95F900u);  // 002242C7 mov eax, [0x0095F900]
                Push(c, 0x223A70u);  // 002242CC push 0x223A70
                Push(c, 0x82C8B8u);  // 002242D1 push 0x82C8B8
                CallAt(c, 0x00012320, 0x002242DB);  // 002242D6 call 0x00012320
                c.eax = R32(0x95F900u);  // 002242DB mov eax, [0x0095F900]
                Push(c, 0x220D70u);  // 002242E0 push 0x220D70
                Push(c, 0x82C8A8u);  // 002242E5 push 0x82C8A8
                CallAt(c, 0x00012320, 0x002242EF);  // 002242EA call 0x00012320
                c.eax = R32(0x95F900u);  // 002242EF mov eax, [0x0095F900]
                c.edx = R32(c.eax + 0xCu);  // 002242F4 mov edx, [eax+0x0C]
                c.ecx = 0u;  // 002242F7 xor ecx, ecx
                ua = c.edx;
                c.edx = R32(c.eax + 0x4u);  // 002242FB mov edx, [eax+0x04]
                SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 002242FE setnz cl
                c.edi = Pop(c);  // 00224301 pop edi
                c.esi = Pop(c);  // 00224302 pop esi
                c.ebp = Pop(c);  // 00224303 pop ebp
                c.eax = R32(c.edx + c.ecx * 4);  // 00224304 mov eax, [edx+ecx*4]
                W16(c.eax + 0x22u, uint16_t(0x1u));  // 00224307 mov word ptr [eax+0x22], 0x01
                W8(c.eax + 0x5Au, uint8_t(0x1u));  // 0022430D mov byte ptr [eax+0x5A], 0x01
                c.esp = c.esp + 0x4u;  // 00224311 add esp, 0x04
                W32(c.esp + 0x4u, 0x1u);  // 00224314 mov dword ptr [esp+0x04], 0x01
                c.eax = R32(0x95F900u);  // 0022431C mov eax, [0x0095F900]
                return Jump(c, 0x00012390);  // 00224321 jmp 0x00012390
            }
            c.edi = 0x40140u;  // 00224326 mov edi, 0x40140
            c.esi = c.ebp;  // 0022432B mov esi, ebp
            CallAt(c, 0x00221EB0, 0x00224332);  // 0022432D call 0x00221EB0
            c.eax = R32(c.esp + 0xCu);  // 00224332 mov eax, [esp+0x0C]
            c.edi = Pop(c);  // 00224336 pop edi
            c.esi = Pop(c);  // 00224337 pop esi
            W8(c.eax + 0x49u, uint8_t(0x1u));  // 00224338 mov byte ptr [eax+0x49], 0x01
            c.ebp = Pop(c);  // 0022433C pop ebp
            c.ecx = Pop(c);  // 0022433D pop ecx
            return Ret(c, 0x4);  // 0022433E ret 0x04
        }
        c.eax = R32(c.ebp + 0x44D0u);  // 00224341 mov eax, [ebp+0x44D0]
        c.edx = c.ebp;  // 00224347 mov edx, ebp
        CallAt(c, 0x00221D50, 0x0022434E);  // 00224349 call 0x00221D50
        ua = R32(c.ebp + 0x4470u); ub = 0x1u;
        c.eax = R32(c.ebp + 0x44D0u);  // 00224355 mov eax, [ebp+0x44D0]
        if (ua == ub) {  // 0022435B jnz 0x0022435F
            c.eax = 0u;  // 0022435D xor eax, eax
        }
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 0022435F imul eax, eax, 0xFE8
        ua = uint32_t(R8(c.eax + c.ebp * 1 + 0x6Cu)); ub = 0x1u;
        c.edi = Pop(c);  // 0022436A pop edi
        if ((ua & ub) != 0) {  // 0022436B jz 0x00224385
            c.ecx = R32(c.esi + 0x4u);  // 0022436D mov ecx, [esi+0x04]
            c.ecx = R32(c.ecx + 0x4u);  // 00224370 mov ecx, [ecx+0x04]
            c.edx = R32(c.ecx);  // 00224373 mov edx, [ecx]
            c.esi = Pop(c);  // 00224375 pop esi
            c.ebp = Pop(c);  // 00224376 pop ebp
            c.esp = c.esp + 0x4u;  // 00224377 add esp, 0x04
            W32(c.esp + 0x4u, 0x83CA34u);  // 0022437A mov dword ptr [esp+0x04], 0x83CA34
            return Jump(c, R32(c.edx + 0x30u));  // 00224382 jmp [edx+0x30]
        }
        c.eax = R32(c.esi + 0x4u);  // 00224385 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x4u);  // 00224388 mov ecx, [eax+0x04]
        c.edx = R32(c.ecx);  // 0022438B mov edx, [ecx]
        c.esi = Pop(c);  // 0022438D pop esi
        c.ebp = Pop(c);  // 0022438E pop ebp
        c.esp = c.esp + 0x4u;  // 0022438F add esp, 0x04
        W32(c.esp + 0x4u, 0x83CA1Cu);  // 00224392 mov dword ptr [esp+0x04], 0x83CA1C
        return Jump(c, R32(c.edx + 0x30u));  // 0022439A jmp [edx+0x30]
    }
    c.esi = R32(c.ebp + 0x44D0u);  // 0022439D mov esi, [ebp+0x44D0]
    c.edi = c.ebp;  // 002243A3 mov edi, ebp
    CallAt(c, 0x00221E60, 0x002243AA);  // 002243A5 call 0x00221E60
loc_002243AA:
    c.edi = Pop(c);  // 002243AA pop edi
loc_002243AB:
    c.esi = Pop(c);  // 002243AB pop esi
    c.ebp = Pop(c);  // 002243AC pop ebp
    c.ecx = Pop(c);  // 002243AD pop ecx
    return Ret(c, 0x4);  // 002243AE ret 0x04
}

// UI_LiveMenuUpdate (002243C0): (ecx the menu; the time) the live menu's frame (0x314BA0, 0x331FB0) and its two items
// (0x321650)
void UI_LiveMenuUpdate(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 002243C0 mov eax, [esp+0x04]
    Push(c, c.ebx);  // 002243C4 push ebx
    Push(c, c.esi);  // 002243C5 push esi
    Push(c, c.edi);  // 002243C6 push edi
    Push(c, c.eax);  // 002243C7 push eax
    c.esi = c.ecx;  // 002243C8 mov esi, ecx
    CallAt(c, 0x00314BA0, 0x002243CF);  // 002243CA call 0x00314BA0
    CallAt(c, 0x00331FB0, 0x002243D4);  // 002243CF call 0x00331FB0
    c.eax = R32(c.esi + 0x34u);  // 002243D4 mov eax, [esi+0x34]
    Push(c, 0x83CA6Cu);  // 002243D7 push 0x83CA6C
    CallAt(c, 0x00321650, 0x002243E1);  // 002243DC call 0x00321650
    c.ebx = c.eax;  // 002243E1 mov ebx, eax
    c.eax = R32(c.esi + 0x34u);  // 002243E3 mov eax, [esi+0x34]
    Push(c, 0x83CA7Cu);  // 002243E6 push 0x83CA7C
    CallAt(c, 0x00321650, 0x002243F0);  // 002243EB call 0x00321650
    c.ecx = c.esi + 0x44u;  // 002243F0 lea ecx, [esi+0x44]
    Push(c, c.ecx);  // 002243F3 push ecx
    c.edi = c.eax;  // 002243F4 mov edi, eax
    CallAt(c, 0x002228E0, 0x002243FB);  // 002243F6 call 0x002228E0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x49u)));  // 002243FB mov al, byte ptr [esi+0x49]
    c.esp = c.esp + 0x4u;  // 002243FE add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00224415;  // 00224403 jz 0x00224415
    c.edx = R32(0x95F6FCu);  // 00224405 mov edx, [0x0095F6FC]
    if (R32(c.edx + 0x4u) == 0x1u) goto loc_00224415;  // 0022440F jz 0x00224415
    W8(c.esi + 0x49u, uint8_t(0x0u));  // 00224411 mov byte ptr [esi+0x49], 0x00
loc_00224415:
    c.edx = R32(0x95F6FCu);  // 00224415 mov edx, [0x0095F6FC]
    c.ebx = R32(c.edx + 0x4u);  // 0022441B mov ebx, [edx+0x04]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x48u)));  // 0022441E mov al, byte ptr [esi+0x48]
    c.ecx = 0u;  // 00224421 xor ecx, ecx
    SetLow8(c.ecx, (c.ebx == 0x2u) ? 1u : 0u);  // 00224426 setz cl
    c.edx = (c.eax & 0xFF);  // 00224429 movzx edx, al
    if (c.edx == c.ecx) goto loc_0022448A;  // 0022442E jz 0x0022448A
    c.ecx = R32(c.esi + 0x4u);  // 00224430 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx);  // 00224433 mov ecx, [ecx]
    c.edx = R32(c.ecx);  // 00224435 mov edx, [ecx]
    Push(c, c.eax);  // 00224437 push eax
    CallAt(c, R32(c.edx + 0x20u), 0x0022443B);  // 00224438 call [edx+0x20]
    c.eax = R32(c.esi + 0x4u);  // 0022443B mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0022443E mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 00224441 mov edx, [ecx]
    c.eax = 0u;  // 00224443 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x48u)));  // 00224445 mov al, byte ptr [esi+0x48]
    Push(c, c.eax);  // 00224448 push eax
    CallAt(c, R32(c.edx + 0x20u), 0x0022444C);  // 00224449 call [edx+0x20]
    c.ecx = R32(c.esi + 0x4u);  // 0022444C mov ecx, [esi+0x04]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x48u)));  // 0022444F mov al, byte ptr [esi+0x48]
    ua = (c.eax & 0xFF);
    c.ecx = R32(c.ecx + 0x8u);  // 00224454 mov ecx, [ecx+0x08]
    c.edx = R32(c.ecx);  // 00224457 mov edx, [ecx]
    if (ua != 0) {  // 00224459 jz 0x00224469
        Push(c, 0x83CA4Cu);  // 0022445B push 0x83CA4C
        CallAt(c, R32(c.edx + 0x30u), 0x00224463);  // 00224460 call [edx+0x30]
        Push(c, 0x1u);  // 00224463 push 0x01
        Push(c, 0x2u);  // 00224465 push 0x02
        goto loc_00224475;  // 00224467 jmp 0x00224475
    }
    Push(c, 0x83CA5Cu);  // 00224469 push 0x83CA5C
    CallAt(c, R32(c.edx + 0x30u), 0x00224471);  // 0022446E call [edx+0x30]
    Push(c, 0x1u);  // 00224471 push 0x01
    Push(c, 0x0u);  // 00224473 push 0x00
loc_00224475:
    c.eax = R32(c.esi);  // 00224475 mov eax, [esi]
    c.ecx = c.esi;  // 00224477 mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x0022447F);  // 00224479 call [eax+0x88]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x48u)));  // 0022447F mov al, byte ptr [esi+0x48]
    SetLow8(c.ecx, ((c.eax & 0xFF) == 0) ? 1u : 0u);  // 00224484 setz cl
    W8(c.esi + 0x48u, uint8_t((c.ecx & 0xFF)));  // 00224487 mov byte ptr [esi+0x48], cl
loc_0022448A:
    c.edi = Pop(c);  // 0022448A pop edi
    c.esi = Pop(c);  // 0022448B pop esi
    c.ebx = Pop(c);  // 0022448C pop ebx
    return Ret(c, 0x4);  // 0022448D ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00223F20) { decomp::UI_LiveMenuSignal(ctx); }
DECOMP_FUNC(00224270) { decomp::UI_LiveMenuSignal2(ctx); }
DECOMP_FUNC(002243C0) { decomp::UI_LiveMenuUpdate(ctx); }
