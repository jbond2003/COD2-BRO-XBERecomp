// G_FreeEntityContents (0x2EDA30): everything an entity holds released before its slot is freed.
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

// G_FreeEntityContents (ecx the entity, thiscall): what the entity holds released in turn: its script object (flag
// 0x1000 of +0x2A4, 0x2c5ef0), its place in the actor block lists (0x1fb7f0), its memory block (+0x3D4, Z_Free) and
// those of the entities linked to it (+0x3D0, each unlinked by 0x2b7900), its physics (0x231670); with a model
// (+0x22C) its DObj (0x240ce0), ragdoll (+0x238, 0x2348e0) and anim object (0x231b0) and its place in the entity
// list (0x24cab0); unlinked from the world (+0xD0 cleared, SV_UnlinkEntity); its anim tree (+0x254) queued for
// clearing (0x987070 list, 0x2ced30); 0x206360 for +0x240; as a sentient (+0x244) removed from the sentients and its
// field strings freed, its +0x5C set from the decremented count at 0x95F420; otherwise every reference to it
// cleared (G_ClearEntityReferences), every actor's turret (+0x136C, Actor_LeaveTurret) and +0x1310 that point to it
// let go, and the first team's sentient list (0x985378, 33 of 0x60) cleared of it; a corpse (type 13) clears its
// g_actorCorpses slot (0x9881C8, 16 of 0x1C; slot 0 when it has none); a turret user (+0x24C, 0x25cc60) and a
// vehicle (+0x248, 0x26a230) released; +0x428 handed to the hook at [0x95F49C]+0x808; with flag 0x200000 its handle
// taken out of the list at 0x960070; its handle freed (0x97A968 table: serial bumped, free bit set) and its number's
// slot at 0x97D370 cleared; its +0xC4 counter bumped; its models (+0x22C, +0x450, +0x454, +0x250) freed to the
// memory context of its level (+0x220, -1 the current one: 0x95F638) or with Z_Free; its +0x230 and +0x234 objects
// to the small heaps at 0x95F570 and 0x95F568; and its 15 script strings (+0x25C to +0x40C) released, the last by a
// jump into ScriptString_Release
void G_FreeEntityContents(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002EDA30 push ebp
    c.ebp = c.ecx;  // 002EDA31 mov ebp, ecx
    c.eax = R32(c.ebp + 0x2A4u);  // 002EDA33 mov eax, [ebp+0x2A4]
    ua = ((c.eax >> 8) & 0xFF); ub = 0x10u;
    Push(c, c.esi);  // 002EDA3C push esi
    Push(c, c.edi);  // 002EDA3D push edi
    if ((ua & ub) != 0) {  // 002EDA3E jz 0x002EDA4D
        c.esi = R32(0x95F4F4u);  // 002EDA40 mov esi, [0x0095F4F4]
        c.eax = c.ebp;  // 002EDA46 mov eax, ebp
        CallAt(c, 0x002C5EF0, 0x002EDA4D);  // 002EDA48 call 0x002C5EF0
    }
    Push(c, c.ebx);  // 002EDA4D push ebx
    c.ebx = c.ebp;  // 002EDA4E mov ebx, ebp
    c.esi = 0x98AA90u;  // 002EDA50 mov esi, 0x98AA90
    CallAt(c, 0x001FB7F0, 0x002EDA5A);  // 002EDA55 call 0x001FB7F0
    c.eax = R32(c.ebp + 0x3D4u);  // 002EDA5A mov eax, [ebp+0x3D4]
    c.ebx = 0u;  // 002EDA60 xor ebx, ebx
    if (c.eax != c.ebx) {  // 002EDA64 jz 0x002EDA75
        Push(c, c.eax);  // 002EDA66 push eax
        CallAt(c, 0x000428D0, 0x002EDA6C);  // 002EDA67 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002EDA6C add esp, 0x04
        W32(c.ebp + 0x3D4u, c.ebx);  // 002EDA6F mov [ebp+0x3D4], ebx
    }
    c.eax = c.ebp;  // 002EDA75 mov eax, ebp
    CallAt(c, 0x002B7900, 0x002EDA7C);  // 002EDA77 call 0x002B7900
    if (R32(c.ebp + 0x3D0u) == c.ebx) goto loc_002EDABE;  // 002EDA82 jz 0x002EDABE
    // 002EDA84 jmp 0x002EDA90 (to the next instruction)
loc_002EDA90:
    c.esi = R32(c.ebp + 0x3D0u);  // 002EDA90 mov esi, [ebp+0x3D0]
    c.eax = R32(c.esi + 0x3D4u);  // 002EDA96 mov eax, [esi+0x3D4]
    if (c.eax != c.ebx) {  // 002EDA9E jz 0x002EDAAF
        Push(c, c.eax);  // 002EDAA0 push eax
        CallAt(c, 0x000428D0, 0x002EDAA6);  // 002EDAA1 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002EDAA6 add esp, 0x04
        W32(c.esi + 0x3D4u, c.ebx);  // 002EDAA9 mov [esi+0x3D4], ebx
    }
    c.eax = c.esi;  // 002EDAAF mov eax, esi
    CallAt(c, 0x002B7900, 0x002EDAB6);  // 002EDAB1 call 0x002B7900
    if (R32(c.ebp + 0x3D0u) != c.ebx) goto loc_002EDA90;  // 002EDABC jnz 0x002EDA90
loc_002EDABE:
    c.eax = c.ebp;  // 002EDABE mov eax, ebp
    CallAt(c, 0x00231670, 0x002EDAC5);  // 002EDAC0 call 0x00231670
    c.edi = R32(c.ebp + 0x22Cu);  // 002EDAC5 mov edi, [ebp+0x22C]
    if (c.edi != c.ebx) {  // 002EDACD jz 0x002EDB17
        c.ebx = 0u;  // 002EDACF xor ebx, ebx
        Push(c, c.ebx);  // 002EDAD1 push ebx
        CallAt(c, 0x00240CE0, 0x002EDAD7);  // 002EDAD2 call 0x00240CE0
        c.esi = R32(c.ebp + 0x238u);  // 002EDAD7 mov esi, [ebp+0x238]
        c.esp = c.esp + 0x4u;  // 002EDADD add esp, 0x04
        if (c.esi != c.ebx) {  // 002EDAE2 jz 0x002EDAEF
            CallAt(c, 0x002348E0, 0x002EDAE9);  // 002EDAE4 call 0x002348E0
            W32(c.ebp + 0x238u, c.ebx);  // 002EDAE9 mov [ebp+0x238], ebx
        }
        c.edi = R32(c.ebp + 0x22Cu);  // 002EDAEF mov edi, [ebp+0x22C]
        c.esi = R32(c.ebp + 0x220u);  // 002EDAF5 mov esi, [ebp+0x220]
        CallAt(c, 0x000231B0, 0x002EDB00);  // 002EDAFB call 0x000231B0
        c.eax = R32(c.ebp + 0x224u);  // 002EDB00 mov eax, [ebp+0x224]
        Push(c, c.eax);  // 002EDB06 push eax
        W32(c.ebp + 0x22Cu, c.ebx);  // 002EDB07 mov [ebp+0x22C], ebx
        CallAt(c, 0x0024CAB0, 0x002EDB12);  // 002EDB0D call 0x0024CAB0
        c.esp = c.esp + 0x4u;  // 002EDB12 add esp, 0x04
        c.ebx = 0u;  // 002EDB15 xor ebx, ebx
    }
    c.eax = c.ebp + 0xD0u;  // 002EDB17 lea eax, [ebp+0xD0]
    W32(c.eax, c.ebx);  // 002EDB1D mov [eax], ebx
    CallAt(c, 0x002AACB0, 0x002EDB24);  // 002EDB1F call 0x002AACB0
    c.eax = R32(c.ebp + 0x254u);  // 002EDB24 mov eax, [ebp+0x254]
    if (c.eax != c.ebx) {  // 002EDB2C jz 0x002EDB4C
        c.ecx = R32(0x987070u);  // 002EDB2E mov ecx, [0x00987070]
        W32(c.ecx * 4 + 0x987074u, c.eax);  // 002EDB34 mov [ecx*4+0x987074], eax
        W32(0x987070u, R32(0x987070u) + 1u);  // 002EDB3B inc [0x00987070]
        CallAt(c, 0x002CED30, 0x002EDB46);  // 002EDB41 call 0x002CED30
        W32(c.ebp + 0x254u, c.ebx);  // 002EDB46 mov [ebp+0x254], ebx
    }
    c.eax = R32(c.ebp + 0x240u);  // 002EDB4C mov eax, [ebp+0x240]
    if (c.eax != c.ebx) {  // 002EDB54 jz 0x002EDB5B
        CallAt(c, 0x00206360, 0x002EDB5B);  // 002EDB56 call 0x00206360
    }
    c.esi = R32(c.ebp + 0x244u);  // 002EDB5B mov esi, [ebp+0x244]
    if (c.esi != c.ebx) {  // 002EDB63 jz 0x002EDB9C
        c.edx = R32(c.esi);  // 002EDB65 mov edx, [esi]
        CallAt(c, 0x002B7780, 0x002EDB6C);  // 002EDB67 call 0x002B7780
        Push(c, c.esi);  // 002EDB6C push esi
        CallAt(c, 0x00200B50, 0x002EDB72);  // 002EDB6D call 0x00200B50
        c.edx = R32(c.esi);  // 002EDB72 mov edx, [esi]
        W32(c.edx + 0x244u, c.ebx);  // 002EDB74 mov [edx+0x244], ebx
        c.esp = c.esp + 0x4u;  // 002EDB7A add esp, 0x04
        c.ebx = c.esi;  // 002EDB7D mov ebx, esi
        c.eax = 0x82FDC0u;  // 002EDB7F mov eax, 0x82FDC0
        CallAt(c, 0x0024C5A0, 0x002EDB89);  // 002EDB84 call 0x0024C5A0
        c.eax = R32(0x95F420u);  // 002EDB89 mov eax, [0x0095F420]
        c.eax = c.eax - 1u;  // 002EDB8E dec eax
        W32(0x95F420u, c.eax);  // 002EDB8F mov [0x0095F420], eax
        W32(c.esi + 0x5Cu, c.eax);  // 002EDB94 mov [esi+0x5C], eax
        goto loc_002EDC38;  // 002EDB97 jmp 0x002EDC38
    }
    c.edx = c.ebp;  // 002EDB9C mov edx, ebp
    CallAt(c, 0x002B7780, 0x002EDBA3);  // 002EDB9E call 0x002B7780
    c.esi = c.esi | 0xFFFFFFFFu;  // 002EDBA3 or esi, 0xFFFFFFFF
    CallAt(c, 0x001FC0C0, 0x002EDBAB);  // 002EDBA6 call 0x001FC0C0
    c.edi = c.eax;  // 002EDBAB mov edi, eax
    if (c.edi == c.ebx) goto loc_002EDBDE;  // 002EDBAF jz 0x002EDBDE
loc_002EDBB1:
    if (R32(c.edi + 0x136Cu) == c.ebp) {  // 002EDBB7 jnz 0x002EDBC0
        c.esi = c.edi;  // 002EDBB9 mov esi, edi
        CallAt(c, 0x00205EF0, 0x002EDBC0);  // 002EDBBB call 0x00205EF0
    }
    if (R32(c.edi + 0x1310u) == c.ebp) {  // 002EDBC6 jnz 0x002EDBCE
        W32(c.edi + 0x1310u, c.ebx);  // 002EDBC8 mov [edi+0x1310], ebx
    }
    c.esi = c.esi | 0xFFFFFFFFu;  // 002EDBCE or esi, 0xFFFFFFFF
    c.eax = c.edi;  // 002EDBD1 mov eax, edi
    CallAt(c, 0x001FC060, 0x002EDBD8);  // 002EDBD3 call 0x001FC060
    c.edi = c.eax;  // 002EDBD8 mov edi, eax
    if (c.edi != c.ebx) goto loc_002EDBB1;  // 002EDBDC jnz 0x002EDBB1
loc_002EDBDE:
    c.esi = R32(0x985378u);  // 002EDBDE mov esi, [0x00985378]
    c.eax = 0u;  // 002EDBE4 xor eax, eax
    c.edx = c.esi + 0x4u;  // 002EDBE6 lea edx, [esi+0x04]
loc_002EDBF0:
    if (int32_t(R32(c.edx + 0x58u)) >= int32_t(c.ebx)) {  // 002EDBF3 jl 0x002EDC02
        c.ecx = R32(c.edx);  // 002EDBF5 mov ecx, [edx]
        c.edi = 0x1u;  // 002EDBF7 mov edi, 0x01
        c.edi = c.edi << (c.ecx & 31);  // 002EDBFC shl edi, cl
        if (c.edi != 0) goto loc_002EDC0D;  // 002EDC00 jnz 0x002EDC0D
    }
    c.eax = c.eax + 1u;  // 002EDC02 inc eax
    c.edx = c.edx + 0x60u;  // 002EDC03 add edx, 0x60
    if (int32_t(c.eax) < int32_t(0x21u)) goto loc_002EDBF0;  // 002EDC09 jl 0x002EDBF0
    goto loc_002EDC38;  // 002EDC0B jmp 0x002EDC38
loc_002EDC0D:
    c.eax = c.eax + c.eax * 2;  // 002EDC0D lea eax, [eax+eax*2]
    c.eax = c.eax << 5u;  // 002EDC10 shl eax, 0x05
    c.eax = c.eax + c.esi;  // 002EDC13 add eax, esi
    if (c.eax == c.ebx) goto loc_002EDC38;  // 002EDC17 jz 0x002EDC38
loc_002EDC20:
    if (R32(c.eax + 0x8u) == c.ebp) {  // 002EDC23 jnz 0x002EDC2C
        W32(c.eax + 0x8u, 0x0u);  // 002EDC25 mov dword ptr [eax+0x08], 0x00
    }
    c.edi = c.edi | 0xFFFFFFFFu;  // 002EDC2C or edi, 0xFFFFFFFF
    CallAt(c, 0x001FA510, 0x002EDC34);  // 002EDC2F call 0x001FA510
    if (c.eax != 0) goto loc_002EDC20;  // 002EDC36 jnz 0x002EDC20
loc_002EDC38:
    SetLow8(c.eax, uint32_t(R8(c.ebp)));  // 002EDC38 mov al, byte ptr [ebp]
    c.ebx = 0u;  // 002EDC3B xor ebx, ebx
    if ((c.eax & 0xFF) != 0xDu) goto loc_002EDC6A;  // 002EDC3F jnz 0x002EDC6A
    c.edx = R32(c.ebp + 0x224u);  // 002EDC41 mov edx, [ebp+0x224]
    c.ecx = 0u;  // 002EDC47 xor ecx, ecx
    c.eax = 0x9881C8u;  // 002EDC49 mov eax, 0x9881C8
loc_002EDC50:
    if (R32(c.eax) != c.edx) {  // 002EDC52 jz 0x002EDC61
        c.eax = c.eax + 0x1Cu;  // 002EDC54 add eax, 0x1C
        c.ecx = c.ecx + 1u;  // 002EDC57 inc ecx
        if (int32_t(c.eax) < int32_t(0x988388u)) goto loc_002EDC50;  // 002EDC5D jl 0x002EDC50
        c.ecx = 0u;  // 002EDC5F xor ecx, ecx
    }
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x1Cu));  // 002EDC61 imul ecx, ecx, 0x1C
    W32(c.ecx + 0x9881C8u, c.ebx);  // 002EDC64 mov [ecx+0x9881C8], ebx
loc_002EDC6A:
    if (R32(c.ebp + 0x24Cu) != c.ebx) {  // 002EDC70 jz 0x002EDC79
        c.edi = c.ebp;  // 002EDC72 mov edi, ebp
        CallAt(c, 0x0025CC60, 0x002EDC79);  // 002EDC74 call 0x0025CC60
    }
    if (R32(c.ebp + 0x248u) != c.ebx) {  // 002EDC7F jz 0x002EDC88
        c.esi = c.ebp;  // 002EDC81 mov esi, ebp
        CallAt(c, 0x0026A230, 0x002EDC88);  // 002EDC83 call 0x0026A230
    }
    c.eax = R32(c.ebp + 0x428u);  // 002EDC88 mov eax, [ebp+0x428]
    if (c.eax == c.ebx) goto loc_002EDCA8;  // 002EDC90 jz 0x002EDCA8
    c.ecx = R32(0x95F49Cu);  // 002EDC92 mov ecx, [0x0095F49C]
    c.ecx = R32(c.ecx + 0x808u);  // 002EDC98 mov ecx, [ecx+0x808]
    if (c.ecx == c.ebx) goto loc_002EDCA8;  // 002EDCA0 jz 0x002EDCA8
    Push(c, c.eax);  // 002EDCA2 push eax
    CallAt(c, c.ecx, 0x002EDCA5);  // 002EDCA3 call ecx
    c.esp = c.esp + 0x4u;  // 002EDCA5 add esp, 0x04
loc_002EDCA8:
    ua = R32(c.ebp + 0x2A4u); ub = 0x200000u;
    W32(c.ebp + 0x428u, c.ebx);  // 002EDCB2 mov [ebp+0x428], ebx
    if ((ua & ub) == 0) goto loc_002EDCFD;  // 002EDCB8 jz 0x002EDCFD
    c.ecx = R32(0x960070u);  // 002EDCBA mov ecx, [0x00960070]
    c.esi = R32(c.ebp + 0x224u);  // 002EDCC0 mov esi, [ebp+0x224]
    c.eax = 0u;  // 002EDCC6 xor eax, eax
    if (int32_t(c.ecx) <= int32_t(c.ebx)) goto loc_002EDCFD;  // 002EDCCA jle 0x002EDCFD
loc_002EDCD0:
    if (R32(c.eax * 4 + 0x960074u) == c.esi) {  // 002EDCD7 jnz 0x002EDCEF
        if (c.ecx != c.ebx) {  // 002EDCDB jz 0x002EDCE4
            c.ecx = c.ecx - 1u;  // 002EDCDD dec ecx
            W32(0x960070u, c.ecx);  // 002EDCDE mov [0x00960070], ecx
        }
        ua = c.eax; ub = c.ecx;
        c.edx = R32(c.ecx * 4 + 0x960074u);  // 002EDCE6 mov edx, [ecx*4+0x960074]
        if (ua != ub) goto loc_002EDCF6;  // 002EDCED jnz 0x002EDCF6
    }
    c.eax = c.eax + 1u;  // 002EDCEF inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002EDCD0;  // 002EDCF2 jl 0x002EDCD0
    goto loc_002EDCFD;  // 002EDCF4 jmp 0x002EDCFD
loc_002EDCF6:
    W32(c.eax * 4 + 0x960074u, c.edx);  // 002EDCF6 mov [eax*4+0x960074], edx
loc_002EDCFD:
    c.eax = R32(c.ebp + 0x224u);  // 002EDCFD mov eax, [ebp+0x224]
    ua = c.eax; ub = c.ebx;
    c.esi = R32(c.ebp + 0xC4u);  // 002EDD05 mov esi, [ebp+0xC4]
    if (ua == ub) goto loc_002EDD5E;  // 002EDD0B jz 0x002EDD5E
    c.edx = c.eax;  // 002EDD0D mov edx, eax
    c.edx = c.edx & 0xFFFu;  // 002EDD0F and edx, 0xFFF
    if (int32_t(c.edx) >= int32_t(0x540u)) goto loc_002EDD51;  // 002EDD1B jnl 0x002EDD51
    c.ecx = R32(c.edx * 8 + 0x97A96Cu);  // 002EDD1D mov ecx, [edx*8+0x97A96C]
    c.eax = c.eax >> 12u;  // 002EDD24 shr eax, 0x0C
    if (c.ecx != c.eax) goto loc_002EDD51;  // 002EDD29 jnz 0x002EDD51
    c.ecx = c.edx;  // 002EDD2B mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 002EDD2D and ecx, 0x1F
    c.edi = 0x1u;  // 002EDD30 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 002EDD35 shl edi, cl
    c.eax = c.edx;  // 002EDD37 mov eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 002EDD39 sar eax, 0x05
    W32(c.eax * 4 + 0x97A8C0u, R32(c.eax * 4 + 0x97A8C0u) | c.edi);  // 002EDD3C or [eax*4+0x97A8C0], edi
    W32(c.edx * 8 + 0x97A96Cu, R32(c.edx * 8 + 0x97A96Cu) + 1u);  // 002EDD43 inc [edx*8+0x97A96C]
    W32(c.edx * 8 + 0x97A968u, c.ebx);  // 002EDD4A mov [edx*8+0x97A968], ebx
loc_002EDD51:
    c.edx = R32(c.ebp + 0x228u);  // 002EDD51 mov edx, [ebp+0x228]
    W32(c.edx * 4 + 0x97D370u, c.ebx);  // 002EDD57 mov [edx*4+0x97D370], ebx
loc_002EDD5E:
    c.esi = c.esi + 1u;  // 002EDD5E inc esi
    W32(c.ebp + 0xC4u, c.esi);  // 002EDD5F mov [ebp+0xC4], esi
    c.esi = R32(c.ebp + 0x220u);  // 002EDD65 mov esi, [ebp+0x220]
    if (c.esi == 0xFFFFFFFFu) {  // 002EDD6E jnz 0x002EDD78
        c.eax = R32(0x95F638u);  // 002EDD70 mov eax, [0x0095F638]
        c.esi = R32(c.eax + 0x34u);  // 002EDD75 mov esi, [eax+0x34]
    }
    c.edi = R32(c.ebp + 0x22Cu);  // 002EDD78 mov edi, [ebp+0x22C]
    if (c.edi == c.ebx) goto loc_002EDDB7;  // 002EDD80 jz 0x002EDDB7
    Push(c, c.edi);  // 002EDD82 push edi
    CallAt(c, 0x0023CEA0, 0x002EDD88);  // 002EDD83 call 0x0023CEA0
    if (c.esi == 0xFFFFFFFFu) goto loc_002EDDAE;  // 002EDD8B jz 0x002EDDAE
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002EDDA2;  // 002EDD8F jl 0x002EDDA2
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_002EDDA2;  // 002EDD94 jnl 0x002EDDA2
    c.ecx = R32(0x95F638u);  // 002EDD96 mov ecx, [0x0095F638]
    c.ecx = R32(c.ecx + c.esi * 4 + 0x38u);  // 002EDD9C mov ecx, [ecx+esi*4+0x38]
    goto loc_002EDDA4;  // 002EDDA0 jmp 0x002EDDA4
loc_002EDDA2:
    c.ecx = 0u;  // 002EDDA2 xor ecx, ecx
loc_002EDDA4:
    Push(c, c.edi);  // 002EDDA4 push edi
    CallAt(c, 0x0028BFC0, 0x002EDDAA);  // 002EDDA5 call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_002EDDB7;  // 002EDDAC jnz 0x002EDDB7
loc_002EDDAE:
    Push(c, c.edi);  // 002EDDAE push edi
    CallAt(c, 0x000428D0, 0x002EDDB4);  // 002EDDAF call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002EDDB4 add esp, 0x04
loc_002EDDB7:
    c.edi = R32(c.ebp + 0x230u);  // 002EDDB7 mov edi, [ebp+0x230]
    if (c.edi != c.ebx) {  // 002EDDBF jz 0x002EDDD4
        c.eax = c.edi;  // 002EDDC1 mov eax, edi
        CallAt(c, 0x0029D500, 0x002EDDC8);  // 002EDDC3 call 0x0029D500
        c.ecx = R32(0x95F570u);  // 002EDDC8 mov ecx, [0x0095F570]
        Push(c, c.edi);  // 002EDDCE push edi
        CallAt(c, 0x00044910, 0x002EDDD4);  // 002EDDCF call 0x00044910
    }
    c.edi = R32(c.ebp + 0x234u);  // 002EDDD4 mov edi, [ebp+0x234]
    if (c.edi != c.ebx) {  // 002EDDDC jz 0x002EDDF8
        c.ecx = R32(c.edi + 0x38u);  // 002EDDDE mov ecx, [edi+0x38]
        if (c.ecx != c.ebx) {  // 002EDDE3 jz 0x002EDDEC
            Push(c, 0x1u);  // 002EDDE5 push 0x01
            CallAt(c, 0x0001EC10, 0x002EDDEC);  // 002EDDE7 call 0x0001EC10
        }
        c.ecx = R32(0x95F568u);  // 002EDDEC mov ecx, [0x0095F568]
        Push(c, c.edi);  // 002EDDF2 push edi
        CallAt(c, 0x00044910, 0x002EDDF8);  // 002EDDF3 call 0x00044910
    }
    c.edi = R32(c.ebp + 0x450u);  // 002EDDF8 mov edi, [ebp+0x450]
    ua = c.edi; ub = c.ebx;
    W32(c.ebp + 0x22Cu, c.ebx);  // 002EDE00 mov [ebp+0x22C], ebx
    W32(c.ebp + 0x230u, c.ebx);  // 002EDE06 mov [ebp+0x230], ebx
    W32(c.ebp + 0x234u, c.ebx);  // 002EDE0C mov [ebp+0x234], ebx
    if (ua == ub) goto loc_002EDE43;  // 002EDE12 jz 0x002EDE43
    if (c.esi == 0xFFFFFFFFu) goto loc_002EDE3A;  // 002EDE17 jz 0x002EDE3A
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002EDE2E;  // 002EDE1B jl 0x002EDE2E
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_002EDE2E;  // 002EDE20 jnl 0x002EDE2E
    c.edx = R32(0x95F638u);  // 002EDE22 mov edx, [0x0095F638]
    c.ecx = R32(c.edx + c.esi * 4 + 0x38u);  // 002EDE28 mov ecx, [edx+esi*4+0x38]
    goto loc_002EDE30;  // 002EDE2C jmp 0x002EDE30
loc_002EDE2E:
    c.ecx = 0u;  // 002EDE2E xor ecx, ecx
loc_002EDE30:
    Push(c, c.edi);  // 002EDE30 push edi
    CallAt(c, 0x0028BFC0, 0x002EDE36);  // 002EDE31 call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_002EDE43;  // 002EDE38 jnz 0x002EDE43
loc_002EDE3A:
    Push(c, c.edi);  // 002EDE3A push edi
    CallAt(c, 0x000428D0, 0x002EDE40);  // 002EDE3B call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002EDE40 add esp, 0x04
loc_002EDE43:
    c.edi = R32(c.ebp + 0x454u);  // 002EDE43 mov edi, [ebp+0x454]
    if (c.edi == c.ebx) goto loc_002EDE7B;  // 002EDE4B jz 0x002EDE7B
    if (c.esi == 0xFFFFFFFFu) goto loc_002EDE72;  // 002EDE50 jz 0x002EDE72
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002EDE66;  // 002EDE54 jl 0x002EDE66
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_002EDE66;  // 002EDE59 jnl 0x002EDE66
    c.eax = R32(0x95F638u);  // 002EDE5B mov eax, [0x0095F638]
    c.ecx = R32(c.eax + c.esi * 4 + 0x38u);  // 002EDE60 mov ecx, [eax+esi*4+0x38]
    goto loc_002EDE68;  // 002EDE64 jmp 0x002EDE68
loc_002EDE66:
    c.ecx = 0u;  // 002EDE66 xor ecx, ecx
loc_002EDE68:
    Push(c, c.edi);  // 002EDE68 push edi
    CallAt(c, 0x0028BFC0, 0x002EDE6E);  // 002EDE69 call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_002EDE7B;  // 002EDE70 jnz 0x002EDE7B
loc_002EDE72:
    Push(c, c.edi);  // 002EDE72 push edi
    CallAt(c, 0x000428D0, 0x002EDE78);  // 002EDE73 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002EDE78 add esp, 0x04
loc_002EDE7B:
    c.edi = R32(c.ebp + 0x250u);  // 002EDE7B mov edi, [ebp+0x250]
    if (c.edi == c.ebx) goto loc_002EDEB4;  // 002EDE83 jz 0x002EDEB4
    if (c.esi == 0xFFFFFFFFu) goto loc_002EDEAB;  // 002EDE88 jz 0x002EDEAB
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002EDE9F;  // 002EDE8C jl 0x002EDE9F
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_002EDE9F;  // 002EDE91 jnl 0x002EDE9F
    c.ecx = R32(0x95F638u);  // 002EDE93 mov ecx, [0x0095F638]
    c.ecx = R32(c.ecx + c.esi * 4 + 0x38u);  // 002EDE99 mov ecx, [ecx+esi*4+0x38]
    goto loc_002EDEA1;  // 002EDE9D jmp 0x002EDEA1
loc_002EDE9F:
    c.ecx = 0u;  // 002EDE9F xor ecx, ecx
loc_002EDEA1:
    Push(c, c.edi);  // 002EDEA1 push edi
    CallAt(c, 0x0028BFC0, 0x002EDEA7);  // 002EDEA2 call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_002EDEB4;  // 002EDEA9 jnz 0x002EDEB4
loc_002EDEAB:
    Push(c, c.edi);  // 002EDEAB push edi
    CallAt(c, 0x000428D0, 0x002EDEB1);  // 002EDEAC call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002EDEB1 add esp, 0x04
loc_002EDEB4:
    c.esi = c.ebp + 0x414u;  // 002EDEB4 lea esi, [ebp+0x414]
    c.edi = 0x7u;  // 002EDEBA mov edi, 0x07
    c.ebx = Pop(c);  // 002EDEBF pop ebx
loc_002EDEC0:
    ua = c.esi;
    c.esi = c.esi - 0x8u;  // 002EDEC0 sub esi, 0x08
    c.ecx = c.esi;  // 002EDEC3 mov ecx, esi
    CallAt(c, 0x0011D640, 0x002EDECA);  // 002EDEC5 call 0x0011D640
    c.edi = c.edi - 1u;  // 002EDECA dec edi
    if (c.edi != 0) goto loc_002EDEC0;  // 002EDECB jnz 0x002EDEC0
    c.ecx = c.ebp + 0x3B8u;  // 002EDECD lea ecx, [ebp+0x3B8]
    CallAt(c, 0x0011D640, 0x002EDED8);  // 002EDED3 call 0x0011D640
    c.ecx = c.ebp + 0x2F8u;  // 002EDED8 lea ecx, [ebp+0x2F8]
    CallAt(c, 0x0011D640, 0x002EDEE3);  // 002EDEDE call 0x0011D640
    c.ecx = c.ebp + 0x284u;  // 002EDEE3 lea ecx, [ebp+0x284]
    CallAt(c, 0x0011D640, 0x002EDEEE);  // 002EDEE9 call 0x0011D640
    c.ecx = c.ebp + 0x27Cu;  // 002EDEEE lea ecx, [ebp+0x27C]
    CallAt(c, 0x0011D640, 0x002EDEF9);  // 002EDEF4 call 0x0011D640
    c.ecx = c.ebp + 0x274u;  // 002EDEF9 lea ecx, [ebp+0x274]
    CallAt(c, 0x0011D640, 0x002EDF04);  // 002EDEFF call 0x0011D640
    c.ecx = c.ebp + 0x26Cu;  // 002EDF04 lea ecx, [ebp+0x26C]
    CallAt(c, 0x0011D640, 0x002EDF0F);  // 002EDF0A call 0x0011D640
    c.ecx = c.ebp + 0x264u;  // 002EDF0F lea ecx, [ebp+0x264]
    CallAt(c, 0x0011D640, 0x002EDF1A);  // 002EDF15 call 0x0011D640
    c.edi = Pop(c);  // 002EDF1A pop edi
    c.esi = Pop(c);  // 002EDF1B pop esi
    c.ecx = c.ebp + 0x25Cu;  // 002EDF1C lea ecx, [ebp+0x25C]
    c.ebp = Pop(c);  // 002EDF22 pop ebp
    // the tail jump hands on the flags of the last sub esi and dec edi (edi 0)
    c.cf = ua < 0x8u;
    c.zf = 1;
    c.sf = 0;
    c.of = 0;
    c.pf = 1;
    return Jump(c, 0x0011D640);  // 002EDF23 jmp 0x0011D640
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002EDA30) { decomp::G_FreeEntityContents(ctx); }
