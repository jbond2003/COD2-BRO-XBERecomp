// script / LIBEATOR mission section, agent 1 round 71: libeator level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_liberator_SetupShipsAndTurrets (0057D520): the texts liberator_debug_turrets, g_gameskill, destroyer.xmp, tanker.xmp, v_b-24_bomb_right.xmp, destroyer_anim.xmp, tanker_anim.xmp; calls DynArray_Resize4_PROLOGUE, DynArray_ReserveString_PROLOGUE, ScriptString_SetText, ScrIface_Jump9E8, KeyTable_Set, ScriptKeyTable_Find, Scr_Free; the script interface's 0x9222DC, 0x9222E4, 0x922828, 0x92282C, 0x922830; a loop; an SEH frame
void BroLvl_liberator_SetupShipsAndTurrets(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0057D520 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0057D526 push 0xFFFFFFFF
    Push(c, 0x34CA2Au);  // 0057D528 push 0x34CA2A
    Push(c, c.eax);  // 0057D52D push eax
    W32(c.fs_base, c.esp);  // 0057D52E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0057D535 sub esp, 0x24
    Push(c, c.ebx);  // 0057D538 push ebx
    Push(c, c.ebp);  // 0057D539 push ebp
    Push(c, c.esi);  // 0057D53A push esi
    Push(c, c.edi);  // 0057D53B push edi
    Push(c, 0x805F1Cu);  // 0057D53C push 0x805F1C
    CallAt(c, R32(0x9222DCu), 0x0057D547);  // 0057D541 call [0x009222DC]
    c.ecx = R32(0x921E54u);  // 0057D547 mov ecx, [0x00921E54]
    W32(c.ecx + 0xCF8u, c.eax);  // 0057D54D mov [ecx+0xCF8], eax
    c.ecx = R32(0x921E54u);  // 0057D553 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xCF8u);  // 0057D559 mov eax, [ecx+0xCF8]
    c.edx = R32(0x922EC0u);  // 0057D55F mov edx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 0057D565 add esp, 0x04
    c.edi = 0u;  // 0057D568 xor edi, edi
    if (c.eax == c.edx) {  // 0057D56C jnz 0x0057D587
        Push(c, 0x82E098u);  // 0057D56E push 0x82E098
        Push(c, 0x805F1Cu);  // 0057D573 push 0x805F1C
        W32(c.ecx + 0xCF8u, c.edi);  // 0057D578 mov [ecx+0xCF8], edi
        CallAt(c, R32(0x9222E4u), 0x0057D584);  // 0057D57E call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 0057D584 add esp, 0x08
    }
    Push(c, 0x832FECu);  // 0057D587 push 0x832FEC
    CallAt(c, R32(0x9222DCu), 0x0057D592);  // 0057D58C call [0x009222DC]
    c.edx = R32(0x921E54u);  // 0057D592 mov edx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 0057D598 add esp, 0x04
    W32(c.esp + 0x10u, c.eax);  // 0057D59B mov [esp+0x10], eax
    W32(c.edx + 0xC7Cu, c.eax);  // 0057D59F mov [edx+0xC7C], eax
    W32(c.esp + 0x28u, c.edi);  // 0057D5A5 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 0057D5A9 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 0057D5AD mov [esp+0x30], edi
    W32(c.esp + 0x3Cu, c.edi);  // 0057D5B1 mov [esp+0x3C], edi
    W32(c.esp + 0x1Cu, c.edi);  // 0057D5B5 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 0057D5B9 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 0057D5BD mov [esp+0x24], edi
    Push(c, 0x4u);  // 0057D5C1 push 0x04
    c.esi = 0x1u;  // 0057D5C3 mov esi, 0x01
    Push(c, c.esi);  // 0057D5C8 push esi
    c.ecx = c.esp + 0x30u;  // 0057D5C9 lea ecx, [esp+0x30]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0057D5CD mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0045CAD0, 0x0057D5D7);  // 0057D5D2 call 0x0045CAD0
    ua = R32(c.esp + 0x30u); ub = c.esi;
    c.eax = R32(c.esp + 0x28u);  // 0057D5DB mov eax, [esp+0x28]
    W32(c.eax, 0x4B1u);  // 0057D5DF mov dword ptr [eax], 0x4B1
    c.ebp = 0x2u;  // 0057D5E5 mov ebp, 0x02
    if (ua <= ub) {  // 0057D5EA jnbe 0x0057D5FC
        Push(c, 0x5u);  // 0057D5EC push 0x05
        Push(c, c.ebp);  // 0057D5EE push ebp
        c.ecx = c.esp + 0x30u;  // 0057D5EF lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x0057D5F8);  // 0057D5F3 call 0x0045CAD0
        c.eax = R32(c.esp + 0x28u);  // 0057D5F8 mov eax, [esp+0x28]
    }
    ua = R32(c.esp + 0x30u); ub = c.ebp;
    W32(c.eax + 0x4u, 0x259u);  // 0057D600 mov dword ptr [eax+0x04], 0x259
    c.ebx = 0x3u;  // 0057D607 mov ebx, 0x03
    if (ua <= ub) {  // 0057D60C jnbe 0x0057D61E
        Push(c, 0x6u);  // 0057D60E push 0x06
        Push(c, c.ebx);  // 0057D610 push ebx
        c.ecx = c.esp + 0x30u;  // 0057D611 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x0057D61A);  // 0057D615 call 0x0045CAD0
        c.eax = R32(c.esp + 0x28u);  // 0057D61A mov eax, [esp+0x28]
    }
    ua = R32(c.esp + 0x30u); ub = c.ebx;
    W32(c.eax + 0x8u, 0x259u);  // 0057D622 mov dword ptr [eax+0x08], 0x259
    if (ua <= ub) {  // 0057D629 jnbe 0x0057D63C
        Push(c, 0x7u);  // 0057D62B push 0x07
        Push(c, 0x4u);  // 0057D62D push 0x04
        c.ecx = c.esp + 0x30u;  // 0057D62F lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x0057D638);  // 0057D633 call 0x0045CAD0
        c.eax = R32(c.esp + 0x28u);  // 0057D638 mov eax, [esp+0x28]
    }
    Push(c, 0x4u);  // 0057D63C push 0x04
    c.eax = c.eax + 0xCu;  // 0057D63E add eax, 0x0C
    Push(c, c.esi);  // 0057D641 push esi
    c.ecx = c.esp + 0x24u;  // 0057D642 lea ecx, [esp+0x24]
    W32(c.eax, 0x4B1u);  // 0057D646 mov dword ptr [eax], 0x4B1
    CallAt(c, 0x0045CAD0, 0x0057D651);  // 0057D64C call 0x0045CAD0
    ua = R32(c.esp + 0x24u); ub = c.esi;
    c.eax = R32(c.esp + 0x1Cu);  // 0057D655 mov eax, [esp+0x1C]
    W32(c.eax, 0x190u);  // 0057D659 mov dword ptr [eax], 0x190
    if (ua <= ub) {  // 0057D65F jnbe 0x0057D671
        Push(c, 0x5u);  // 0057D661 push 0x05
        Push(c, c.ebp);  // 0057D663 push ebp
        c.ecx = c.esp + 0x24u;  // 0057D664 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x0057D66D);  // 0057D668 call 0x0045CAD0
        c.eax = R32(c.esp + 0x1Cu);  // 0057D66D mov eax, [esp+0x1C]
    }
    ua = R32(c.esp + 0x24u); ub = c.ebp;
    W32(c.eax + 0x4u, 0x12Cu);  // 0057D675 mov dword ptr [eax+0x04], 0x12C
    if (ua <= ub) {  // 0057D67C jnbe 0x0057D68E
        Push(c, 0x6u);  // 0057D67E push 0x06
        Push(c, c.ebx);  // 0057D680 push ebx
        c.ecx = c.esp + 0x24u;  // 0057D681 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x0057D68A);  // 0057D685 call 0x0045CAD0
        c.eax = R32(c.esp + 0x1Cu);  // 0057D68A mov eax, [esp+0x1C]
    }
    ua = R32(c.esp + 0x24u); ub = c.ebx;
    W32(c.eax + 0x8u, 0x12Cu);  // 0057D692 mov dword ptr [eax+0x08], 0x12C
    if (ua <= ub) {  // 0057D699 jnbe 0x0057D6AC
        Push(c, 0x7u);  // 0057D69B push 0x07
        Push(c, 0x4u);  // 0057D69D push 0x04
        c.ecx = c.esp + 0x24u;  // 0057D69F lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x0057D6A8);  // 0057D6A3 call 0x0045CAD0
        c.eax = R32(c.esp + 0x1Cu);  // 0057D6A8 mov eax, [esp+0x1C]
    }
    c.eax = c.eax + 0xCu;  // 0057D6AC add eax, 0x0C
    W32(c.eax, 0x190u);  // 0057D6AF mov dword ptr [eax], 0x190
loc_0057D6B5:
    c.eax = R32(c.esp + 0x24u);  // 0057D6B5 mov eax, [esp+0x24]
    c.ebx = c.esi - 0x1u;  // 0057D6B9 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0057D6BE jnb 0x0057D6C8
        c.eax = R32(c.esp + 0x1Cu);  // 0057D6C0 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0057D6C4 add eax, edi
        goto loc_0057D6DD;  // 0057D6C6 jmp 0x0057D6DD
    }
    c.ecx = c.esi + 0x3u;  // 0057D6C8 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0057D6CB push ecx
    Push(c, c.esi);  // 0057D6CC push esi
    c.ecx = c.esp + 0x24u;  // 0057D6CD lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057D6D6);  // 0057D6D1 call 0x0045CAD0
    c.edx = R32(c.esp + 0x1Cu);  // 0057D6D6 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0057D6DA lea eax, [edi+edx*1]
loc_0057D6DD:
    c.eax = R32(c.eax);  // 0057D6DD mov eax, [eax]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x10u)));  // 0057D6DF imul eax, [esp+0x10]
    c.ebp = c.eax;  // 0057D6E4 mov ebp, eax
    if (c.ebx < R32(c.esp + 0x30u)) {  // 0057D6EA jnb 0x0057D6F4
        c.eax = R32(c.esp + 0x28u);  // 0057D6EC mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 0057D6F0 add eax, edi
        goto loc_0057D709;  // 0057D6F2 jmp 0x0057D709
    }
    c.ecx = c.esi + 0x3u;  // 0057D6F4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0057D6F7 push ecx
    Push(c, c.esi);  // 0057D6F8 push esi
    c.ecx = c.esp + 0x30u;  // 0057D6F9 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057D702);  // 0057D6FD call 0x0045CAD0
    c.edx = R32(c.esp + 0x28u);  // 0057D702 mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 0057D706 lea eax, [edi+edx*1]
loc_0057D709:
    c.eax = R32(c.eax);  // 0057D709 mov eax, [eax]
    c.eax = c.eax + c.ebp;  // 0057D70B add eax, ebp
    c.ebp = R32(0x921E54u);  // 0057D70D mov ebp, [0x00921E54]
    c.ebp = c.ebp + 0xD90u;  // 0057D713 add ebp, 0xD90
    W32(c.esp + 0x14u, c.eax);  // 0057D719 mov [esp+0x14], eax
    if (c.ebx >= R32(c.ebp + 0x8u)) {  // 0057D720 jb 0x0057D72E
        c.eax = c.esi + 0x3u;  // 0057D722 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0057D725 push eax
        Push(c, c.esi);  // 0057D726 push esi
        c.ecx = c.ebp;  // 0057D727 mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x0057D72E);  // 0057D729 call 0x0045CAD0
    }
    c.eax = R32(c.ebp);  // 0057D72E mov eax, [ebp]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x14u)));  // 0057D731 cvtsi2ss xmm0, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0057D737 add eax, edi
    c.esi = c.esi + 1u;  // 0057D739 inc esi
    W32(c.eax, c.xmm[0].u[0]);  // 0057D73A movss [eax], xmm0
    c.eax = 0u;  // 0057D73E xor eax, eax
    c.edi = c.edi + 0x4u;  // 0057D740 add edi, 0x04
    c.ecx = c.esi - 0x1u;  // 0057D743 lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(0x4u)) ? 1u : 0u);  // 0057D749 setl al
    if (c.eax != 0) goto loc_0057D6B5;  // 0057D74E jnz 0x0057D6B5
    c.eax = R32(c.esp + 0x10u);  // 0057D754 mov eax, [esp+0x10]
    c.edx = 0u;  // 0057D758 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0x1u)) ? 1u : 0u);  // 0057D75D setnle dl
    W32(c.esp + 0x14u, c.eax);  // 0057D760 mov [esp+0x14], eax
    c.eax = c.edx;  // 0057D764 mov eax, edx
    if (c.eax != 0) {  // 0057D768 jz 0x0057D772
        W32(c.esp + 0x10u, 0x1u);  // 0057D76A mov dword ptr [esp+0x10], 0x01
    }
    c.eax = R32(c.esp + 0x30u);  // 0057D772 mov eax, [esp+0x30]
    if (int32_t(c.eax) == 0) {  // 0057D778 jnbe 0x0057D787
        Push(c, 0x4u);  // 0057D77A push 0x04
        Push(c, 0x1u);  // 0057D77C push 0x01
        c.ecx = c.esp + 0x30u;  // 0057D77E lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x0057D787);  // 0057D782 call 0x0045CAD0
    }
    ua = R32(c.esp + 0x30u); ub = 0x1u;
    c.ecx = R32(c.esp + 0x28u);  // 0057D78C mov ecx, [esp+0x28]
    W32(c.ecx, 0x97u);  // 0057D790 mov dword ptr [ecx], 0x97
    if (ua > ub) {  // 0057D796 jbe 0x0057D79D
        c.eax = c.ecx + 0x4u;  // 0057D798 lea eax, [ecx+0x04]
        goto loc_0057D7B5;  // 0057D79B jmp 0x0057D7B5
    }
    Push(c, 0x5u);  // 0057D79D push 0x05
    Push(c, 0x2u);  // 0057D79F push 0x02
    c.ecx = c.esp + 0x30u;  // 0057D7A1 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057D7AA);  // 0057D7A5 call 0x0045CAD0
    c.eax = R32(c.esp + 0x28u);  // 0057D7AA mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x28u);  // 0057D7AE mov ecx, [esp+0x28]
    c.eax = c.eax + 0x4u;  // 0057D7B2 add eax, 0x04
loc_0057D7B5:
    W32(c.eax, 0x12Du);  // 0057D7B5 mov dword ptr [eax], 0x12D
    if (R32(c.esp + 0x30u) > 0x2u) {  // 0057D7C0 jbe 0x0057D7C7
        c.eax = c.ecx + 0x8u;  // 0057D7C2 lea eax, [ecx+0x08]
        goto loc_0057D7DF;  // 0057D7C5 jmp 0x0057D7DF
    }
    Push(c, 0x6u);  // 0057D7C7 push 0x06
    Push(c, 0x3u);  // 0057D7C9 push 0x03
    c.ecx = c.esp + 0x30u;  // 0057D7CB lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057D7D4);  // 0057D7CF call 0x0045CAD0
    c.eax = R32(c.esp + 0x28u);  // 0057D7D4 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x28u);  // 0057D7D8 mov ecx, [esp+0x28]
    c.eax = c.eax + 0x8u;  // 0057D7DC add eax, 0x08
loc_0057D7DF:
    W32(c.eax, 0x12Du);  // 0057D7DF mov dword ptr [eax], 0x12D
    if (R32(c.esp + 0x30u) > 0x3u) {  // 0057D7EA jbe 0x0057D7F1
        c.eax = c.ecx + 0xCu;  // 0057D7EC lea eax, [ecx+0x0C]
        goto loc_0057D805;  // 0057D7EF jmp 0x0057D805
    }
    Push(c, 0x7u);  // 0057D7F1 push 0x07
    Push(c, 0x4u);  // 0057D7F3 push 0x04
    c.ecx = c.esp + 0x30u;  // 0057D7F5 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057D7FE);  // 0057D7F9 call 0x0045CAD0
    c.eax = R32(c.esp + 0x28u);  // 0057D7FE mov eax, [esp+0x28]
    c.eax = c.eax + 0xCu;  // 0057D802 add eax, 0x0C
loc_0057D805:
    W32(c.eax, 0x97u);  // 0057D805 mov dword ptr [eax], 0x97
    c.eax = R32(c.esp + 0x24u);  // 0057D80B mov eax, [esp+0x24]
    if (int32_t(c.eax) == 0) {  // 0057D811 jnbe 0x0057D820
        Push(c, 0x4u);  // 0057D813 push 0x04
        Push(c, 0x1u);  // 0057D815 push 0x01
        c.ecx = c.esp + 0x24u;  // 0057D817 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x0057D820);  // 0057D81B call 0x0045CAD0
    }
    ua = R32(c.esp + 0x24u); ub = 0x1u;
    c.ecx = R32(c.esp + 0x1Cu);  // 0057D825 mov ecx, [esp+0x1C]
    W32(c.ecx, 0x64u);  // 0057D829 mov dword ptr [ecx], 0x64
    if (ua > ub) {  // 0057D82F jbe 0x0057D836
        c.eax = c.ecx + 0x4u;  // 0057D831 lea eax, [ecx+0x04]
        goto loc_0057D84E;  // 0057D834 jmp 0x0057D84E
    }
    Push(c, 0x5u);  // 0057D836 push 0x05
    Push(c, 0x2u);  // 0057D838 push 0x02
    c.ecx = c.esp + 0x24u;  // 0057D83A lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057D843);  // 0057D83E call 0x0045CAD0
    c.eax = R32(c.esp + 0x1Cu);  // 0057D843 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0057D847 mov ecx, [esp+0x1C]
    c.eax = c.eax + 0x4u;  // 0057D84B add eax, 0x04
loc_0057D84E:
    W32(c.eax, 0x96u);  // 0057D84E mov dword ptr [eax], 0x96
    if (R32(c.esp + 0x24u) > 0x2u) {  // 0057D859 jbe 0x0057D860
        c.eax = c.ecx + 0x8u;  // 0057D85B lea eax, [ecx+0x08]
        goto loc_0057D878;  // 0057D85E jmp 0x0057D878
    }
    Push(c, 0x6u);  // 0057D860 push 0x06
    Push(c, 0x3u);  // 0057D862 push 0x03
    c.ecx = c.esp + 0x24u;  // 0057D864 lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057D86D);  // 0057D868 call 0x0045CAD0
    c.eax = R32(c.esp + 0x1Cu);  // 0057D86D mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0057D871 mov ecx, [esp+0x1C]
    c.eax = c.eax + 0x8u;  // 0057D875 add eax, 0x08
loc_0057D878:
    W32(c.eax, 0x96u);  // 0057D878 mov dword ptr [eax], 0x96
    if (R32(c.esp + 0x24u) > 0x3u) {  // 0057D883 jbe 0x0057D88A
        c.eax = c.ecx + 0xCu;  // 0057D885 lea eax, [ecx+0x0C]
        goto loc_0057D89E;  // 0057D888 jmp 0x0057D89E
    }
    Push(c, 0x7u);  // 0057D88A push 0x07
    Push(c, 0x4u);  // 0057D88C push 0x04
    c.ecx = c.esp + 0x24u;  // 0057D88E lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057D897);  // 0057D892 call 0x0045CAD0
    c.eax = R32(c.esp + 0x1Cu);  // 0057D897 mov eax, [esp+0x1C]
    c.eax = c.eax + 0xCu;  // 0057D89B add eax, 0x0C
loc_0057D89E:
    W32(c.eax, 0x64u);  // 0057D89E mov dword ptr [eax], 0x64
    c.edi = 0u;  // 0057D8A4 xor edi, edi
    c.esi = 0x1u;  // 0057D8A6 mov esi, 0x01
    goto loc_0057D8B0;  // 0057D8AB jmp 0x0057D8B0
loc_0057D8B0:
    c.eax = R32(c.esp + 0x24u);  // 0057D8B0 mov eax, [esp+0x24]
    c.ebx = c.esi - 0x1u;  // 0057D8B4 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0057D8B9 jnb 0x0057D8C3
        c.eax = R32(c.esp + 0x1Cu);  // 0057D8BB mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0057D8BF add eax, edi
        goto loc_0057D8D8;  // 0057D8C1 jmp 0x0057D8D8
    }
    c.ecx = c.esi + 0x3u;  // 0057D8C3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0057D8C6 push ecx
    Push(c, c.esi);  // 0057D8C7 push esi
    c.ecx = c.esp + 0x24u;  // 0057D8C8 lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057D8D1);  // 0057D8CC call 0x0045CAD0
    c.edx = R32(c.esp + 0x1Cu);  // 0057D8D1 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0057D8D5 lea eax, [edi+edx*1]
loc_0057D8D8:
    c.eax = R32(c.eax);  // 0057D8D8 mov eax, [eax]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x10u)));  // 0057D8DA imul eax, [esp+0x10]
    c.ebp = c.eax;  // 0057D8DF mov ebp, eax
    if (c.ebx < R32(c.esp + 0x30u)) {  // 0057D8E5 jnb 0x0057D8EF
        c.eax = R32(c.esp + 0x28u);  // 0057D8E7 mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 0057D8EB add eax, edi
        goto loc_0057D904;  // 0057D8ED jmp 0x0057D904
    }
    c.ecx = c.esi + 0x3u;  // 0057D8EF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0057D8F2 push ecx
    Push(c, c.esi);  // 0057D8F3 push esi
    c.ecx = c.esp + 0x30u;  // 0057D8F4 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057D8FD);  // 0057D8F8 call 0x0045CAD0
    c.edx = R32(c.esp + 0x28u);  // 0057D8FD mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 0057D901 lea eax, [edi+edx*1]
loc_0057D904:
    c.eax = R32(c.eax);  // 0057D904 mov eax, [eax]
    c.eax = c.eax + c.ebp;  // 0057D906 add eax, ebp
    c.ebp = R32(0x921E54u);  // 0057D908 mov ebp, [0x00921E54]
    c.ebp = c.ebp + 0xD40u;  // 0057D90E add ebp, 0xD40
    W32(c.esp + 0x18u, c.eax);  // 0057D914 mov [esp+0x18], eax
    if (c.ebx >= R32(c.ebp + 0x8u)) {  // 0057D91B jb 0x0057D929
        c.eax = c.esi + 0x3u;  // 0057D91D lea eax, [esi+0x03]
        Push(c, c.eax);  // 0057D920 push eax
        Push(c, c.esi);  // 0057D921 push esi
        c.ecx = c.ebp;  // 0057D922 mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x0057D929);  // 0057D924 call 0x0045CAD0
    }
    c.eax = R32(c.ebp);  // 0057D929 mov eax, [ebp]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x18u)));  // 0057D92C cvtsi2ss xmm0, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0057D932 add eax, edi
    c.esi = c.esi + 1u;  // 0057D934 inc esi
    W32(c.eax, c.xmm[0].u[0]);  // 0057D935 movss [eax], xmm0
    c.eax = 0u;  // 0057D939 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0057D93B add edi, 0x04
    c.ecx = c.esi - 0x1u;  // 0057D93E lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(0x4u)) ? 1u : 0u);  // 0057D944 setl al
    if (c.eax != 0) goto loc_0057D8B0;  // 0057D949 jnz 0x0057D8B0
    c.eax = R32(c.esp + 0x30u);  // 0057D94F mov eax, [esp+0x30]
    ua = c.eax;
    c.edx = R32(c.esp + 0x14u);  // 0057D955 mov edx, [esp+0x14]
    W32(c.esp + 0x10u, c.edx);  // 0057D959 mov [esp+0x10], edx
    if (int32_t(ua) == 0) {  // 0057D95D jnbe 0x0057D96C
        Push(c, 0x4u);  // 0057D95F push 0x04
        Push(c, 0x1u);  // 0057D961 push 0x01
        c.ecx = c.esp + 0x30u;  // 0057D963 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x0057D96C);  // 0057D967 call 0x0045CAD0
    }
    ua = R32(c.esp + 0x30u); ub = 0x1u;
    c.ecx = R32(c.esp + 0x28u);  // 0057D971 mov ecx, [esp+0x28]
    W32(c.ecx, 0x1C3u);  // 0057D975 mov dword ptr [ecx], 0x1C3
    if (ua > ub) {  // 0057D97B jbe 0x0057D982
        c.eax = c.ecx + 0x4u;  // 0057D97D lea eax, [ecx+0x04]
        goto loc_0057D99A;  // 0057D980 jmp 0x0057D99A
    }
    Push(c, 0x5u);  // 0057D982 push 0x05
    Push(c, 0x2u);  // 0057D984 push 0x02
    c.ecx = c.esp + 0x30u;  // 0057D986 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057D98F);  // 0057D98A call 0x0045CAD0
    c.eax = R32(c.esp + 0x28u);  // 0057D98F mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x28u);  // 0057D993 mov ecx, [esp+0x28]
    c.eax = c.eax + 0x4u;  // 0057D997 add eax, 0x04
loc_0057D99A:
    W32(c.eax, 0x2EFu);  // 0057D99A mov dword ptr [eax], 0x2EF
    if (R32(c.esp + 0x30u) > 0x2u) {  // 0057D9A5 jbe 0x0057D9AC
        c.eax = c.ecx + 0x8u;  // 0057D9A7 lea eax, [ecx+0x08]
        goto loc_0057D9C4;  // 0057D9AA jmp 0x0057D9C4
    }
    Push(c, 0x6u);  // 0057D9AC push 0x06
    Push(c, 0x3u);  // 0057D9AE push 0x03
    c.ecx = c.esp + 0x30u;  // 0057D9B0 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057D9B9);  // 0057D9B4 call 0x0045CAD0
    c.eax = R32(c.esp + 0x28u);  // 0057D9B9 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x28u);  // 0057D9BD mov ecx, [esp+0x28]
    c.eax = c.eax + 0x8u;  // 0057D9C1 add eax, 0x08
loc_0057D9C4:
    W32(c.eax, 0x2EFu);  // 0057D9C4 mov dword ptr [eax], 0x2EF
    if (R32(c.esp + 0x30u) > 0x3u) {  // 0057D9CF jbe 0x0057D9D6
        c.eax = c.ecx + 0xCu;  // 0057D9D1 lea eax, [ecx+0x0C]
        goto loc_0057D9EA;  // 0057D9D4 jmp 0x0057D9EA
    }
    Push(c, 0x7u);  // 0057D9D6 push 0x07
    Push(c, 0x4u);  // 0057D9D8 push 0x04
    c.ecx = c.esp + 0x30u;  // 0057D9DA lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057D9E3);  // 0057D9DE call 0x0045CAD0
    c.eax = R32(c.esp + 0x28u);  // 0057D9E3 mov eax, [esp+0x28]
    c.eax = c.eax + 0xCu;  // 0057D9E7 add eax, 0x0C
loc_0057D9EA:
    W32(c.eax, 0x1C3u);  // 0057D9EA mov dword ptr [eax], 0x1C3
    c.eax = R32(c.esp + 0x24u);  // 0057D9F0 mov eax, [esp+0x24]
    if (int32_t(c.eax) == 0) {  // 0057D9F6 jnbe 0x0057DA05
        Push(c, 0x4u);  // 0057D9F8 push 0x04
        Push(c, 0x1u);  // 0057D9FA push 0x01
        c.ecx = c.esp + 0x24u;  // 0057D9FC lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x0057DA05);  // 0057DA00 call 0x0045CAD0
    }
    ua = R32(c.esp + 0x24u); ub = 0x1u;
    c.ecx = R32(c.esp + 0x1Cu);  // 0057DA0A mov ecx, [esp+0x1C]
    W32(c.ecx, 0x96u);  // 0057DA0E mov dword ptr [ecx], 0x96
    if (ua > ub) {  // 0057DA14 jbe 0x0057DA1B
        c.eax = c.ecx + 0x4u;  // 0057DA16 lea eax, [ecx+0x04]
        goto loc_0057DA33;  // 0057DA19 jmp 0x0057DA33
    }
    Push(c, 0x5u);  // 0057DA1B push 0x05
    Push(c, 0x2u);  // 0057DA1D push 0x02
    c.ecx = c.esp + 0x24u;  // 0057DA1F lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DA28);  // 0057DA23 call 0x0045CAD0
    c.eax = R32(c.esp + 0x1Cu);  // 0057DA28 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0057DA2C mov ecx, [esp+0x1C]
    c.eax = c.eax + 0x4u;  // 0057DA30 add eax, 0x04
loc_0057DA33:
    W32(c.eax, 0x96u);  // 0057DA33 mov dword ptr [eax], 0x96
    if (R32(c.esp + 0x24u) > 0x2u) {  // 0057DA3E jbe 0x0057DA45
        c.eax = c.ecx + 0x8u;  // 0057DA40 lea eax, [ecx+0x08]
        goto loc_0057DA5D;  // 0057DA43 jmp 0x0057DA5D
    }
    Push(c, 0x6u);  // 0057DA45 push 0x06
    Push(c, 0x3u);  // 0057DA47 push 0x03
    c.ecx = c.esp + 0x24u;  // 0057DA49 lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DA52);  // 0057DA4D call 0x0045CAD0
    c.eax = R32(c.esp + 0x1Cu);  // 0057DA52 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0057DA56 mov ecx, [esp+0x1C]
    c.eax = c.eax + 0x8u;  // 0057DA5A add eax, 0x08
loc_0057DA5D:
    W32(c.eax, 0x96u);  // 0057DA5D mov dword ptr [eax], 0x96
    if (R32(c.esp + 0x24u) > 0x3u) {  // 0057DA68 jbe 0x0057DA6F
        c.eax = c.ecx + 0xCu;  // 0057DA6A lea eax, [ecx+0x0C]
        goto loc_0057DA83;  // 0057DA6D jmp 0x0057DA83
    }
    Push(c, 0x7u);  // 0057DA6F push 0x07
    Push(c, 0x4u);  // 0057DA71 push 0x04
    c.ecx = c.esp + 0x24u;  // 0057DA73 lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DA7C);  // 0057DA77 call 0x0045CAD0
    c.eax = R32(c.esp + 0x1Cu);  // 0057DA7C mov eax, [esp+0x1C]
    c.eax = c.eax + 0xCu;  // 0057DA80 add eax, 0x0C
loc_0057DA83:
    W32(c.eax, 0x96u);  // 0057DA83 mov dword ptr [eax], 0x96
    c.edi = 0u;  // 0057DA89 xor edi, edi
    c.esi = 0x1u;  // 0057DA8B mov esi, 0x01
loc_0057DA90:
    c.eax = R32(c.esp + 0x24u);  // 0057DA90 mov eax, [esp+0x24]
    c.ebx = c.esi - 0x1u;  // 0057DA94 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0057DA99 jnb 0x0057DAA3
        c.eax = R32(c.esp + 0x1Cu);  // 0057DA9B mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0057DA9F add eax, edi
        goto loc_0057DAB8;  // 0057DAA1 jmp 0x0057DAB8
    }
    c.ecx = c.esi + 0x3u;  // 0057DAA3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0057DAA6 push ecx
    Push(c, c.esi);  // 0057DAA7 push esi
    c.ecx = c.esp + 0x24u;  // 0057DAA8 lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DAB1);  // 0057DAAC call 0x0045CAD0
    c.edx = R32(c.esp + 0x1Cu);  // 0057DAB1 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0057DAB5 lea eax, [edi+edx*1]
loc_0057DAB8:
    c.eax = R32(c.eax);  // 0057DAB8 mov eax, [eax]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x14u)));  // 0057DABA imul eax, [esp+0x14]
    c.ebp = c.eax;  // 0057DABF mov ebp, eax
    if (c.ebx < R32(c.esp + 0x30u)) {  // 0057DAC5 jnb 0x0057DACF
        c.eax = R32(c.esp + 0x28u);  // 0057DAC7 mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 0057DACB add eax, edi
        goto loc_0057DAE4;  // 0057DACD jmp 0x0057DAE4
    }
    c.ecx = c.esi + 0x3u;  // 0057DACF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0057DAD2 push ecx
    Push(c, c.esi);  // 0057DAD3 push esi
    c.ecx = c.esp + 0x30u;  // 0057DAD4 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057DADD);  // 0057DAD8 call 0x0045CAD0
    c.edx = R32(c.esp + 0x28u);  // 0057DADD mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 0057DAE1 lea eax, [edi+edx*1]
loc_0057DAE4:
    c.eax = R32(c.eax);  // 0057DAE4 mov eax, [eax]
    c.eax = c.eax + c.ebp;  // 0057DAE6 add eax, ebp
    c.ebp = R32(0x921E54u);  // 0057DAE8 mov ebp, [0x00921E54]
    c.ebp = c.ebp + 0xAD0u;  // 0057DAEE add ebp, 0xAD0
    W32(c.esp + 0x18u, c.eax);  // 0057DAF4 mov [esp+0x18], eax
    if (c.ebx >= R32(c.ebp + 0x8u)) {  // 0057DAFB jb 0x0057DB09
        c.eax = c.esi + 0x3u;  // 0057DAFD lea eax, [esi+0x03]
        Push(c, c.eax);  // 0057DB00 push eax
        Push(c, c.esi);  // 0057DB01 push esi
        c.ecx = c.ebp;  // 0057DB02 mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x0057DB09);  // 0057DB04 call 0x0045CAD0
    }
    c.eax = R32(c.ebp);  // 0057DB09 mov eax, [ebp]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x18u)));  // 0057DB0C cvtsi2ss xmm0, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0057DB12 add eax, edi
    c.esi = c.esi + 1u;  // 0057DB14 inc esi
    W32(c.eax, c.xmm[0].u[0]);  // 0057DB15 movss [eax], xmm0
    c.eax = 0u;  // 0057DB19 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0057DB1B add edi, 0x04
    c.ecx = c.esi - 0x1u;  // 0057DB1E lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(0x4u)) ? 1u : 0u);  // 0057DB24 setl al
    if (c.eax != 0) goto loc_0057DA90;  // 0057DB29 jnz 0x0057DA90
    c.eax = R32(c.esp + 0x30u);  // 0057DB2F mov eax, [esp+0x30]
    if (int32_t(c.eax) == 0) {  // 0057DB35 jnbe 0x0057DB44
        Push(c, 0x4u);  // 0057DB37 push 0x04
        Push(c, 0x1u);  // 0057DB39 push 0x01
        c.ecx = c.esp + 0x30u;  // 0057DB3B lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x0057DB44);  // 0057DB3F call 0x0045CAD0
    }
    ua = R32(c.esp + 0x30u); ub = 0x1u;
    c.eax = R32(c.esp + 0x28u);  // 0057DB49 mov eax, [esp+0x28]
    W32(c.eax, 0x41Bu);  // 0057DB4D mov dword ptr [eax], 0x41B
    if (ua <= ub) {  // 0057DB53 jnbe 0x0057DB66
        Push(c, 0x5u);  // 0057DB55 push 0x05
        Push(c, 0x2u);  // 0057DB57 push 0x02
        c.ecx = c.esp + 0x30u;  // 0057DB59 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x0057DB62);  // 0057DB5D call 0x0045CAD0
        c.eax = R32(c.esp + 0x28u);  // 0057DB62 mov eax, [esp+0x28]
    }
    c.eax = c.eax + 0x4u;  // 0057DB66 add eax, 0x04
    W32(c.eax, 0x41Bu);  // 0057DB69 mov dword ptr [eax], 0x41B
    c.eax = R32(c.esp + 0x24u);  // 0057DB6F mov eax, [esp+0x24]
    if (int32_t(c.eax) == 0) {  // 0057DB75 jnbe 0x0057DB84
        Push(c, 0x4u);  // 0057DB77 push 0x04
        Push(c, 0x1u);  // 0057DB79 push 0x01
        c.ecx = c.esp + 0x24u;  // 0057DB7B lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x0057DB84);  // 0057DB7F call 0x0045CAD0
    }
    ua = R32(c.esp + 0x24u); ub = 0x1u;
    c.eax = R32(c.esp + 0x1Cu);  // 0057DB89 mov eax, [esp+0x1C]
    W32(c.eax, 0x96u);  // 0057DB8D mov dword ptr [eax], 0x96
    if (ua <= ub) {  // 0057DB93 jnbe 0x0057DBA6
        Push(c, 0x5u);  // 0057DB95 push 0x05
        Push(c, 0x2u);  // 0057DB97 push 0x02
        c.ecx = c.esp + 0x24u;  // 0057DB99 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x0057DBA2);  // 0057DB9D call 0x0045CAD0
        c.eax = R32(c.esp + 0x1Cu);  // 0057DBA2 mov eax, [esp+0x1C]
    }
    c.eax = c.eax + 0x4u;  // 0057DBA6 add eax, 0x04
    W32(c.eax, 0x96u);  // 0057DBA9 mov dword ptr [eax], 0x96
    c.edi = 0u;  // 0057DBAF xor edi, edi
    c.esi = 0x1u;  // 0057DBB1 mov esi, 0x01
loc_0057DBB6:
    c.eax = R32(c.esp + 0x30u);  // 0057DBB6 mov eax, [esp+0x30]
    c.ebx = c.esi - 0x1u;  // 0057DBBA lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 0057DBBF jb 0x0057DBCF
        c.edx = c.esi + 0x3u;  // 0057DBC1 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0057DBC4 push edx
        Push(c, c.esi);  // 0057DBC5 push esi
        c.ecx = c.esp + 0x30u;  // 0057DBC6 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x0057DBCF);  // 0057DBCA call 0x0045CAD0
    }
    if (c.ebx < R32(c.esp + 0x24u)) {  // 0057DBD3 jnb 0x0057DBDD
        c.eax = R32(c.esp + 0x1Cu);  // 0057DBD5 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0057DBD9 add eax, edi
        goto loc_0057DBF2;  // 0057DBDB jmp 0x0057DBF2
    }
    c.ecx = c.esi + 0x3u;  // 0057DBDD lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0057DBE0 push ecx
    Push(c, c.esi);  // 0057DBE1 push esi
    c.ecx = c.esp + 0x24u;  // 0057DBE2 lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DBEB);  // 0057DBE6 call 0x0045CAD0
    c.edx = R32(c.esp + 0x1Cu);  // 0057DBEB mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0057DBEF lea eax, [edi+edx*1]
loc_0057DBF2:
    c.eax = R32(c.eax);  // 0057DBF2 mov eax, [eax]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x14u)));  // 0057DBF4 imul eax, [esp+0x14]
    c.ebp = R32(0x921E54u);  // 0057DBF9 mov ebp, [0x00921E54]
    c.ecx = R32(c.ebp + 0xC68u);  // 0057DBFF mov ecx, [ebp+0xC68]
    c.ebp = c.ebp + 0xC60u;  // 0057DC05 add ebp, 0xC60
    c.ebx = c.eax;  // 0057DC0B mov ebx, eax
    c.eax = c.esi - 0x1u;  // 0057DC0D lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0057DC12 jb 0x0057DC20
        c.eax = c.esi + 0x3u;  // 0057DC14 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0057DC17 push eax
        Push(c, c.esi);  // 0057DC18 push esi
        c.ecx = c.ebp;  // 0057DC19 mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x0057DC20);  // 0057DC1B call 0x0045CAD0
    }
    c.ecx = R32(c.esp + 0x28u);  // 0057DC20 mov ecx, [esp+0x28]
    c.edx = R32(c.edi + c.ecx * 1);  // 0057DC24 mov edx, [edi+ecx*1]
    c.eax = R32(c.ebp);  // 0057DC27 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0057DC2A add eax, edi
    c.edx = c.edx - c.ebx;  // 0057DC2C sub edx, ebx
    c.esi = c.esi + 1u;  // 0057DC2E inc esi
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 0057DC2F cvtsi2ss xmm0, edx
    W32(c.eax, c.xmm[0].u[0]);  // 0057DC33 movss [eax], xmm0
    c.ecx = 0u;  // 0057DC37 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0057DC39 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0057DC3C add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x4u)) ? 1u : 0u);  // 0057DC42 setl cl
    c.eax = c.ecx;  // 0057DC45 mov eax, ecx
    if (c.eax != 0) goto loc_0057DBB6;  // 0057DC49 jnz 0x0057DBB6
    c.esi = R32(c.esp + 0x14u);  // 0057DC4F mov esi, [esp+0x14]
    c.ecx = 0x1u;  // 0057DC53 mov ecx, 0x01
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(c.ecx)) ? 1u : 0u);  // 0057DC5A setnle al
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0057DC5F mov [esp+0x18], eax
    if (ua != 0) {  // 0057DC63 jz 0x0057DC69
        W32(c.esp + 0x10u, c.ecx);  // 0057DC65 mov [esp+0x10], ecx
    }
    c.eax = R32(c.esp + 0x30u);  // 0057DC69 mov eax, [esp+0x30]
    if (int32_t(c.eax) == 0) {  // 0057DC6F jnbe 0x0057DC7E
        Push(c, 0x4u);  // 0057DC71 push 0x04
        Push(c, 0x1u);  // 0057DC73 push 0x01
        c.ecx = c.esp + 0x30u;  // 0057DC75 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x0057DC7E);  // 0057DC79 call 0x0045CAD0
    }
    ua = R32(c.esp + 0x30u); ub = 0x1u;
    c.ecx = R32(c.esp + 0x28u);  // 0057DC83 mov ecx, [esp+0x28]
    W32(c.ecx, 0x2EE1u);  // 0057DC87 mov dword ptr [ecx], 0x2EE1
    if (ua > ub) {  // 0057DC8D jbe 0x0057DC94
        c.eax = c.ecx + 0x4u;  // 0057DC8F lea eax, [ecx+0x04]
        goto loc_0057DCAC;  // 0057DC92 jmp 0x0057DCAC
    }
    Push(c, 0x5u);  // 0057DC94 push 0x05
    Push(c, 0x2u);  // 0057DC96 push 0x02
    c.ecx = c.esp + 0x30u;  // 0057DC98 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057DCA1);  // 0057DC9C call 0x0045CAD0
    c.eax = R32(c.esp + 0x28u);  // 0057DCA1 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x28u);  // 0057DCA5 mov ecx, [esp+0x28]
    c.eax = c.eax + 0x4u;  // 0057DCA9 add eax, 0x04
loc_0057DCAC:
    W32(c.eax, 0x2EE1u);  // 0057DCAC mov dword ptr [eax], 0x2EE1
    if (R32(c.esp + 0x30u) > 0x2u) {  // 0057DCB7 jbe 0x0057DCBE
        c.eax = c.ecx + 0x8u;  // 0057DCB9 lea eax, [ecx+0x08]
        goto loc_0057DCD6;  // 0057DCBC jmp 0x0057DCD6
    }
    Push(c, 0x6u);  // 0057DCBE push 0x06
    Push(c, 0x3u);  // 0057DCC0 push 0x03
    c.ecx = c.esp + 0x30u;  // 0057DCC2 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057DCCB);  // 0057DCC6 call 0x0045CAD0
    c.eax = R32(c.esp + 0x28u);  // 0057DCCB mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x28u);  // 0057DCCF mov ecx, [esp+0x28]
    c.eax = c.eax + 0x8u;  // 0057DCD3 add eax, 0x08
loc_0057DCD6:
    W32(c.eax, 0x2EE1u);  // 0057DCD6 mov dword ptr [eax], 0x2EE1
    if (R32(c.esp + 0x30u) > 0x3u) {  // 0057DCE1 jbe 0x0057DCE8
        c.eax = c.ecx + 0xCu;  // 0057DCE3 lea eax, [ecx+0x0C]
        goto loc_0057DCFC;  // 0057DCE6 jmp 0x0057DCFC
    }
    Push(c, 0x7u);  // 0057DCE8 push 0x07
    Push(c, 0x4u);  // 0057DCEA push 0x04
    c.ecx = c.esp + 0x30u;  // 0057DCEC lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057DCF5);  // 0057DCF0 call 0x0045CAD0
    c.eax = R32(c.esp + 0x28u);  // 0057DCF5 mov eax, [esp+0x28]
    c.eax = c.eax + 0xCu;  // 0057DCF9 add eax, 0x0C
loc_0057DCFC:
    W32(c.eax, 0x2EE1u);  // 0057DCFC mov dword ptr [eax], 0x2EE1
    c.eax = R32(c.esp + 0x24u);  // 0057DD02 mov eax, [esp+0x24]
    if (int32_t(c.eax) == 0) {  // 0057DD08 jnbe 0x0057DD17
        Push(c, 0x4u);  // 0057DD0A push 0x04
        Push(c, 0x1u);  // 0057DD0C push 0x01
        c.ecx = c.esp + 0x24u;  // 0057DD0E lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x0057DD17);  // 0057DD12 call 0x0045CAD0
    }
    ua = R32(c.esp + 0x24u); ub = 0x1u;
    c.ecx = R32(c.esp + 0x1Cu);  // 0057DD1C mov ecx, [esp+0x1C]
    W32(c.ecx, 0x7D0u);  // 0057DD20 mov dword ptr [ecx], 0x7D0
    if (ua > ub) {  // 0057DD26 jbe 0x0057DD2D
        c.eax = c.ecx + 0x4u;  // 0057DD28 lea eax, [ecx+0x04]
        goto loc_0057DD45;  // 0057DD2B jmp 0x0057DD45
    }
    Push(c, 0x5u);  // 0057DD2D push 0x05
    Push(c, 0x2u);  // 0057DD2F push 0x02
    c.ecx = c.esp + 0x24u;  // 0057DD31 lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DD3A);  // 0057DD35 call 0x0045CAD0
    c.eax = R32(c.esp + 0x1Cu);  // 0057DD3A mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0057DD3E mov ecx, [esp+0x1C]
    c.eax = c.eax + 0x4u;  // 0057DD42 add eax, 0x04
loc_0057DD45:
    W32(c.eax, 0x5DCu);  // 0057DD45 mov dword ptr [eax], 0x5DC
    if (R32(c.esp + 0x24u) > 0x2u) {  // 0057DD50 jbe 0x0057DD57
        c.eax = c.ecx + 0x8u;  // 0057DD52 lea eax, [ecx+0x08]
        goto loc_0057DD6F;  // 0057DD55 jmp 0x0057DD6F
    }
    Push(c, 0x6u);  // 0057DD57 push 0x06
    Push(c, 0x3u);  // 0057DD59 push 0x03
    c.ecx = c.esp + 0x24u;  // 0057DD5B lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DD64);  // 0057DD5F call 0x0045CAD0
    c.eax = R32(c.esp + 0x1Cu);  // 0057DD64 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0057DD68 mov ecx, [esp+0x1C]
    c.eax = c.eax + 0x8u;  // 0057DD6C add eax, 0x08
loc_0057DD6F:
    W32(c.eax, 0x5DCu);  // 0057DD6F mov dword ptr [eax], 0x5DC
    if (R32(c.esp + 0x24u) > 0x3u) {  // 0057DD7A jbe 0x0057DD81
        c.eax = c.ecx + 0xCu;  // 0057DD7C lea eax, [ecx+0x0C]
        goto loc_0057DD95;  // 0057DD7F jmp 0x0057DD95
    }
    Push(c, 0x7u);  // 0057DD81 push 0x07
    Push(c, 0x4u);  // 0057DD83 push 0x04
    c.ecx = c.esp + 0x24u;  // 0057DD85 lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DD8E);  // 0057DD89 call 0x0045CAD0
    c.eax = R32(c.esp + 0x1Cu);  // 0057DD8E mov eax, [esp+0x1C]
    c.eax = c.eax + 0xCu;  // 0057DD92 add eax, 0x0C
loc_0057DD95:
    W32(c.eax, 0x7D0u);  // 0057DD95 mov dword ptr [eax], 0x7D0
    c.edi = 0u;  // 0057DD9B xor edi, edi
    c.esi = 0x1u;  // 0057DD9D mov esi, 0x01
loc_0057DDA2:
    c.eax = R32(c.esp + 0x30u);  // 0057DDA2 mov eax, [esp+0x30]
    c.ebx = c.esi - 0x1u;  // 0057DDA6 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 0057DDAB jb 0x0057DDBB
        c.edx = c.esi + 0x3u;  // 0057DDAD lea edx, [esi+0x03]
        Push(c, c.edx);  // 0057DDB0 push edx
        Push(c, c.esi);  // 0057DDB1 push esi
        c.ecx = c.esp + 0x30u;  // 0057DDB2 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x0057DDBB);  // 0057DDB6 call 0x0045CAD0
    }
    if (c.ebx < R32(c.esp + 0x24u)) {  // 0057DDBF jnb 0x0057DDC9
        c.eax = R32(c.esp + 0x1Cu);  // 0057DDC1 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0057DDC5 add eax, edi
        goto loc_0057DDDE;  // 0057DDC7 jmp 0x0057DDDE
    }
    c.ecx = c.esi + 0x3u;  // 0057DDC9 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0057DDCC push ecx
    Push(c, c.esi);  // 0057DDCD push esi
    c.ecx = c.esp + 0x24u;  // 0057DDCE lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DDD7);  // 0057DDD2 call 0x0045CAD0
    c.edx = R32(c.esp + 0x1Cu);  // 0057DDD7 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0057DDDB lea eax, [edi+edx*1]
loc_0057DDDE:
    c.eax = R32(c.eax);  // 0057DDDE mov eax, [eax]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x10u)));  // 0057DDE0 imul eax, [esp+0x10]
    c.ebp = R32(0x921E54u);  // 0057DDE5 mov ebp, [0x00921E54]
    c.ecx = R32(c.ebp + 0xB40u);  // 0057DDEB mov ecx, [ebp+0xB40]
    c.ebp = c.ebp + 0xB38u;  // 0057DDF1 add ebp, 0xB38
    c.ebx = c.eax;  // 0057DDF7 mov ebx, eax
    c.eax = c.esi - 0x1u;  // 0057DDF9 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0057DDFE jb 0x0057DE0C
        c.eax = c.esi + 0x3u;  // 0057DE00 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0057DE03 push eax
        Push(c, c.esi);  // 0057DE04 push esi
        c.ecx = c.ebp;  // 0057DE05 mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x0057DE0C);  // 0057DE07 call 0x0045CAD0
    }
    c.ecx = R32(c.esp + 0x28u);  // 0057DE0C mov ecx, [esp+0x28]
    c.edx = R32(c.edi + c.ecx * 1);  // 0057DE10 mov edx, [edi+ecx*1]
    c.eax = R32(c.ebp);  // 0057DE13 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0057DE16 add eax, edi
    c.edx = c.edx - c.ebx;  // 0057DE18 sub edx, ebx
    c.esi = c.esi + 1u;  // 0057DE1A inc esi
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 0057DE1B cvtsi2ss xmm0, edx
    W32(c.eax, c.xmm[0].u[0]);  // 0057DE1F movss [eax], xmm0
    c.ecx = 0u;  // 0057DE23 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0057DE25 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0057DE28 add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x4u)) ? 1u : 0u);  // 0057DE2E setl cl
    c.eax = c.ecx;  // 0057DE31 mov eax, ecx
    if (c.eax != 0) goto loc_0057DDA2;  // 0057DE35 jnz 0x0057DDA2
    c.eax = R32(c.esp + 0x14u);  // 0057DE3B mov eax, [esp+0x14]
    c.edx = R32(0x921E54u);  // 0057DE3F mov edx, [0x00921E54]
    c.esi = c.eax;  // 0057DE45 mov esi, eax
    c.eax = c.eax + c.eax * 4;  // 0057DE47 lea eax, [eax+eax*4]
    c.eax = c.eax << 2u;  // 0057DE4A shl eax, 0x02
    c.ecx = c.eax + 0x50u;  // 0057DE4D lea ecx, [eax+0x50]
    W32(c.edx + 0xD1Cu, c.ecx);  // 0057DE50 mov [edx+0xD1C], ecx
    c.edx = R32(0x921E54u);  // 0057DE56 mov edx, [0x00921E54]
    c.ecx = c.eax + 0x64u;  // 0057DE5C lea ecx, [eax+0x64]
    W32(c.edx + 0xD9Cu, c.ecx);  // 0057DE5F mov [edx+0xD9C], ecx
    c.edx = R32(0x921E54u);  // 0057DE65 mov edx, [0x00921E54]
    c.ecx = c.eax + 0x78u;  // 0057DE6B lea ecx, [eax+0x78]
    W32(c.edx + 0xA48u, c.ecx);  // 0057DE6E mov [edx+0xA48], ecx
    c.ecx = R32(0x921E54u);  // 0057DE74 mov ecx, [0x00921E54]
    c.edx = 0x1F4u;  // 0057DE7A mov edx, 0x1F4
    W32(c.ecx + 0xCCCu, c.edx);  // 0057DE7F mov [ecx+0xCCC], edx
    c.edi = R32(0x921E54u);  // 0057DE85 mov edi, [0x00921E54]
    c.ecx = c.eax + 0x78u;  // 0057DE8B lea ecx, [eax+0x78]
    W32(c.edi + 0xA84u, c.ecx);  // 0057DE8E mov [edi+0xA84], ecx
    c.ecx = R32(0x921E54u);  // 0057DE94 mov ecx, [0x00921E54]
    c.eax = c.eax + 0xB4u;  // 0057DE9A add eax, 0xB4
    W32(c.ecx + 0x8A0u, c.eax);  // 0057DE9F mov [ecx+0x8A0], eax
    c.eax = R32(0x921E54u);  // 0057DEA5 mov eax, [0x00921E54]
    W32(c.eax + 0xB84u, c.edx);  // 0057DEAA mov [eax+0xB84], edx
    c.eax = R32(c.esp + 0x18u);  // 0057DEB0 mov eax, [esp+0x18]
    if (c.eax != 0) {  // 0057DEB6 jz 0x0057DEBD
        c.esi = 0x1u;  // 0057DEB8 mov esi, 0x01
    }
    c.edi = R32(0x921E54u);  // 0057DEBD mov edi, [0x00921E54]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x7D0u));  // 0057DEC3 imul esi, esi, 0x7D0
    c.eax = R32(c.edi + 0xBC8u);  // 0057DEC9 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057DECF add edi, 0xBC0
    if (int32_t(c.eax) == 0) {  // 0057DED7 jnbe 0x0057DEE4
        Push(c, 0x4u);  // 0057DED9 push 0x04
        Push(c, 0x1u);  // 0057DEDB push 0x01
        c.ecx = c.edi;  // 0057DEDD mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057DEE4);  // 0057DEDF call 0x0045CAD0
    }
    c.edi = R32(c.edi);  // 0057DEE4 mov edi, [edi]
    c.ecx = 0x32C9u;  // 0057DEE6 mov ecx, 0x32C9
    c.ecx = c.ecx - c.esi;  // 0057DEEB sub ecx, esi
    W32(c.edi, c.ecx);  // 0057DEED mov [edi], ecx
    c.edi = R32(0x921E54u);  // 0057DEEF mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057DEF5 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057DEFB add edi, 0xBC0
    if (c.eax <= 0x1u) {  // 0057DF04 jnbe 0x0057DF11
        Push(c, 0x5u);  // 0057DF06 push 0x05
        Push(c, 0x2u);  // 0057DF08 push 0x02
        c.ecx = c.edi;  // 0057DF0A mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057DF11);  // 0057DF0C call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057DF11 mov eax, [edi]
    c.eax = c.eax + 0x4u;  // 0057DF13 add eax, 0x04
    c.edx = 0x32C9u;  // 0057DF16 mov edx, 0x32C9
    c.edx = c.edx - c.esi;  // 0057DF1B sub edx, esi
    W32(c.eax, c.edx);  // 0057DF1D mov [eax], edx
    c.edi = R32(0x921E54u);  // 0057DF1F mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057DF25 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057DF2B add edi, 0xBC0
    if (c.eax <= 0x2u) {  // 0057DF34 jnbe 0x0057DF41
        Push(c, 0x6u);  // 0057DF36 push 0x06
        Push(c, 0x3u);  // 0057DF38 push 0x03
        c.ecx = c.edi;  // 0057DF3A mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057DF41);  // 0057DF3C call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057DF41 mov eax, [edi]
    c.eax = c.eax + 0x8u;  // 0057DF43 add eax, 0x08
    c.ecx = 0x61A9u;  // 0057DF46 mov ecx, 0x61A9
    c.ecx = c.ecx - c.esi;  // 0057DF4B sub ecx, esi
    W32(c.eax, c.ecx);  // 0057DF4D mov [eax], ecx
    c.edi = R32(0x921E54u);  // 0057DF4F mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057DF55 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057DF5B add edi, 0xBC0
    if (c.eax <= 0x3u) {  // 0057DF64 jnbe 0x0057DF71
        Push(c, 0x7u);  // 0057DF66 push 0x07
        Push(c, 0x4u);  // 0057DF68 push 0x04
        c.ecx = c.edi;  // 0057DF6A mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057DF71);  // 0057DF6C call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057DF71 mov eax, [edi]
    c.eax = c.eax + 0xCu;  // 0057DF73 add eax, 0x0C
    c.edx = 0x61A9u;  // 0057DF76 mov edx, 0x61A9
    c.edx = c.edx - c.esi;  // 0057DF7B sub edx, esi
    W32(c.eax, c.edx);  // 0057DF7D mov [eax], edx
    c.edi = R32(0x921E54u);  // 0057DF7F mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057DF85 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057DF8B add edi, 0xBC0
    if (c.eax <= 0x4u) {  // 0057DF94 jnbe 0x0057DFA1
        Push(c, 0x8u);  // 0057DF96 push 0x08
        Push(c, 0x5u);  // 0057DF98 push 0x05
        c.ecx = c.edi;  // 0057DF9A mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057DFA1);  // 0057DF9C call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057DFA1 mov eax, [edi]
    c.eax = c.eax + 0x10u;  // 0057DFA3 add eax, 0x10
    c.ecx = 0x32C9u;  // 0057DFA6 mov ecx, 0x32C9
    c.ecx = c.ecx - c.esi;  // 0057DFAB sub ecx, esi
    W32(c.eax, c.ecx);  // 0057DFAD mov [eax], ecx
    c.edi = R32(0x921E54u);  // 0057DFAF mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057DFB5 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057DFBB add edi, 0xBC0
    if (c.eax <= 0x5u) {  // 0057DFC4 jnbe 0x0057DFD1
        Push(c, 0x9u);  // 0057DFC6 push 0x09
        Push(c, 0x6u);  // 0057DFC8 push 0x06
        c.ecx = c.edi;  // 0057DFCA mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057DFD1);  // 0057DFCC call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057DFD1 mov eax, [edi]
    c.eax = c.eax + 0x14u;  // 0057DFD3 add eax, 0x14
    c.edx = 0x32C9u;  // 0057DFD6 mov edx, 0x32C9
    c.edx = c.edx - c.esi;  // 0057DFDB sub edx, esi
    W32(c.eax, c.edx);  // 0057DFDD mov [eax], edx
    c.edi = R32(0x921E54u);  // 0057DFDF mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057DFE5 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057DFEB add edi, 0xBC0
    if (c.eax <= 0x6u) {  // 0057DFF4 jnbe 0x0057E001
        Push(c, 0xAu);  // 0057DFF6 push 0x0A
        Push(c, 0x7u);  // 0057DFF8 push 0x07
        c.ecx = c.edi;  // 0057DFFA mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057E001);  // 0057DFFC call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057E001 mov eax, [edi]
    c.eax = c.eax + 0x18u;  // 0057E003 add eax, 0x18
    c.ecx = 0x2329u;  // 0057E006 mov ecx, 0x2329
    c.ecx = c.ecx - c.esi;  // 0057E00B sub ecx, esi
    W32(c.eax, c.ecx);  // 0057E00D mov [eax], ecx
    c.edi = R32(0x921E54u);  // 0057E00F mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057E015 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057E01B add edi, 0xBC0
    if (c.eax <= 0x7u) {  // 0057E024 jnbe 0x0057E031
        Push(c, 0xBu);  // 0057E026 push 0x0B
        Push(c, 0x8u);  // 0057E028 push 0x08
        c.ecx = c.edi;  // 0057E02A mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057E031);  // 0057E02C call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057E031 mov eax, [edi]
    c.eax = c.eax + 0x1Cu;  // 0057E033 add eax, 0x1C
    c.edx = 0x2329u;  // 0057E036 mov edx, 0x2329
    c.edx = c.edx - c.esi;  // 0057E03B sub edx, esi
    W32(c.eax, c.edx);  // 0057E03D mov [eax], edx
    c.edi = R32(0x921E54u);  // 0057E03F mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057E045 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057E04B add edi, 0xBC0
    if (c.eax <= 0x8u) {  // 0057E054 jnbe 0x0057E061
        Push(c, 0xCu);  // 0057E056 push 0x0C
        Push(c, 0x9u);  // 0057E058 push 0x09
        c.ecx = c.edi;  // 0057E05A mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057E061);  // 0057E05C call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057E061 mov eax, [edi]
    c.eax = c.eax + 0x20u;  // 0057E063 add eax, 0x20
    c.ecx = 0x2AF9u;  // 0057E066 mov ecx, 0x2AF9
    c.ecx = c.ecx - c.esi;  // 0057E06B sub ecx, esi
    W32(c.eax, c.ecx);  // 0057E06D mov [eax], ecx
    c.edi = R32(0x921E54u);  // 0057E06F mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057E075 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057E07B add edi, 0xBC0
    if (c.eax <= 0x9u) {  // 0057E084 jnbe 0x0057E091
        Push(c, 0xDu);  // 0057E086 push 0x0D
        Push(c, 0xAu);  // 0057E088 push 0x0A
        c.ecx = c.edi;  // 0057E08A mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057E091);  // 0057E08C call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057E091 mov eax, [edi]
    c.eax = c.eax + 0x24u;  // 0057E093 add eax, 0x24
    c.edx = 0x2AF9u;  // 0057E096 mov edx, 0x2AF9
    c.edx = c.edx - c.esi;  // 0057E09B sub edx, esi
    W32(c.eax, c.edx);  // 0057E09D mov [eax], edx
    c.eax = R32(0x921E54u);  // 0057E09F mov eax, [0x00921E54]
    c.ecx = 0x2u;  // 0057E0A4 mov ecx, 0x02
    W32(c.eax + 0x9F8u, c.ecx);  // 0057E0A9 mov [eax+0x9F8], ecx
    c.edx = R32(0x921E54u);  // 0057E0AF mov edx, [0x00921E54]
    W32(c.edx + 0x85Cu, 0x5u);  // 0057E0B5 mov dword ptr [edx+0x85C], 0x05
    c.eax = R32(0x921E54u);  // 0057E0BF mov eax, [0x00921E54]
    W32(c.eax + 0xCA0u, 0xC350u);  // 0057E0C4 mov dword ptr [eax+0xCA0], 0xC350
    c.edx = R32(0x921E54u);  // 0057E0CE mov edx, [0x00921E54]
    c.eax = 0u;  // 0057E0D4 xor eax, eax
    W32(c.edx + 0xAB0u, c.eax);  // 0057E0D6 mov [edx+0xAB0], eax
    c.edx = R32(0x921E54u);  // 0057E0DC mov edx, [0x00921E54]
    W32(c.edx + 0x870u, 0x32u);  // 0057E0E2 mov dword ptr [edx+0x870], 0x32
    c.edx = R32(0x921E54u);  // 0057E0EC mov edx, [0x00921E54]
    W32(c.edx + 0x8DCu, c.eax);  // 0057E0F2 mov [edx+0x8DC], eax
    c.edx = R32(0x921E54u);  // 0057E0F8 mov edx, [0x00921E54]
    W32(c.edx + 0xDD4u, c.eax);  // 0057E0FE mov [edx+0xDD4], eax
    c.edx = R32(0x921E54u);  // 0057E104 mov edx, [0x00921E54]
    W32(c.edx + 0xC6Cu, 0xFFFFFD12u);  // 0057E10A mov dword ptr [edx+0xC6C], 0xFFFFFD12
    c.edx = R32(0x921E54u);  // 0057E114 mov edx, [0x00921E54]
    W32(c.edx + 0x8FCu, 0xCu);  // 0057E11A mov dword ptr [edx+0x8FC], 0x0C
    c.edx = R32(0x921E54u);  // 0057E124 mov edx, [0x00921E54]
    W32(c.edx + 0xD3Cu, c.eax);  // 0057E12A mov [edx+0xD3C], eax
    c.edx = R32(0x921E54u);  // 0057E130 mov edx, [0x00921E54]
    W32(c.edx + 0x9C8u, c.eax);  // 0057E136 mov [edx+0x9C8], eax
    c.edx = R32(0x921E54u);  // 0057E13C mov edx, [0x00921E54]
    W32(c.edx + 0xA78u, 0x6Eu);  // 0057E142 mov dword ptr [edx+0xA78], 0x6E
    c.edx = R32(0x921E54u);  // 0057E14C mov edx, [0x00921E54]
    W32(c.edx + 0xA24u, 0x8Cu);  // 0057E152 mov dword ptr [edx+0xA24], 0x8C
    c.edx = R32(0x921E54u);  // 0057E15C mov edx, [0x00921E54]
    W32(c.edx + 0xD4Cu, 0xB4u);  // 0057E162 mov dword ptr [edx+0xD4C], 0xB4
    c.edx = R32(0x921E54u);  // 0057E16C mov edx, [0x00921E54]
    W32(c.edx + 0x994u, 0xFAu);  // 0057E172 mov dword ptr [edx+0x994], 0xFA
    c.edx = R32(0x921E54u);  // 0057E17C mov edx, [0x00921E54]
    W32(c.edx + 0xC24u, 0x12Cu);  // 0057E182 mov dword ptr [edx+0xC24], 0x12C
    c.edx = R32(0x921E54u);  // 0057E18C mov edx, [0x00921E54]
    W32(c.edx + 0xA88u, 0x15Eu);  // 0057E192 mov dword ptr [edx+0xA88], 0x15E
    c.edx = R32(0x921E54u);  // 0057E19C mov edx, [0x00921E54]
    W32(c.edx + 0x884u, 0x1u);  // 0057E1A2 mov dword ptr [edx+0x884], 0x01
    c.edx = R32(0x921E54u);  // 0057E1AC mov edx, [0x00921E54]
    W32(c.edx + 0xA68u, c.ecx);  // 0057E1B2 mov [edx+0xA68], ecx
    c.ecx = R32(0x921E54u);  // 0057E1B8 mov ecx, [0x00921E54]
    W32(c.ecx + 0xDA0u, 0x4u);  // 0057E1BE mov dword ptr [ecx+0xDA0], 0x04
    c.edx = R32(0x921E54u);  // 0057E1C8 mov edx, [0x00921E54]
    W32(c.edx + 0x8E0u, c.eax);  // 0057E1CE mov [edx+0x8E0], eax
    c.ecx = R32(0x921E54u);  // 0057E1D4 mov ecx, [0x00921E54]
    W32(c.ecx + 0x98Cu, c.eax);  // 0057E1DA mov [ecx+0x98C], eax
    c.edx = R32(0x921E54u);  // 0057E1E0 mov edx, [0x00921E54]
    W8(c.edx + 0xA28u, uint8_t((c.eax & 0xFF)));  // 0057E1E6 mov byte ptr [edx+0xA28], al
    c.esi = R32(0x921E54u);  // 0057E1EC mov esi, [0x00921E54]
    c.ecx = R32(c.esi + 0xB9Cu);  // 0057E1F2 mov ecx, [esi+0xB9C]
    c.esi = c.esi + 0xB94u;  // 0057E1F8 add esi, 0xB94
    ua = c.ecx; ub = c.eax;
    c.ebx = 0x4u;  // 0057E200 mov ebx, 0x04
    if (ua <= ub) {  // 0057E205 jnbe 0x0057E211
        Push(c, c.ebx);  // 0057E207 push ebx
        Push(c, 0x1u);  // 0057E208 push 0x01
        c.ecx = c.esi;  // 0057E20A mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0057E211);  // 0057E20C call 0x0045C2E0
    }
    c.esi = R32(c.esi);  // 0057E211 mov esi, [esi]
    Push(c, 0x805F0Cu);  // 0057E213 push 0x805F0C
    c.ecx = c.esi;  // 0057E218 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x0057E21F);  // 0057E21A call 0x0011DD20
    c.esi = R32(0x921E54u);  // 0057E21F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB9Cu);  // 0057E225 mov eax, [esi+0xB9C]
    c.esi = c.esi + 0xB94u;  // 0057E22B add esi, 0xB94
    ua = c.eax; ub = 0x1u;
    c.edi = 0x2u;  // 0057E234 mov edi, 0x02
    if (ua <= ub) {  // 0057E239 jnbe 0x0057E245
        Push(c, 0x5u);  // 0057E23B push 0x05
        Push(c, c.edi);  // 0057E23D push edi
        c.ecx = c.esi;  // 0057E23E mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0057E245);  // 0057E240 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0057E245 mov ecx, [esi]
    c.ecx = c.ecx + c.ebx;  // 0057E247 add ecx, ebx
    Push(c, 0x805F00u);  // 0057E249 push 0x805F00
    CallAt(c, 0x0011DD20, 0x0057E253);  // 0057E24E call 0x0011DD20
    c.esi = R32(0x921E54u);  // 0057E253 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB9Cu);  // 0057E259 mov eax, [esi+0xB9C]
    c.esi = c.esi + 0xB94u;  // 0057E25F add esi, 0xB94
    ua = c.eax; ub = c.edi;
    c.ebp = 0x3u;  // 0057E267 mov ebp, 0x03
    if (ua <= ub) {  // 0057E26C jnbe 0x0057E278
        Push(c, 0x6u);  // 0057E26E push 0x06
        Push(c, c.ebp);  // 0057E270 push ebp
        c.ecx = c.esi;  // 0057E271 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0057E278);  // 0057E273 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0057E278 mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 0057E27A add ecx, 0x08
    Push(c, 0x805EE8u);  // 0057E27D push 0x805EE8
    CallAt(c, 0x0011DD20, 0x0057E287);  // 0057E282 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 0057E287 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB9Cu);  // 0057E28D mov eax, [esi+0xB9C]
    c.esi = c.esi + 0xB94u;  // 0057E293 add esi, 0xB94
    if (c.eax <= c.ebp) {  // 0057E29B jnbe 0x0057E2A7
        Push(c, 0x7u);  // 0057E29D push 0x07
        Push(c, c.ebx);  // 0057E29F push ebx
        c.ecx = c.esi;  // 0057E2A0 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0057E2A7);  // 0057E2A2 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0057E2A7 mov ecx, [esi]
    c.ecx = c.ecx + 0xCu;  // 0057E2A9 add ecx, 0x0C
    Push(c, 0x82DFEBu);  // 0057E2AC push 0x82DFEB
    CallAt(c, 0x0011DD20, 0x0057E2B6);  // 0057E2B1 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 0057E2B6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB9Cu);  // 0057E2BC mov eax, [esi+0xB9C]
    c.esi = c.esi + 0xB94u;  // 0057E2C2 add esi, 0xB94
    if (c.eax <= c.ebx) {  // 0057E2CA jnbe 0x0057E2D7
        Push(c, 0x8u);  // 0057E2CC push 0x08
        Push(c, 0x5u);  // 0057E2CE push 0x05
        c.ecx = c.esi;  // 0057E2D0 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0057E2D7);  // 0057E2D2 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0057E2D7 mov ecx, [esi]
    c.ecx = c.ecx + 0x10u;  // 0057E2D9 add ecx, 0x10
    Push(c, 0x805ED4u);  // 0057E2DC push 0x805ED4
    CallAt(c, 0x0011DD20, 0x0057E2E6);  // 0057E2E1 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 0057E2E6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB9Cu);  // 0057E2EC mov eax, [esi+0xB9C]
    c.esi = c.esi + 0xB94u;  // 0057E2F2 add esi, 0xB94
    if (c.eax <= 0x5u) {  // 0057E2FB jnbe 0x0057E308
        Push(c, 0x9u);  // 0057E2FD push 0x09
        Push(c, 0x6u);  // 0057E2FF push 0x06
        c.ecx = c.esi;  // 0057E301 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0057E308);  // 0057E303 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0057E308 mov ecx, [esi]
    c.ecx = c.ecx + 0x14u;  // 0057E30A add ecx, 0x14
    Push(c, 0x805EC4u);  // 0057E30D push 0x805EC4
    CallAt(c, 0x0011DD20, 0x0057E317);  // 0057E312 call 0x0011DD20
    c.eax = R32(0x921E68u);  // 0057E317 mov eax, [0x00921E68]
    c.esi = 0u;  // 0057E31C xor esi, esi
    Push(c, c.esi);  // 0057E31E push esi
    Push(c, c.eax);  // 0057E31F push eax
    CallAt(c, R32(0x922828u), 0x0057E326);  // 0057E320 call [0x00922828]
    c.ecx = R32(0x921E68u);  // 0057E326 mov ecx, [0x00921E68]
    Push(c, c.esi);  // 0057E32C push esi
    Push(c, c.ecx);  // 0057E32D push ecx
    CallAt(c, R32(0x92282Cu), 0x0057E334);  // 0057E32E call [0x0092282C]
    c.edx = R32(0x921E68u);  // 0057E334 mov edx, [0x00921E68]
    Push(c, c.esi);  // 0057E33A push esi
    Push(c, c.edx);  // 0057E33B push edx
    CallAt(c, R32(0x922830u), 0x0057E342);  // 0057E33C call [0x00922830]
    c.eax = R32(0x921E54u);  // 0057E342 mov eax, [0x00921E54]
    W32(c.eax + 0x990u, c.esi);  // 0057E347 mov [eax+0x990], esi
    c.ecx = R32(0x921E54u);  // 0057E34D mov ecx, [0x00921E54]
    W32(c.ecx + 0xA1Cu, 0x6u);  // 0057E353 mov dword ptr [ecx+0xA1C], 0x06
    c.edx = R32(0x921E54u);  // 0057E35D mov edx, [0x00921E54]
    W32(c.edx + 0xB8Cu, c.esi);  // 0057E363 mov [edx+0xB8C], esi
    c.eax = R32(0x921E54u);  // 0057E369 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x4u);  // 0057E36E mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 0057E371 push ecx
    CallAt(c, 0x0011DB20, 0x0057E377);  // 0057E372 call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 0057E377 add esp, 0x1C
    if (c.eax == c.esi) {  // 0057E37C jnz 0x0057E383
        c.eax = 0x922E94u;  // 0057E37E mov eax, 0x922E94
    }
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0057E383 mov byte ptr [esp+0x18], 0x00
    c.edx = R32(c.esp + 0x18u);  // 0057E388 mov edx, [esp+0x18]
    Push(c, c.edx);  // 0057E38C push edx
    Push(c, 0xCAA8A9A7u);  // 0057E38D push 0xCAA8A9A7
    c.ecx = c.eax;  // 0057E392 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x0057E399);  // 0057E394 call 0x0011EA10
    c.eax = R32(0x921E68u);  // 0057E399 mov eax, [0x00921E68]
    Push(c, c.eax);  // 0057E39E push eax
    CallAt(c, 0x0011DB20, 0x0057E3A4);  // 0057E39F call 0x0011DB20
    c.esi = c.eax;  // 0057E3A4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0057E3A6 add esp, 0x04
    if (c.esi == 0) {  // 0057E3AB jnz 0x0057E3B2
        c.esi = 0x922E94u;  // 0057E3AD mov esi, 0x922E94
    }
    Push(c, 0xE61FE49Bu);  // 0057E3B2 push 0xE61FE49B
    c.ecx = c.esi;  // 0057E3B7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057E3BE);  // 0057E3B9 call 0x0011DB70
    if (c.eax == 0) {  // 0057E3C0 jnz 0x0057E3DD
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0057E3C2 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.ecx & 0xFF)));  // 0057E3C8 mov byte ptr [esp+0x18], cl
        c.edx = R32(c.esp + 0x18u);  // 0057E3CC mov edx, [esp+0x18]
        Push(c, c.edx);  // 0057E3D0 push edx
        Push(c, 0xE61FE49Bu);  // 0057E3D1 push 0xE61FE49B
        c.ecx = c.esi;  // 0057E3D6 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057E3DD);  // 0057E3D8 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0057E3DD mov byte ptr [eax], 0x00
    c.eax = R32(0x921E54u);  // 0057E3E0 mov eax, [0x00921E54]
    W8(c.eax + 0xDC0u, uint8_t(0x0u));  // 0057E3E5 mov byte ptr [eax+0xDC0], 0x00
    c.esi = R32(0x921E54u);  // 0057E3EC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E3F2 mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E3F8 add esi, 0x9E8
    if (int32_t(c.eax) == 0) {  // 0057E400 jnbe 0x0057E40C
        Push(c, c.ebx);  // 0057E402 push ebx
        Push(c, 0x1u);  // 0057E403 push 0x01
        c.ecx = c.esi;  // 0057E405 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E40C);  // 0057E407 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 0057E40C mov esi, [esi]
    LoadSS(c, 0, R32(0x83ECE8u));  // 0057E40E movss xmm0, dword ptr [0x0083ECE8]
    W32(c.esi, c.xmm[0].u[0]);  // 0057E416 movss [esi], xmm0
    c.esi = R32(0x921E54u);  // 0057E41A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E420 mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E426 add esi, 0x9E8
    if (c.eax <= 0x1u) {  // 0057E42F jnbe 0x0057E43B
        Push(c, 0x5u);  // 0057E431 push 0x05
        Push(c, c.edi);  // 0057E433 push edi
        c.ecx = c.esi;  // 0057E434 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E43B);  // 0057E436 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E43B mov eax, [esi]
    LoadSS(c, 0, R32(0x83ECD0u));  // 0057E43D movss xmm0, dword ptr [0x0083ECD0]
    c.eax = c.eax + c.ebx;  // 0057E445 add eax, ebx
    W32(c.eax, c.xmm[0].u[0]);  // 0057E447 movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E44B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E451 mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E457 add esi, 0x9E8
    if (c.eax <= c.edi) {  // 0057E45F jnbe 0x0057E46B
        Push(c, 0x6u);  // 0057E461 push 0x06
        Push(c, c.ebp);  // 0057E463 push ebp
        c.ecx = c.esi;  // 0057E464 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E46B);  // 0057E466 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E46B mov eax, [esi]
    LoadSS(c, 0, R32(0x805EC0u));  // 0057E46D movss xmm0, dword ptr [0x00805EC0]
    c.eax = c.eax + 0x8u;  // 0057E475 add eax, 0x08
    W32(c.eax, c.xmm[0].u[0]);  // 0057E478 movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E47C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E482 mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E488 add esi, 0x9E8
    if (c.eax <= c.ebp) {  // 0057E490 jnbe 0x0057E49C
        Push(c, 0x7u);  // 0057E492 push 0x07
        Push(c, c.ebx);  // 0057E494 push ebx
        c.ecx = c.esi;  // 0057E495 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E49C);  // 0057E497 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E49C mov eax, [esi]
    LoadSS(c, 0, R32(0x7F8190u));  // 0057E49E movss xmm0, dword ptr [0x007F8190]
    c.eax = c.eax + 0xCu;  // 0057E4A6 add eax, 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 0057E4A9 movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E4AD mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E4B3 mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E4B9 add esi, 0x9E8
    if (c.eax <= c.ebx) {  // 0057E4C1 jnbe 0x0057E4CE
        Push(c, 0x8u);  // 0057E4C3 push 0x08
        Push(c, 0x5u);  // 0057E4C5 push 0x05
        c.ecx = c.esi;  // 0057E4C7 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E4CE);  // 0057E4C9 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E4CE mov eax, [esi]
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0057E4D0 movss xmm0, dword ptr [0x0083EC9C]
    c.eax = c.eax + 0x10u;  // 0057E4D8 add eax, 0x10
    W32(c.eax, c.xmm[0].u[0]);  // 0057E4DB movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E4DF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E4E5 mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E4EB add esi, 0x9E8
    if (c.eax <= 0x5u) {  // 0057E4F4 jnbe 0x0057E501
        Push(c, 0x9u);  // 0057E4F6 push 0x09
        Push(c, 0x6u);  // 0057E4F8 push 0x06
        c.ecx = c.esi;  // 0057E4FA mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E501);  // 0057E4FC call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E501 mov eax, [esi]
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0057E503 movss xmm0, dword ptr [0x0083EC9C]
    c.eax = c.eax + 0x14u;  // 0057E50B add eax, 0x14
    W32(c.eax, c.xmm[0].u[0]);  // 0057E50E movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E512 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E518 mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E51E add esi, 0x9E8
    if (c.eax <= 0x6u) {  // 0057E527 jnbe 0x0057E534
        Push(c, 0xAu);  // 0057E529 push 0x0A
        Push(c, 0x7u);  // 0057E52B push 0x07
        c.ecx = c.esi;  // 0057E52D mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E534);  // 0057E52F call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E534 mov eax, [esi]
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0057E536 movss xmm0, dword ptr [0x0083EC9C]
    c.eax = c.eax + 0x18u;  // 0057E53E add eax, 0x18
    W32(c.eax, c.xmm[0].u[0]);  // 0057E541 movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E545 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E54B mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E551 add esi, 0x9E8
    if (c.eax <= 0x7u) {  // 0057E55A jnbe 0x0057E567
        Push(c, 0xBu);  // 0057E55C push 0x0B
        Push(c, 0x8u);  // 0057E55E push 0x08
        c.ecx = c.esi;  // 0057E560 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E567);  // 0057E562 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E567 mov eax, [esi]
    LoadSS(c, 0, R32(0x7BD0C8u));  // 0057E569 movss xmm0, dword ptr [0x007BD0C8]
    c.eax = c.eax + 0x1Cu;  // 0057E571 add eax, 0x1C
    W32(c.eax, c.xmm[0].u[0]);  // 0057E574 movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E578 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E57E mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E584 add esi, 0x9E8
    if (c.eax <= 0x8u) {  // 0057E58D jnbe 0x0057E59A
        Push(c, 0xCu);  // 0057E58F push 0x0C
        Push(c, 0x9u);  // 0057E591 push 0x09
        c.ecx = c.esi;  // 0057E593 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E59A);  // 0057E595 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E59A mov eax, [esi]
    LoadSS(c, 0, R32(0x805EBCu));  // 0057E59C movss xmm0, dword ptr [0x00805EBC]
    c.eax = c.eax + 0x20u;  // 0057E5A4 add eax, 0x20
    W32(c.eax, c.xmm[0].u[0]);  // 0057E5A7 movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E5AB mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E5B1 mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E5B7 add esi, 0x9E8
    if (c.eax <= 0x9u) {  // 0057E5C0 jnbe 0x0057E5CD
        Push(c, 0xDu);  // 0057E5C2 push 0x0D
        Push(c, 0xAu);  // 0057E5C4 push 0x0A
        c.ecx = c.esi;  // 0057E5C6 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E5CD);  // 0057E5C8 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E5CD mov eax, [esi]
    LoadSS(c, 0, R32(0x805EB8u));  // 0057E5CF movss xmm0, dword ptr [0x00805EB8]
    c.eax = c.eax + 0x24u;  // 0057E5D7 add eax, 0x24
    W32(c.eax, c.xmm[0].u[0]);  // 0057E5DA movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E5DE mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xCF4u);  // 0057E5E4 mov eax, [esi+0xCF4]
    c.esi = c.esi + 0xCECu;  // 0057E5EA add esi, 0xCEC
    if (int32_t(c.eax) == 0) {  // 0057E5F2 jnbe 0x0057E5FE
        Push(c, c.ebx);  // 0057E5F4 push ebx
        Push(c, 0x1u);  // 0057E5F5 push 0x01
        c.ecx = c.esi;  // 0057E5F7 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E5FE);  // 0057E5F9 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 0057E5FE mov esi, [esi]
    LoadSS(c, 0, R32(0x805EB4u));  // 0057E600 movss xmm0, dword ptr [0x00805EB4]
    W32(c.esi, c.xmm[0].u[0]);  // 0057E608 movss [esi], xmm0
    c.esi = R32(0x921E54u);  // 0057E60C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xCF4u);  // 0057E612 mov eax, [esi+0xCF4]
    c.esi = c.esi + 0xCECu;  // 0057E618 add esi, 0xCEC
    if (c.eax <= 0x1u) {  // 0057E621 jnbe 0x0057E62D
        Push(c, 0x5u);  // 0057E623 push 0x05
        Push(c, c.edi);  // 0057E625 push edi
        c.ecx = c.esi;  // 0057E626 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E62D);  // 0057E628 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E62D mov eax, [esi]
    LoadSS(c, 0, R32(0x805EB0u));  // 0057E62F movss xmm0, dword ptr [0x00805EB0]
    c.eax = c.eax + c.ebx;  // 0057E637 add eax, ebx
    W32(c.eax, c.xmm[0].u[0]);  // 0057E639 movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E63D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xCF4u);  // 0057E643 mov eax, [esi+0xCF4]
    c.esi = c.esi + 0xCECu;  // 0057E649 add esi, 0xCEC
    if (c.eax <= c.edi) {  // 0057E651 jnbe 0x0057E65D
        Push(c, 0x6u);  // 0057E653 push 0x06
        Push(c, c.ebp);  // 0057E655 push ebp
        c.ecx = c.esi;  // 0057E656 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E65D);  // 0057E658 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E65D mov eax, [esi]
    LoadSS(c, 0, R32(0x7E43E8u));  // 0057E65F movss xmm0, dword ptr [0x007E43E8]
    c.eax = c.eax + 0x8u;  // 0057E667 add eax, 0x08
    W32(c.eax, c.xmm[0].u[0]);  // 0057E66A movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E66E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xCF4u);  // 0057E674 mov eax, [esi+0xCF4]
    c.esi = c.esi + 0xCECu;  // 0057E67A add esi, 0xCEC
    if (c.eax <= c.ebp) {  // 0057E682 jnbe 0x0057E68E
        Push(c, 0x7u);  // 0057E684 push 0x07
        Push(c, c.ebx);  // 0057E686 push ebx
        c.ecx = c.esi;  // 0057E687 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E68E);  // 0057E689 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E68E mov eax, [esi]
    LoadSS(c, 0, R32(0x805EACu));  // 0057E690 movss xmm0, dword ptr [0x00805EAC]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0057E698 movss [eax+0x0C], xmm0
    c.ecx = R32(0x921E54u);  // 0057E69D mov ecx, [0x00921E54]
    W8(c.ecx + 0x8F8u, uint8_t(0x0u));  // 0057E6A3 mov byte ptr [ecx+0x8F8], 0x00
    c.edx = R32(0x921E54u);  // 0057E6AA mov edx, [0x00921E54]
    c.eax = c.eax + 0xCu;  // 0057E6B0 add eax, 0x0C
    W32(c.edx + 0xC08u, 0xFFFE7960u);  // 0057E6B3 mov dword ptr [edx+0xC08], 0xFFFE7960
    c.eax = R32(0x921E54u);  // 0057E6BD mov eax, [0x00921E54]
    W32(c.eax + 0xCD0u, 0xFFFF63C0u);  // 0057E6C2 mov dword ptr [eax+0xCD0], 0xFFFF63C0
    c.ecx = R32(0x921E54u);  // 0057E6CC mov ecx, [0x00921E54]
    W8(c.ecx + 0xB90u, uint8_t(0x0u));  // 0057E6D2 mov byte ptr [ecx+0xB90], 0x00
    c.edx = R32(0x921E54u);  // 0057E6D9 mov edx, [0x00921E54]
    W32(c.edx + 0xB24u, c.edi);  // 0057E6DF mov [edx+0xB24], edi
    c.eax = R32(0x921E54u);  // 0057E6E5 mov eax, [0x00921E54]
    W8(c.eax + 0xBBCu, uint8_t(0x0u));  // 0057E6EA mov byte ptr [eax+0xBBC], 0x00
    c.ecx = R32(0x921E54u);  // 0057E6F1 mov ecx, [0x00921E54]
    W8(c.ecx + 0x8A4u, uint8_t(0x0u));  // 0057E6F7 mov byte ptr [ecx+0x8A4], 0x00
    c.esi = R32(0x921E54u);  // 0057E6FE mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E704 mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E70A add esi, 0xA08
    if (c.eax <= 0x1u) {  // 0057E713 jnbe 0x0057E71F
        Push(c, 0x5u);  // 0057E715 push 0x05
        Push(c, c.edi);  // 0057E717 push edi
        c.ecx = c.esi;  // 0057E718 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E71F);  // 0057E71A call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 0057E71F mov esi, [esi]
    c.esi = c.esi + c.ebx;  // 0057E721 add esi, ebx
    W32(c.esi, 0x546u);  // 0057E723 mov dword ptr [esi], 0x546
    c.esi = R32(0x921E54u);  // 0057E729 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E72F mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E735 add esi, 0xA08
    if (c.eax <= c.edi) {  // 0057E73D jnbe 0x0057E749
        Push(c, 0x6u);  // 0057E73F push 0x06
        Push(c, c.ebp);  // 0057E741 push ebp
        c.ecx = c.esi;  // 0057E742 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E749);  // 0057E744 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E749 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 0057E74B add eax, 0x08
    W32(c.eax, 0xAA0u);  // 0057E74E mov dword ptr [eax], 0xAA0
    c.esi = R32(0x921E54u);  // 0057E754 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E75A mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E760 add esi, 0xA08
    if (c.eax <= c.ebp) {  // 0057E768 jnbe 0x0057E774
        Push(c, 0x7u);  // 0057E76A push 0x07
        Push(c, c.ebx);  // 0057E76C push ebx
        c.ecx = c.esi;  // 0057E76D mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E774);  // 0057E76F call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E774 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 0057E776 add eax, 0x0C
    W32(c.eax, 0x200u);  // 0057E779 mov dword ptr [eax], 0x200
    c.esi = R32(0x921E54u);  // 0057E77F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E785 mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E78B add esi, 0xA08
    if (c.eax <= c.ebx) {  // 0057E793 jnbe 0x0057E7A0
        Push(c, 0x8u);  // 0057E795 push 0x08
        Push(c, 0x5u);  // 0057E797 push 0x05
        c.ecx = c.esi;  // 0057E799 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E7A0);  // 0057E79B call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E7A0 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 0057E7A2 add eax, 0x10
    W32(c.eax, 0x400u);  // 0057E7A5 mov dword ptr [eax], 0x400
    c.esi = R32(0x921E54u);  // 0057E7AB mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E7B1 mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E7B7 add esi, 0xA08
    if (c.eax <= 0x5u) {  // 0057E7C0 jnbe 0x0057E7CD
        Push(c, 0x9u);  // 0057E7C2 push 0x09
        Push(c, 0x6u);  // 0057E7C4 push 0x06
        c.ecx = c.esi;  // 0057E7C6 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E7CD);  // 0057E7C8 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E7CD mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 0057E7CF add eax, 0x14
    W32(c.eax, 0x400u);  // 0057E7D2 mov dword ptr [eax], 0x400
    c.esi = R32(0x921E54u);  // 0057E7D8 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E7DE mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E7E4 add esi, 0xA08
    if (c.eax <= 0x6u) {  // 0057E7ED jnbe 0x0057E7FA
        Push(c, 0xAu);  // 0057E7EF push 0x0A
        Push(c, 0x7u);  // 0057E7F1 push 0x07
        c.ecx = c.esi;  // 0057E7F3 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E7FA);  // 0057E7F5 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E7FA mov eax, [esi]
    c.eax = c.eax + 0x18u;  // 0057E7FC add eax, 0x18
    W32(c.eax, 0x640u);  // 0057E7FF mov dword ptr [eax], 0x640
    c.esi = R32(0x921E54u);  // 0057E805 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E80B mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E811 add esi, 0xA08
    if (c.eax <= 0x7u) {  // 0057E81A jnbe 0x0057E827
        Push(c, 0xBu);  // 0057E81C push 0x0B
        Push(c, 0x8u);  // 0057E81E push 0x08
        c.ecx = c.esi;  // 0057E820 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E827);  // 0057E822 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E827 mov eax, [esi]
    c.eax = c.eax + 0x1Cu;  // 0057E829 add eax, 0x1C
    W32(c.eax, 0xAA0u);  // 0057E82C mov dword ptr [eax], 0xAA0
    c.esi = R32(0x921E54u);  // 0057E832 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E838 mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E83E add esi, 0xA08
    if (c.eax <= 0x8u) {  // 0057E847 jnbe 0x0057E854
        Push(c, 0xCu);  // 0057E849 push 0x0C
        Push(c, 0x9u);  // 0057E84B push 0x09
        c.ecx = c.esi;  // 0057E84D mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E854);  // 0057E84F call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E854 mov eax, [esi]
    c.eax = c.eax + 0x20u;  // 0057E856 add eax, 0x20
    W32(c.eax, 0xAA0u);  // 0057E859 mov dword ptr [eax], 0xAA0
    c.esi = R32(0x921E54u);  // 0057E85F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E865 mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E86B add esi, 0xA08
    if (c.eax <= 0x9u) {  // 0057E874 jnbe 0x0057E881
        Push(c, 0xDu);  // 0057E876 push 0x0D
        Push(c, 0xAu);  // 0057E878 push 0x0A
        c.ecx = c.esi;  // 0057E87A mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E881);  // 0057E87C call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E881 mov eax, [esi]
    c.eax = c.eax + 0x24u;  // 0057E883 add eax, 0x24
    W32(c.eax, 0xAA0u);  // 0057E886 mov dword ptr [eax], 0xAA0
    c.edx = R32(0x921E68u);  // 0057E88C mov edx, [0x00921E68]
    Push(c, c.edx);  // 0057E892 push edx
    CallAt(c, 0x0011DB20, 0x0057E898);  // 0057E893 call 0x0011DB20
    c.esi = c.eax;  // 0057E898 mov esi, eax
    c.edi = 0u;  // 0057E89A xor edi, edi
    c.esp = c.esp + 0x4u;  // 0057E89C add esp, 0x04
    if (c.esi == c.edi) {  // 0057E8A1 jnz 0x0057E8A8
        c.esi = 0x922E94u;  // 0057E8A3 mov esi, 0x922E94
    }
    Push(c, 0xE61FE49Bu);  // 0057E8A8 push 0xE61FE49B
    c.ecx = c.esi;  // 0057E8AD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057E8B4);  // 0057E8AF call 0x0011DB70
    if (c.eax == c.edi) {  // 0057E8B6 jnz 0x0057E8D2
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0057E8B8 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 0057E8BD mov byte ptr [esp+0x18], al
        c.ecx = R32(c.esp + 0x18u);  // 0057E8C1 mov ecx, [esp+0x18]
        Push(c, c.ecx);  // 0057E8C5 push ecx
        Push(c, 0xE61FE49Bu);  // 0057E8C6 push 0xE61FE49B
        c.ecx = c.esi;  // 0057E8CB mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057E8D2);  // 0057E8CD call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0057E8D2 mov byte ptr [eax], 0x00
    c.edx = R32(0x921E54u);  // 0057E8D5 mov edx, [0x00921E54]
    W8(c.edx + 0x8A5u, uint8_t(0x0u));  // 0057E8DB mov byte ptr [edx+0x8A5], 0x00
    c.eax = R32(0x921E54u);  // 0057E8E2 mov eax, [0x00921E54]
    W8(c.eax + 0xF0u, uint8_t(0x0u));  // 0057E8E7 mov byte ptr [eax+0xF0], 0x00
    c.ecx = R32(0x921E54u);  // 0057E8EE mov ecx, [0x00921E54]
    W8(c.ecx + 0xB88u, uint8_t(0x0u));  // 0057E8F4 mov byte ptr [ecx+0xB88], 0x00
    c.edx = R32(0x921E54u);  // 0057E8FB mov edx, [0x00921E54]
    W32(c.edx + 0xADCu, c.edi);  // 0057E901 mov [edx+0xADC], edi
    c.eax = R32(0x921E54u);  // 0057E907 mov eax, [0x00921E54]
    W8(c.eax + 0xD20u, uint8_t(0x1u));  // 0057E90C mov byte ptr [eax+0xD20], 0x01
    c.ecx = R32(0x921E54u);  // 0057E913 mov ecx, [0x00921E54]
    W8(c.ecx + 0xB04u, uint8_t(0x0u));  // 0057E919 mov byte ptr [ecx+0xB04], 0x00
    c.edx = R32(0x921E54u);  // 0057E920 mov edx, [0x00921E54]
    W32(c.edx + 0xD24u, c.edi);  // 0057E926 mov [edx+0xD24], edi
    c.eax = R32(0x921E54u);  // 0057E92C mov eax, [0x00921E54]
    W32(c.eax + 0xDC4u, c.edi);  // 0057E931 mov [eax+0xDC4], edi
    c.ecx = R32(0x921E54u);  // 0057E937 mov ecx, [0x00921E54]
    W32(c.ecx + 0xB2Cu, c.edi);  // 0057E93D mov [ecx+0xB2C], edi
    c.edx = R32(0x921E54u);  // 0057E943 mov edx, [0x00921E54]
    W32(c.edx + 0xBA8u, c.edi);  // 0057E949 mov [edx+0xBA8], edi
    c.eax = R32(0x921E54u);  // 0057E94F mov eax, [0x00921E54]
    W8(c.eax + 0x9F4u, uint8_t(0x0u));  // 0057E954 mov byte ptr [eax+0x9F4], 0x00
    c.ecx = R32(0x921E54u);  // 0057E95B mov ecx, [0x00921E54]
    W8(c.ecx + 0xB28u, uint8_t(0x0u));  // 0057E961 mov byte ptr [ecx+0xB28], 0x00
    c.edx = R32(0x921E54u);  // 0057E968 mov edx, [0x00921E54]
    W8(c.edx + 0x858u, uint8_t(0x0u));  // 0057E96E mov byte ptr [edx+0x858], 0x00
    c.eax = R32(0x921E54u);  // 0057E975 mov eax, [0x00921E54]
    W8(c.eax + 0xC18u, uint8_t(0x1u));  // 0057E97A mov byte ptr [eax+0xC18], 0x01
    c.eax = R32(c.esp + 0x1Cu);  // 0057E981 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0057E987 mov byte ptr [esp+0x3C], 0x00
    if (ua != ub) {  // 0057E98C jz 0x0057E997
        Push(c, c.eax);  // 0057E98E push eax
        CallAt(c, 0x002F5E10, 0x0057E994);  // 0057E98F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0057E994 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 0057E997 mov eax, [esp+0x28]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0057E99D mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 0057E9A5 jz 0x0057E9B0
        Push(c, c.eax);  // 0057E9A7 push eax
        CallAt(c, 0x002F5E10, 0x0057E9AD);  // 0057E9A8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0057E9AD add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 0057E9B0 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0057E9B4 pop edi
    c.esi = Pop(c);  // 0057E9B5 pop esi
    c.ebp = Pop(c);  // 0057E9B6 pop ebp
    W32(c.fs_base, c.ecx);  // 0057E9B7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0057E9BE pop ebx
    c.esp = c.esp + 0x30u;  // 0057E9BF add esp, 0x30
    return Ret(c);  // 0057E9C2 ret
}

// BroLvl_liberator_SetupShipsAndTurretsTail (0057D8AD): a piece of BroLvl_liberator_SetupShipsAndTurrets (+0x38D); the texts destroyer.xmp, tanker.xmp, v_b-24_bomb_right.xmp, destroyer_anim.xmp, tanker_anim.xmp; calls DynArray_Resize4_PROLOGUE, DynArray_ReserveString_PROLOGUE, ScriptString_SetText, ScrIface_Jump9E8, KeyTable_Set, ScriptKeyTable_Find, Scr_Free; the script interface's 0x922828, 0x92282C, 0x922830; a loop
void BroLvl_liberator_SetupShipsAndTurretsTail(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0057D8AD lea ecx, [ecx]
loc_0057D8B0:
    c.eax = R32(c.esp + 0x24u);  // 0057D8B0 mov eax, [esp+0x24]
    c.ebx = c.esi - 0x1u;  // 0057D8B4 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0057D8B9 jnb 0x0057D8C3
        c.eax = R32(c.esp + 0x1Cu);  // 0057D8BB mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0057D8BF add eax, edi
        goto loc_0057D8D8;  // 0057D8C1 jmp 0x0057D8D8
    }
    c.ecx = c.esi + 0x3u;  // 0057D8C3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0057D8C6 push ecx
    Push(c, c.esi);  // 0057D8C7 push esi
    c.ecx = c.esp + 0x24u;  // 0057D8C8 lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057D8D1);  // 0057D8CC call 0x0045CAD0
    c.edx = R32(c.esp + 0x1Cu);  // 0057D8D1 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0057D8D5 lea eax, [edi+edx*1]
loc_0057D8D8:
    c.eax = R32(c.eax);  // 0057D8D8 mov eax, [eax]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x10u)));  // 0057D8DA imul eax, [esp+0x10]
    c.ebp = c.eax;  // 0057D8DF mov ebp, eax
    if (c.ebx < R32(c.esp + 0x30u)) {  // 0057D8E5 jnb 0x0057D8EF
        c.eax = R32(c.esp + 0x28u);  // 0057D8E7 mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 0057D8EB add eax, edi
        goto loc_0057D904;  // 0057D8ED jmp 0x0057D904
    }
    c.ecx = c.esi + 0x3u;  // 0057D8EF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0057D8F2 push ecx
    Push(c, c.esi);  // 0057D8F3 push esi
    c.ecx = c.esp + 0x30u;  // 0057D8F4 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057D8FD);  // 0057D8F8 call 0x0045CAD0
    c.edx = R32(c.esp + 0x28u);  // 0057D8FD mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 0057D901 lea eax, [edi+edx*1]
loc_0057D904:
    c.eax = R32(c.eax);  // 0057D904 mov eax, [eax]
    c.eax = c.eax + c.ebp;  // 0057D906 add eax, ebp
    c.ebp = R32(0x921E54u);  // 0057D908 mov ebp, [0x00921E54]
    c.ebp = c.ebp + 0xD40u;  // 0057D90E add ebp, 0xD40
    W32(c.esp + 0x18u, c.eax);  // 0057D914 mov [esp+0x18], eax
    if (c.ebx >= R32(c.ebp + 0x8u)) {  // 0057D91B jb 0x0057D929
        c.eax = c.esi + 0x3u;  // 0057D91D lea eax, [esi+0x03]
        Push(c, c.eax);  // 0057D920 push eax
        Push(c, c.esi);  // 0057D921 push esi
        c.ecx = c.ebp;  // 0057D922 mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x0057D929);  // 0057D924 call 0x0045CAD0
    }
    c.eax = R32(c.ebp);  // 0057D929 mov eax, [ebp]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x18u)));  // 0057D92C cvtsi2ss xmm0, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0057D932 add eax, edi
    c.esi = c.esi + 1u;  // 0057D934 inc esi
    W32(c.eax, c.xmm[0].u[0]);  // 0057D935 movss [eax], xmm0
    c.eax = 0u;  // 0057D939 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0057D93B add edi, 0x04
    c.ecx = c.esi - 0x1u;  // 0057D93E lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(0x4u)) ? 1u : 0u);  // 0057D944 setl al
    if (c.eax != 0) goto loc_0057D8B0;  // 0057D949 jnz 0x0057D8B0
    c.eax = R32(c.esp + 0x30u);  // 0057D94F mov eax, [esp+0x30]
    ua = c.eax;
    c.edx = R32(c.esp + 0x14u);  // 0057D955 mov edx, [esp+0x14]
    W32(c.esp + 0x10u, c.edx);  // 0057D959 mov [esp+0x10], edx
    if (int32_t(ua) == 0) {  // 0057D95D jnbe 0x0057D96C
        Push(c, 0x4u);  // 0057D95F push 0x04
        Push(c, 0x1u);  // 0057D961 push 0x01
        c.ecx = c.esp + 0x30u;  // 0057D963 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x0057D96C);  // 0057D967 call 0x0045CAD0
    }
    ua = R32(c.esp + 0x30u); ub = 0x1u;
    c.ecx = R32(c.esp + 0x28u);  // 0057D971 mov ecx, [esp+0x28]
    W32(c.ecx, 0x1C3u);  // 0057D975 mov dword ptr [ecx], 0x1C3
    if (ua > ub) {  // 0057D97B jbe 0x0057D982
        c.eax = c.ecx + 0x4u;  // 0057D97D lea eax, [ecx+0x04]
        goto loc_0057D99A;  // 0057D980 jmp 0x0057D99A
    }
    Push(c, 0x5u);  // 0057D982 push 0x05
    Push(c, 0x2u);  // 0057D984 push 0x02
    c.ecx = c.esp + 0x30u;  // 0057D986 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057D98F);  // 0057D98A call 0x0045CAD0
    c.eax = R32(c.esp + 0x28u);  // 0057D98F mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x28u);  // 0057D993 mov ecx, [esp+0x28]
    c.eax = c.eax + 0x4u;  // 0057D997 add eax, 0x04
loc_0057D99A:
    W32(c.eax, 0x2EFu);  // 0057D99A mov dword ptr [eax], 0x2EF
    if (R32(c.esp + 0x30u) > 0x2u) {  // 0057D9A5 jbe 0x0057D9AC
        c.eax = c.ecx + 0x8u;  // 0057D9A7 lea eax, [ecx+0x08]
        goto loc_0057D9C4;  // 0057D9AA jmp 0x0057D9C4
    }
    Push(c, 0x6u);  // 0057D9AC push 0x06
    Push(c, 0x3u);  // 0057D9AE push 0x03
    c.ecx = c.esp + 0x30u;  // 0057D9B0 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057D9B9);  // 0057D9B4 call 0x0045CAD0
    c.eax = R32(c.esp + 0x28u);  // 0057D9B9 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x28u);  // 0057D9BD mov ecx, [esp+0x28]
    c.eax = c.eax + 0x8u;  // 0057D9C1 add eax, 0x08
loc_0057D9C4:
    W32(c.eax, 0x2EFu);  // 0057D9C4 mov dword ptr [eax], 0x2EF
    if (R32(c.esp + 0x30u) > 0x3u) {  // 0057D9CF jbe 0x0057D9D6
        c.eax = c.ecx + 0xCu;  // 0057D9D1 lea eax, [ecx+0x0C]
        goto loc_0057D9EA;  // 0057D9D4 jmp 0x0057D9EA
    }
    Push(c, 0x7u);  // 0057D9D6 push 0x07
    Push(c, 0x4u);  // 0057D9D8 push 0x04
    c.ecx = c.esp + 0x30u;  // 0057D9DA lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057D9E3);  // 0057D9DE call 0x0045CAD0
    c.eax = R32(c.esp + 0x28u);  // 0057D9E3 mov eax, [esp+0x28]
    c.eax = c.eax + 0xCu;  // 0057D9E7 add eax, 0x0C
loc_0057D9EA:
    W32(c.eax, 0x1C3u);  // 0057D9EA mov dword ptr [eax], 0x1C3
    c.eax = R32(c.esp + 0x24u);  // 0057D9F0 mov eax, [esp+0x24]
    if (int32_t(c.eax) == 0) {  // 0057D9F6 jnbe 0x0057DA05
        Push(c, 0x4u);  // 0057D9F8 push 0x04
        Push(c, 0x1u);  // 0057D9FA push 0x01
        c.ecx = c.esp + 0x24u;  // 0057D9FC lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x0057DA05);  // 0057DA00 call 0x0045CAD0
    }
    ua = R32(c.esp + 0x24u); ub = 0x1u;
    c.ecx = R32(c.esp + 0x1Cu);  // 0057DA0A mov ecx, [esp+0x1C]
    W32(c.ecx, 0x96u);  // 0057DA0E mov dword ptr [ecx], 0x96
    if (ua > ub) {  // 0057DA14 jbe 0x0057DA1B
        c.eax = c.ecx + 0x4u;  // 0057DA16 lea eax, [ecx+0x04]
        goto loc_0057DA33;  // 0057DA19 jmp 0x0057DA33
    }
    Push(c, 0x5u);  // 0057DA1B push 0x05
    Push(c, 0x2u);  // 0057DA1D push 0x02
    c.ecx = c.esp + 0x24u;  // 0057DA1F lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DA28);  // 0057DA23 call 0x0045CAD0
    c.eax = R32(c.esp + 0x1Cu);  // 0057DA28 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0057DA2C mov ecx, [esp+0x1C]
    c.eax = c.eax + 0x4u;  // 0057DA30 add eax, 0x04
loc_0057DA33:
    W32(c.eax, 0x96u);  // 0057DA33 mov dword ptr [eax], 0x96
    if (R32(c.esp + 0x24u) > 0x2u) {  // 0057DA3E jbe 0x0057DA45
        c.eax = c.ecx + 0x8u;  // 0057DA40 lea eax, [ecx+0x08]
        goto loc_0057DA5D;  // 0057DA43 jmp 0x0057DA5D
    }
    Push(c, 0x6u);  // 0057DA45 push 0x06
    Push(c, 0x3u);  // 0057DA47 push 0x03
    c.ecx = c.esp + 0x24u;  // 0057DA49 lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DA52);  // 0057DA4D call 0x0045CAD0
    c.eax = R32(c.esp + 0x1Cu);  // 0057DA52 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0057DA56 mov ecx, [esp+0x1C]
    c.eax = c.eax + 0x8u;  // 0057DA5A add eax, 0x08
loc_0057DA5D:
    W32(c.eax, 0x96u);  // 0057DA5D mov dword ptr [eax], 0x96
    if (R32(c.esp + 0x24u) > 0x3u) {  // 0057DA68 jbe 0x0057DA6F
        c.eax = c.ecx + 0xCu;  // 0057DA6A lea eax, [ecx+0x0C]
        goto loc_0057DA83;  // 0057DA6D jmp 0x0057DA83
    }
    Push(c, 0x7u);  // 0057DA6F push 0x07
    Push(c, 0x4u);  // 0057DA71 push 0x04
    c.ecx = c.esp + 0x24u;  // 0057DA73 lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DA7C);  // 0057DA77 call 0x0045CAD0
    c.eax = R32(c.esp + 0x1Cu);  // 0057DA7C mov eax, [esp+0x1C]
    c.eax = c.eax + 0xCu;  // 0057DA80 add eax, 0x0C
loc_0057DA83:
    W32(c.eax, 0x96u);  // 0057DA83 mov dword ptr [eax], 0x96
    c.edi = 0u;  // 0057DA89 xor edi, edi
    c.esi = 0x1u;  // 0057DA8B mov esi, 0x01
loc_0057DA90:
    c.eax = R32(c.esp + 0x24u);  // 0057DA90 mov eax, [esp+0x24]
    c.ebx = c.esi - 0x1u;  // 0057DA94 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0057DA99 jnb 0x0057DAA3
        c.eax = R32(c.esp + 0x1Cu);  // 0057DA9B mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0057DA9F add eax, edi
        goto loc_0057DAB8;  // 0057DAA1 jmp 0x0057DAB8
    }
    c.ecx = c.esi + 0x3u;  // 0057DAA3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0057DAA6 push ecx
    Push(c, c.esi);  // 0057DAA7 push esi
    c.ecx = c.esp + 0x24u;  // 0057DAA8 lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DAB1);  // 0057DAAC call 0x0045CAD0
    c.edx = R32(c.esp + 0x1Cu);  // 0057DAB1 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0057DAB5 lea eax, [edi+edx*1]
loc_0057DAB8:
    c.eax = R32(c.eax);  // 0057DAB8 mov eax, [eax]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x14u)));  // 0057DABA imul eax, [esp+0x14]
    c.ebp = c.eax;  // 0057DABF mov ebp, eax
    if (c.ebx < R32(c.esp + 0x30u)) {  // 0057DAC5 jnb 0x0057DACF
        c.eax = R32(c.esp + 0x28u);  // 0057DAC7 mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 0057DACB add eax, edi
        goto loc_0057DAE4;  // 0057DACD jmp 0x0057DAE4
    }
    c.ecx = c.esi + 0x3u;  // 0057DACF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0057DAD2 push ecx
    Push(c, c.esi);  // 0057DAD3 push esi
    c.ecx = c.esp + 0x30u;  // 0057DAD4 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057DADD);  // 0057DAD8 call 0x0045CAD0
    c.edx = R32(c.esp + 0x28u);  // 0057DADD mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 0057DAE1 lea eax, [edi+edx*1]
loc_0057DAE4:
    c.eax = R32(c.eax);  // 0057DAE4 mov eax, [eax]
    c.eax = c.eax + c.ebp;  // 0057DAE6 add eax, ebp
    c.ebp = R32(0x921E54u);  // 0057DAE8 mov ebp, [0x00921E54]
    c.ebp = c.ebp + 0xAD0u;  // 0057DAEE add ebp, 0xAD0
    W32(c.esp + 0x18u, c.eax);  // 0057DAF4 mov [esp+0x18], eax
    if (c.ebx >= R32(c.ebp + 0x8u)) {  // 0057DAFB jb 0x0057DB09
        c.eax = c.esi + 0x3u;  // 0057DAFD lea eax, [esi+0x03]
        Push(c, c.eax);  // 0057DB00 push eax
        Push(c, c.esi);  // 0057DB01 push esi
        c.ecx = c.ebp;  // 0057DB02 mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x0057DB09);  // 0057DB04 call 0x0045CAD0
    }
    c.eax = R32(c.ebp);  // 0057DB09 mov eax, [ebp]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x18u)));  // 0057DB0C cvtsi2ss xmm0, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0057DB12 add eax, edi
    c.esi = c.esi + 1u;  // 0057DB14 inc esi
    W32(c.eax, c.xmm[0].u[0]);  // 0057DB15 movss [eax], xmm0
    c.eax = 0u;  // 0057DB19 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0057DB1B add edi, 0x04
    c.ecx = c.esi - 0x1u;  // 0057DB1E lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(0x4u)) ? 1u : 0u);  // 0057DB24 setl al
    if (c.eax != 0) goto loc_0057DA90;  // 0057DB29 jnz 0x0057DA90
    c.eax = R32(c.esp + 0x30u);  // 0057DB2F mov eax, [esp+0x30]
    if (int32_t(c.eax) == 0) {  // 0057DB35 jnbe 0x0057DB44
        Push(c, 0x4u);  // 0057DB37 push 0x04
        Push(c, 0x1u);  // 0057DB39 push 0x01
        c.ecx = c.esp + 0x30u;  // 0057DB3B lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x0057DB44);  // 0057DB3F call 0x0045CAD0
    }
    ua = R32(c.esp + 0x30u); ub = 0x1u;
    c.eax = R32(c.esp + 0x28u);  // 0057DB49 mov eax, [esp+0x28]
    W32(c.eax, 0x41Bu);  // 0057DB4D mov dword ptr [eax], 0x41B
    if (ua <= ub) {  // 0057DB53 jnbe 0x0057DB66
        Push(c, 0x5u);  // 0057DB55 push 0x05
        Push(c, 0x2u);  // 0057DB57 push 0x02
        c.ecx = c.esp + 0x30u;  // 0057DB59 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x0057DB62);  // 0057DB5D call 0x0045CAD0
        c.eax = R32(c.esp + 0x28u);  // 0057DB62 mov eax, [esp+0x28]
    }
    c.eax = c.eax + 0x4u;  // 0057DB66 add eax, 0x04
    W32(c.eax, 0x41Bu);  // 0057DB69 mov dword ptr [eax], 0x41B
    c.eax = R32(c.esp + 0x24u);  // 0057DB6F mov eax, [esp+0x24]
    if (int32_t(c.eax) == 0) {  // 0057DB75 jnbe 0x0057DB84
        Push(c, 0x4u);  // 0057DB77 push 0x04
        Push(c, 0x1u);  // 0057DB79 push 0x01
        c.ecx = c.esp + 0x24u;  // 0057DB7B lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x0057DB84);  // 0057DB7F call 0x0045CAD0
    }
    ua = R32(c.esp + 0x24u); ub = 0x1u;
    c.eax = R32(c.esp + 0x1Cu);  // 0057DB89 mov eax, [esp+0x1C]
    W32(c.eax, 0x96u);  // 0057DB8D mov dword ptr [eax], 0x96
    if (ua <= ub) {  // 0057DB93 jnbe 0x0057DBA6
        Push(c, 0x5u);  // 0057DB95 push 0x05
        Push(c, 0x2u);  // 0057DB97 push 0x02
        c.ecx = c.esp + 0x24u;  // 0057DB99 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x0057DBA2);  // 0057DB9D call 0x0045CAD0
        c.eax = R32(c.esp + 0x1Cu);  // 0057DBA2 mov eax, [esp+0x1C]
    }
    c.eax = c.eax + 0x4u;  // 0057DBA6 add eax, 0x04
    W32(c.eax, 0x96u);  // 0057DBA9 mov dword ptr [eax], 0x96
    c.edi = 0u;  // 0057DBAF xor edi, edi
    c.esi = 0x1u;  // 0057DBB1 mov esi, 0x01
loc_0057DBB6:
    c.eax = R32(c.esp + 0x30u);  // 0057DBB6 mov eax, [esp+0x30]
    c.ebx = c.esi - 0x1u;  // 0057DBBA lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 0057DBBF jb 0x0057DBCF
        c.edx = c.esi + 0x3u;  // 0057DBC1 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0057DBC4 push edx
        Push(c, c.esi);  // 0057DBC5 push esi
        c.ecx = c.esp + 0x30u;  // 0057DBC6 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x0057DBCF);  // 0057DBCA call 0x0045CAD0
    }
    if (c.ebx < R32(c.esp + 0x24u)) {  // 0057DBD3 jnb 0x0057DBDD
        c.eax = R32(c.esp + 0x1Cu);  // 0057DBD5 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0057DBD9 add eax, edi
        goto loc_0057DBF2;  // 0057DBDB jmp 0x0057DBF2
    }
    c.ecx = c.esi + 0x3u;  // 0057DBDD lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0057DBE0 push ecx
    Push(c, c.esi);  // 0057DBE1 push esi
    c.ecx = c.esp + 0x24u;  // 0057DBE2 lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DBEB);  // 0057DBE6 call 0x0045CAD0
    c.edx = R32(c.esp + 0x1Cu);  // 0057DBEB mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0057DBEF lea eax, [edi+edx*1]
loc_0057DBF2:
    c.eax = R32(c.eax);  // 0057DBF2 mov eax, [eax]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x14u)));  // 0057DBF4 imul eax, [esp+0x14]
    c.ebp = R32(0x921E54u);  // 0057DBF9 mov ebp, [0x00921E54]
    c.ecx = R32(c.ebp + 0xC68u);  // 0057DBFF mov ecx, [ebp+0xC68]
    c.ebp = c.ebp + 0xC60u;  // 0057DC05 add ebp, 0xC60
    c.ebx = c.eax;  // 0057DC0B mov ebx, eax
    c.eax = c.esi - 0x1u;  // 0057DC0D lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0057DC12 jb 0x0057DC20
        c.eax = c.esi + 0x3u;  // 0057DC14 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0057DC17 push eax
        Push(c, c.esi);  // 0057DC18 push esi
        c.ecx = c.ebp;  // 0057DC19 mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x0057DC20);  // 0057DC1B call 0x0045CAD0
    }
    c.ecx = R32(c.esp + 0x28u);  // 0057DC20 mov ecx, [esp+0x28]
    c.edx = R32(c.edi + c.ecx * 1);  // 0057DC24 mov edx, [edi+ecx*1]
    c.eax = R32(c.ebp);  // 0057DC27 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0057DC2A add eax, edi
    c.edx = c.edx - c.ebx;  // 0057DC2C sub edx, ebx
    c.esi = c.esi + 1u;  // 0057DC2E inc esi
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 0057DC2F cvtsi2ss xmm0, edx
    W32(c.eax, c.xmm[0].u[0]);  // 0057DC33 movss [eax], xmm0
    c.ecx = 0u;  // 0057DC37 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0057DC39 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0057DC3C add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x4u)) ? 1u : 0u);  // 0057DC42 setl cl
    c.eax = c.ecx;  // 0057DC45 mov eax, ecx
    if (c.eax != 0) goto loc_0057DBB6;  // 0057DC49 jnz 0x0057DBB6
    c.esi = R32(c.esp + 0x14u);  // 0057DC4F mov esi, [esp+0x14]
    c.ecx = 0x1u;  // 0057DC53 mov ecx, 0x01
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(c.ecx)) ? 1u : 0u);  // 0057DC5A setnle al
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0057DC5F mov [esp+0x18], eax
    if (ua != 0) {  // 0057DC63 jz 0x0057DC69
        W32(c.esp + 0x10u, c.ecx);  // 0057DC65 mov [esp+0x10], ecx
    }
    c.eax = R32(c.esp + 0x30u);  // 0057DC69 mov eax, [esp+0x30]
    if (int32_t(c.eax) == 0) {  // 0057DC6F jnbe 0x0057DC7E
        Push(c, 0x4u);  // 0057DC71 push 0x04
        Push(c, 0x1u);  // 0057DC73 push 0x01
        c.ecx = c.esp + 0x30u;  // 0057DC75 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x0057DC7E);  // 0057DC79 call 0x0045CAD0
    }
    ua = R32(c.esp + 0x30u); ub = 0x1u;
    c.ecx = R32(c.esp + 0x28u);  // 0057DC83 mov ecx, [esp+0x28]
    W32(c.ecx, 0x2EE1u);  // 0057DC87 mov dword ptr [ecx], 0x2EE1
    if (ua > ub) {  // 0057DC8D jbe 0x0057DC94
        c.eax = c.ecx + 0x4u;  // 0057DC8F lea eax, [ecx+0x04]
        goto loc_0057DCAC;  // 0057DC92 jmp 0x0057DCAC
    }
    Push(c, 0x5u);  // 0057DC94 push 0x05
    Push(c, 0x2u);  // 0057DC96 push 0x02
    c.ecx = c.esp + 0x30u;  // 0057DC98 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057DCA1);  // 0057DC9C call 0x0045CAD0
    c.eax = R32(c.esp + 0x28u);  // 0057DCA1 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x28u);  // 0057DCA5 mov ecx, [esp+0x28]
    c.eax = c.eax + 0x4u;  // 0057DCA9 add eax, 0x04
loc_0057DCAC:
    W32(c.eax, 0x2EE1u);  // 0057DCAC mov dword ptr [eax], 0x2EE1
    if (R32(c.esp + 0x30u) > 0x2u) {  // 0057DCB7 jbe 0x0057DCBE
        c.eax = c.ecx + 0x8u;  // 0057DCB9 lea eax, [ecx+0x08]
        goto loc_0057DCD6;  // 0057DCBC jmp 0x0057DCD6
    }
    Push(c, 0x6u);  // 0057DCBE push 0x06
    Push(c, 0x3u);  // 0057DCC0 push 0x03
    c.ecx = c.esp + 0x30u;  // 0057DCC2 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057DCCB);  // 0057DCC6 call 0x0045CAD0
    c.eax = R32(c.esp + 0x28u);  // 0057DCCB mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x28u);  // 0057DCCF mov ecx, [esp+0x28]
    c.eax = c.eax + 0x8u;  // 0057DCD3 add eax, 0x08
loc_0057DCD6:
    W32(c.eax, 0x2EE1u);  // 0057DCD6 mov dword ptr [eax], 0x2EE1
    if (R32(c.esp + 0x30u) > 0x3u) {  // 0057DCE1 jbe 0x0057DCE8
        c.eax = c.ecx + 0xCu;  // 0057DCE3 lea eax, [ecx+0x0C]
        goto loc_0057DCFC;  // 0057DCE6 jmp 0x0057DCFC
    }
    Push(c, 0x7u);  // 0057DCE8 push 0x07
    Push(c, 0x4u);  // 0057DCEA push 0x04
    c.ecx = c.esp + 0x30u;  // 0057DCEC lea ecx, [esp+0x30]
    CallAt(c, 0x0045CAD0, 0x0057DCF5);  // 0057DCF0 call 0x0045CAD0
    c.eax = R32(c.esp + 0x28u);  // 0057DCF5 mov eax, [esp+0x28]
    c.eax = c.eax + 0xCu;  // 0057DCF9 add eax, 0x0C
loc_0057DCFC:
    W32(c.eax, 0x2EE1u);  // 0057DCFC mov dword ptr [eax], 0x2EE1
    c.eax = R32(c.esp + 0x24u);  // 0057DD02 mov eax, [esp+0x24]
    if (int32_t(c.eax) == 0) {  // 0057DD08 jnbe 0x0057DD17
        Push(c, 0x4u);  // 0057DD0A push 0x04
        Push(c, 0x1u);  // 0057DD0C push 0x01
        c.ecx = c.esp + 0x24u;  // 0057DD0E lea ecx, [esp+0x24]
        CallAt(c, 0x0045CAD0, 0x0057DD17);  // 0057DD12 call 0x0045CAD0
    }
    ua = R32(c.esp + 0x24u); ub = 0x1u;
    c.ecx = R32(c.esp + 0x1Cu);  // 0057DD1C mov ecx, [esp+0x1C]
    W32(c.ecx, 0x7D0u);  // 0057DD20 mov dword ptr [ecx], 0x7D0
    if (ua > ub) {  // 0057DD26 jbe 0x0057DD2D
        c.eax = c.ecx + 0x4u;  // 0057DD28 lea eax, [ecx+0x04]
        goto loc_0057DD45;  // 0057DD2B jmp 0x0057DD45
    }
    Push(c, 0x5u);  // 0057DD2D push 0x05
    Push(c, 0x2u);  // 0057DD2F push 0x02
    c.ecx = c.esp + 0x24u;  // 0057DD31 lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DD3A);  // 0057DD35 call 0x0045CAD0
    c.eax = R32(c.esp + 0x1Cu);  // 0057DD3A mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0057DD3E mov ecx, [esp+0x1C]
    c.eax = c.eax + 0x4u;  // 0057DD42 add eax, 0x04
loc_0057DD45:
    W32(c.eax, 0x5DCu);  // 0057DD45 mov dword ptr [eax], 0x5DC
    if (R32(c.esp + 0x24u) > 0x2u) {  // 0057DD50 jbe 0x0057DD57
        c.eax = c.ecx + 0x8u;  // 0057DD52 lea eax, [ecx+0x08]
        goto loc_0057DD6F;  // 0057DD55 jmp 0x0057DD6F
    }
    Push(c, 0x6u);  // 0057DD57 push 0x06
    Push(c, 0x3u);  // 0057DD59 push 0x03
    c.ecx = c.esp + 0x24u;  // 0057DD5B lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DD64);  // 0057DD5F call 0x0045CAD0
    c.eax = R32(c.esp + 0x1Cu);  // 0057DD64 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0057DD68 mov ecx, [esp+0x1C]
    c.eax = c.eax + 0x8u;  // 0057DD6C add eax, 0x08
loc_0057DD6F:
    W32(c.eax, 0x5DCu);  // 0057DD6F mov dword ptr [eax], 0x5DC
    if (R32(c.esp + 0x24u) > 0x3u) {  // 0057DD7A jbe 0x0057DD81
        c.eax = c.ecx + 0xCu;  // 0057DD7C lea eax, [ecx+0x0C]
        goto loc_0057DD95;  // 0057DD7F jmp 0x0057DD95
    }
    Push(c, 0x7u);  // 0057DD81 push 0x07
    Push(c, 0x4u);  // 0057DD83 push 0x04
    c.ecx = c.esp + 0x24u;  // 0057DD85 lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DD8E);  // 0057DD89 call 0x0045CAD0
    c.eax = R32(c.esp + 0x1Cu);  // 0057DD8E mov eax, [esp+0x1C]
    c.eax = c.eax + 0xCu;  // 0057DD92 add eax, 0x0C
loc_0057DD95:
    W32(c.eax, 0x7D0u);  // 0057DD95 mov dword ptr [eax], 0x7D0
    c.edi = 0u;  // 0057DD9B xor edi, edi
    c.esi = 0x1u;  // 0057DD9D mov esi, 0x01
loc_0057DDA2:
    c.eax = R32(c.esp + 0x30u);  // 0057DDA2 mov eax, [esp+0x30]
    c.ebx = c.esi - 0x1u;  // 0057DDA6 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 0057DDAB jb 0x0057DDBB
        c.edx = c.esi + 0x3u;  // 0057DDAD lea edx, [esi+0x03]
        Push(c, c.edx);  // 0057DDB0 push edx
        Push(c, c.esi);  // 0057DDB1 push esi
        c.ecx = c.esp + 0x30u;  // 0057DDB2 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x0057DDBB);  // 0057DDB6 call 0x0045CAD0
    }
    if (c.ebx < R32(c.esp + 0x24u)) {  // 0057DDBF jnb 0x0057DDC9
        c.eax = R32(c.esp + 0x1Cu);  // 0057DDC1 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0057DDC5 add eax, edi
        goto loc_0057DDDE;  // 0057DDC7 jmp 0x0057DDDE
    }
    c.ecx = c.esi + 0x3u;  // 0057DDC9 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0057DDCC push ecx
    Push(c, c.esi);  // 0057DDCD push esi
    c.ecx = c.esp + 0x24u;  // 0057DDCE lea ecx, [esp+0x24]
    CallAt(c, 0x0045CAD0, 0x0057DDD7);  // 0057DDD2 call 0x0045CAD0
    c.edx = R32(c.esp + 0x1Cu);  // 0057DDD7 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0057DDDB lea eax, [edi+edx*1]
loc_0057DDDE:
    c.eax = R32(c.eax);  // 0057DDDE mov eax, [eax]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x10u)));  // 0057DDE0 imul eax, [esp+0x10]
    c.ebp = R32(0x921E54u);  // 0057DDE5 mov ebp, [0x00921E54]
    c.ecx = R32(c.ebp + 0xB40u);  // 0057DDEB mov ecx, [ebp+0xB40]
    c.ebp = c.ebp + 0xB38u;  // 0057DDF1 add ebp, 0xB38
    c.ebx = c.eax;  // 0057DDF7 mov ebx, eax
    c.eax = c.esi - 0x1u;  // 0057DDF9 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0057DDFE jb 0x0057DE0C
        c.eax = c.esi + 0x3u;  // 0057DE00 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0057DE03 push eax
        Push(c, c.esi);  // 0057DE04 push esi
        c.ecx = c.ebp;  // 0057DE05 mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x0057DE0C);  // 0057DE07 call 0x0045CAD0
    }
    c.ecx = R32(c.esp + 0x28u);  // 0057DE0C mov ecx, [esp+0x28]
    c.edx = R32(c.edi + c.ecx * 1);  // 0057DE10 mov edx, [edi+ecx*1]
    c.eax = R32(c.ebp);  // 0057DE13 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0057DE16 add eax, edi
    c.edx = c.edx - c.ebx;  // 0057DE18 sub edx, ebx
    c.esi = c.esi + 1u;  // 0057DE1A inc esi
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 0057DE1B cvtsi2ss xmm0, edx
    W32(c.eax, c.xmm[0].u[0]);  // 0057DE1F movss [eax], xmm0
    c.ecx = 0u;  // 0057DE23 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0057DE25 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0057DE28 add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x4u)) ? 1u : 0u);  // 0057DE2E setl cl
    c.eax = c.ecx;  // 0057DE31 mov eax, ecx
    if (c.eax != 0) goto loc_0057DDA2;  // 0057DE35 jnz 0x0057DDA2
    c.eax = R32(c.esp + 0x14u);  // 0057DE3B mov eax, [esp+0x14]
    c.edx = R32(0x921E54u);  // 0057DE3F mov edx, [0x00921E54]
    c.esi = c.eax;  // 0057DE45 mov esi, eax
    c.eax = c.eax + c.eax * 4;  // 0057DE47 lea eax, [eax+eax*4]
    c.eax = c.eax << 2u;  // 0057DE4A shl eax, 0x02
    c.ecx = c.eax + 0x50u;  // 0057DE4D lea ecx, [eax+0x50]
    W32(c.edx + 0xD1Cu, c.ecx);  // 0057DE50 mov [edx+0xD1C], ecx
    c.edx = R32(0x921E54u);  // 0057DE56 mov edx, [0x00921E54]
    c.ecx = c.eax + 0x64u;  // 0057DE5C lea ecx, [eax+0x64]
    W32(c.edx + 0xD9Cu, c.ecx);  // 0057DE5F mov [edx+0xD9C], ecx
    c.edx = R32(0x921E54u);  // 0057DE65 mov edx, [0x00921E54]
    c.ecx = c.eax + 0x78u;  // 0057DE6B lea ecx, [eax+0x78]
    W32(c.edx + 0xA48u, c.ecx);  // 0057DE6E mov [edx+0xA48], ecx
    c.ecx = R32(0x921E54u);  // 0057DE74 mov ecx, [0x00921E54]
    c.edx = 0x1F4u;  // 0057DE7A mov edx, 0x1F4
    W32(c.ecx + 0xCCCu, c.edx);  // 0057DE7F mov [ecx+0xCCC], edx
    c.edi = R32(0x921E54u);  // 0057DE85 mov edi, [0x00921E54]
    c.ecx = c.eax + 0x78u;  // 0057DE8B lea ecx, [eax+0x78]
    W32(c.edi + 0xA84u, c.ecx);  // 0057DE8E mov [edi+0xA84], ecx
    c.ecx = R32(0x921E54u);  // 0057DE94 mov ecx, [0x00921E54]
    c.eax = c.eax + 0xB4u;  // 0057DE9A add eax, 0xB4
    W32(c.ecx + 0x8A0u, c.eax);  // 0057DE9F mov [ecx+0x8A0], eax
    c.eax = R32(0x921E54u);  // 0057DEA5 mov eax, [0x00921E54]
    W32(c.eax + 0xB84u, c.edx);  // 0057DEAA mov [eax+0xB84], edx
    c.eax = R32(c.esp + 0x18u);  // 0057DEB0 mov eax, [esp+0x18]
    if (c.eax != 0) {  // 0057DEB6 jz 0x0057DEBD
        c.esi = 0x1u;  // 0057DEB8 mov esi, 0x01
    }
    c.edi = R32(0x921E54u);  // 0057DEBD mov edi, [0x00921E54]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x7D0u));  // 0057DEC3 imul esi, esi, 0x7D0
    c.eax = R32(c.edi + 0xBC8u);  // 0057DEC9 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057DECF add edi, 0xBC0
    if (int32_t(c.eax) == 0) {  // 0057DED7 jnbe 0x0057DEE4
        Push(c, 0x4u);  // 0057DED9 push 0x04
        Push(c, 0x1u);  // 0057DEDB push 0x01
        c.ecx = c.edi;  // 0057DEDD mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057DEE4);  // 0057DEDF call 0x0045CAD0
    }
    c.edi = R32(c.edi);  // 0057DEE4 mov edi, [edi]
    c.ecx = 0x32C9u;  // 0057DEE6 mov ecx, 0x32C9
    c.ecx = c.ecx - c.esi;  // 0057DEEB sub ecx, esi
    W32(c.edi, c.ecx);  // 0057DEED mov [edi], ecx
    c.edi = R32(0x921E54u);  // 0057DEEF mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057DEF5 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057DEFB add edi, 0xBC0
    if (c.eax <= 0x1u) {  // 0057DF04 jnbe 0x0057DF11
        Push(c, 0x5u);  // 0057DF06 push 0x05
        Push(c, 0x2u);  // 0057DF08 push 0x02
        c.ecx = c.edi;  // 0057DF0A mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057DF11);  // 0057DF0C call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057DF11 mov eax, [edi]
    c.eax = c.eax + 0x4u;  // 0057DF13 add eax, 0x04
    c.edx = 0x32C9u;  // 0057DF16 mov edx, 0x32C9
    c.edx = c.edx - c.esi;  // 0057DF1B sub edx, esi
    W32(c.eax, c.edx);  // 0057DF1D mov [eax], edx
    c.edi = R32(0x921E54u);  // 0057DF1F mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057DF25 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057DF2B add edi, 0xBC0
    if (c.eax <= 0x2u) {  // 0057DF34 jnbe 0x0057DF41
        Push(c, 0x6u);  // 0057DF36 push 0x06
        Push(c, 0x3u);  // 0057DF38 push 0x03
        c.ecx = c.edi;  // 0057DF3A mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057DF41);  // 0057DF3C call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057DF41 mov eax, [edi]
    c.eax = c.eax + 0x8u;  // 0057DF43 add eax, 0x08
    c.ecx = 0x61A9u;  // 0057DF46 mov ecx, 0x61A9
    c.ecx = c.ecx - c.esi;  // 0057DF4B sub ecx, esi
    W32(c.eax, c.ecx);  // 0057DF4D mov [eax], ecx
    c.edi = R32(0x921E54u);  // 0057DF4F mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057DF55 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057DF5B add edi, 0xBC0
    if (c.eax <= 0x3u) {  // 0057DF64 jnbe 0x0057DF71
        Push(c, 0x7u);  // 0057DF66 push 0x07
        Push(c, 0x4u);  // 0057DF68 push 0x04
        c.ecx = c.edi;  // 0057DF6A mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057DF71);  // 0057DF6C call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057DF71 mov eax, [edi]
    c.eax = c.eax + 0xCu;  // 0057DF73 add eax, 0x0C
    c.edx = 0x61A9u;  // 0057DF76 mov edx, 0x61A9
    c.edx = c.edx - c.esi;  // 0057DF7B sub edx, esi
    W32(c.eax, c.edx);  // 0057DF7D mov [eax], edx
    c.edi = R32(0x921E54u);  // 0057DF7F mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057DF85 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057DF8B add edi, 0xBC0
    if (c.eax <= 0x4u) {  // 0057DF94 jnbe 0x0057DFA1
        Push(c, 0x8u);  // 0057DF96 push 0x08
        Push(c, 0x5u);  // 0057DF98 push 0x05
        c.ecx = c.edi;  // 0057DF9A mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057DFA1);  // 0057DF9C call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057DFA1 mov eax, [edi]
    c.eax = c.eax + 0x10u;  // 0057DFA3 add eax, 0x10
    c.ecx = 0x32C9u;  // 0057DFA6 mov ecx, 0x32C9
    c.ecx = c.ecx - c.esi;  // 0057DFAB sub ecx, esi
    W32(c.eax, c.ecx);  // 0057DFAD mov [eax], ecx
    c.edi = R32(0x921E54u);  // 0057DFAF mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057DFB5 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057DFBB add edi, 0xBC0
    if (c.eax <= 0x5u) {  // 0057DFC4 jnbe 0x0057DFD1
        Push(c, 0x9u);  // 0057DFC6 push 0x09
        Push(c, 0x6u);  // 0057DFC8 push 0x06
        c.ecx = c.edi;  // 0057DFCA mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057DFD1);  // 0057DFCC call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057DFD1 mov eax, [edi]
    c.eax = c.eax + 0x14u;  // 0057DFD3 add eax, 0x14
    c.edx = 0x32C9u;  // 0057DFD6 mov edx, 0x32C9
    c.edx = c.edx - c.esi;  // 0057DFDB sub edx, esi
    W32(c.eax, c.edx);  // 0057DFDD mov [eax], edx
    c.edi = R32(0x921E54u);  // 0057DFDF mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057DFE5 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057DFEB add edi, 0xBC0
    if (c.eax <= 0x6u) {  // 0057DFF4 jnbe 0x0057E001
        Push(c, 0xAu);  // 0057DFF6 push 0x0A
        Push(c, 0x7u);  // 0057DFF8 push 0x07
        c.ecx = c.edi;  // 0057DFFA mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057E001);  // 0057DFFC call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057E001 mov eax, [edi]
    c.eax = c.eax + 0x18u;  // 0057E003 add eax, 0x18
    c.ecx = 0x2329u;  // 0057E006 mov ecx, 0x2329
    c.ecx = c.ecx - c.esi;  // 0057E00B sub ecx, esi
    W32(c.eax, c.ecx);  // 0057E00D mov [eax], ecx
    c.edi = R32(0x921E54u);  // 0057E00F mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057E015 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057E01B add edi, 0xBC0
    if (c.eax <= 0x7u) {  // 0057E024 jnbe 0x0057E031
        Push(c, 0xBu);  // 0057E026 push 0x0B
        Push(c, 0x8u);  // 0057E028 push 0x08
        c.ecx = c.edi;  // 0057E02A mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057E031);  // 0057E02C call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057E031 mov eax, [edi]
    c.eax = c.eax + 0x1Cu;  // 0057E033 add eax, 0x1C
    c.edx = 0x2329u;  // 0057E036 mov edx, 0x2329
    c.edx = c.edx - c.esi;  // 0057E03B sub edx, esi
    W32(c.eax, c.edx);  // 0057E03D mov [eax], edx
    c.edi = R32(0x921E54u);  // 0057E03F mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057E045 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057E04B add edi, 0xBC0
    if (c.eax <= 0x8u) {  // 0057E054 jnbe 0x0057E061
        Push(c, 0xCu);  // 0057E056 push 0x0C
        Push(c, 0x9u);  // 0057E058 push 0x09
        c.ecx = c.edi;  // 0057E05A mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057E061);  // 0057E05C call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057E061 mov eax, [edi]
    c.eax = c.eax + 0x20u;  // 0057E063 add eax, 0x20
    c.ecx = 0x2AF9u;  // 0057E066 mov ecx, 0x2AF9
    c.ecx = c.ecx - c.esi;  // 0057E06B sub ecx, esi
    W32(c.eax, c.ecx);  // 0057E06D mov [eax], ecx
    c.edi = R32(0x921E54u);  // 0057E06F mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xBC8u);  // 0057E075 mov eax, [edi+0xBC8]
    c.edi = c.edi + 0xBC0u;  // 0057E07B add edi, 0xBC0
    if (c.eax <= 0x9u) {  // 0057E084 jnbe 0x0057E091
        Push(c, 0xDu);  // 0057E086 push 0x0D
        Push(c, 0xAu);  // 0057E088 push 0x0A
        c.ecx = c.edi;  // 0057E08A mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057E091);  // 0057E08C call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057E091 mov eax, [edi]
    c.eax = c.eax + 0x24u;  // 0057E093 add eax, 0x24
    c.edx = 0x2AF9u;  // 0057E096 mov edx, 0x2AF9
    c.edx = c.edx - c.esi;  // 0057E09B sub edx, esi
    W32(c.eax, c.edx);  // 0057E09D mov [eax], edx
    c.eax = R32(0x921E54u);  // 0057E09F mov eax, [0x00921E54]
    c.ecx = 0x2u;  // 0057E0A4 mov ecx, 0x02
    W32(c.eax + 0x9F8u, c.ecx);  // 0057E0A9 mov [eax+0x9F8], ecx
    c.edx = R32(0x921E54u);  // 0057E0AF mov edx, [0x00921E54]
    W32(c.edx + 0x85Cu, 0x5u);  // 0057E0B5 mov dword ptr [edx+0x85C], 0x05
    c.eax = R32(0x921E54u);  // 0057E0BF mov eax, [0x00921E54]
    W32(c.eax + 0xCA0u, 0xC350u);  // 0057E0C4 mov dword ptr [eax+0xCA0], 0xC350
    c.edx = R32(0x921E54u);  // 0057E0CE mov edx, [0x00921E54]
    c.eax = 0u;  // 0057E0D4 xor eax, eax
    W32(c.edx + 0xAB0u, c.eax);  // 0057E0D6 mov [edx+0xAB0], eax
    c.edx = R32(0x921E54u);  // 0057E0DC mov edx, [0x00921E54]
    W32(c.edx + 0x870u, 0x32u);  // 0057E0E2 mov dword ptr [edx+0x870], 0x32
    c.edx = R32(0x921E54u);  // 0057E0EC mov edx, [0x00921E54]
    W32(c.edx + 0x8DCu, c.eax);  // 0057E0F2 mov [edx+0x8DC], eax
    c.edx = R32(0x921E54u);  // 0057E0F8 mov edx, [0x00921E54]
    W32(c.edx + 0xDD4u, c.eax);  // 0057E0FE mov [edx+0xDD4], eax
    c.edx = R32(0x921E54u);  // 0057E104 mov edx, [0x00921E54]
    W32(c.edx + 0xC6Cu, 0xFFFFFD12u);  // 0057E10A mov dword ptr [edx+0xC6C], 0xFFFFFD12
    c.edx = R32(0x921E54u);  // 0057E114 mov edx, [0x00921E54]
    W32(c.edx + 0x8FCu, 0xCu);  // 0057E11A mov dword ptr [edx+0x8FC], 0x0C
    c.edx = R32(0x921E54u);  // 0057E124 mov edx, [0x00921E54]
    W32(c.edx + 0xD3Cu, c.eax);  // 0057E12A mov [edx+0xD3C], eax
    c.edx = R32(0x921E54u);  // 0057E130 mov edx, [0x00921E54]
    W32(c.edx + 0x9C8u, c.eax);  // 0057E136 mov [edx+0x9C8], eax
    c.edx = R32(0x921E54u);  // 0057E13C mov edx, [0x00921E54]
    W32(c.edx + 0xA78u, 0x6Eu);  // 0057E142 mov dword ptr [edx+0xA78], 0x6E
    c.edx = R32(0x921E54u);  // 0057E14C mov edx, [0x00921E54]
    W32(c.edx + 0xA24u, 0x8Cu);  // 0057E152 mov dword ptr [edx+0xA24], 0x8C
    c.edx = R32(0x921E54u);  // 0057E15C mov edx, [0x00921E54]
    W32(c.edx + 0xD4Cu, 0xB4u);  // 0057E162 mov dword ptr [edx+0xD4C], 0xB4
    c.edx = R32(0x921E54u);  // 0057E16C mov edx, [0x00921E54]
    W32(c.edx + 0x994u, 0xFAu);  // 0057E172 mov dword ptr [edx+0x994], 0xFA
    c.edx = R32(0x921E54u);  // 0057E17C mov edx, [0x00921E54]
    W32(c.edx + 0xC24u, 0x12Cu);  // 0057E182 mov dword ptr [edx+0xC24], 0x12C
    c.edx = R32(0x921E54u);  // 0057E18C mov edx, [0x00921E54]
    W32(c.edx + 0xA88u, 0x15Eu);  // 0057E192 mov dword ptr [edx+0xA88], 0x15E
    c.edx = R32(0x921E54u);  // 0057E19C mov edx, [0x00921E54]
    W32(c.edx + 0x884u, 0x1u);  // 0057E1A2 mov dword ptr [edx+0x884], 0x01
    c.edx = R32(0x921E54u);  // 0057E1AC mov edx, [0x00921E54]
    W32(c.edx + 0xA68u, c.ecx);  // 0057E1B2 mov [edx+0xA68], ecx
    c.ecx = R32(0x921E54u);  // 0057E1B8 mov ecx, [0x00921E54]
    W32(c.ecx + 0xDA0u, 0x4u);  // 0057E1BE mov dword ptr [ecx+0xDA0], 0x04
    c.edx = R32(0x921E54u);  // 0057E1C8 mov edx, [0x00921E54]
    W32(c.edx + 0x8E0u, c.eax);  // 0057E1CE mov [edx+0x8E0], eax
    c.ecx = R32(0x921E54u);  // 0057E1D4 mov ecx, [0x00921E54]
    W32(c.ecx + 0x98Cu, c.eax);  // 0057E1DA mov [ecx+0x98C], eax
    c.edx = R32(0x921E54u);  // 0057E1E0 mov edx, [0x00921E54]
    W8(c.edx + 0xA28u, uint8_t((c.eax & 0xFF)));  // 0057E1E6 mov byte ptr [edx+0xA28], al
    c.esi = R32(0x921E54u);  // 0057E1EC mov esi, [0x00921E54]
    c.ecx = R32(c.esi + 0xB9Cu);  // 0057E1F2 mov ecx, [esi+0xB9C]
    c.esi = c.esi + 0xB94u;  // 0057E1F8 add esi, 0xB94
    ua = c.ecx; ub = c.eax;
    c.ebx = 0x4u;  // 0057E200 mov ebx, 0x04
    if (ua <= ub) {  // 0057E205 jnbe 0x0057E211
        Push(c, c.ebx);  // 0057E207 push ebx
        Push(c, 0x1u);  // 0057E208 push 0x01
        c.ecx = c.esi;  // 0057E20A mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0057E211);  // 0057E20C call 0x0045C2E0
    }
    c.esi = R32(c.esi);  // 0057E211 mov esi, [esi]
    Push(c, 0x805F0Cu);  // 0057E213 push 0x805F0C
    c.ecx = c.esi;  // 0057E218 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x0057E21F);  // 0057E21A call 0x0011DD20
    c.esi = R32(0x921E54u);  // 0057E21F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB9Cu);  // 0057E225 mov eax, [esi+0xB9C]
    c.esi = c.esi + 0xB94u;  // 0057E22B add esi, 0xB94
    ua = c.eax; ub = 0x1u;
    c.edi = 0x2u;  // 0057E234 mov edi, 0x02
    if (ua <= ub) {  // 0057E239 jnbe 0x0057E245
        Push(c, 0x5u);  // 0057E23B push 0x05
        Push(c, c.edi);  // 0057E23D push edi
        c.ecx = c.esi;  // 0057E23E mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0057E245);  // 0057E240 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0057E245 mov ecx, [esi]
    c.ecx = c.ecx + c.ebx;  // 0057E247 add ecx, ebx
    Push(c, 0x805F00u);  // 0057E249 push 0x805F00
    CallAt(c, 0x0011DD20, 0x0057E253);  // 0057E24E call 0x0011DD20
    c.esi = R32(0x921E54u);  // 0057E253 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB9Cu);  // 0057E259 mov eax, [esi+0xB9C]
    c.esi = c.esi + 0xB94u;  // 0057E25F add esi, 0xB94
    ua = c.eax; ub = c.edi;
    c.ebp = 0x3u;  // 0057E267 mov ebp, 0x03
    if (ua <= ub) {  // 0057E26C jnbe 0x0057E278
        Push(c, 0x6u);  // 0057E26E push 0x06
        Push(c, c.ebp);  // 0057E270 push ebp
        c.ecx = c.esi;  // 0057E271 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0057E278);  // 0057E273 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0057E278 mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 0057E27A add ecx, 0x08
    Push(c, 0x805EE8u);  // 0057E27D push 0x805EE8
    CallAt(c, 0x0011DD20, 0x0057E287);  // 0057E282 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 0057E287 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB9Cu);  // 0057E28D mov eax, [esi+0xB9C]
    c.esi = c.esi + 0xB94u;  // 0057E293 add esi, 0xB94
    if (c.eax <= c.ebp) {  // 0057E29B jnbe 0x0057E2A7
        Push(c, 0x7u);  // 0057E29D push 0x07
        Push(c, c.ebx);  // 0057E29F push ebx
        c.ecx = c.esi;  // 0057E2A0 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0057E2A7);  // 0057E2A2 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0057E2A7 mov ecx, [esi]
    c.ecx = c.ecx + 0xCu;  // 0057E2A9 add ecx, 0x0C
    Push(c, 0x82DFEBu);  // 0057E2AC push 0x82DFEB
    CallAt(c, 0x0011DD20, 0x0057E2B6);  // 0057E2B1 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 0057E2B6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB9Cu);  // 0057E2BC mov eax, [esi+0xB9C]
    c.esi = c.esi + 0xB94u;  // 0057E2C2 add esi, 0xB94
    if (c.eax <= c.ebx) {  // 0057E2CA jnbe 0x0057E2D7
        Push(c, 0x8u);  // 0057E2CC push 0x08
        Push(c, 0x5u);  // 0057E2CE push 0x05
        c.ecx = c.esi;  // 0057E2D0 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0057E2D7);  // 0057E2D2 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0057E2D7 mov ecx, [esi]
    c.ecx = c.ecx + 0x10u;  // 0057E2D9 add ecx, 0x10
    Push(c, 0x805ED4u);  // 0057E2DC push 0x805ED4
    CallAt(c, 0x0011DD20, 0x0057E2E6);  // 0057E2E1 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 0057E2E6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB9Cu);  // 0057E2EC mov eax, [esi+0xB9C]
    c.esi = c.esi + 0xB94u;  // 0057E2F2 add esi, 0xB94
    if (c.eax <= 0x5u) {  // 0057E2FB jnbe 0x0057E308
        Push(c, 0x9u);  // 0057E2FD push 0x09
        Push(c, 0x6u);  // 0057E2FF push 0x06
        c.ecx = c.esi;  // 0057E301 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0057E308);  // 0057E303 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0057E308 mov ecx, [esi]
    c.ecx = c.ecx + 0x14u;  // 0057E30A add ecx, 0x14
    Push(c, 0x805EC4u);  // 0057E30D push 0x805EC4
    CallAt(c, 0x0011DD20, 0x0057E317);  // 0057E312 call 0x0011DD20
    c.eax = R32(0x921E68u);  // 0057E317 mov eax, [0x00921E68]
    c.esi = 0u;  // 0057E31C xor esi, esi
    Push(c, c.esi);  // 0057E31E push esi
    Push(c, c.eax);  // 0057E31F push eax
    CallAt(c, R32(0x922828u), 0x0057E326);  // 0057E320 call [0x00922828]
    c.ecx = R32(0x921E68u);  // 0057E326 mov ecx, [0x00921E68]
    Push(c, c.esi);  // 0057E32C push esi
    Push(c, c.ecx);  // 0057E32D push ecx
    CallAt(c, R32(0x92282Cu), 0x0057E334);  // 0057E32E call [0x0092282C]
    c.edx = R32(0x921E68u);  // 0057E334 mov edx, [0x00921E68]
    Push(c, c.esi);  // 0057E33A push esi
    Push(c, c.edx);  // 0057E33B push edx
    CallAt(c, R32(0x922830u), 0x0057E342);  // 0057E33C call [0x00922830]
    c.eax = R32(0x921E54u);  // 0057E342 mov eax, [0x00921E54]
    W32(c.eax + 0x990u, c.esi);  // 0057E347 mov [eax+0x990], esi
    c.ecx = R32(0x921E54u);  // 0057E34D mov ecx, [0x00921E54]
    W32(c.ecx + 0xA1Cu, 0x6u);  // 0057E353 mov dword ptr [ecx+0xA1C], 0x06
    c.edx = R32(0x921E54u);  // 0057E35D mov edx, [0x00921E54]
    W32(c.edx + 0xB8Cu, c.esi);  // 0057E363 mov [edx+0xB8C], esi
    c.eax = R32(0x921E54u);  // 0057E369 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x4u);  // 0057E36E mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 0057E371 push ecx
    CallAt(c, 0x0011DB20, 0x0057E377);  // 0057E372 call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 0057E377 add esp, 0x1C
    if (c.eax == c.esi) {  // 0057E37C jnz 0x0057E383
        c.eax = 0x922E94u;  // 0057E37E mov eax, 0x922E94
    }
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0057E383 mov byte ptr [esp+0x18], 0x00
    c.edx = R32(c.esp + 0x18u);  // 0057E388 mov edx, [esp+0x18]
    Push(c, c.edx);  // 0057E38C push edx
    Push(c, 0xCAA8A9A7u);  // 0057E38D push 0xCAA8A9A7
    c.ecx = c.eax;  // 0057E392 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x0057E399);  // 0057E394 call 0x0011EA10
    c.eax = R32(0x921E68u);  // 0057E399 mov eax, [0x00921E68]
    Push(c, c.eax);  // 0057E39E push eax
    CallAt(c, 0x0011DB20, 0x0057E3A4);  // 0057E39F call 0x0011DB20
    c.esi = c.eax;  // 0057E3A4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0057E3A6 add esp, 0x04
    if (c.esi == 0) {  // 0057E3AB jnz 0x0057E3B2
        c.esi = 0x922E94u;  // 0057E3AD mov esi, 0x922E94
    }
    Push(c, 0xE61FE49Bu);  // 0057E3B2 push 0xE61FE49B
    c.ecx = c.esi;  // 0057E3B7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057E3BE);  // 0057E3B9 call 0x0011DB70
    if (c.eax == 0) {  // 0057E3C0 jnz 0x0057E3DD
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0057E3C2 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.ecx & 0xFF)));  // 0057E3C8 mov byte ptr [esp+0x18], cl
        c.edx = R32(c.esp + 0x18u);  // 0057E3CC mov edx, [esp+0x18]
        Push(c, c.edx);  // 0057E3D0 push edx
        Push(c, 0xE61FE49Bu);  // 0057E3D1 push 0xE61FE49B
        c.ecx = c.esi;  // 0057E3D6 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057E3DD);  // 0057E3D8 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0057E3DD mov byte ptr [eax], 0x00
    c.eax = R32(0x921E54u);  // 0057E3E0 mov eax, [0x00921E54]
    W8(c.eax + 0xDC0u, uint8_t(0x0u));  // 0057E3E5 mov byte ptr [eax+0xDC0], 0x00
    c.esi = R32(0x921E54u);  // 0057E3EC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E3F2 mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E3F8 add esi, 0x9E8
    if (int32_t(c.eax) == 0) {  // 0057E400 jnbe 0x0057E40C
        Push(c, c.ebx);  // 0057E402 push ebx
        Push(c, 0x1u);  // 0057E403 push 0x01
        c.ecx = c.esi;  // 0057E405 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E40C);  // 0057E407 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 0057E40C mov esi, [esi]
    LoadSS(c, 0, R32(0x83ECE8u));  // 0057E40E movss xmm0, dword ptr [0x0083ECE8]
    W32(c.esi, c.xmm[0].u[0]);  // 0057E416 movss [esi], xmm0
    c.esi = R32(0x921E54u);  // 0057E41A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E420 mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E426 add esi, 0x9E8
    if (c.eax <= 0x1u) {  // 0057E42F jnbe 0x0057E43B
        Push(c, 0x5u);  // 0057E431 push 0x05
        Push(c, c.edi);  // 0057E433 push edi
        c.ecx = c.esi;  // 0057E434 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E43B);  // 0057E436 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E43B mov eax, [esi]
    LoadSS(c, 0, R32(0x83ECD0u));  // 0057E43D movss xmm0, dword ptr [0x0083ECD0]
    c.eax = c.eax + c.ebx;  // 0057E445 add eax, ebx
    W32(c.eax, c.xmm[0].u[0]);  // 0057E447 movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E44B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E451 mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E457 add esi, 0x9E8
    if (c.eax <= c.edi) {  // 0057E45F jnbe 0x0057E46B
        Push(c, 0x6u);  // 0057E461 push 0x06
        Push(c, c.ebp);  // 0057E463 push ebp
        c.ecx = c.esi;  // 0057E464 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E46B);  // 0057E466 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E46B mov eax, [esi]
    LoadSS(c, 0, R32(0x805EC0u));  // 0057E46D movss xmm0, dword ptr [0x00805EC0]
    c.eax = c.eax + 0x8u;  // 0057E475 add eax, 0x08
    W32(c.eax, c.xmm[0].u[0]);  // 0057E478 movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E47C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E482 mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E488 add esi, 0x9E8
    if (c.eax <= c.ebp) {  // 0057E490 jnbe 0x0057E49C
        Push(c, 0x7u);  // 0057E492 push 0x07
        Push(c, c.ebx);  // 0057E494 push ebx
        c.ecx = c.esi;  // 0057E495 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E49C);  // 0057E497 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E49C mov eax, [esi]
    LoadSS(c, 0, R32(0x7F8190u));  // 0057E49E movss xmm0, dword ptr [0x007F8190]
    c.eax = c.eax + 0xCu;  // 0057E4A6 add eax, 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 0057E4A9 movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E4AD mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E4B3 mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E4B9 add esi, 0x9E8
    if (c.eax <= c.ebx) {  // 0057E4C1 jnbe 0x0057E4CE
        Push(c, 0x8u);  // 0057E4C3 push 0x08
        Push(c, 0x5u);  // 0057E4C5 push 0x05
        c.ecx = c.esi;  // 0057E4C7 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E4CE);  // 0057E4C9 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E4CE mov eax, [esi]
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0057E4D0 movss xmm0, dword ptr [0x0083EC9C]
    c.eax = c.eax + 0x10u;  // 0057E4D8 add eax, 0x10
    W32(c.eax, c.xmm[0].u[0]);  // 0057E4DB movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E4DF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E4E5 mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E4EB add esi, 0x9E8
    if (c.eax <= 0x5u) {  // 0057E4F4 jnbe 0x0057E501
        Push(c, 0x9u);  // 0057E4F6 push 0x09
        Push(c, 0x6u);  // 0057E4F8 push 0x06
        c.ecx = c.esi;  // 0057E4FA mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E501);  // 0057E4FC call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E501 mov eax, [esi]
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0057E503 movss xmm0, dword ptr [0x0083EC9C]
    c.eax = c.eax + 0x14u;  // 0057E50B add eax, 0x14
    W32(c.eax, c.xmm[0].u[0]);  // 0057E50E movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E512 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E518 mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E51E add esi, 0x9E8
    if (c.eax <= 0x6u) {  // 0057E527 jnbe 0x0057E534
        Push(c, 0xAu);  // 0057E529 push 0x0A
        Push(c, 0x7u);  // 0057E52B push 0x07
        c.ecx = c.esi;  // 0057E52D mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E534);  // 0057E52F call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E534 mov eax, [esi]
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0057E536 movss xmm0, dword ptr [0x0083EC9C]
    c.eax = c.eax + 0x18u;  // 0057E53E add eax, 0x18
    W32(c.eax, c.xmm[0].u[0]);  // 0057E541 movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E545 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E54B mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E551 add esi, 0x9E8
    if (c.eax <= 0x7u) {  // 0057E55A jnbe 0x0057E567
        Push(c, 0xBu);  // 0057E55C push 0x0B
        Push(c, 0x8u);  // 0057E55E push 0x08
        c.ecx = c.esi;  // 0057E560 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E567);  // 0057E562 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E567 mov eax, [esi]
    LoadSS(c, 0, R32(0x7BD0C8u));  // 0057E569 movss xmm0, dword ptr [0x007BD0C8]
    c.eax = c.eax + 0x1Cu;  // 0057E571 add eax, 0x1C
    W32(c.eax, c.xmm[0].u[0]);  // 0057E574 movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E578 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E57E mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E584 add esi, 0x9E8
    if (c.eax <= 0x8u) {  // 0057E58D jnbe 0x0057E59A
        Push(c, 0xCu);  // 0057E58F push 0x0C
        Push(c, 0x9u);  // 0057E591 push 0x09
        c.ecx = c.esi;  // 0057E593 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E59A);  // 0057E595 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E59A mov eax, [esi]
    LoadSS(c, 0, R32(0x805EBCu));  // 0057E59C movss xmm0, dword ptr [0x00805EBC]
    c.eax = c.eax + 0x20u;  // 0057E5A4 add eax, 0x20
    W32(c.eax, c.xmm[0].u[0]);  // 0057E5A7 movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E5AB mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x9F0u);  // 0057E5B1 mov eax, [esi+0x9F0]
    c.esi = c.esi + 0x9E8u;  // 0057E5B7 add esi, 0x9E8
    if (c.eax <= 0x9u) {  // 0057E5C0 jnbe 0x0057E5CD
        Push(c, 0xDu);  // 0057E5C2 push 0x0D
        Push(c, 0xAu);  // 0057E5C4 push 0x0A
        c.ecx = c.esi;  // 0057E5C6 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E5CD);  // 0057E5C8 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E5CD mov eax, [esi]
    LoadSS(c, 0, R32(0x805EB8u));  // 0057E5CF movss xmm0, dword ptr [0x00805EB8]
    c.eax = c.eax + 0x24u;  // 0057E5D7 add eax, 0x24
    W32(c.eax, c.xmm[0].u[0]);  // 0057E5DA movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E5DE mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xCF4u);  // 0057E5E4 mov eax, [esi+0xCF4]
    c.esi = c.esi + 0xCECu;  // 0057E5EA add esi, 0xCEC
    if (int32_t(c.eax) == 0) {  // 0057E5F2 jnbe 0x0057E5FE
        Push(c, c.ebx);  // 0057E5F4 push ebx
        Push(c, 0x1u);  // 0057E5F5 push 0x01
        c.ecx = c.esi;  // 0057E5F7 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E5FE);  // 0057E5F9 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 0057E5FE mov esi, [esi]
    LoadSS(c, 0, R32(0x805EB4u));  // 0057E600 movss xmm0, dword ptr [0x00805EB4]
    W32(c.esi, c.xmm[0].u[0]);  // 0057E608 movss [esi], xmm0
    c.esi = R32(0x921E54u);  // 0057E60C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xCF4u);  // 0057E612 mov eax, [esi+0xCF4]
    c.esi = c.esi + 0xCECu;  // 0057E618 add esi, 0xCEC
    if (c.eax <= 0x1u) {  // 0057E621 jnbe 0x0057E62D
        Push(c, 0x5u);  // 0057E623 push 0x05
        Push(c, c.edi);  // 0057E625 push edi
        c.ecx = c.esi;  // 0057E626 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E62D);  // 0057E628 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E62D mov eax, [esi]
    LoadSS(c, 0, R32(0x805EB0u));  // 0057E62F movss xmm0, dword ptr [0x00805EB0]
    c.eax = c.eax + c.ebx;  // 0057E637 add eax, ebx
    W32(c.eax, c.xmm[0].u[0]);  // 0057E639 movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E63D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xCF4u);  // 0057E643 mov eax, [esi+0xCF4]
    c.esi = c.esi + 0xCECu;  // 0057E649 add esi, 0xCEC
    if (c.eax <= c.edi) {  // 0057E651 jnbe 0x0057E65D
        Push(c, 0x6u);  // 0057E653 push 0x06
        Push(c, c.ebp);  // 0057E655 push ebp
        c.ecx = c.esi;  // 0057E656 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E65D);  // 0057E658 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E65D mov eax, [esi]
    LoadSS(c, 0, R32(0x7E43E8u));  // 0057E65F movss xmm0, dword ptr [0x007E43E8]
    c.eax = c.eax + 0x8u;  // 0057E667 add eax, 0x08
    W32(c.eax, c.xmm[0].u[0]);  // 0057E66A movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0057E66E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xCF4u);  // 0057E674 mov eax, [esi+0xCF4]
    c.esi = c.esi + 0xCECu;  // 0057E67A add esi, 0xCEC
    if (c.eax <= c.ebp) {  // 0057E682 jnbe 0x0057E68E
        Push(c, 0x7u);  // 0057E684 push 0x07
        Push(c, c.ebx);  // 0057E686 push ebx
        c.ecx = c.esi;  // 0057E687 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E68E);  // 0057E689 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E68E mov eax, [esi]
    LoadSS(c, 0, R32(0x805EACu));  // 0057E690 movss xmm0, dword ptr [0x00805EAC]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0057E698 movss [eax+0x0C], xmm0
    c.ecx = R32(0x921E54u);  // 0057E69D mov ecx, [0x00921E54]
    W8(c.ecx + 0x8F8u, uint8_t(0x0u));  // 0057E6A3 mov byte ptr [ecx+0x8F8], 0x00
    c.edx = R32(0x921E54u);  // 0057E6AA mov edx, [0x00921E54]
    c.eax = c.eax + 0xCu;  // 0057E6B0 add eax, 0x0C
    W32(c.edx + 0xC08u, 0xFFFE7960u);  // 0057E6B3 mov dword ptr [edx+0xC08], 0xFFFE7960
    c.eax = R32(0x921E54u);  // 0057E6BD mov eax, [0x00921E54]
    W32(c.eax + 0xCD0u, 0xFFFF63C0u);  // 0057E6C2 mov dword ptr [eax+0xCD0], 0xFFFF63C0
    c.ecx = R32(0x921E54u);  // 0057E6CC mov ecx, [0x00921E54]
    W8(c.ecx + 0xB90u, uint8_t(0x0u));  // 0057E6D2 mov byte ptr [ecx+0xB90], 0x00
    c.edx = R32(0x921E54u);  // 0057E6D9 mov edx, [0x00921E54]
    W32(c.edx + 0xB24u, c.edi);  // 0057E6DF mov [edx+0xB24], edi
    c.eax = R32(0x921E54u);  // 0057E6E5 mov eax, [0x00921E54]
    W8(c.eax + 0xBBCu, uint8_t(0x0u));  // 0057E6EA mov byte ptr [eax+0xBBC], 0x00
    c.ecx = R32(0x921E54u);  // 0057E6F1 mov ecx, [0x00921E54]
    W8(c.ecx + 0x8A4u, uint8_t(0x0u));  // 0057E6F7 mov byte ptr [ecx+0x8A4], 0x00
    c.esi = R32(0x921E54u);  // 0057E6FE mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E704 mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E70A add esi, 0xA08
    if (c.eax <= 0x1u) {  // 0057E713 jnbe 0x0057E71F
        Push(c, 0x5u);  // 0057E715 push 0x05
        Push(c, c.edi);  // 0057E717 push edi
        c.ecx = c.esi;  // 0057E718 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E71F);  // 0057E71A call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 0057E71F mov esi, [esi]
    c.esi = c.esi + c.ebx;  // 0057E721 add esi, ebx
    W32(c.esi, 0x546u);  // 0057E723 mov dword ptr [esi], 0x546
    c.esi = R32(0x921E54u);  // 0057E729 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E72F mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E735 add esi, 0xA08
    if (c.eax <= c.edi) {  // 0057E73D jnbe 0x0057E749
        Push(c, 0x6u);  // 0057E73F push 0x06
        Push(c, c.ebp);  // 0057E741 push ebp
        c.ecx = c.esi;  // 0057E742 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E749);  // 0057E744 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E749 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 0057E74B add eax, 0x08
    W32(c.eax, 0xAA0u);  // 0057E74E mov dword ptr [eax], 0xAA0
    c.esi = R32(0x921E54u);  // 0057E754 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E75A mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E760 add esi, 0xA08
    if (c.eax <= c.ebp) {  // 0057E768 jnbe 0x0057E774
        Push(c, 0x7u);  // 0057E76A push 0x07
        Push(c, c.ebx);  // 0057E76C push ebx
        c.ecx = c.esi;  // 0057E76D mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E774);  // 0057E76F call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E774 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 0057E776 add eax, 0x0C
    W32(c.eax, 0x200u);  // 0057E779 mov dword ptr [eax], 0x200
    c.esi = R32(0x921E54u);  // 0057E77F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E785 mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E78B add esi, 0xA08
    if (c.eax <= c.ebx) {  // 0057E793 jnbe 0x0057E7A0
        Push(c, 0x8u);  // 0057E795 push 0x08
        Push(c, 0x5u);  // 0057E797 push 0x05
        c.ecx = c.esi;  // 0057E799 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E7A0);  // 0057E79B call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E7A0 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 0057E7A2 add eax, 0x10
    W32(c.eax, 0x400u);  // 0057E7A5 mov dword ptr [eax], 0x400
    c.esi = R32(0x921E54u);  // 0057E7AB mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E7B1 mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E7B7 add esi, 0xA08
    if (c.eax <= 0x5u) {  // 0057E7C0 jnbe 0x0057E7CD
        Push(c, 0x9u);  // 0057E7C2 push 0x09
        Push(c, 0x6u);  // 0057E7C4 push 0x06
        c.ecx = c.esi;  // 0057E7C6 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E7CD);  // 0057E7C8 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E7CD mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 0057E7CF add eax, 0x14
    W32(c.eax, 0x400u);  // 0057E7D2 mov dword ptr [eax], 0x400
    c.esi = R32(0x921E54u);  // 0057E7D8 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E7DE mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E7E4 add esi, 0xA08
    if (c.eax <= 0x6u) {  // 0057E7ED jnbe 0x0057E7FA
        Push(c, 0xAu);  // 0057E7EF push 0x0A
        Push(c, 0x7u);  // 0057E7F1 push 0x07
        c.ecx = c.esi;  // 0057E7F3 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E7FA);  // 0057E7F5 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E7FA mov eax, [esi]
    c.eax = c.eax + 0x18u;  // 0057E7FC add eax, 0x18
    W32(c.eax, 0x640u);  // 0057E7FF mov dword ptr [eax], 0x640
    c.esi = R32(0x921E54u);  // 0057E805 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E80B mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E811 add esi, 0xA08
    if (c.eax <= 0x7u) {  // 0057E81A jnbe 0x0057E827
        Push(c, 0xBu);  // 0057E81C push 0x0B
        Push(c, 0x8u);  // 0057E81E push 0x08
        c.ecx = c.esi;  // 0057E820 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E827);  // 0057E822 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E827 mov eax, [esi]
    c.eax = c.eax + 0x1Cu;  // 0057E829 add eax, 0x1C
    W32(c.eax, 0xAA0u);  // 0057E82C mov dword ptr [eax], 0xAA0
    c.esi = R32(0x921E54u);  // 0057E832 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E838 mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E83E add esi, 0xA08
    if (c.eax <= 0x8u) {  // 0057E847 jnbe 0x0057E854
        Push(c, 0xCu);  // 0057E849 push 0x0C
        Push(c, 0x9u);  // 0057E84B push 0x09
        c.ecx = c.esi;  // 0057E84D mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E854);  // 0057E84F call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E854 mov eax, [esi]
    c.eax = c.eax + 0x20u;  // 0057E856 add eax, 0x20
    W32(c.eax, 0xAA0u);  // 0057E859 mov dword ptr [eax], 0xAA0
    c.esi = R32(0x921E54u);  // 0057E85F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA10u);  // 0057E865 mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 0057E86B add esi, 0xA08
    if (c.eax <= 0x9u) {  // 0057E874 jnbe 0x0057E881
        Push(c, 0xDu);  // 0057E876 push 0x0D
        Push(c, 0xAu);  // 0057E878 push 0x0A
        c.ecx = c.esi;  // 0057E87A mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0057E881);  // 0057E87C call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0057E881 mov eax, [esi]
    c.eax = c.eax + 0x24u;  // 0057E883 add eax, 0x24
    W32(c.eax, 0xAA0u);  // 0057E886 mov dword ptr [eax], 0xAA0
    c.edx = R32(0x921E68u);  // 0057E88C mov edx, [0x00921E68]
    Push(c, c.edx);  // 0057E892 push edx
    CallAt(c, 0x0011DB20, 0x0057E898);  // 0057E893 call 0x0011DB20
    c.esi = c.eax;  // 0057E898 mov esi, eax
    c.edi = 0u;  // 0057E89A xor edi, edi
    c.esp = c.esp + 0x4u;  // 0057E89C add esp, 0x04
    if (c.esi == c.edi) {  // 0057E8A1 jnz 0x0057E8A8
        c.esi = 0x922E94u;  // 0057E8A3 mov esi, 0x922E94
    }
    Push(c, 0xE61FE49Bu);  // 0057E8A8 push 0xE61FE49B
    c.ecx = c.esi;  // 0057E8AD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057E8B4);  // 0057E8AF call 0x0011DB70
    if (c.eax == c.edi) {  // 0057E8B6 jnz 0x0057E8D2
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0057E8B8 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 0057E8BD mov byte ptr [esp+0x18], al
        c.ecx = R32(c.esp + 0x18u);  // 0057E8C1 mov ecx, [esp+0x18]
        Push(c, c.ecx);  // 0057E8C5 push ecx
        Push(c, 0xE61FE49Bu);  // 0057E8C6 push 0xE61FE49B
        c.ecx = c.esi;  // 0057E8CB mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057E8D2);  // 0057E8CD call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0057E8D2 mov byte ptr [eax], 0x00
    c.edx = R32(0x921E54u);  // 0057E8D5 mov edx, [0x00921E54]
    W8(c.edx + 0x8A5u, uint8_t(0x0u));  // 0057E8DB mov byte ptr [edx+0x8A5], 0x00
    c.eax = R32(0x921E54u);  // 0057E8E2 mov eax, [0x00921E54]
    W8(c.eax + 0xF0u, uint8_t(0x0u));  // 0057E8E7 mov byte ptr [eax+0xF0], 0x00
    c.ecx = R32(0x921E54u);  // 0057E8EE mov ecx, [0x00921E54]
    W8(c.ecx + 0xB88u, uint8_t(0x0u));  // 0057E8F4 mov byte ptr [ecx+0xB88], 0x00
    c.edx = R32(0x921E54u);  // 0057E8FB mov edx, [0x00921E54]
    W32(c.edx + 0xADCu, c.edi);  // 0057E901 mov [edx+0xADC], edi
    c.eax = R32(0x921E54u);  // 0057E907 mov eax, [0x00921E54]
    W8(c.eax + 0xD20u, uint8_t(0x1u));  // 0057E90C mov byte ptr [eax+0xD20], 0x01
    c.ecx = R32(0x921E54u);  // 0057E913 mov ecx, [0x00921E54]
    W8(c.ecx + 0xB04u, uint8_t(0x0u));  // 0057E919 mov byte ptr [ecx+0xB04], 0x00
    c.edx = R32(0x921E54u);  // 0057E920 mov edx, [0x00921E54]
    W32(c.edx + 0xD24u, c.edi);  // 0057E926 mov [edx+0xD24], edi
    c.eax = R32(0x921E54u);  // 0057E92C mov eax, [0x00921E54]
    W32(c.eax + 0xDC4u, c.edi);  // 0057E931 mov [eax+0xDC4], edi
    c.ecx = R32(0x921E54u);  // 0057E937 mov ecx, [0x00921E54]
    W32(c.ecx + 0xB2Cu, c.edi);  // 0057E93D mov [ecx+0xB2C], edi
    c.edx = R32(0x921E54u);  // 0057E943 mov edx, [0x00921E54]
    W32(c.edx + 0xBA8u, c.edi);  // 0057E949 mov [edx+0xBA8], edi
    c.eax = R32(0x921E54u);  // 0057E94F mov eax, [0x00921E54]
    W8(c.eax + 0x9F4u, uint8_t(0x0u));  // 0057E954 mov byte ptr [eax+0x9F4], 0x00
    c.ecx = R32(0x921E54u);  // 0057E95B mov ecx, [0x00921E54]
    W8(c.ecx + 0xB28u, uint8_t(0x0u));  // 0057E961 mov byte ptr [ecx+0xB28], 0x00
    c.edx = R32(0x921E54u);  // 0057E968 mov edx, [0x00921E54]
    W8(c.edx + 0x858u, uint8_t(0x0u));  // 0057E96E mov byte ptr [edx+0x858], 0x00
    c.eax = R32(0x921E54u);  // 0057E975 mov eax, [0x00921E54]
    W8(c.eax + 0xC18u, uint8_t(0x1u));  // 0057E97A mov byte ptr [eax+0xC18], 0x01
    c.eax = R32(c.esp + 0x1Cu);  // 0057E981 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0057E987 mov byte ptr [esp+0x3C], 0x00
    if (ua != ub) {  // 0057E98C jz 0x0057E997
        Push(c, c.eax);  // 0057E98E push eax
        CallAt(c, 0x002F5E10, 0x0057E994);  // 0057E98F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0057E994 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 0057E997 mov eax, [esp+0x28]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0057E99D mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 0057E9A5 jz 0x0057E9B0
        Push(c, c.eax);  // 0057E9A7 push eax
        CallAt(c, 0x002F5E10, 0x0057E9AD);  // 0057E9A8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0057E9AD add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 0057E9B0 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0057E9B4 pop edi
    c.esi = Pop(c);  // 0057E9B5 pop esi
    c.ebp = Pop(c);  // 0057E9B6 pop ebp
    W32(c.fs_base, c.ecx);  // 0057E9B7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0057E9BE pop ebx
    c.esp = c.esp + 0x30u;  // 0057E9BF add esp, 0x30
    return Ret(c);  // 0057E9C2 ret
}

// BroLvl_liberator_SaveStats (0057F850): the texts Saving stats; calls ScrCall_SendGameMessageBoldCStr_LIBEATOR, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, ScrField_hefb05f93_LIBEATOR_56B1B0, KeyTable_Set, ScrField_003B894C_LIBEATOR, ScrField_890B89DE_LIBEATOR; the script interface's 0x922338, 0x922B90, 0x922B20, 0x922334, 0x922214, 0x92233C
void BroLvl_liberator_SaveStats(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x921E54u);  // 0057F850 mov eax, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.eax + 0xB68u)));  // 0057F855 mov al, byte ptr [eax+0xB68]
    c.esp = c.esp - 0x1Cu;  // 0057F85B sub esp, 0x1C
    Push(c, c.ebx);  // 0057F85E push ebx
    Push(c, c.ebp);  // 0057F85F push ebp
    c.ebx = 0u;  // 0057F860 xor ebx, ebx
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, c.esi);  // 0057F864 push esi
    Push(c, c.edi);  // 0057F865 push edi
    if (ua != ub) {  // 0057F866 jz 0x0057F875
        Push(c, 0x805F98u);  // 0057F868 push 0x805F98
        CallAt(c, 0x005B45B0, 0x0057F872);  // 0057F86D call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 0057F872 add esp, 0x04
    }
    c.ecx = R32(0x921E54u);  // 0057F875 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA44u);  // 0057F87B mov eax, [ecx+0xA44]
    Push(c, c.eax);  // 0057F881 push eax
    Push(c, 0x18494u);  // 0057F882 push 0x18494
    CallAt(c, R32(0x922338u), 0x0057F88D);  // 0057F887 call [0x00922338]
    c.edx = R32(0x921E68u);  // 0057F88D mov edx, [0x00921E68]
    Push(c, c.edx);  // 0057F893 push edx
    CallAt(c, R32(0x922B90u), 0x0057F89A);  // 0057F894 call [0x00922B90]
    Push(c, c.eax);  // 0057F89A push eax
    Push(c, 0xE68u);  // 0057F89B push 0xE68
    CallAt(c, R32(0x922338u), 0x0057F8A6);  // 0057F8A0 call [0x00922338]
    c.eax = R32(0x921E68u);  // 0057F8A6 mov eax, [0x00921E68]
    Push(c, c.eax);  // 0057F8AB push eax
    c.ecx = c.esp + 0x38u;  // 0057F8AC lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0057F8B0 push ecx
    CallAt(c, R32(0x922B20u), 0x0057F8B7);  // 0057F8B1 call [0x00922B20]
    c.edx = R32(c.eax);  // 0057F8B7 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0057F8B9 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0057F8BD mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0057F8C0 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0057F8C4 mov edx, [eax+0x08]
    c.eax = c.esp + 0x30u;  // 0057F8C7 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0057F8CB push eax
    Push(c, 0xE6Fu);  // 0057F8CC push 0xE6F
    W32(c.esp + 0x40u, c.edx);  // 0057F8D1 mov [esp+0x40], edx
    CallAt(c, R32(0x922334u), 0x0057F8DB);  // 0057F8D5 call [0x00922334]
    c.esi = R32(0x921E54u);  // 0057F8DB mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 0057F8E1 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 0057F8E7 add esi, 0xAE0
    c.esp = c.esp + 0x24u;  // 0057F8ED add esp, 0x24
    ua = c.eax; ub = c.ebx;
    c.edi = 0x1u;  // 0057F8F2 mov edi, 0x01
    if (ua <= ub) {  // 0057F8F7 jnbe 0x0057F903
        Push(c, 0x4u);  // 0057F8F9 push 0x04
        Push(c, c.edi);  // 0057F8FB push edi
        c.ecx = c.esi;  // 0057F8FC mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057F903);  // 0057F8FE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0057F903 mov esi, [esi]
    c.ecx = R32(c.esi);  // 0057F905 mov ecx, [esi]
    Push(c, c.ecx);  // 0057F907 push ecx
    CallAt(c, R32(0x922214u), 0x0057F90E);  // 0057F908 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0057F90E add esp, 0x04
    if (c.eax != 0) {  // 0057F913 jz 0x0057FDB9
        Push(c, c.edi);  // 0057F919 push edi
        Push(c, 0x6A54367Au);  // 0057F91A push 0x6A54367A
        CallAt(c, R32(0x922338u), 0x0057F925);  // 0057F91F call [0x00922338]
        c.esi = R32(0x921E54u);  // 0057F925 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0057F92B mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 0057F931 add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 0057F937 add esp, 0x08
        if (c.eax <= c.ebx) {  // 0057F93C jnbe 0x0057F948
            Push(c, 0x4u);  // 0057F93E push 0x04
            Push(c, c.edi);  // 0057F940 push edi
            c.ecx = c.esi;  // 0057F941 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0057F948);  // 0057F943 call 0x00015A90
        }
        c.esi = R32(c.esi);  // 0057F948 mov esi, [esi]
        c.esi = R32(c.esi);  // 0057F94A mov esi, [esi]
        Push(c, c.esi);  // 0057F94C push esi
        CallAt(c, 0x0011DB20, 0x0057F952);  // 0057F94D call 0x0011DB20
        c.esi = c.eax;  // 0057F952 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057F954 add esp, 0x04
        if (c.esi == c.ebx) {  // 0057F959 jnz 0x0057F960
            c.esi = 0x922E94u;  // 0057F95B mov esi, 0x922E94
        }
        Push(c, 0x36B205u);  // 0057F960 push 0x36B205
        c.ecx = c.esi;  // 0057F965 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057F96C);  // 0057F967 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057F96E jnz 0x0057F985
            c.edx = c.esp + 0x10u;  // 0057F970 lea edx, [esp+0x10]
            Push(c, c.edx);  // 0057F974 push edx
            Push(c, 0x36B205u);  // 0057F975 push 0x36B205
            c.ecx = c.esi;  // 0057F97A mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 0057F97C mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x0057F985);  // 0057F980 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 0057F985 mov eax, [eax]
        Push(c, c.ecx);  // 0057F987 push ecx
        c.ecx = c.esp;  // 0057F988 mov ecx, esp
        W32(c.ecx, c.eax);  // 0057F98A mov [ecx], eax
        CallAt(c, 0x0056B1B0, 0x0057F991);  // 0057F98C call 0x0056B1B0
        c.ecx = R32(c.eax);  // 0057F991 mov ecx, [eax]
        c.edx = c.ecx;  // 0057F993 mov edx, ecx
        Push(c, c.edx);  // 0057F995 push edx
        Push(c, 0x3A89B0u);  // 0057F996 push 0x3A89B0
        W32(c.esp + 0x1Cu, c.ecx);  // 0057F99B mov [esp+0x1C], ecx
        CallAt(c, R32(0x92233Cu), 0x0057F9A5);  // 0057F99F call [0x0092233C]
        c.esi = R32(0x921E54u);  // 0057F9A5 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0057F9AB mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 0057F9B1 add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 0057F9B7 add esp, 0x0C
        if (c.eax <= c.ebx) {  // 0057F9BC jnbe 0x0057F9C8
            Push(c, 0x4u);  // 0057F9BE push 0x04
            Push(c, c.edi);  // 0057F9C0 push edi
            c.ecx = c.esi;  // 0057F9C1 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0057F9C8);  // 0057F9C3 call 0x00015A90
        }
        c.esi = R32(c.esi);  // 0057F9C8 mov esi, [esi]
        c.esi = R32(c.esi);  // 0057F9CA mov esi, [esi]
        Push(c, c.esi);  // 0057F9CC push esi
        CallAt(c, 0x0011DB20, 0x0057F9D2);  // 0057F9CD call 0x0011DB20
        c.esi = c.eax;  // 0057F9D2 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057F9D4 add esp, 0x04
        if (c.esi == c.ebx) {  // 0057F9D9 jnz 0x0057F9E0
            c.esi = 0x922E94u;  // 0057F9DB mov esi, 0x922E94
        }
        Push(c, 0x6FA29A7u);  // 0057F9E0 push 0x6FA29A7
        c.ecx = c.esi;  // 0057F9E5 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057F9EC);  // 0057F9E7 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057F9EE jnz 0x0057FA05
            c.eax = c.esp + 0x10u;  // 0057F9F0 lea eax, [esp+0x10]
            Push(c, c.eax);  // 0057F9F4 push eax
            Push(c, 0x6FA29A7u);  // 0057F9F5 push 0x6FA29A7
            c.ecx = c.esi;  // 0057F9FA mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 0057F9FC mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x0057FA05);  // 0057FA00 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 0057FA05 mov edx, [eax]
        Push(c, c.ecx);  // 0057FA07 push ecx
        c.ecx = c.esp;  // 0057FA08 mov ecx, esp
        W32(c.ecx, c.edx);  // 0057FA0A mov [ecx], edx
        CallAt(c, 0x0056B1B0, 0x0057FA11);  // 0057FA0C call 0x0056B1B0
        c.eax = R32(c.eax);  // 0057FA11 mov eax, [eax]
        c.ecx = c.eax;  // 0057FA13 mov ecx, eax
        Push(c, c.ecx);  // 0057FA15 push ecx
        Push(c, 0x3A89B5u);  // 0057FA16 push 0x3A89B5
        W32(c.esp + 0x1Cu, c.eax);  // 0057FA1B mov [esp+0x1C], eax
        CallAt(c, R32(0x92233Cu), 0x0057FA25);  // 0057FA1F call [0x0092233C]
        c.esi = R32(0x921E54u);  // 0057FA25 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0057FA2B mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 0057FA31 add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 0057FA37 add esp, 0x0C
        if (c.eax <= c.ebx) {  // 0057FA3C jnbe 0x0057FA48
            Push(c, 0x4u);  // 0057FA3E push 0x04
            Push(c, c.edi);  // 0057FA40 push edi
            c.ecx = c.esi;  // 0057FA41 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0057FA48);  // 0057FA43 call 0x00015A90
        }
        c.esi = R32(c.esi);  // 0057FA48 mov esi, [esi]
        c.esi = R32(c.esi);  // 0057FA4A mov esi, [esi]
        Push(c, c.esi);  // 0057FA4C push esi
        CallAt(c, 0x0011DB20, 0x0057FA52);  // 0057FA4D call 0x0011DB20
        c.esi = c.eax;  // 0057FA52 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057FA54 add esp, 0x04
        if (c.esi == c.ebx) {  // 0057FA59 jnz 0x0057FA60
            c.esi = 0x922E94u;  // 0057FA5B mov esi, 0x922E94
        }
        Push(c, 0x71A29A7u);  // 0057FA60 push 0x71A29A7
        c.ecx = c.esi;  // 0057FA65 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057FA6C);  // 0057FA67 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057FA6E jnz 0x0057FA85
            c.edx = c.esp + 0x10u;  // 0057FA70 lea edx, [esp+0x10]
            Push(c, c.edx);  // 0057FA74 push edx
            Push(c, 0x71A29A7u);  // 0057FA75 push 0x71A29A7
            c.ecx = c.esi;  // 0057FA7A mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 0057FA7C mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x0057FA85);  // 0057FA80 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 0057FA85 mov eax, [eax]
        Push(c, c.ecx);  // 0057FA87 push ecx
        c.ecx = c.esp;  // 0057FA88 mov ecx, esp
        W32(c.ecx, c.eax);  // 0057FA8A mov [ecx], eax
        CallAt(c, 0x0056B1B0, 0x0057FA91);  // 0057FA8C call 0x0056B1B0
        c.ecx = R32(c.eax);  // 0057FA91 mov ecx, [eax]
        c.edx = c.ecx;  // 0057FA93 mov edx, ecx
        Push(c, c.edx);  // 0057FA95 push edx
        Push(c, 0x7513610u);  // 0057FA96 push 0x7513610
        W32(c.esp + 0x1Cu, c.ecx);  // 0057FA9B mov [esp+0x1C], ecx
        CallAt(c, R32(0x92233Cu), 0x0057FAA5);  // 0057FA9F call [0x0092233C]
        c.esi = R32(0x921E54u);  // 0057FAA5 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0057FAAB mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 0057FAB1 add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 0057FAB7 add esp, 0x0C
        if (c.eax <= c.ebx) {  // 0057FABC jnbe 0x0057FAC8
            Push(c, 0x4u);  // 0057FABE push 0x04
            Push(c, c.edi);  // 0057FAC0 push edi
            c.ecx = c.esi;  // 0057FAC1 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0057FAC8);  // 0057FAC3 call 0x00015A90
        }
        c.esi = R32(c.esi);  // 0057FAC8 mov esi, [esi]
        c.esi = R32(c.esi);  // 0057FACA mov esi, [esi]
        Push(c, c.esi);  // 0057FACC push esi
        CallAt(c, 0x0011DB20, 0x0057FAD2);  // 0057FACD call 0x0011DB20
        c.esi = c.eax;  // 0057FAD2 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057FAD4 add esp, 0x04
        if (c.esi == c.ebx) {  // 0057FAD9 jnz 0x0057FAE0
            c.esi = 0x922E94u;  // 0057FADB mov esi, 0x922E94
        }
        Push(c, 0x3B894Cu);  // 0057FAE0 push 0x3B894C
        c.ecx = c.esi;  // 0057FAE5 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057FAEC);  // 0057FAE7 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057FAEE jnz 0x0057FB05
            c.eax = c.esp + 0x10u;  // 0057FAF0 lea eax, [esp+0x10]
            Push(c, c.eax);  // 0057FAF4 push eax
            Push(c, 0x3B894Cu);  // 0057FAF5 push 0x3B894C
            c.ecx = c.esi;  // 0057FAFA mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 0057FAFC mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x0057FB05);  // 0057FB00 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 0057FB05 mov edx, [eax]
        Push(c, c.ecx);  // 0057FB07 push ecx
        c.ecx = c.esp;  // 0057FB08 mov ecx, esp
        W32(c.ecx, c.edx);  // 0057FB0A mov [ecx], edx
        CallAt(c, 0x0056B1B0, 0x0057FB11);  // 0057FB0C call 0x0056B1B0
        c.eax = R32(c.eax);  // 0057FB11 mov eax, [eax]
        c.ecx = c.eax;  // 0057FB13 mov ecx, eax
        Push(c, c.ecx);  // 0057FB15 push ecx
        Push(c, 0x7513615u);  // 0057FB16 push 0x7513615
        W32(c.esp + 0x1Cu, c.eax);  // 0057FB1B mov [esp+0x1C], eax
        CallAt(c, R32(0x92233Cu), 0x0057FB25);  // 0057FB1F call [0x0092233C]
        c.esi = R32(0x921E54u);  // 0057FB25 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0057FB2B mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 0057FB31 add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 0057FB37 add esp, 0x0C
        if (c.eax <= c.ebx) {  // 0057FB3C jnbe 0x0057FB48
            Push(c, 0x4u);  // 0057FB3E push 0x04
            Push(c, c.edi);  // 0057FB40 push edi
            c.ecx = c.esi;  // 0057FB41 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0057FB48);  // 0057FB43 call 0x00015A90
        }
        c.esi = R32(c.esi);  // 0057FB48 mov esi, [esi]
        c.esi = R32(c.esi);  // 0057FB4A mov esi, [esi]
        Push(c, c.esi);  // 0057FB4C push esi
        CallAt(c, 0x0011DB20, 0x0057FB52);  // 0057FB4D call 0x0011DB20
        c.esi = c.eax;  // 0057FB52 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057FB54 add esp, 0x04
        if (c.esi == c.ebx) {  // 0057FB59 jnz 0x0057FB60
            c.esi = 0x922E94u;  // 0057FB5B mov esi, 0x922E94
        }
        Push(c, 0x36B205u);  // 0057FB60 push 0x36B205
        c.ecx = c.esi;  // 0057FB65 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057FB6C);  // 0057FB67 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057FB6E jnz 0x0057FB85
            c.edx = c.esp + 0x10u;  // 0057FB70 lea edx, [esp+0x10]
            Push(c, c.edx);  // 0057FB74 push edx
            Push(c, 0x36B205u);  // 0057FB75 push 0x36B205
            c.ecx = c.esi;  // 0057FB7A mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 0057FB7C mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x0057FB85);  // 0057FB80 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 0057FB85 mov eax, [eax]
        Push(c, c.eax);  // 0057FB87 push eax
        CallAt(c, 0x0011DB20, 0x0057FB8D);  // 0057FB88 call 0x0011DB20
        c.esi = c.eax;  // 0057FB8D mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057FB8F add esp, 0x04
        if (c.esi == c.ebx) {  // 0057FB94 jnz 0x0057FB9B
            c.esi = 0x922E94u;  // 0057FB96 mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 0057FB9B push 0x890B89DE
        c.ecx = c.esi;  // 0057FBA0 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057FBA7);  // 0057FBA2 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057FBA9 jnz 0x0057FBBD
            c.eax = R32(0x922EC0u);  // 0057FBAB mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0057FBB0 push eax
            Push(c, 0x890B89DEu);  // 0057FBB1 push 0x890B89DE
            c.ecx = c.esi;  // 0057FBB6 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0057FBBD);  // 0057FBB8 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0057FBBD mov eax, [eax]
        Push(c, c.eax);  // 0057FBBF push eax
        Push(c, 0xCA399E50u);  // 0057FBC0 push 0xCA399E50
        CallAt(c, R32(0x922338u), 0x0057FBCB);  // 0057FBC5 call [0x00922338]
        c.esi = R32(0x921E54u);  // 0057FBCB mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0057FBD1 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 0057FBD7 add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 0057FBDD add esp, 0x08
        if (c.eax <= c.ebx) {  // 0057FBE2 jnbe 0x0057FBEE
            Push(c, 0x4u);  // 0057FBE4 push 0x04
            Push(c, c.edi);  // 0057FBE6 push edi
            c.ecx = c.esi;  // 0057FBE7 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0057FBEE);  // 0057FBE9 call 0x00015A90
        }
        c.esi = R32(c.esi);  // 0057FBEE mov esi, [esi]
        c.esi = R32(c.esi);  // 0057FBF0 mov esi, [esi]
        Push(c, c.esi);  // 0057FBF2 push esi
        CallAt(c, 0x0011DB20, 0x0057FBF8);  // 0057FBF3 call 0x0011DB20
        c.esi = c.eax;  // 0057FBF8 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057FBFA add esp, 0x04
        if (c.esi == c.ebx) {  // 0057FBFF jnz 0x0057FC06
            c.esi = 0x922E94u;  // 0057FC01 mov esi, 0x922E94
        }
        Push(c, 0x6FA29A7u);  // 0057FC06 push 0x6FA29A7
        c.ecx = c.esi;  // 0057FC0B mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057FC12);  // 0057FC0D call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057FC14 jnz 0x0057FC2B
            c.eax = c.esp + 0x10u;  // 0057FC16 lea eax, [esp+0x10]
            Push(c, c.eax);  // 0057FC1A push eax
            Push(c, 0x6FA29A7u);  // 0057FC1B push 0x6FA29A7
            c.ecx = c.esi;  // 0057FC20 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 0057FC22 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x0057FC2B);  // 0057FC26 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 0057FC2B mov eax, [eax]
        Push(c, c.eax);  // 0057FC2D push eax
        CallAt(c, 0x0011DB20, 0x0057FC33);  // 0057FC2E call 0x0011DB20
        c.esi = c.eax;  // 0057FC33 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057FC35 add esp, 0x04
        if (c.esi == c.ebx) {  // 0057FC3A jnz 0x0057FC41
            c.esi = 0x922E94u;  // 0057FC3C mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 0057FC41 push 0x890B89DE
        c.ecx = c.esi;  // 0057FC46 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057FC4D);  // 0057FC48 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057FC4F jnz 0x0057FC63
            c.eax = R32(0x922EC0u);  // 0057FC51 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0057FC56 push eax
            Push(c, 0x890B89DEu);  // 0057FC57 push 0x890B89DE
            c.ecx = c.esi;  // 0057FC5C mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0057FC63);  // 0057FC5E call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0057FC63 mov eax, [eax]
        Push(c, c.eax);  // 0057FC65 push eax
        Push(c, 0xCA399E51u);  // 0057FC66 push 0xCA399E51
        CallAt(c, R32(0x922338u), 0x0057FC71);  // 0057FC6B call [0x00922338]
        c.esi = R32(0x921E54u);  // 0057FC71 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0057FC77 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 0057FC7D add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 0057FC83 add esp, 0x08
        if (c.eax <= c.ebx) {  // 0057FC88 jnbe 0x0057FC94
            Push(c, 0x4u);  // 0057FC8A push 0x04
            Push(c, c.edi);  // 0057FC8C push edi
            c.ecx = c.esi;  // 0057FC8D mov ecx, esi
            CallAt(c, 0x00015A90, 0x0057FC94);  // 0057FC8F call 0x00015A90
        }
        c.esi = R32(c.esi);  // 0057FC94 mov esi, [esi]
        c.esi = R32(c.esi);  // 0057FC96 mov esi, [esi]
        Push(c, c.esi);  // 0057FC98 push esi
        CallAt(c, 0x0011DB20, 0x0057FC9E);  // 0057FC99 call 0x0011DB20
        c.esi = c.eax;  // 0057FC9E mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057FCA0 add esp, 0x04
        if (c.esi == c.ebx) {  // 0057FCA5 jnz 0x0057FCAC
            c.esi = 0x922E94u;  // 0057FCA7 mov esi, 0x922E94
        }
        Push(c, 0x71A29A7u);  // 0057FCAC push 0x71A29A7
        c.ecx = c.esi;  // 0057FCB1 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057FCB8);  // 0057FCB3 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057FCBA jnz 0x0057FCD1
            c.ecx = c.esp + 0x10u;  // 0057FCBC lea ecx, [esp+0x10]
            Push(c, c.ecx);  // 0057FCC0 push ecx
            Push(c, 0x71A29A7u);  // 0057FCC1 push 0x71A29A7
            c.ecx = c.esi;  // 0057FCC6 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 0057FCC8 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x0057FCD1);  // 0057FCCC call 0x00458E10
        }
        c.eax = R32(c.eax);  // 0057FCD1 mov eax, [eax]
        Push(c, c.eax);  // 0057FCD3 push eax
        CallAt(c, 0x0011DB20, 0x0057FCD9);  // 0057FCD4 call 0x0011DB20
        c.esi = c.eax;  // 0057FCD9 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057FCDB add esp, 0x04
        if (c.esi == c.ebx) {  // 0057FCE0 jnz 0x0057FCE7
            c.esi = 0x922E94u;  // 0057FCE2 mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 0057FCE7 push 0x890B89DE
        c.ecx = c.esi;  // 0057FCEC mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057FCF3);  // 0057FCEE call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057FCF5 jnz 0x0057FD09
            c.eax = R32(0x922EC0u);  // 0057FCF7 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0057FCFC push eax
            Push(c, 0x890B89DEu);  // 0057FCFD push 0x890B89DE
            c.ecx = c.esi;  // 0057FD02 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0057FD09);  // 0057FD04 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0057FD09 mov eax, [eax]
        Push(c, c.eax);  // 0057FD0B push eax
        Push(c, 0xCA399E52u);  // 0057FD0C push 0xCA399E52
        CallAt(c, R32(0x922338u), 0x0057FD17);  // 0057FD11 call [0x00922338]
        c.esi = R32(0x921E54u);  // 0057FD17 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0057FD1D mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 0057FD23 add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 0057FD29 add esp, 0x08
        if (c.eax <= c.ebx) {  // 0057FD2E jnbe 0x0057FD3A
            Push(c, 0x4u);  // 0057FD30 push 0x04
            Push(c, c.edi);  // 0057FD32 push edi
            c.ecx = c.esi;  // 0057FD33 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0057FD3A);  // 0057FD35 call 0x00015A90
        }
        c.esi = R32(c.esi);  // 0057FD3A mov esi, [esi]
        c.esi = R32(c.esi);  // 0057FD3C mov esi, [esi]
        Push(c, c.esi);  // 0057FD3E push esi
        CallAt(c, 0x0011DB20, 0x0057FD44);  // 0057FD3F call 0x0011DB20
        c.esi = c.eax;  // 0057FD44 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057FD46 add esp, 0x04
        if (c.esi == c.ebx) {  // 0057FD4B jnz 0x0057FD52
            c.esi = 0x922E94u;  // 0057FD4D mov esi, 0x922E94
        }
        Push(c, 0x3B894Cu);  // 0057FD52 push 0x3B894C
        c.ecx = c.esi;  // 0057FD57 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057FD5E);  // 0057FD59 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057FD60 jnz 0x0057FD77
            c.edx = c.esp + 0x10u;  // 0057FD62 lea edx, [esp+0x10]
            Push(c, c.edx);  // 0057FD66 push edx
            Push(c, 0x3B894Cu);  // 0057FD67 push 0x3B894C
            c.ecx = c.esi;  // 0057FD6C mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 0057FD6E mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x0057FD77);  // 0057FD72 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 0057FD77 mov eax, [eax]
        Push(c, c.eax);  // 0057FD79 push eax
        CallAt(c, 0x0011DB20, 0x0057FD7F);  // 0057FD7A call 0x0011DB20
        c.esi = c.eax;  // 0057FD7F mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057FD81 add esp, 0x04
        if (c.esi == c.ebx) {  // 0057FD86 jnz 0x0057FD8D
            c.esi = 0x922E94u;  // 0057FD88 mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 0057FD8D push 0x890B89DE
        c.ecx = c.esi;  // 0057FD92 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057FD99);  // 0057FD94 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057FD9B jnz 0x0057FDAF
            c.eax = R32(0x922EC0u);  // 0057FD9D mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0057FDA2 push eax
            Push(c, 0x890B89DEu);  // 0057FDA3 push 0x890B89DE
            c.ecx = c.esi;  // 0057FDA8 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0057FDAF);  // 0057FDAA call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0057FDAF mov eax, [eax]
        Push(c, c.eax);  // 0057FDB1 push eax
        Push(c, 0xCA399E53u);  // 0057FDB2 push 0xCA399E53
        goto loc_0057FDBF;  // 0057FDB7 jmp 0x0057FDBF
    }
    Push(c, c.ebx);  // 0057FDB9 push ebx
    Push(c, 0x6A54367Au);  // 0057FDBA push 0x6A54367A
loc_0057FDBF:
    CallAt(c, R32(0x922338u), 0x0057FDC5);  // 0057FDBF call [0x00922338]
    c.esi = R32(0x921E54u);  // 0057FDC5 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 0057FDCB mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 0057FDD1 add esi, 0xAE0
    c.esp = c.esp + 0x8u;  // 0057FDD7 add esp, 0x08
    ua = c.eax; ub = c.edi;
    c.ebp = 0x2u;  // 0057FDDC mov ebp, 0x02
    if (ua <= ub) {  // 0057FDE1 jnbe 0x0057FDED
        Push(c, 0x5u);  // 0057FDE3 push 0x05
        Push(c, c.ebp);  // 0057FDE5 push ebp
        c.ecx = c.esi;  // 0057FDE6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057FDED);  // 0057FDE8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057FDED mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 0057FDEF add eax, 0x04
    c.eax = R32(c.eax);  // 0057FDF2 mov eax, [eax]
    Push(c, c.eax);  // 0057FDF4 push eax
    CallAt(c, R32(0x922214u), 0x0057FDFB);  // 0057FDF5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0057FDFB add esp, 0x04
    if (c.eax != 0) {  // 0057FE00 jz 0x005802BE
        Push(c, c.edi);  // 0057FE06 push edi
        Push(c, 0x6A54367Bu);  // 0057FE07 push 0x6A54367B
        CallAt(c, R32(0x922338u), 0x0057FE12);  // 0057FE0C call [0x00922338]
        c.esi = R32(0x921E54u);  // 0057FE12 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0057FE18 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 0057FE1E add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 0057FE24 add esp, 0x08
        if (c.eax <= c.edi) {  // 0057FE29 jnbe 0x0057FE35
            Push(c, 0x5u);  // 0057FE2B push 0x05
            Push(c, c.ebp);  // 0057FE2D push ebp
            c.ecx = c.esi;  // 0057FE2E mov ecx, esi
            CallAt(c, 0x00015A90, 0x0057FE35);  // 0057FE30 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0057FE35 mov eax, [esi]
        c.eax = c.eax + 0x4u;  // 0057FE37 add eax, 0x04
        c.eax = R32(c.eax);  // 0057FE3A mov eax, [eax]
        Push(c, c.eax);  // 0057FE3C push eax
        CallAt(c, 0x0011DB20, 0x0057FE42);  // 0057FE3D call 0x0011DB20
        c.esi = c.eax;  // 0057FE42 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057FE44 add esp, 0x04
        if (c.esi == c.ebx) {  // 0057FE49 jnz 0x0057FE50
            c.esi = 0x922E94u;  // 0057FE4B mov esi, 0x922E94
        }
        Push(c, 0x36B205u);  // 0057FE50 push 0x36B205
        c.ecx = c.esi;  // 0057FE55 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057FE5C);  // 0057FE57 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057FE5E jnz 0x0057FE75
            c.ecx = c.esp + 0x10u;  // 0057FE60 lea ecx, [esp+0x10]
            Push(c, c.ecx);  // 0057FE64 push ecx
            Push(c, 0x36B205u);  // 0057FE65 push 0x36B205
            c.ecx = c.esi;  // 0057FE6A mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 0057FE6C mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x0057FE75);  // 0057FE70 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 0057FE75 mov edx, [eax]
        Push(c, c.ecx);  // 0057FE77 push ecx
        c.ecx = c.esp;  // 0057FE78 mov ecx, esp
        W32(c.ecx, c.edx);  // 0057FE7A mov [ecx], edx
        CallAt(c, 0x0056B1B0, 0x0057FE81);  // 0057FE7C call 0x0056B1B0
        c.eax = R32(c.eax);  // 0057FE81 mov eax, [eax]
        c.ecx = c.eax;  // 0057FE83 mov ecx, eax
        Push(c, c.ecx);  // 0057FE85 push ecx
        Push(c, 0x3A89B1u);  // 0057FE86 push 0x3A89B1
        W32(c.esp + 0x1Cu, c.eax);  // 0057FE8B mov [esp+0x1C], eax
        CallAt(c, R32(0x92233Cu), 0x0057FE95);  // 0057FE8F call [0x0092233C]
        c.esi = R32(0x921E54u);  // 0057FE95 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0057FE9B mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 0057FEA1 add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 0057FEA7 add esp, 0x0C
        if (c.eax <= c.edi) {  // 0057FEAC jnbe 0x0057FEB8
            Push(c, 0x5u);  // 0057FEAE push 0x05
            Push(c, c.ebp);  // 0057FEB0 push ebp
            c.ecx = c.esi;  // 0057FEB1 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0057FEB8);  // 0057FEB3 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0057FEB8 mov eax, [esi]
        c.eax = c.eax + 0x4u;  // 0057FEBA add eax, 0x04
        c.eax = R32(c.eax);  // 0057FEBD mov eax, [eax]
        Push(c, c.eax);  // 0057FEBF push eax
        CallAt(c, 0x0011DB20, 0x0057FEC5);  // 0057FEC0 call 0x0011DB20
        c.esi = c.eax;  // 0057FEC5 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057FEC7 add esp, 0x04
        if (c.esi == c.ebx) {  // 0057FECC jnz 0x0057FED3
            c.esi = 0x922E94u;  // 0057FECE mov esi, 0x922E94
        }
        Push(c, 0x6FA29A7u);  // 0057FED3 push 0x6FA29A7
        c.ecx = c.esi;  // 0057FED8 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057FEDF);  // 0057FEDA call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057FEE1 jnz 0x0057FEF8
            c.edx = c.esp + 0x10u;  // 0057FEE3 lea edx, [esp+0x10]
            Push(c, c.edx);  // 0057FEE7 push edx
            Push(c, 0x6FA29A7u);  // 0057FEE8 push 0x6FA29A7
            c.ecx = c.esi;  // 0057FEED mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 0057FEEF mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x0057FEF8);  // 0057FEF3 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 0057FEF8 mov eax, [eax]
        Push(c, c.ecx);  // 0057FEFA push ecx
        c.ecx = c.esp;  // 0057FEFB mov ecx, esp
        W32(c.ecx, c.eax);  // 0057FEFD mov [ecx], eax
        CallAt(c, 0x0056B1B0, 0x0057FF04);  // 0057FEFF call 0x0056B1B0
        c.ecx = R32(c.eax);  // 0057FF04 mov ecx, [eax]
        c.edx = c.ecx;  // 0057FF06 mov edx, ecx
        Push(c, c.edx);  // 0057FF08 push edx
        Push(c, 0x3A89B6u);  // 0057FF09 push 0x3A89B6
        W32(c.esp + 0x1Cu, c.ecx);  // 0057FF0E mov [esp+0x1C], ecx
        CallAt(c, R32(0x92233Cu), 0x0057FF18);  // 0057FF12 call [0x0092233C]
        c.esi = R32(0x921E54u);  // 0057FF18 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0057FF1E mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 0057FF24 add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 0057FF2A add esp, 0x0C
        if (c.eax <= c.edi) {  // 0057FF2F jnbe 0x0057FF3B
            Push(c, 0x5u);  // 0057FF31 push 0x05
            Push(c, c.ebp);  // 0057FF33 push ebp
            c.ecx = c.esi;  // 0057FF34 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0057FF3B);  // 0057FF36 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0057FF3B mov eax, [esi]
        c.eax = c.eax + 0x4u;  // 0057FF3D add eax, 0x04
        c.eax = R32(c.eax);  // 0057FF40 mov eax, [eax]
        Push(c, c.eax);  // 0057FF42 push eax
        CallAt(c, 0x0011DB20, 0x0057FF48);  // 0057FF43 call 0x0011DB20
        c.esi = c.eax;  // 0057FF48 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057FF4A add esp, 0x04
        if (c.esi == c.ebx) {  // 0057FF4F jnz 0x0057FF56
            c.esi = 0x922E94u;  // 0057FF51 mov esi, 0x922E94
        }
        Push(c, 0x71A29A7u);  // 0057FF56 push 0x71A29A7
        c.ecx = c.esi;  // 0057FF5B mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057FF62);  // 0057FF5D call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057FF64 jnz 0x0057FF7B
            c.eax = c.esp + 0x10u;  // 0057FF66 lea eax, [esp+0x10]
            Push(c, c.eax);  // 0057FF6A push eax
            Push(c, 0x71A29A7u);  // 0057FF6B push 0x71A29A7
            c.ecx = c.esi;  // 0057FF70 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 0057FF72 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x0057FF7B);  // 0057FF76 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 0057FF7B mov edx, [eax]
        Push(c, c.ecx);  // 0057FF7D push ecx
        c.ecx = c.esp;  // 0057FF7E mov ecx, esp
        W32(c.ecx, c.edx);  // 0057FF80 mov [ecx], edx
        CallAt(c, 0x0056B1B0, 0x0057FF87);  // 0057FF82 call 0x0056B1B0
        c.eax = R32(c.eax);  // 0057FF87 mov eax, [eax]
        c.ecx = c.eax;  // 0057FF89 mov ecx, eax
        Push(c, c.ecx);  // 0057FF8B push ecx
        Push(c, 0x7513611u);  // 0057FF8C push 0x7513611
        W32(c.esp + 0x1Cu, c.eax);  // 0057FF91 mov [esp+0x1C], eax
        CallAt(c, R32(0x92233Cu), 0x0057FF9B);  // 0057FF95 call [0x0092233C]
        c.esi = R32(0x921E54u);  // 0057FF9B mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0057FFA1 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 0057FFA7 add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 0057FFAD add esp, 0x0C
        if (c.eax <= c.edi) {  // 0057FFB2 jnbe 0x0057FFBE
            Push(c, 0x5u);  // 0057FFB4 push 0x05
            Push(c, c.ebp);  // 0057FFB6 push ebp
            c.ecx = c.esi;  // 0057FFB7 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0057FFBE);  // 0057FFB9 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0057FFBE mov eax, [esi]
        c.eax = c.eax + 0x4u;  // 0057FFC0 add eax, 0x04
        c.eax = R32(c.eax);  // 0057FFC3 mov eax, [eax]
        Push(c, c.eax);  // 0057FFC5 push eax
        CallAt(c, 0x0011DB20, 0x0057FFCB);  // 0057FFC6 call 0x0011DB20
        c.esi = c.eax;  // 0057FFCB mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057FFCD add esp, 0x04
        if (c.esi == c.ebx) {  // 0057FFD2 jnz 0x0057FFD9
            c.esi = 0x922E94u;  // 0057FFD4 mov esi, 0x922E94
        }
        Push(c, 0x3B894Cu);  // 0057FFD9 push 0x3B894C
        c.ecx = c.esi;  // 0057FFDE mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057FFE5);  // 0057FFE0 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057FFE7 jnz 0x0057FFFE
            c.edx = c.esp + 0x10u;  // 0057FFE9 lea edx, [esp+0x10]
            Push(c, c.edx);  // 0057FFED push edx
            Push(c, 0x3B894Cu);  // 0057FFEE push 0x3B894C
            c.ecx = c.esi;  // 0057FFF3 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 0057FFF5 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x0057FFFE);  // 0057FFF9 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 0057FFFE mov eax, [eax]
        Push(c, c.ecx);  // 00580000 push ecx
        c.ecx = c.esp;  // 00580001 mov ecx, esp
        W32(c.ecx, c.eax);  // 00580003 mov [ecx], eax
        CallAt(c, 0x0056B1B0, 0x0058000A);  // 00580005 call 0x0056B1B0
        c.ecx = R32(c.eax);  // 0058000A mov ecx, [eax]
        c.edx = c.ecx;  // 0058000C mov edx, ecx
        Push(c, c.edx);  // 0058000E push edx
        Push(c, 0x7513616u);  // 0058000F push 0x7513616
        W32(c.esp + 0x1Cu, c.ecx);  // 00580014 mov [esp+0x1C], ecx
        CallAt(c, R32(0x92233Cu), 0x0058001E);  // 00580018 call [0x0092233C]
        c.esi = R32(0x921E54u);  // 0058001E mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 00580024 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 0058002A add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 00580030 add esp, 0x0C
        if (c.eax <= c.edi) {  // 00580035 jnbe 0x00580041
            Push(c, 0x5u);  // 00580037 push 0x05
            Push(c, c.ebp);  // 00580039 push ebp
            c.ecx = c.esi;  // 0058003A mov ecx, esi
            CallAt(c, 0x00015A90, 0x00580041);  // 0058003C call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00580041 mov eax, [esi]
        c.eax = c.eax + 0x4u;  // 00580043 add eax, 0x04
        c.eax = R32(c.eax);  // 00580046 mov eax, [eax]
        Push(c, c.eax);  // 00580048 push eax
        CallAt(c, 0x0011DB20, 0x0058004E);  // 00580049 call 0x0011DB20
        c.esi = c.eax;  // 0058004E mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580050 add esp, 0x04
        if (c.esi == c.ebx) {  // 00580055 jnz 0x0058005C
            c.esi = 0x922E94u;  // 00580057 mov esi, 0x922E94
        }
        Push(c, 0x36B205u);  // 0058005C push 0x36B205
        c.ecx = c.esi;  // 00580061 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580068);  // 00580063 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0058006A jnz 0x00580081
            c.eax = c.esp + 0x10u;  // 0058006C lea eax, [esp+0x10]
            Push(c, c.eax);  // 00580070 push eax
            Push(c, 0x36B205u);  // 00580071 push 0x36B205
            c.ecx = c.esi;  // 00580076 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 00580078 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580081);  // 0058007C call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00580081 mov eax, [eax]
        Push(c, c.eax);  // 00580083 push eax
        CallAt(c, 0x0011DB20, 0x00580089);  // 00580084 call 0x0011DB20
        c.esi = c.eax;  // 00580089 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0058008B add esp, 0x04
        if (c.esi == c.ebx) {  // 00580090 jnz 0x00580097
            c.esi = 0x922E94u;  // 00580092 mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 00580097 push 0x890B89DE
        c.ecx = c.esi;  // 0058009C mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005800A3);  // 0058009E call 0x0011DB70
        if (c.eax == c.ebx) {  // 005800A5 jnz 0x005800B9
            c.eax = R32(0x922EC0u);  // 005800A7 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 005800AC push eax
            Push(c, 0x890B89DEu);  // 005800AD push 0x890B89DE
            c.ecx = c.esi;  // 005800B2 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x005800B9);  // 005800B4 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 005800B9 mov eax, [eax]
        Push(c, c.eax);  // 005800BB push eax
        Push(c, 0xCA391E50u);  // 005800BC push 0xCA391E50
        CallAt(c, R32(0x922338u), 0x005800C7);  // 005800C1 call [0x00922338]
        c.esi = R32(0x921E54u);  // 005800C7 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 005800CD mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 005800D3 add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 005800D9 add esp, 0x08
        if (c.eax <= c.edi) {  // 005800DE jnbe 0x005800EA
            Push(c, 0x5u);  // 005800E0 push 0x05
            Push(c, c.ebp);  // 005800E2 push ebp
            c.ecx = c.esi;  // 005800E3 mov ecx, esi
            CallAt(c, 0x00015A90, 0x005800EA);  // 005800E5 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 005800EA mov eax, [esi]
        c.eax = c.eax + 0x4u;  // 005800EC add eax, 0x04
        c.eax = R32(c.eax);  // 005800EF mov eax, [eax]
        Push(c, c.eax);  // 005800F1 push eax
        CallAt(c, 0x0011DB20, 0x005800F7);  // 005800F2 call 0x0011DB20
        c.esi = c.eax;  // 005800F7 mov esi, eax
        c.esp = c.esp + 0x4u;  // 005800F9 add esp, 0x04
        if (c.esi == c.ebx) {  // 005800FE jnz 0x00580105
            c.esi = 0x922E94u;  // 00580100 mov esi, 0x922E94
        }
        Push(c, 0x6FA29A7u);  // 00580105 push 0x6FA29A7
        c.ecx = c.esi;  // 0058010A mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580111);  // 0058010C call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580113 jnz 0x0058012A
            c.ecx = c.esp + 0x10u;  // 00580115 lea ecx, [esp+0x10]
            Push(c, c.ecx);  // 00580119 push ecx
            Push(c, 0x6FA29A7u);  // 0058011A push 0x6FA29A7
            c.ecx = c.esi;  // 0058011F mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 00580121 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x0058012A);  // 00580125 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 0058012A mov eax, [eax]
        Push(c, c.eax);  // 0058012C push eax
        CallAt(c, 0x0011DB20, 0x00580132);  // 0058012D call 0x0011DB20
        c.esi = c.eax;  // 00580132 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580134 add esp, 0x04
        if (c.esi == c.ebx) {  // 00580139 jnz 0x00580140
            c.esi = 0x922E94u;  // 0058013B mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 00580140 push 0x890B89DE
        c.ecx = c.esi;  // 00580145 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0058014C);  // 00580147 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0058014E jnz 0x00580162
            c.eax = R32(0x922EC0u);  // 00580150 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00580155 push eax
            Push(c, 0x890B89DEu);  // 00580156 push 0x890B89DE
            c.ecx = c.esi;  // 0058015B mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00580162);  // 0058015D call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00580162 mov eax, [eax]
        Push(c, c.eax);  // 00580164 push eax
        Push(c, 0xCA391E51u);  // 00580165 push 0xCA391E51
        CallAt(c, R32(0x922338u), 0x00580170);  // 0058016A call [0x00922338]
        c.esi = R32(0x921E54u);  // 00580170 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 00580176 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 0058017C add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 00580182 add esp, 0x08
        if (c.eax <= c.edi) {  // 00580187 jnbe 0x00580193
            Push(c, 0x5u);  // 00580189 push 0x05
            Push(c, c.ebp);  // 0058018B push ebp
            c.ecx = c.esi;  // 0058018C mov ecx, esi
            CallAt(c, 0x00015A90, 0x00580193);  // 0058018E call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00580193 mov eax, [esi]
        c.eax = c.eax + 0x4u;  // 00580195 add eax, 0x04
        c.eax = R32(c.eax);  // 00580198 mov eax, [eax]
        Push(c, c.eax);  // 0058019A push eax
        CallAt(c, 0x0011DB20, 0x005801A0);  // 0058019B call 0x0011DB20
        c.esi = c.eax;  // 005801A0 mov esi, eax
        c.esp = c.esp + 0x4u;  // 005801A2 add esp, 0x04
        if (c.esi == c.ebx) {  // 005801A7 jnz 0x005801AE
            c.esi = 0x922E94u;  // 005801A9 mov esi, 0x922E94
        }
        Push(c, 0x71A29A7u);  // 005801AE push 0x71A29A7
        c.ecx = c.esi;  // 005801B3 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005801BA);  // 005801B5 call 0x0011DB70
        if (c.eax == c.ebx) {  // 005801BC jnz 0x005801D3
            c.edx = c.esp + 0x10u;  // 005801BE lea edx, [esp+0x10]
            Push(c, c.edx);  // 005801C2 push edx
            Push(c, 0x71A29A7u);  // 005801C3 push 0x71A29A7
            c.ecx = c.esi;  // 005801C8 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 005801CA mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x005801D3);  // 005801CE call 0x00458E10
        }
        c.eax = R32(c.eax);  // 005801D3 mov eax, [eax]
        Push(c, c.eax);  // 005801D5 push eax
        CallAt(c, 0x0011DB20, 0x005801DB);  // 005801D6 call 0x0011DB20
        c.esi = c.eax;  // 005801DB mov esi, eax
        c.esp = c.esp + 0x4u;  // 005801DD add esp, 0x04
        if (c.esi == c.ebx) {  // 005801E2 jnz 0x005801E9
            c.esi = 0x922E94u;  // 005801E4 mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 005801E9 push 0x890B89DE
        c.ecx = c.esi;  // 005801EE mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005801F5);  // 005801F0 call 0x0011DB70
        if (c.eax == c.ebx) {  // 005801F7 jnz 0x0058020B
            c.eax = R32(0x922EC0u);  // 005801F9 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 005801FE push eax
            Push(c, 0x890B89DEu);  // 005801FF push 0x890B89DE
            c.ecx = c.esi;  // 00580204 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0058020B);  // 00580206 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0058020B mov eax, [eax]
        Push(c, c.eax);  // 0058020D push eax
        Push(c, 0xCA391E52u);  // 0058020E push 0xCA391E52
        CallAt(c, R32(0x922338u), 0x00580219);  // 00580213 call [0x00922338]
        c.esi = R32(0x921E54u);  // 00580219 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0058021F mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 00580225 add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 0058022B add esp, 0x08
        if (c.eax <= c.edi) {  // 00580230 jnbe 0x0058023C
            Push(c, 0x5u);  // 00580232 push 0x05
            Push(c, c.ebp);  // 00580234 push ebp
            c.ecx = c.esi;  // 00580235 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0058023C);  // 00580237 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0058023C mov eax, [esi]
        c.eax = c.eax + 0x4u;  // 0058023E add eax, 0x04
        c.eax = R32(c.eax);  // 00580241 mov eax, [eax]
        Push(c, c.eax);  // 00580243 push eax
        CallAt(c, 0x0011DB20, 0x00580249);  // 00580244 call 0x0011DB20
        c.esi = c.eax;  // 00580249 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0058024B add esp, 0x04
        if (c.esi == c.ebx) {  // 00580250 jnz 0x00580257
            c.esi = 0x922E94u;  // 00580252 mov esi, 0x922E94
        }
        Push(c, 0x3B894Cu);  // 00580257 push 0x3B894C
        c.ecx = c.esi;  // 0058025C mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580263);  // 0058025E call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580265 jnz 0x0058027C
            c.eax = c.esp + 0x10u;  // 00580267 lea eax, [esp+0x10]
            Push(c, c.eax);  // 0058026B push eax
            Push(c, 0x3B894Cu);  // 0058026C push 0x3B894C
            c.ecx = c.esi;  // 00580271 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 00580273 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x0058027C);  // 00580277 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 0058027C mov eax, [eax]
        Push(c, c.eax);  // 0058027E push eax
        CallAt(c, 0x0011DB20, 0x00580284);  // 0058027F call 0x0011DB20
        c.esi = c.eax;  // 00580284 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580286 add esp, 0x04
        if (c.esi == c.ebx) {  // 0058028B jnz 0x00580292
            c.esi = 0x922E94u;  // 0058028D mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 00580292 push 0x890B89DE
        c.ecx = c.esi;  // 00580297 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0058029E);  // 00580299 call 0x0011DB70
        if (c.eax == c.ebx) {  // 005802A0 jnz 0x005802B4
            c.eax = R32(0x922EC0u);  // 005802A2 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 005802A7 push eax
            Push(c, 0x890B89DEu);  // 005802A8 push 0x890B89DE
            c.ecx = c.esi;  // 005802AD mov ecx, esi
            CallAt(c, 0x0011EA10, 0x005802B4);  // 005802AF call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 005802B4 mov eax, [eax]
        Push(c, c.eax);  // 005802B6 push eax
        Push(c, 0xCA391E53u);  // 005802B7 push 0xCA391E53
        goto loc_005802C4;  // 005802BC jmp 0x005802C4
    }
    Push(c, c.ebx);  // 005802BE push ebx
    Push(c, 0x6A54367Bu);  // 005802BF push 0x6A54367B
loc_005802C4:
    CallAt(c, R32(0x922338u), 0x005802CA);  // 005802C4 call [0x00922338]
    c.esi = R32(0x921E54u);  // 005802CA mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005802D0 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005802D6 add esi, 0xAE0
    c.esp = c.esp + 0x8u;  // 005802DC add esp, 0x08
    ua = c.eax; ub = c.ebp;
    c.edi = 0x3u;  // 005802E1 mov edi, 0x03
    if (ua <= ub) {  // 005802E6 jnbe 0x005802F2
        Push(c, 0x6u);  // 005802E8 push 0x06
        Push(c, c.edi);  // 005802EA push edi
        c.ecx = c.esi;  // 005802EB mov ecx, esi
        CallAt(c, 0x00015A90, 0x005802F2);  // 005802ED call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005802F2 mov eax, [esi]
    c.ecx = R32(c.eax + 0x8u);  // 005802F4 mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 005802F7 add eax, 0x08
    Push(c, c.ecx);  // 005802FA push ecx
    CallAt(c, R32(0x922214u), 0x00580301);  // 005802FB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00580301 add esp, 0x04
    if (c.eax != 0) {  // 00580306 jz 0x005807C5
        Push(c, 0x1u);  // 0058030C push 0x01
        Push(c, 0x6A543678u);  // 0058030E push 0x6A543678
        CallAt(c, R32(0x922338u), 0x00580319);  // 00580313 call [0x00922338]
        c.esi = R32(0x921E54u);  // 00580319 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0058031F mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 00580325 add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 0058032B add esp, 0x08
        if (c.eax <= c.ebp) {  // 00580330 jnbe 0x0058033C
            Push(c, 0x6u);  // 00580332 push 0x06
            Push(c, c.edi);  // 00580334 push edi
            c.ecx = c.esi;  // 00580335 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0058033C);  // 00580337 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0058033C mov eax, [esi]
        c.eax = c.eax + 0x8u;  // 0058033E add eax, 0x08
        c.eax = R32(c.eax);  // 00580341 mov eax, [eax]
        Push(c, c.eax);  // 00580343 push eax
        CallAt(c, 0x0011DB20, 0x00580349);  // 00580344 call 0x0011DB20
        c.esi = c.eax;  // 00580349 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0058034B add esp, 0x04
        if (c.esi == c.ebx) {  // 00580350 jnz 0x00580357
            c.esi = 0x922E94u;  // 00580352 mov esi, 0x922E94
        }
        Push(c, 0x36B205u);  // 00580357 push 0x36B205
        c.ecx = c.esi;  // 0058035C mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580363);  // 0058035E call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580365 jnz 0x0058037C
            c.edx = c.esp + 0x10u;  // 00580367 lea edx, [esp+0x10]
            Push(c, c.edx);  // 0058036B push edx
            Push(c, 0x36B205u);  // 0058036C push 0x36B205
            c.ecx = c.esi;  // 00580371 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 00580373 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x0058037C);  // 00580377 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 0058037C mov eax, [eax]
        Push(c, c.ecx);  // 0058037E push ecx
        c.ecx = c.esp;  // 0058037F mov ecx, esp
        W32(c.ecx, c.eax);  // 00580381 mov [ecx], eax
        CallAt(c, 0x0056B1B0, 0x00580388);  // 00580383 call 0x0056B1B0
        c.ecx = R32(c.eax);  // 00580388 mov ecx, [eax]
        c.edx = c.ecx;  // 0058038A mov edx, ecx
        Push(c, c.edx);  // 0058038C push edx
        Push(c, 0x3A89B2u);  // 0058038D push 0x3A89B2
        W32(c.esp + 0x1Cu, c.ecx);  // 00580392 mov [esp+0x1C], ecx
        CallAt(c, R32(0x92233Cu), 0x0058039C);  // 00580396 call [0x0092233C]
        c.esi = R32(0x921E54u);  // 0058039C mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 005803A2 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 005803A8 add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 005803AE add esp, 0x0C
        if (c.eax <= c.ebp) {  // 005803B3 jnbe 0x005803BF
            Push(c, 0x6u);  // 005803B5 push 0x06
            Push(c, c.edi);  // 005803B7 push edi
            c.ecx = c.esi;  // 005803B8 mov ecx, esi
            CallAt(c, 0x00015A90, 0x005803BF);  // 005803BA call 0x00015A90
        }
        c.eax = R32(c.esi);  // 005803BF mov eax, [esi]
        c.eax = c.eax + 0x8u;  // 005803C1 add eax, 0x08
        c.eax = R32(c.eax);  // 005803C4 mov eax, [eax]
        Push(c, c.eax);  // 005803C6 push eax
        CallAt(c, 0x0011DB20, 0x005803CC);  // 005803C7 call 0x0011DB20
        c.esi = c.eax;  // 005803CC mov esi, eax
        c.esp = c.esp + 0x4u;  // 005803CE add esp, 0x04
        if (c.esi == c.ebx) {  // 005803D3 jnz 0x005803DA
            c.esi = 0x922E94u;  // 005803D5 mov esi, 0x922E94
        }
        Push(c, 0x6FA29A7u);  // 005803DA push 0x6FA29A7
        c.ecx = c.esi;  // 005803DF mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005803E6);  // 005803E1 call 0x0011DB70
        if (c.eax == c.ebx) {  // 005803E8 jnz 0x005803FF
            c.eax = c.esp + 0x10u;  // 005803EA lea eax, [esp+0x10]
            Push(c, c.eax);  // 005803EE push eax
            Push(c, 0x6FA29A7u);  // 005803EF push 0x6FA29A7
            c.ecx = c.esi;  // 005803F4 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 005803F6 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x005803FF);  // 005803FA call 0x00458E10
        }
        c.edx = R32(c.eax);  // 005803FF mov edx, [eax]
        Push(c, c.ecx);  // 00580401 push ecx
        c.ecx = c.esp;  // 00580402 mov ecx, esp
        W32(c.ecx, c.edx);  // 00580404 mov [ecx], edx
        CallAt(c, 0x0056B1B0, 0x0058040B);  // 00580406 call 0x0056B1B0
        c.eax = R32(c.eax);  // 0058040B mov eax, [eax]
        c.ecx = c.eax;  // 0058040D mov ecx, eax
        Push(c, c.ecx);  // 0058040F push ecx
        Push(c, 0x3A89B7u);  // 00580410 push 0x3A89B7
        W32(c.esp + 0x1Cu, c.eax);  // 00580415 mov [esp+0x1C], eax
        CallAt(c, R32(0x92233Cu), 0x0058041F);  // 00580419 call [0x0092233C]
        c.esi = R32(0x921E54u);  // 0058041F mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 00580425 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 0058042B add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 00580431 add esp, 0x0C
        if (c.eax <= c.ebp) {  // 00580436 jnbe 0x00580442
            Push(c, 0x6u);  // 00580438 push 0x06
            Push(c, c.edi);  // 0058043A push edi
            c.ecx = c.esi;  // 0058043B mov ecx, esi
            CallAt(c, 0x00015A90, 0x00580442);  // 0058043D call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00580442 mov eax, [esi]
        c.eax = c.eax + 0x8u;  // 00580444 add eax, 0x08
        c.eax = R32(c.eax);  // 00580447 mov eax, [eax]
        Push(c, c.eax);  // 00580449 push eax
        CallAt(c, 0x0011DB20, 0x0058044F);  // 0058044A call 0x0011DB20
        c.esi = c.eax;  // 0058044F mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580451 add esp, 0x04
        if (c.esi == c.ebx) {  // 00580456 jnz 0x0058045D
            c.esi = 0x922E94u;  // 00580458 mov esi, 0x922E94
        }
        Push(c, 0x71A29A7u);  // 0058045D push 0x71A29A7
        c.ecx = c.esi;  // 00580462 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580469);  // 00580464 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0058046B jnz 0x00580482
            c.edx = c.esp + 0x10u;  // 0058046D lea edx, [esp+0x10]
            Push(c, c.edx);  // 00580471 push edx
            Push(c, 0x71A29A7u);  // 00580472 push 0x71A29A7
            c.ecx = c.esi;  // 00580477 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 00580479 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580482);  // 0058047D call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00580482 mov eax, [eax]
        Push(c, c.ecx);  // 00580484 push ecx
        c.ecx = c.esp;  // 00580485 mov ecx, esp
        W32(c.ecx, c.eax);  // 00580487 mov [ecx], eax
        CallAt(c, 0x0056B1B0, 0x0058048E);  // 00580489 call 0x0056B1B0
        c.ecx = R32(c.eax);  // 0058048E mov ecx, [eax]
        c.edx = c.ecx;  // 00580490 mov edx, ecx
        Push(c, c.edx);  // 00580492 push edx
        Push(c, 0x7513612u);  // 00580493 push 0x7513612
        W32(c.esp + 0x1Cu, c.ecx);  // 00580498 mov [esp+0x1C], ecx
        CallAt(c, R32(0x92233Cu), 0x005804A2);  // 0058049C call [0x0092233C]
        c.esi = R32(0x921E54u);  // 005804A2 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 005804A8 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 005804AE add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 005804B4 add esp, 0x0C
        if (c.eax <= c.ebp) {  // 005804B9 jnbe 0x005804C5
            Push(c, 0x6u);  // 005804BB push 0x06
            Push(c, c.edi);  // 005804BD push edi
            c.ecx = c.esi;  // 005804BE mov ecx, esi
            CallAt(c, 0x00015A90, 0x005804C5);  // 005804C0 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 005804C5 mov eax, [esi]
        c.eax = c.eax + 0x8u;  // 005804C7 add eax, 0x08
        c.eax = R32(c.eax);  // 005804CA mov eax, [eax]
        Push(c, c.eax);  // 005804CC push eax
        CallAt(c, 0x0011DB20, 0x005804D2);  // 005804CD call 0x0011DB20
        c.esi = c.eax;  // 005804D2 mov esi, eax
        c.esp = c.esp + 0x4u;  // 005804D4 add esp, 0x04
        if (c.esi == c.ebx) {  // 005804D9 jnz 0x005804E0
            c.esi = 0x922E94u;  // 005804DB mov esi, 0x922E94
        }
        Push(c, 0x3B894Cu);  // 005804E0 push 0x3B894C
        c.ecx = c.esi;  // 005804E5 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005804EC);  // 005804E7 call 0x0011DB70
        if (c.eax == c.ebx) {  // 005804EE jnz 0x00580505
            c.eax = c.esp + 0x10u;  // 005804F0 lea eax, [esp+0x10]
            Push(c, c.eax);  // 005804F4 push eax
            Push(c, 0x3B894Cu);  // 005804F5 push 0x3B894C
            c.ecx = c.esi;  // 005804FA mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 005804FC mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580505);  // 00580500 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 00580505 mov edx, [eax]
        Push(c, c.ecx);  // 00580507 push ecx
        c.ecx = c.esp;  // 00580508 mov ecx, esp
        W32(c.ecx, c.edx);  // 0058050A mov [ecx], edx
        CallAt(c, 0x0056B1B0, 0x00580511);  // 0058050C call 0x0056B1B0
        c.eax = R32(c.eax);  // 00580511 mov eax, [eax]
        c.ecx = c.eax;  // 00580513 mov ecx, eax
        Push(c, c.ecx);  // 00580515 push ecx
        Push(c, 0x7513617u);  // 00580516 push 0x7513617
        W32(c.esp + 0x1Cu, c.eax);  // 0058051B mov [esp+0x1C], eax
        CallAt(c, R32(0x92233Cu), 0x00580525);  // 0058051F call [0x0092233C]
        c.esi = R32(0x921E54u);  // 00580525 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0058052B mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 00580531 add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 00580537 add esp, 0x0C
        if (c.eax <= c.ebp) {  // 0058053C jnbe 0x00580548
            Push(c, 0x6u);  // 0058053E push 0x06
            Push(c, c.edi);  // 00580540 push edi
            c.ecx = c.esi;  // 00580541 mov ecx, esi
            CallAt(c, 0x00015A90, 0x00580548);  // 00580543 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00580548 mov eax, [esi]
        c.eax = c.eax + 0x8u;  // 0058054A add eax, 0x08
        c.eax = R32(c.eax);  // 0058054D mov eax, [eax]
        Push(c, c.eax);  // 0058054F push eax
        CallAt(c, 0x0011DB20, 0x00580555);  // 00580550 call 0x0011DB20
        c.esi = c.eax;  // 00580555 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580557 add esp, 0x04
        if (c.esi == c.ebx) {  // 0058055C jnz 0x00580563
            c.esi = 0x922E94u;  // 0058055E mov esi, 0x922E94
        }
        Push(c, 0x36B205u);  // 00580563 push 0x36B205
        c.ecx = c.esi;  // 00580568 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0058056F);  // 0058056A call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580571 jnz 0x00580588
            c.edx = c.esp + 0x10u;  // 00580573 lea edx, [esp+0x10]
            Push(c, c.edx);  // 00580577 push edx
            Push(c, 0x36B205u);  // 00580578 push 0x36B205
            c.ecx = c.esi;  // 0058057D mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 0058057F mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580588);  // 00580583 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00580588 mov eax, [eax]
        Push(c, c.eax);  // 0058058A push eax
        CallAt(c, 0x0011DB20, 0x00580590);  // 0058058B call 0x0011DB20
        c.esi = c.eax;  // 00580590 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580592 add esp, 0x04
        if (c.esi == c.ebx) {  // 00580597 jnz 0x0058059E
            c.esi = 0x922E94u;  // 00580599 mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 0058059E push 0x890B89DE
        c.ecx = c.esi;  // 005805A3 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005805AA);  // 005805A5 call 0x0011DB70
        if (c.eax == c.ebx) {  // 005805AC jnz 0x005805C0
            c.eax = R32(0x922EC0u);  // 005805AE mov eax, [0x00922EC0]
            Push(c, c.eax);  // 005805B3 push eax
            Push(c, 0x890B89DEu);  // 005805B4 push 0x890B89DE
            c.ecx = c.esi;  // 005805B9 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x005805C0);  // 005805BB call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 005805C0 mov eax, [eax]
        Push(c, c.eax);  // 005805C2 push eax
        Push(c, 0xCA389E50u);  // 005805C3 push 0xCA389E50
        CallAt(c, R32(0x922338u), 0x005805CE);  // 005805C8 call [0x00922338]
        c.esi = R32(0x921E54u);  // 005805CE mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 005805D4 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 005805DA add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 005805E0 add esp, 0x08
        if (c.eax <= c.ebp) {  // 005805E5 jnbe 0x005805F1
            Push(c, 0x6u);  // 005805E7 push 0x06
            Push(c, c.edi);  // 005805E9 push edi
            c.ecx = c.esi;  // 005805EA mov ecx, esi
            CallAt(c, 0x00015A90, 0x005805F1);  // 005805EC call 0x00015A90
        }
        c.eax = R32(c.esi);  // 005805F1 mov eax, [esi]
        c.eax = c.eax + 0x8u;  // 005805F3 add eax, 0x08
        c.eax = R32(c.eax);  // 005805F6 mov eax, [eax]
        Push(c, c.eax);  // 005805F8 push eax
        CallAt(c, 0x0011DB20, 0x005805FE);  // 005805F9 call 0x0011DB20
        c.esi = c.eax;  // 005805FE mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580600 add esp, 0x04
        if (c.esi == c.ebx) {  // 00580605 jnz 0x0058060C
            c.esi = 0x922E94u;  // 00580607 mov esi, 0x922E94
        }
        Push(c, 0x6FA29A7u);  // 0058060C push 0x6FA29A7
        c.ecx = c.esi;  // 00580611 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580618);  // 00580613 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0058061A jnz 0x00580631
            c.eax = c.esp + 0x10u;  // 0058061C lea eax, [esp+0x10]
            Push(c, c.eax);  // 00580620 push eax
            Push(c, 0x6FA29A7u);  // 00580621 push 0x6FA29A7
            c.ecx = c.esi;  // 00580626 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 00580628 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580631);  // 0058062C call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00580631 mov eax, [eax]
        Push(c, c.eax);  // 00580633 push eax
        CallAt(c, 0x0011DB20, 0x00580639);  // 00580634 call 0x0011DB20
        c.esi = c.eax;  // 00580639 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0058063B add esp, 0x04
        if (c.esi == c.ebx) {  // 00580640 jnz 0x00580647
            c.esi = 0x922E94u;  // 00580642 mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 00580647 push 0x890B89DE
        c.ecx = c.esi;  // 0058064C mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580653);  // 0058064E call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580655 jnz 0x00580669
            c.eax = R32(0x922EC0u);  // 00580657 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0058065C push eax
            Push(c, 0x890B89DEu);  // 0058065D push 0x890B89DE
            c.ecx = c.esi;  // 00580662 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00580669);  // 00580664 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00580669 mov eax, [eax]
        Push(c, c.eax);  // 0058066B push eax
        Push(c, 0xCA389E51u);  // 0058066C push 0xCA389E51
        CallAt(c, R32(0x922338u), 0x00580677);  // 00580671 call [0x00922338]
        c.esi = R32(0x921E54u);  // 00580677 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0058067D mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 00580683 add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 00580689 add esp, 0x08
        if (c.eax <= c.ebp) {  // 0058068E jnbe 0x0058069A
            Push(c, 0x6u);  // 00580690 push 0x06
            Push(c, c.edi);  // 00580692 push edi
            c.ecx = c.esi;  // 00580693 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0058069A);  // 00580695 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0058069A mov eax, [esi]
        c.eax = c.eax + 0x8u;  // 0058069C add eax, 0x08
        c.eax = R32(c.eax);  // 0058069F mov eax, [eax]
        Push(c, c.eax);  // 005806A1 push eax
        CallAt(c, 0x0011DB20, 0x005806A7);  // 005806A2 call 0x0011DB20
        c.esi = c.eax;  // 005806A7 mov esi, eax
        c.esp = c.esp + 0x4u;  // 005806A9 add esp, 0x04
        if (c.esi == c.ebx) {  // 005806AE jnz 0x005806B5
            c.esi = 0x922E94u;  // 005806B0 mov esi, 0x922E94
        }
        Push(c, 0x71A29A7u);  // 005806B5 push 0x71A29A7
        c.ecx = c.esi;  // 005806BA mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005806C1);  // 005806BC call 0x0011DB70
        if (c.eax == c.ebx) {  // 005806C3 jnz 0x005806DA
            c.ecx = c.esp + 0x10u;  // 005806C5 lea ecx, [esp+0x10]
            Push(c, c.ecx);  // 005806C9 push ecx
            Push(c, 0x71A29A7u);  // 005806CA push 0x71A29A7
            c.ecx = c.esi;  // 005806CF mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 005806D1 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x005806DA);  // 005806D5 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 005806DA mov eax, [eax]
        Push(c, c.eax);  // 005806DC push eax
        CallAt(c, 0x0011DB20, 0x005806E2);  // 005806DD call 0x0011DB20
        c.esi = c.eax;  // 005806E2 mov esi, eax
        c.esp = c.esp + 0x4u;  // 005806E4 add esp, 0x04
        if (c.esi == c.ebx) {  // 005806E9 jnz 0x005806F0
            c.esi = 0x922E94u;  // 005806EB mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 005806F0 push 0x890B89DE
        c.ecx = c.esi;  // 005806F5 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005806FC);  // 005806F7 call 0x0011DB70
        if (c.eax == c.ebx) {  // 005806FE jnz 0x00580712
            c.eax = R32(0x922EC0u);  // 00580700 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00580705 push eax
            Push(c, 0x890B89DEu);  // 00580706 push 0x890B89DE
            c.ecx = c.esi;  // 0058070B mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00580712);  // 0058070D call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00580712 mov eax, [eax]
        Push(c, c.eax);  // 00580714 push eax
        Push(c, 0xCA389E52u);  // 00580715 push 0xCA389E52
        CallAt(c, R32(0x922338u), 0x00580720);  // 0058071A call [0x00922338]
        c.esi = R32(0x921E54u);  // 00580720 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 00580726 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 0058072C add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 00580732 add esp, 0x08
        if (c.eax <= c.ebp) {  // 00580737 jnbe 0x00580743
            Push(c, 0x6u);  // 00580739 push 0x06
            Push(c, c.edi);  // 0058073B push edi
            c.ecx = c.esi;  // 0058073C mov ecx, esi
            CallAt(c, 0x00015A90, 0x00580743);  // 0058073E call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00580743 mov eax, [esi]
        c.eax = c.eax + 0x8u;  // 00580745 add eax, 0x08
        c.eax = R32(c.eax);  // 00580748 mov eax, [eax]
        Push(c, c.eax);  // 0058074A push eax
        CallAt(c, 0x0011DB20, 0x00580750);  // 0058074B call 0x0011DB20
        c.esi = c.eax;  // 00580750 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580752 add esp, 0x04
        if (c.esi == c.ebx) {  // 00580757 jnz 0x0058075E
            c.esi = 0x922E94u;  // 00580759 mov esi, 0x922E94
        }
        Push(c, 0x3B894Cu);  // 0058075E push 0x3B894C
        c.ecx = c.esi;  // 00580763 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0058076A);  // 00580765 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0058076C jnz 0x00580783
            c.edx = c.esp + 0x10u;  // 0058076E lea edx, [esp+0x10]
            Push(c, c.edx);  // 00580772 push edx
            Push(c, 0x3B894Cu);  // 00580773 push 0x3B894C
            c.ecx = c.esi;  // 00580778 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 0058077A mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580783);  // 0058077E call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00580783 mov eax, [eax]
        Push(c, c.eax);  // 00580785 push eax
        CallAt(c, 0x0011DB20, 0x0058078B);  // 00580786 call 0x0011DB20
        c.esi = c.eax;  // 0058078B mov esi, eax
        c.esp = c.esp + 0x4u;  // 0058078D add esp, 0x04
        if (c.esi == c.ebx) {  // 00580792 jnz 0x00580799
            c.esi = 0x922E94u;  // 00580794 mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 00580799 push 0x890B89DE
        c.ecx = c.esi;  // 0058079E mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005807A5);  // 005807A0 call 0x0011DB70
        if (c.eax == c.ebx) {  // 005807A7 jnz 0x005807BB
            c.eax = R32(0x922EC0u);  // 005807A9 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 005807AE push eax
            Push(c, 0x890B89DEu);  // 005807AF push 0x890B89DE
            c.ecx = c.esi;  // 005807B4 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x005807BB);  // 005807B6 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 005807BB mov eax, [eax]
        Push(c, c.eax);  // 005807BD push eax
        Push(c, 0xCA389E53u);  // 005807BE push 0xCA389E53
        goto loc_005807CB;  // 005807C3 jmp 0x005807CB
    }
    Push(c, c.ebx);  // 005807C5 push ebx
    Push(c, 0x6A543678u);  // 005807C6 push 0x6A543678
loc_005807CB:
    CallAt(c, R32(0x922338u), 0x005807D1);  // 005807CB call [0x00922338]
    c.esi = R32(0x921E54u);  // 005807D1 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005807D7 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005807DD add esi, 0xAE0
    c.esp = c.esp + 0x8u;  // 005807E3 add esp, 0x08
    ua = c.eax; ub = c.edi;
    c.ebp = 0x7u;  // 005807E8 mov ebp, 0x07
    if (ua <= ub) {  // 005807ED jnbe 0x005807F9
        Push(c, c.ebp);  // 005807EF push ebp
        Push(c, 0x4u);  // 005807F0 push 0x04
        c.ecx = c.esi;  // 005807F2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005807F9);  // 005807F4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005807F9 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005807FB add eax, 0x0C
    c.eax = R32(c.eax);  // 005807FE mov eax, [eax]
    Push(c, c.eax);  // 00580800 push eax
    CallAt(c, R32(0x922214u), 0x00580807);  // 00580801 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00580807 add esp, 0x04
    if (c.eax != 0) {  // 0058080C jz 0x00580CCB
        Push(c, 0x1u);  // 00580812 push 0x01
        Push(c, 0x6A543679u);  // 00580814 push 0x6A543679
        CallAt(c, R32(0x922338u), 0x0058081F);  // 00580819 call [0x00922338]
        c.esi = R32(0x921E54u);  // 0058081F mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 00580825 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 0058082B add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 00580831 add esp, 0x08
        if (c.eax <= c.edi) {  // 00580836 jnbe 0x00580842
            Push(c, c.ebp);  // 00580838 push ebp
            Push(c, 0x4u);  // 00580839 push 0x04
            c.ecx = c.esi;  // 0058083B mov ecx, esi
            CallAt(c, 0x00015A90, 0x00580842);  // 0058083D call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00580842 mov eax, [esi]
        c.eax = c.eax + 0xCu;  // 00580844 add eax, 0x0C
        c.eax = R32(c.eax);  // 00580847 mov eax, [eax]
        Push(c, c.eax);  // 00580849 push eax
        CallAt(c, 0x0011DB20, 0x0058084F);  // 0058084A call 0x0011DB20
        c.esi = c.eax;  // 0058084F mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580851 add esp, 0x04
        if (c.esi == c.ebx) {  // 00580856 jnz 0x0058085D
            c.esi = 0x922E94u;  // 00580858 mov esi, 0x922E94
        }
        Push(c, 0x36B205u);  // 0058085D push 0x36B205
        c.ecx = c.esi;  // 00580862 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580869);  // 00580864 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0058086B jnz 0x00580882
            c.ecx = c.esp + 0x10u;  // 0058086D lea ecx, [esp+0x10]
            Push(c, c.ecx);  // 00580871 push ecx
            Push(c, 0x36B205u);  // 00580872 push 0x36B205
            c.ecx = c.esi;  // 00580877 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 00580879 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580882);  // 0058087D call 0x00458E10
        }
        c.edx = R32(c.eax);  // 00580882 mov edx, [eax]
        Push(c, c.ecx);  // 00580884 push ecx
        c.ecx = c.esp;  // 00580885 mov ecx, esp
        W32(c.ecx, c.edx);  // 00580887 mov [ecx], edx
        CallAt(c, 0x0056B1B0, 0x0058088E);  // 00580889 call 0x0056B1B0
        c.eax = R32(c.eax);  // 0058088E mov eax, [eax]
        c.ecx = c.eax;  // 00580890 mov ecx, eax
        Push(c, c.ecx);  // 00580892 push ecx
        Push(c, 0x3A89B3u);  // 00580893 push 0x3A89B3
        W32(c.esp + 0x1Cu, c.eax);  // 00580898 mov [esp+0x1C], eax
        CallAt(c, R32(0x92233Cu), 0x005808A2);  // 0058089C call [0x0092233C]
        c.esi = R32(0x921E54u);  // 005808A2 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 005808A8 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 005808AE add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 005808B4 add esp, 0x0C
        if (c.eax <= c.edi) {  // 005808B9 jnbe 0x005808C5
            Push(c, c.ebp);  // 005808BB push ebp
            Push(c, 0x4u);  // 005808BC push 0x04
            c.ecx = c.esi;  // 005808BE mov ecx, esi
            CallAt(c, 0x00015A90, 0x005808C5);  // 005808C0 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 005808C5 mov eax, [esi]
        c.eax = c.eax + 0xCu;  // 005808C7 add eax, 0x0C
        c.eax = R32(c.eax);  // 005808CA mov eax, [eax]
        Push(c, c.eax);  // 005808CC push eax
        CallAt(c, 0x0011DB20, 0x005808D2);  // 005808CD call 0x0011DB20
        c.esi = c.eax;  // 005808D2 mov esi, eax
        c.esp = c.esp + 0x4u;  // 005808D4 add esp, 0x04
        if (c.esi == c.ebx) {  // 005808D9 jnz 0x005808E0
            c.esi = 0x922E94u;  // 005808DB mov esi, 0x922E94
        }
        Push(c, 0x6FA29A7u);  // 005808E0 push 0x6FA29A7
        c.ecx = c.esi;  // 005808E5 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005808EC);  // 005808E7 call 0x0011DB70
        if (c.eax == c.ebx) {  // 005808EE jnz 0x00580905
            c.edx = c.esp + 0x10u;  // 005808F0 lea edx, [esp+0x10]
            Push(c, c.edx);  // 005808F4 push edx
            Push(c, 0x6FA29A7u);  // 005808F5 push 0x6FA29A7
            c.ecx = c.esi;  // 005808FA mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 005808FC mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580905);  // 00580900 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00580905 mov eax, [eax]
        Push(c, c.ecx);  // 00580907 push ecx
        c.ecx = c.esp;  // 00580908 mov ecx, esp
        W32(c.ecx, c.eax);  // 0058090A mov [ecx], eax
        CallAt(c, 0x0056B1B0, 0x00580911);  // 0058090C call 0x0056B1B0
        c.ecx = R32(c.eax);  // 00580911 mov ecx, [eax]
        c.edx = c.ecx;  // 00580913 mov edx, ecx
        Push(c, c.edx);  // 00580915 push edx
        Push(c, 0x3A89B8u);  // 00580916 push 0x3A89B8
        W32(c.esp + 0x1Cu, c.ecx);  // 0058091B mov [esp+0x1C], ecx
        CallAt(c, R32(0x92233Cu), 0x00580925);  // 0058091F call [0x0092233C]
        c.esi = R32(0x921E54u);  // 00580925 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0058092B mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 00580931 add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 00580937 add esp, 0x0C
        if (c.eax <= c.edi) {  // 0058093C jnbe 0x00580948
            Push(c, c.ebp);  // 0058093E push ebp
            Push(c, 0x4u);  // 0058093F push 0x04
            c.ecx = c.esi;  // 00580941 mov ecx, esi
            CallAt(c, 0x00015A90, 0x00580948);  // 00580943 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00580948 mov eax, [esi]
        c.eax = c.eax + 0xCu;  // 0058094A add eax, 0x0C
        c.eax = R32(c.eax);  // 0058094D mov eax, [eax]
        Push(c, c.eax);  // 0058094F push eax
        CallAt(c, 0x0011DB20, 0x00580955);  // 00580950 call 0x0011DB20
        c.esi = c.eax;  // 00580955 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580957 add esp, 0x04
        if (c.esi == c.ebx) {  // 0058095C jnz 0x00580963
            c.esi = 0x922E94u;  // 0058095E mov esi, 0x922E94
        }
        Push(c, 0x71A29A7u);  // 00580963 push 0x71A29A7
        c.ecx = c.esi;  // 00580968 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0058096F);  // 0058096A call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580971 jnz 0x00580988
            c.eax = c.esp + 0x10u;  // 00580973 lea eax, [esp+0x10]
            Push(c, c.eax);  // 00580977 push eax
            Push(c, 0x71A29A7u);  // 00580978 push 0x71A29A7
            c.ecx = c.esi;  // 0058097D mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 0058097F mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580988);  // 00580983 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 00580988 mov edx, [eax]
        Push(c, c.ecx);  // 0058098A push ecx
        c.ecx = c.esp;  // 0058098B mov ecx, esp
        W32(c.ecx, c.edx);  // 0058098D mov [ecx], edx
        CallAt(c, 0x0056B1B0, 0x00580994);  // 0058098F call 0x0056B1B0
        c.eax = R32(c.eax);  // 00580994 mov eax, [eax]
        c.ecx = c.eax;  // 00580996 mov ecx, eax
        Push(c, c.ecx);  // 00580998 push ecx
        Push(c, 0x7513613u);  // 00580999 push 0x7513613
        W32(c.esp + 0x1Cu, c.eax);  // 0058099E mov [esp+0x1C], eax
        CallAt(c, R32(0x92233Cu), 0x005809A8);  // 005809A2 call [0x0092233C]
        c.esi = R32(0x921E54u);  // 005809A8 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 005809AE mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 005809B4 add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 005809BA add esp, 0x0C
        if (c.eax <= c.edi) {  // 005809BF jnbe 0x005809CB
            Push(c, c.ebp);  // 005809C1 push ebp
            Push(c, 0x4u);  // 005809C2 push 0x04
            c.ecx = c.esi;  // 005809C4 mov ecx, esi
            CallAt(c, 0x00015A90, 0x005809CB);  // 005809C6 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 005809CB mov eax, [esi]
        c.eax = c.eax + 0xCu;  // 005809CD add eax, 0x0C
        c.eax = R32(c.eax);  // 005809D0 mov eax, [eax]
        Push(c, c.eax);  // 005809D2 push eax
        CallAt(c, 0x0011DB20, 0x005809D8);  // 005809D3 call 0x0011DB20
        c.esi = c.eax;  // 005809D8 mov esi, eax
        c.esp = c.esp + 0x4u;  // 005809DA add esp, 0x04
        if (c.esi == c.ebx) {  // 005809DF jnz 0x005809E6
            c.esi = 0x922E94u;  // 005809E1 mov esi, 0x922E94
        }
        Push(c, 0x3B894Cu);  // 005809E6 push 0x3B894C
        c.ecx = c.esi;  // 005809EB mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005809F2);  // 005809ED call 0x0011DB70
        if (c.eax == c.ebx) {  // 005809F4 jnz 0x00580A0B
            c.edx = c.esp + 0x10u;  // 005809F6 lea edx, [esp+0x10]
            Push(c, c.edx);  // 005809FA push edx
            Push(c, 0x3B894Cu);  // 005809FB push 0x3B894C
            c.ecx = c.esi;  // 00580A00 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 00580A02 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580A0B);  // 00580A06 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00580A0B mov eax, [eax]
        Push(c, c.ecx);  // 00580A0D push ecx
        c.ecx = c.esp;  // 00580A0E mov ecx, esp
        W32(c.ecx, c.eax);  // 00580A10 mov [ecx], eax
        CallAt(c, 0x0056B1B0, 0x00580A17);  // 00580A12 call 0x0056B1B0
        c.ecx = R32(c.eax);  // 00580A17 mov ecx, [eax]
        c.edx = c.ecx;  // 00580A19 mov edx, ecx
        Push(c, c.edx);  // 00580A1B push edx
        Push(c, 0x7513618u);  // 00580A1C push 0x7513618
        W32(c.esp + 0x1Cu, c.ecx);  // 00580A21 mov [esp+0x1C], ecx
        CallAt(c, R32(0x92233Cu), 0x00580A2B);  // 00580A25 call [0x0092233C]
        c.esi = R32(0x921E54u);  // 00580A2B mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 00580A31 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 00580A37 add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 00580A3D add esp, 0x0C
        if (c.eax <= c.edi) {  // 00580A42 jnbe 0x00580A4E
            Push(c, c.ebp);  // 00580A44 push ebp
            Push(c, 0x4u);  // 00580A45 push 0x04
            c.ecx = c.esi;  // 00580A47 mov ecx, esi
            CallAt(c, 0x00015A90, 0x00580A4E);  // 00580A49 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00580A4E mov eax, [esi]
        c.eax = c.eax + 0xCu;  // 00580A50 add eax, 0x0C
        c.eax = R32(c.eax);  // 00580A53 mov eax, [eax]
        Push(c, c.eax);  // 00580A55 push eax
        CallAt(c, 0x0011DB20, 0x00580A5B);  // 00580A56 call 0x0011DB20
        c.esi = c.eax;  // 00580A5B mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580A5D add esp, 0x04
        if (c.esi == c.ebx) {  // 00580A62 jnz 0x00580A69
            c.esi = 0x922E94u;  // 00580A64 mov esi, 0x922E94
        }
        Push(c, 0x36B205u);  // 00580A69 push 0x36B205
        c.ecx = c.esi;  // 00580A6E mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580A75);  // 00580A70 call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580A77 jnz 0x00580A8E
            c.eax = c.esp + 0x10u;  // 00580A79 lea eax, [esp+0x10]
            Push(c, c.eax);  // 00580A7D push eax
            Push(c, 0x36B205u);  // 00580A7E push 0x36B205
            c.ecx = c.esi;  // 00580A83 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 00580A85 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580A8E);  // 00580A89 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00580A8E mov eax, [eax]
        Push(c, c.eax);  // 00580A90 push eax
        CallAt(c, 0x0011DB20, 0x00580A96);  // 00580A91 call 0x0011DB20
        c.esi = c.eax;  // 00580A96 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580A98 add esp, 0x04
        if (c.esi == c.ebx) {  // 00580A9D jnz 0x00580AA4
            c.esi = 0x922E94u;  // 00580A9F mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 00580AA4 push 0x890B89DE
        c.ecx = c.esi;  // 00580AA9 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580AB0);  // 00580AAB call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580AB2 jnz 0x00580AC6
            c.eax = R32(0x922EC0u);  // 00580AB4 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00580AB9 push eax
            Push(c, 0x890B89DEu);  // 00580ABA push 0x890B89DE
            c.ecx = c.esi;  // 00580ABF mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00580AC6);  // 00580AC1 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00580AC6 mov eax, [eax]
        Push(c, c.eax);  // 00580AC8 push eax
        Push(c, 0xCA381E50u);  // 00580AC9 push 0xCA381E50
        CallAt(c, R32(0x922338u), 0x00580AD4);  // 00580ACE call [0x00922338]
        c.esi = R32(0x921E54u);  // 00580AD4 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 00580ADA mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 00580AE0 add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 00580AE6 add esp, 0x08
        if (c.eax <= c.edi) {  // 00580AEB jnbe 0x00580AF7
            Push(c, c.ebp);  // 00580AED push ebp
            Push(c, 0x4u);  // 00580AEE push 0x04
            c.ecx = c.esi;  // 00580AF0 mov ecx, esi
            CallAt(c, 0x00015A90, 0x00580AF7);  // 00580AF2 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00580AF7 mov eax, [esi]
        c.eax = c.eax + 0xCu;  // 00580AF9 add eax, 0x0C
        c.eax = R32(c.eax);  // 00580AFC mov eax, [eax]
        Push(c, c.eax);  // 00580AFE push eax
        CallAt(c, 0x0011DB20, 0x00580B04);  // 00580AFF call 0x0011DB20
        c.esi = c.eax;  // 00580B04 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580B06 add esp, 0x04
        if (c.esi == c.ebx) {  // 00580B0B jnz 0x00580B12
            c.esi = 0x922E94u;  // 00580B0D mov esi, 0x922E94
        }
        Push(c, 0x6FA29A7u);  // 00580B12 push 0x6FA29A7
        c.ecx = c.esi;  // 00580B17 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580B1E);  // 00580B19 call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580B20 jnz 0x00580B37
            c.ecx = c.esp + 0x10u;  // 00580B22 lea ecx, [esp+0x10]
            Push(c, c.ecx);  // 00580B26 push ecx
            Push(c, 0x6FA29A7u);  // 00580B27 push 0x6FA29A7
            c.ecx = c.esi;  // 00580B2C mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 00580B2E mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580B37);  // 00580B32 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00580B37 mov eax, [eax]
        Push(c, c.eax);  // 00580B39 push eax
        CallAt(c, 0x0011DB20, 0x00580B3F);  // 00580B3A call 0x0011DB20
        c.esi = c.eax;  // 00580B3F mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580B41 add esp, 0x04
        if (c.esi == c.ebx) {  // 00580B46 jnz 0x00580B4D
            c.esi = 0x922E94u;  // 00580B48 mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 00580B4D push 0x890B89DE
        c.ecx = c.esi;  // 00580B52 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580B59);  // 00580B54 call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580B5B jnz 0x00580B6F
            c.eax = R32(0x922EC0u);  // 00580B5D mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00580B62 push eax
            Push(c, 0x890B89DEu);  // 00580B63 push 0x890B89DE
            c.ecx = c.esi;  // 00580B68 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00580B6F);  // 00580B6A call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00580B6F mov eax, [eax]
        Push(c, c.eax);  // 00580B71 push eax
        Push(c, 0xCA381E51u);  // 00580B72 push 0xCA381E51
        CallAt(c, R32(0x922338u), 0x00580B7D);  // 00580B77 call [0x00922338]
        c.esi = R32(0x921E54u);  // 00580B7D mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 00580B83 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 00580B89 add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 00580B8F add esp, 0x08
        if (c.eax <= c.edi) {  // 00580B94 jnbe 0x00580BA0
            Push(c, c.ebp);  // 00580B96 push ebp
            Push(c, 0x4u);  // 00580B97 push 0x04
            c.ecx = c.esi;  // 00580B99 mov ecx, esi
            CallAt(c, 0x00015A90, 0x00580BA0);  // 00580B9B call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00580BA0 mov eax, [esi]
        c.eax = c.eax + 0xCu;  // 00580BA2 add eax, 0x0C
        c.eax = R32(c.eax);  // 00580BA5 mov eax, [eax]
        Push(c, c.eax);  // 00580BA7 push eax
        CallAt(c, 0x0011DB20, 0x00580BAD);  // 00580BA8 call 0x0011DB20
        c.esi = c.eax;  // 00580BAD mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580BAF add esp, 0x04
        if (c.esi == c.ebx) {  // 00580BB4 jnz 0x00580BBB
            c.esi = 0x922E94u;  // 00580BB6 mov esi, 0x922E94
        }
        Push(c, 0x71A29A7u);  // 00580BBB push 0x71A29A7
        c.ecx = c.esi;  // 00580BC0 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580BC7);  // 00580BC2 call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580BC9 jnz 0x00580BE0
            c.edx = c.esp + 0x10u;  // 00580BCB lea edx, [esp+0x10]
            Push(c, c.edx);  // 00580BCF push edx
            Push(c, 0x71A29A7u);  // 00580BD0 push 0x71A29A7
            c.ecx = c.esi;  // 00580BD5 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 00580BD7 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580BE0);  // 00580BDB call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00580BE0 mov eax, [eax]
        Push(c, c.eax);  // 00580BE2 push eax
        CallAt(c, 0x0011DB20, 0x00580BE8);  // 00580BE3 call 0x0011DB20
        c.esi = c.eax;  // 00580BE8 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580BEA add esp, 0x04
        if (c.esi == c.ebx) {  // 00580BEF jnz 0x00580BF6
            c.esi = 0x922E94u;  // 00580BF1 mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 00580BF6 push 0x890B89DE
        c.ecx = c.esi;  // 00580BFB mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580C02);  // 00580BFD call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580C04 jnz 0x00580C18
            c.eax = R32(0x922EC0u);  // 00580C06 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00580C0B push eax
            Push(c, 0x890B89DEu);  // 00580C0C push 0x890B89DE
            c.ecx = c.esi;  // 00580C11 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00580C18);  // 00580C13 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00580C18 mov eax, [eax]
        Push(c, c.eax);  // 00580C1A push eax
        Push(c, 0xCA381E52u);  // 00580C1B push 0xCA381E52
        CallAt(c, R32(0x922338u), 0x00580C26);  // 00580C20 call [0x00922338]
        c.esi = R32(0x921E54u);  // 00580C26 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 00580C2C mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 00580C32 add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 00580C38 add esp, 0x08
        if (c.eax <= c.edi) {  // 00580C3D jnbe 0x00580C49
            Push(c, c.ebp);  // 00580C3F push ebp
            Push(c, 0x4u);  // 00580C40 push 0x04
            c.ecx = c.esi;  // 00580C42 mov ecx, esi
            CallAt(c, 0x00015A90, 0x00580C49);  // 00580C44 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00580C49 mov eax, [esi]
        c.eax = c.eax + 0xCu;  // 00580C4B add eax, 0x0C
        c.eax = R32(c.eax);  // 00580C4E mov eax, [eax]
        Push(c, c.eax);  // 00580C50 push eax
        CallAt(c, 0x0011DB20, 0x00580C56);  // 00580C51 call 0x0011DB20
        c.esi = c.eax;  // 00580C56 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580C58 add esp, 0x04
        if (c.esi == c.ebx) {  // 00580C5D jnz 0x00580C64
            c.esi = 0x922E94u;  // 00580C5F mov esi, 0x922E94
        }
        Push(c, 0x3B894Cu);  // 00580C64 push 0x3B894C
        c.ecx = c.esi;  // 00580C69 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580C70);  // 00580C6B call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580C72 jnz 0x00580C89
            c.eax = c.esp + 0x10u;  // 00580C74 lea eax, [esp+0x10]
            Push(c, c.eax);  // 00580C78 push eax
            Push(c, 0x3B894Cu);  // 00580C79 push 0x3B894C
            c.ecx = c.esi;  // 00580C7E mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 00580C80 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580C89);  // 00580C84 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00580C89 mov eax, [eax]
        Push(c, c.eax);  // 00580C8B push eax
        CallAt(c, 0x0011DB20, 0x00580C91);  // 00580C8C call 0x0011DB20
        c.esi = c.eax;  // 00580C91 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580C93 add esp, 0x04
        if (c.esi == c.ebx) {  // 00580C98 jnz 0x00580C9F
            c.esi = 0x922E94u;  // 00580C9A mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 00580C9F push 0x890B89DE
        c.ecx = c.esi;  // 00580CA4 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580CAB);  // 00580CA6 call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580CAD jnz 0x00580CC1
            c.eax = R32(0x922EC0u);  // 00580CAF mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00580CB4 push eax
            Push(c, 0x890B89DEu);  // 00580CB5 push 0x890B89DE
            c.ecx = c.esi;  // 00580CBA mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00580CC1);  // 00580CBC call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00580CC1 mov eax, [eax]
        Push(c, c.eax);  // 00580CC3 push eax
        Push(c, 0xCA381E53u);  // 00580CC4 push 0xCA381E53
        goto loc_00580CD1;  // 00580CC9 jmp 0x00580CD1
    }
    Push(c, c.ebx);  // 00580CCB push ebx
    Push(c, 0x6A543679u);  // 00580CCC push 0x6A543679
loc_00580CD1:
    CallAt(c, R32(0x922338u), 0x00580CD7);  // 00580CD1 call [0x00922338]
    c.esi = R32(0x921E54u);  // 00580CD7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 00580CDD mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 00580CE3 add esi, 0xAE0
    c.esp = c.esp + 0x8u;  // 00580CE9 add esp, 0x08
    if (c.eax <= 0x4u) {  // 00580CEF jnbe 0x00580CFC
        Push(c, 0x8u);  // 00580CF1 push 0x08
        Push(c, 0x5u);  // 00580CF3 push 0x05
        c.ecx = c.esi;  // 00580CF5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00580CFC);  // 00580CF7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00580CFC mov eax, [esi]
    c.ecx = R32(c.eax + 0x10u);  // 00580CFE mov ecx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 00580D01 add eax, 0x10
    Push(c, c.ecx);  // 00580D04 push ecx
    CallAt(c, R32(0x922214u), 0x00580D0B);  // 00580D05 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00580D0B add esp, 0x04
    if (c.eax != 0) {  // 00580D10 jz 0x0058118D
        Push(c, 0x1u);  // 00580D16 push 0x01
        Push(c, 0x6A54367Eu);  // 00580D18 push 0x6A54367E
        CallAt(c, R32(0x922338u), 0x00580D23);  // 00580D1D call [0x00922338]
        c.esi = R32(0x921E54u);  // 00580D23 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 00580D29 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 00580D2F add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 00580D35 add esp, 0x08
        if (c.eax <= 0x4u) {  // 00580D3B jnbe 0x00580D48
            Push(c, 0x8u);  // 00580D3D push 0x08
            Push(c, 0x5u);  // 00580D3F push 0x05
            c.ecx = c.esi;  // 00580D41 mov ecx, esi
            CallAt(c, 0x00015A90, 0x00580D48);  // 00580D43 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00580D48 mov eax, [esi]
        c.eax = c.eax + 0x10u;  // 00580D4A add eax, 0x10
        c.eax = R32(c.eax);  // 00580D4D mov eax, [eax]
        Push(c, c.eax);  // 00580D4F push eax
        CallAt(c, 0x0011DB20, 0x00580D55);  // 00580D50 call 0x0011DB20
        c.esi = c.eax;  // 00580D55 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580D57 add esp, 0x04
        if (c.esi == c.ebx) {  // 00580D5C jnz 0x00580D63
            c.esi = 0x922E94u;  // 00580D5E mov esi, 0x922E94
        }
        Push(c, 0x36B205u);  // 00580D63 push 0x36B205
        c.ecx = c.esi;  // 00580D68 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580D6F);  // 00580D6A call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580D71 jnz 0x00580D88
            c.edx = c.esp + 0x10u;  // 00580D73 lea edx, [esp+0x10]
            Push(c, c.edx);  // 00580D77 push edx
            Push(c, 0x36B205u);  // 00580D78 push 0x36B205
            c.ecx = c.esi;  // 00580D7D mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 00580D7F mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580D88);  // 00580D83 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00580D88 mov eax, [eax]
        Push(c, c.ecx);  // 00580D8A push ecx
        c.ecx = c.esp;  // 00580D8B mov ecx, esp
        W32(c.ecx, c.eax);  // 00580D8D mov [ecx], eax
        CallAt(c, 0x0056B1B0, 0x00580D94);  // 00580D8F call 0x0056B1B0
        c.ecx = R32(c.eax);  // 00580D94 mov ecx, [eax]
        c.edx = c.ecx;  // 00580D96 mov edx, ecx
        Push(c, c.edx);  // 00580D98 push edx
        Push(c, 0x3A89B4u);  // 00580D99 push 0x3A89B4
        W32(c.esp + 0x1Cu, c.ecx);  // 00580D9E mov [esp+0x1C], ecx
        CallAt(c, R32(0x92233Cu), 0x00580DA8);  // 00580DA2 call [0x0092233C]
        c.esi = R32(0x921E54u);  // 00580DA8 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 00580DAE mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 00580DB4 add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 00580DBA add esp, 0x0C
        if (c.eax <= 0x4u) {  // 00580DC0 jnbe 0x00580DCD
            Push(c, 0x8u);  // 00580DC2 push 0x08
            Push(c, 0x5u);  // 00580DC4 push 0x05
            c.ecx = c.esi;  // 00580DC6 mov ecx, esi
            CallAt(c, 0x00015A90, 0x00580DCD);  // 00580DC8 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00580DCD mov eax, [esi]
        c.eax = c.eax + 0x10u;  // 00580DCF add eax, 0x10
        c.eax = R32(c.eax);  // 00580DD2 mov eax, [eax]
        Push(c, c.eax);  // 00580DD4 push eax
        CallAt(c, 0x0011DB20, 0x00580DDA);  // 00580DD5 call 0x0011DB20
        c.esi = c.eax;  // 00580DDA mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580DDC add esp, 0x04
        if (c.esi == c.ebx) {  // 00580DE1 jnz 0x00580DE8
            c.esi = 0x922E94u;  // 00580DE3 mov esi, 0x922E94
        }
        Push(c, 0x6FA29A7u);  // 00580DE8 push 0x6FA29A7
        c.ecx = c.esi;  // 00580DED mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580DF4);  // 00580DEF call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580DF6 jnz 0x00580E0D
            c.eax = c.esp + 0x10u;  // 00580DF8 lea eax, [esp+0x10]
            Push(c, c.eax);  // 00580DFC push eax
            Push(c, 0x6FA29A7u);  // 00580DFD push 0x6FA29A7
            c.ecx = c.esi;  // 00580E02 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 00580E04 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580E0D);  // 00580E08 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 00580E0D mov edx, [eax]
        Push(c, c.ecx);  // 00580E0F push ecx
        c.ecx = c.esp;  // 00580E10 mov ecx, esp
        W32(c.ecx, c.edx);  // 00580E12 mov [ecx], edx
        CallAt(c, 0x0056B1B0, 0x00580E19);  // 00580E14 call 0x0056B1B0
        c.eax = R32(c.eax);  // 00580E19 mov eax, [eax]
        c.ecx = c.eax;  // 00580E1B mov ecx, eax
        Push(c, c.ecx);  // 00580E1D push ecx
        Push(c, 0x3A89B9u);  // 00580E1E push 0x3A89B9
        W32(c.esp + 0x1Cu, c.eax);  // 00580E23 mov [esp+0x1C], eax
        CallAt(c, R32(0x92233Cu), 0x00580E2D);  // 00580E27 call [0x0092233C]
        c.esi = R32(0x921E54u);  // 00580E2D mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 00580E33 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 00580E39 add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 00580E3F add esp, 0x0C
        if (c.eax <= 0x4u) {  // 00580E45 jnbe 0x00580E52
            Push(c, 0x8u);  // 00580E47 push 0x08
            Push(c, 0x5u);  // 00580E49 push 0x05
            c.ecx = c.esi;  // 00580E4B mov ecx, esi
            CallAt(c, 0x00015A90, 0x00580E52);  // 00580E4D call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00580E52 mov eax, [esi]
        c.eax = c.eax + 0x10u;  // 00580E54 add eax, 0x10
        c.eax = R32(c.eax);  // 00580E57 mov eax, [eax]
        Push(c, c.eax);  // 00580E59 push eax
        CallAt(c, 0x0011DB20, 0x00580E5F);  // 00580E5A call 0x0011DB20
        c.esi = c.eax;  // 00580E5F mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580E61 add esp, 0x04
        if (c.esi == c.ebx) {  // 00580E66 jnz 0x00580E6D
            c.esi = 0x922E94u;  // 00580E68 mov esi, 0x922E94
        }
        Push(c, 0x71A29A7u);  // 00580E6D push 0x71A29A7
        c.ecx = c.esi;  // 00580E72 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580E79);  // 00580E74 call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580E7B jnz 0x00580E92
            c.edx = c.esp + 0x10u;  // 00580E7D lea edx, [esp+0x10]
            Push(c, c.edx);  // 00580E81 push edx
            Push(c, 0x71A29A7u);  // 00580E82 push 0x71A29A7
            c.ecx = c.esi;  // 00580E87 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 00580E89 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580E92);  // 00580E8D call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00580E92 mov eax, [eax]
        Push(c, c.ecx);  // 00580E94 push ecx
        c.ecx = c.esp;  // 00580E95 mov ecx, esp
        W32(c.ecx, c.eax);  // 00580E97 mov [ecx], eax
        CallAt(c, 0x0056B1B0, 0x00580E9E);  // 00580E99 call 0x0056B1B0
        c.ecx = R32(c.eax);  // 00580E9E mov ecx, [eax]
        c.edx = c.ecx;  // 00580EA0 mov edx, ecx
        Push(c, c.edx);  // 00580EA2 push edx
        Push(c, 0x7513614u);  // 00580EA3 push 0x7513614
        W32(c.esp + 0x1Cu, c.ecx);  // 00580EA8 mov [esp+0x1C], ecx
        CallAt(c, R32(0x92233Cu), 0x00580EB2);  // 00580EAC call [0x0092233C]
        c.esi = R32(0x921E54u);  // 00580EB2 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 00580EB8 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 00580EBE add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 00580EC4 add esp, 0x0C
        if (c.eax <= 0x4u) {  // 00580ECA jnbe 0x00580ED7
            Push(c, 0x8u);  // 00580ECC push 0x08
            Push(c, 0x5u);  // 00580ECE push 0x05
            c.ecx = c.esi;  // 00580ED0 mov ecx, esi
            CallAt(c, 0x00015A90, 0x00580ED7);  // 00580ED2 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00580ED7 mov eax, [esi]
        c.eax = c.eax + 0x10u;  // 00580ED9 add eax, 0x10
        c.eax = R32(c.eax);  // 00580EDC mov eax, [eax]
        Push(c, c.eax);  // 00580EDE push eax
        CallAt(c, 0x0011DB20, 0x00580EE4);  // 00580EDF call 0x0011DB20
        c.esi = c.eax;  // 00580EE4 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580EE6 add esp, 0x04
        if (c.esi == c.ebx) {  // 00580EEB jnz 0x00580EF2
            c.esi = 0x922E94u;  // 00580EED mov esi, 0x922E94
        }
        Push(c, 0x3B894Cu);  // 00580EF2 push 0x3B894C
        c.ecx = c.esi;  // 00580EF7 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580EFE);  // 00580EF9 call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580F00 jnz 0x00580F17
            c.eax = c.esp + 0x10u;  // 00580F02 lea eax, [esp+0x10]
            Push(c, c.eax);  // 00580F06 push eax
            Push(c, 0x3B894Cu);  // 00580F07 push 0x3B894C
            c.ecx = c.esi;  // 00580F0C mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 00580F0E mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580F17);  // 00580F12 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 00580F17 mov edx, [eax]
        Push(c, c.ecx);  // 00580F19 push ecx
        c.ecx = c.esp;  // 00580F1A mov ecx, esp
        W32(c.ecx, c.edx);  // 00580F1C mov [ecx], edx
        CallAt(c, 0x0056B1B0, 0x00580F23);  // 00580F1E call 0x0056B1B0
        c.eax = R32(c.eax);  // 00580F23 mov eax, [eax]
        c.ecx = c.eax;  // 00580F25 mov ecx, eax
        Push(c, c.ecx);  // 00580F27 push ecx
        Push(c, 0x7513619u);  // 00580F28 push 0x7513619
        W32(c.esp + 0x1Cu, c.eax);  // 00580F2D mov [esp+0x1C], eax
        CallAt(c, R32(0x92233Cu), 0x00580F37);  // 00580F31 call [0x0092233C]
        c.esi = R32(0x921E54u);  // 00580F37 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 00580F3D mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 00580F43 add esi, 0xAE0
        c.esp = c.esp + 0xCu;  // 00580F49 add esp, 0x0C
        if (c.eax <= 0x4u) {  // 00580F4F jnbe 0x00580F5C
            Push(c, 0x8u);  // 00580F51 push 0x08
            Push(c, 0x5u);  // 00580F53 push 0x05
            c.ecx = c.esi;  // 00580F55 mov ecx, esi
            CallAt(c, 0x00015A90, 0x00580F5C);  // 00580F57 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00580F5C mov eax, [esi]
        c.eax = c.eax + 0x10u;  // 00580F5E add eax, 0x10
        c.eax = R32(c.eax);  // 00580F61 mov eax, [eax]
        Push(c, c.eax);  // 00580F63 push eax
        CallAt(c, 0x0011DB20, 0x00580F69);  // 00580F64 call 0x0011DB20
        c.esi = c.eax;  // 00580F69 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580F6B add esp, 0x04
        if (c.esi == c.ebx) {  // 00580F70 jnz 0x00580F77
            c.esi = 0x922E94u;  // 00580F72 mov esi, 0x922E94
        }
        Push(c, 0x36B205u);  // 00580F77 push 0x36B205
        c.ecx = c.esi;  // 00580F7C mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580F83);  // 00580F7E call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580F85 jnz 0x00580F9C
            c.edx = c.esp + 0x10u;  // 00580F87 lea edx, [esp+0x10]
            Push(c, c.edx);  // 00580F8B push edx
            Push(c, 0x36B205u);  // 00580F8C push 0x36B205
            c.ecx = c.esi;  // 00580F91 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 00580F93 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00580F9C);  // 00580F97 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00580F9C mov eax, [eax]
        Push(c, c.eax);  // 00580F9E push eax
        CallAt(c, 0x0011DB20, 0x00580FA4);  // 00580F9F call 0x0011DB20
        c.esi = c.eax;  // 00580FA4 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00580FA6 add esp, 0x04
        if (c.esi == c.ebx) {  // 00580FAB jnz 0x00580FB2
            c.esi = 0x922E94u;  // 00580FAD mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 00580FB2 push 0x890B89DE
        c.ecx = c.esi;  // 00580FB7 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00580FBE);  // 00580FB9 call 0x0011DB70
        if (c.eax == c.ebx) {  // 00580FC0 jnz 0x00580FD4
            c.eax = R32(0x922EC0u);  // 00580FC2 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00580FC7 push eax
            Push(c, 0x890B89DEu);  // 00580FC8 push 0x890B89DE
            c.ecx = c.esi;  // 00580FCD mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00580FD4);  // 00580FCF call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00580FD4 mov eax, [eax]
        Push(c, c.eax);  // 00580FD6 push eax
        Push(c, 0xCA3B9E50u);  // 00580FD7 push 0xCA3B9E50
        CallAt(c, R32(0x922338u), 0x00580FE2);  // 00580FDC call [0x00922338]
        c.esi = R32(0x921E54u);  // 00580FE2 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 00580FE8 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 00580FEE add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 00580FF4 add esp, 0x08
        if (c.eax <= 0x4u) {  // 00580FFA jnbe 0x00581007
            Push(c, 0x8u);  // 00580FFC push 0x08
            Push(c, 0x5u);  // 00580FFE push 0x05
            c.ecx = c.esi;  // 00581000 mov ecx, esi
            CallAt(c, 0x00015A90, 0x00581007);  // 00581002 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00581007 mov eax, [esi]
        c.eax = c.eax + 0x10u;  // 00581009 add eax, 0x10
        c.eax = R32(c.eax);  // 0058100C mov eax, [eax]
        Push(c, c.eax);  // 0058100E push eax
        CallAt(c, 0x0011DB20, 0x00581014);  // 0058100F call 0x0011DB20
        c.esi = c.eax;  // 00581014 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00581016 add esp, 0x04
        if (c.esi == c.ebx) {  // 0058101B jnz 0x00581022
            c.esi = 0x922E94u;  // 0058101D mov esi, 0x922E94
        }
        Push(c, 0x6FA29A7u);  // 00581022 push 0x6FA29A7
        c.ecx = c.esi;  // 00581027 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0058102E);  // 00581029 call 0x0011DB70
        if (c.eax == c.ebx) {  // 00581030 jnz 0x00581047
            c.eax = c.esp + 0x10u;  // 00581032 lea eax, [esp+0x10]
            Push(c, c.eax);  // 00581036 push eax
            Push(c, 0x6FA29A7u);  // 00581037 push 0x6FA29A7
            c.ecx = c.esi;  // 0058103C mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 0058103E mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x00581047);  // 00581042 call 0x00458E10
        }
        c.eax = R32(c.eax);  // 00581047 mov eax, [eax]
        Push(c, c.eax);  // 00581049 push eax
        CallAt(c, 0x0011DB20, 0x0058104F);  // 0058104A call 0x0011DB20
        c.esi = c.eax;  // 0058104F mov esi, eax
        c.esp = c.esp + 0x4u;  // 00581051 add esp, 0x04
        if (c.esi == c.ebx) {  // 00581056 jnz 0x0058105D
            c.esi = 0x922E94u;  // 00581058 mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 0058105D push 0x890B89DE
        c.ecx = c.esi;  // 00581062 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00581069);  // 00581064 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0058106B jnz 0x0058107F
            c.eax = R32(0x922EC0u);  // 0058106D mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00581072 push eax
            Push(c, 0x890B89DEu);  // 00581073 push 0x890B89DE
            c.ecx = c.esi;  // 00581078 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0058107F);  // 0058107A call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0058107F mov eax, [eax]
        Push(c, c.eax);  // 00581081 push eax
        Push(c, 0xCA3B9E51u);  // 00581082 push 0xCA3B9E51
        CallAt(c, R32(0x922338u), 0x0058108D);  // 00581087 call [0x00922338]
        c.esi = R32(0x921E54u);  // 0058108D mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 00581093 mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 00581099 add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 0058109F add esp, 0x08
        if (c.eax <= 0x4u) {  // 005810A5 jnbe 0x005810B2
            Push(c, 0x8u);  // 005810A7 push 0x08
            Push(c, 0x5u);  // 005810A9 push 0x05
            c.ecx = c.esi;  // 005810AB mov ecx, esi
            CallAt(c, 0x00015A90, 0x005810B2);  // 005810AD call 0x00015A90
        }
        c.eax = R32(c.esi);  // 005810B2 mov eax, [esi]
        c.eax = c.eax + 0x10u;  // 005810B4 add eax, 0x10
        c.eax = R32(c.eax);  // 005810B7 mov eax, [eax]
        Push(c, c.eax);  // 005810B9 push eax
        CallAt(c, 0x0011DB20, 0x005810BF);  // 005810BA call 0x0011DB20
        c.esi = c.eax;  // 005810BF mov esi, eax
        c.esp = c.esp + 0x4u;  // 005810C1 add esp, 0x04
        if (c.esi == c.ebx) {  // 005810C6 jnz 0x005810CD
            c.esi = 0x922E94u;  // 005810C8 mov esi, 0x922E94
        }
        Push(c, 0x71A29A7u);  // 005810CD push 0x71A29A7
        c.ecx = c.esi;  // 005810D2 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005810D9);  // 005810D4 call 0x0011DB70
        if (c.eax == c.ebx) {  // 005810DB jnz 0x005810F2
            c.ecx = c.esp + 0x10u;  // 005810DD lea ecx, [esp+0x10]
            Push(c, c.ecx);  // 005810E1 push ecx
            Push(c, 0x71A29A7u);  // 005810E2 push 0x71A29A7
            c.ecx = c.esi;  // 005810E7 mov ecx, esi
            W32(c.esp + 0x18u, c.ebx);  // 005810E9 mov [esp+0x18], ebx
            CallAt(c, 0x00458E10, 0x005810F2);  // 005810ED call 0x00458E10
        }
        c.eax = R32(c.eax);  // 005810F2 mov eax, [eax]
        Push(c, c.eax);  // 005810F4 push eax
        CallAt(c, 0x0011DB20, 0x005810FA);  // 005810F5 call 0x0011DB20
        c.esi = c.eax;  // 005810FA mov esi, eax
        c.esp = c.esp + 0x4u;  // 005810FC add esp, 0x04
        if (c.esi == c.ebx) {  // 00581101 jnz 0x00581108
            c.esi = 0x922E94u;  // 00581103 mov esi, 0x922E94
        }
        Push(c, 0x890B89DEu);  // 00581108 push 0x890B89DE
        c.ecx = c.esi;  // 0058110D mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00581114);  // 0058110F call 0x0011DB70
        if (c.eax == c.ebx) {  // 00581116 jnz 0x0058112A
            c.eax = R32(0x922EC0u);  // 00581118 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0058111D push eax
            Push(c, 0x890B89DEu);  // 0058111E push 0x890B89DE
            c.ecx = c.esi;  // 00581123 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0058112A);  // 00581125 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0058112A mov eax, [eax]
        Push(c, c.eax);  // 0058112C push eax
        Push(c, 0xCA3B9E52u);  // 0058112D push 0xCA3B9E52
        CallAt(c, R32(0x922338u), 0x00581138);  // 00581132 call [0x00922338]
        c.esi = R32(0x921E54u);  // 00581138 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xAE8u);  // 0058113E mov eax, [esi+0xAE8]
        c.esi = c.esi + 0xAE0u;  // 00581144 add esi, 0xAE0
        c.esp = c.esp + 0x8u;  // 0058114A add esp, 0x08
        if (c.eax <= 0x4u) {  // 00581150 jnbe 0x0058115D
            Push(c, 0x8u);  // 00581152 push 0x08
            Push(c, 0x5u);  // 00581154 push 0x05
            c.ecx = c.esi;  // 00581156 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0058115D);  // 00581158 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0058115D mov eax, [esi]
        c.edx = R32(c.eax + 0x10u);  // 0058115F mov edx, [eax+0x10]
        c.eax = c.eax + 0x10u;  // 00581162 add eax, 0x10
        Push(c, c.ecx);  // 00581165 push ecx
        c.ecx = c.esp;  // 00581166 mov ecx, esp
        W32(c.ecx, c.edx);  // 00581168 mov [ecx], edx
        CallAt(c, 0x0056B630, 0x0058116F);  // 0058116A call 0x0056B630
        c.eax = R32(c.eax);  // 0058116F mov eax, [eax]
        c.ecx = c.esp;  // 00581171 mov ecx, esp
        W32(c.ecx, c.eax);  // 00581173 mov [ecx], eax
        CallAt(c, 0x0056BAF0, 0x0058117A);  // 00581175 call 0x0056BAF0
        c.ecx = R32(c.eax);  // 0058117A mov ecx, [eax]
        Push(c, c.ecx);  // 0058117C push ecx
        Push(c, 0xCA3B9E53u);  // 0058117D push 0xCA3B9E53
        CallAt(c, R32(0x922338u), 0x00581188);  // 00581182 call [0x00922338]
        c.esp = c.esp + 0xCu;  // 00581188 add esp, 0x0C
        goto loc_0058119C;  // 0058118B jmp 0x0058119C
    }
    Push(c, c.ebx);  // 0058118D push ebx
    Push(c, 0x6A54367Eu);  // 0058118E push 0x6A54367E
    CallAt(c, R32(0x922338u), 0x00581199);  // 00581193 call [0x00922338]
    c.esp = c.esp + 0x8u;  // 00581199 add esp, 0x08
loc_0058119C:
    c.esi = R32(0x921E54u);  // 0058119C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 005811A2 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005811A8 add esi, 0xDB4
    if (c.eax <= c.ebx) {  // 005811B0 jnbe 0x005811BD
        Push(c, 0x4u);  // 005811B2 push 0x04
        Push(c, 0x1u);  // 005811B4 push 0x01
        c.ecx = c.esi;  // 005811B6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005811BD);  // 005811B8 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005811BD mov esi, [esi]
    c.edx = R32(c.esi);  // 005811BF mov edx, [esi]
    Push(c, c.ecx);  // 005811C1 push ecx
    c.eax = c.esp;  // 005811C2 mov eax, esp
    W32(c.eax, c.edx);  // 005811C4 mov [eax], edx
    CallAt(c, 0x0056B1B0, 0x005811CB);  // 005811C6 call 0x0056B1B0
    c.eax = R32(c.eax);  // 005811CB mov eax, [eax]
    Push(c, c.eax);  // 005811CD push eax
    Push(c, 0x7514E70u);  // 005811CE push 0x7514E70
    CallAt(c, R32(0x92233Cu), 0x005811D9);  // 005811D3 call [0x0092233C]
    c.esi = R32(0x921E54u);  // 005811D9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 005811DF mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005811E5 add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 005811EB add esp, 0x0C
    if (c.eax <= 0x1u) {  // 005811F1 jnbe 0x005811FE
        Push(c, 0x5u);  // 005811F3 push 0x05
        Push(c, 0x2u);  // 005811F5 push 0x02
        c.ecx = c.esi;  // 005811F7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005811FE);  // 005811F9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005811FE mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 00581200 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00581203 add eax, 0x04
    Push(c, c.ecx);  // 00581206 push ecx
    c.ecx = c.esp;  // 00581207 mov ecx, esp
    W32(c.ecx, c.edx);  // 00581209 mov [ecx], edx
    CallAt(c, 0x0056B1B0, 0x00581210);  // 0058120B call 0x0056B1B0
    c.eax = R32(c.eax);  // 00581210 mov eax, [eax]
    Push(c, c.eax);  // 00581212 push eax
    Push(c, 0x7514E71u);  // 00581213 push 0x7514E71
    CallAt(c, R32(0x92233Cu), 0x0058121E);  // 00581218 call [0x0092233C]
    c.esi = R32(0x921E54u);  // 0058121E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00581224 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 0058122A add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 00581230 add esp, 0x0C
    if (c.eax <= 0x2u) {  // 00581236 jnbe 0x00581242
        Push(c, 0x6u);  // 00581238 push 0x06
        Push(c, c.edi);  // 0058123A push edi
        c.ecx = c.esi;  // 0058123B mov ecx, esi
        CallAt(c, 0x00015A90, 0x00581242);  // 0058123D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00581242 mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 00581244 mov edx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 00581247 add eax, 0x08
    Push(c, c.ecx);  // 0058124A push ecx
    c.ecx = c.esp;  // 0058124B mov ecx, esp
    W32(c.ecx, c.edx);  // 0058124D mov [ecx], edx
    CallAt(c, 0x0056B1B0, 0x00581254);  // 0058124F call 0x0056B1B0
    c.eax = R32(c.eax);  // 00581254 mov eax, [eax]
    Push(c, c.eax);  // 00581256 push eax
    Push(c, 0x7514E72u);  // 00581257 push 0x7514E72
    CallAt(c, R32(0x92233Cu), 0x00581262);  // 0058125C call [0x0092233C]
    c.esi = R32(0x921E54u);  // 00581262 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00581268 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 0058126E add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 00581274 add esp, 0x0C
    if (c.eax <= c.edi) {  // 00581279 jnbe 0x00581285
        Push(c, c.ebp);  // 0058127B push ebp
        Push(c, 0x4u);  // 0058127C push 0x04
        c.ecx = c.esi;  // 0058127E mov ecx, esi
        CallAt(c, 0x00015A90, 0x00581285);  // 00581280 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00581285 mov eax, [esi]
    c.edx = R32(c.eax + 0xCu);  // 00581287 mov edx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 0058128A add eax, 0x0C
    Push(c, c.ecx);  // 0058128D push ecx
    c.ecx = c.esp;  // 0058128E mov ecx, esp
    W32(c.ecx, c.edx);  // 00581290 mov [ecx], edx
    CallAt(c, 0x0056B1B0, 0x00581297);  // 00581292 call 0x0056B1B0
    c.eax = R32(c.eax);  // 00581297 mov eax, [eax]
    Push(c, c.eax);  // 00581299 push eax
    Push(c, 0x7514E73u);  // 0058129A push 0x7514E73
    CallAt(c, R32(0x92233Cu), 0x005812A5);  // 0058129F call [0x0092233C]
    c.esi = R32(0x921E54u);  // 005812A5 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 005812AB mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005812B1 add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 005812B7 add esp, 0x0C
    if (c.eax <= 0x4u) {  // 005812BD jnbe 0x005812CA
        Push(c, 0x8u);  // 005812BF push 0x08
        Push(c, 0x5u);  // 005812C1 push 0x05
        c.ecx = c.esi;  // 005812C3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005812CA);  // 005812C5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005812CA mov eax, [esi]
    c.edx = R32(c.eax + 0x10u);  // 005812CC mov edx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 005812CF add eax, 0x10
    Push(c, c.ecx);  // 005812D2 push ecx
    c.ecx = c.esp;  // 005812D3 mov ecx, esp
    W32(c.ecx, c.edx);  // 005812D5 mov [ecx], edx
    CallAt(c, 0x0056B1B0, 0x005812DC);  // 005812D7 call 0x0056B1B0
    c.eax = R32(c.eax);  // 005812DC mov eax, [eax]
    Push(c, c.eax);  // 005812DE push eax
    Push(c, 0x7514E74u);  // 005812DF push 0x7514E74
    CallAt(c, R32(0x92233Cu), 0x005812EA);  // 005812E4 call [0x0092233C]
    c.esi = R32(0x921E54u);  // 005812EA mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 005812F0 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005812F6 add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 005812FC add esp, 0x0C
    ua = c.eax; ub = 0x5u;
    c.edi = 0x9u;  // 00581302 mov edi, 0x09
    if (ua <= ub) {  // 00581307 jnbe 0x00581313
        Push(c, c.edi);  // 00581309 push edi
        Push(c, 0x6u);  // 0058130A push 0x06
        c.ecx = c.esi;  // 0058130C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00581313);  // 0058130E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00581313 mov eax, [esi]
    c.edx = R32(c.eax + 0x14u);  // 00581315 mov edx, [eax+0x14]
    c.eax = c.eax + 0x14u;  // 00581318 add eax, 0x14
    Push(c, c.ecx);  // 0058131B push ecx
    c.ecx = c.esp;  // 0058131C mov ecx, esp
    W32(c.ecx, c.edx);  // 0058131E mov [ecx], edx
    CallAt(c, 0x0056B1B0, 0x00581325);  // 00581320 call 0x0056B1B0
    c.eax = R32(c.eax);  // 00581325 mov eax, [eax]
    Push(c, c.eax);  // 00581327 push eax
    Push(c, 0x7514E75u);  // 00581328 push 0x7514E75
    CallAt(c, R32(0x92233Cu), 0x00581333);  // 0058132D call [0x0092233C]
    c.esi = R32(0x921E54u);  // 00581333 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00581339 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 0058133F add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 00581345 add esp, 0x0C
    if (c.eax <= 0x6u) {  // 0058134B jnbe 0x00581357
        Push(c, 0xAu);  // 0058134D push 0x0A
        Push(c, c.ebp);  // 0058134F push ebp
        c.ecx = c.esi;  // 00581350 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00581357);  // 00581352 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00581357 mov eax, [esi]
    c.edx = R32(c.eax + 0x18u);  // 00581359 mov edx, [eax+0x18]
    c.eax = c.eax + 0x18u;  // 0058135C add eax, 0x18
    Push(c, c.ecx);  // 0058135F push ecx
    c.ecx = c.esp;  // 00581360 mov ecx, esp
    W32(c.ecx, c.edx);  // 00581362 mov [ecx], edx
    CallAt(c, 0x0056B1B0, 0x00581369);  // 00581364 call 0x0056B1B0
    c.eax = R32(c.eax);  // 00581369 mov eax, [eax]
    Push(c, c.eax);  // 0058136B push eax
    Push(c, 0x7514E76u);  // 0058136C push 0x7514E76
    CallAt(c, R32(0x92233Cu), 0x00581377);  // 00581371 call [0x0092233C]
    c.esi = R32(0x921E54u);  // 00581377 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 0058137D mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 00581383 add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 00581389 add esp, 0x0C
    if (c.eax <= c.ebp) {  // 0058138E jnbe 0x0058139B
        Push(c, 0xBu);  // 00581390 push 0x0B
        Push(c, 0x8u);  // 00581392 push 0x08
        c.ecx = c.esi;  // 00581394 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058139B);  // 00581396 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0058139B mov eax, [esi]
    c.edx = R32(c.eax + 0x1Cu);  // 0058139D mov edx, [eax+0x1C]
    c.eax = c.eax + 0x1Cu;  // 005813A0 add eax, 0x1C
    Push(c, c.ecx);  // 005813A3 push ecx
    c.ecx = c.esp;  // 005813A4 mov ecx, esp
    W32(c.ecx, c.edx);  // 005813A6 mov [ecx], edx
    CallAt(c, 0x0056B1B0, 0x005813AD);  // 005813A8 call 0x0056B1B0
    c.eax = R32(c.eax);  // 005813AD mov eax, [eax]
    Push(c, c.eax);  // 005813AF push eax
    Push(c, 0x7514E77u);  // 005813B0 push 0x7514E77
    CallAt(c, R32(0x92233Cu), 0x005813BB);  // 005813B5 call [0x0092233C]
    c.esi = R32(0x921E54u);  // 005813BB mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 005813C1 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005813C7 add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 005813CD add esp, 0x0C
    if (c.eax <= 0x8u) {  // 005813D3 jnbe 0x005813DF
        Push(c, 0xCu);  // 005813D5 push 0x0C
        Push(c, c.edi);  // 005813D7 push edi
        c.ecx = c.esi;  // 005813D8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005813DF);  // 005813DA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005813DF mov eax, [esi]
    c.edx = R32(c.eax + 0x20u);  // 005813E1 mov edx, [eax+0x20]
    c.eax = c.eax + 0x20u;  // 005813E4 add eax, 0x20
    Push(c, c.ecx);  // 005813E7 push ecx
    c.ecx = c.esp;  // 005813E8 mov ecx, esp
    W32(c.ecx, c.edx);  // 005813EA mov [ecx], edx
    CallAt(c, 0x0056B1B0, 0x005813F1);  // 005813EC call 0x0056B1B0
    c.eax = R32(c.eax);  // 005813F1 mov eax, [eax]
    Push(c, c.eax);  // 005813F3 push eax
    Push(c, 0x7514E78u);  // 005813F4 push 0x7514E78
    CallAt(c, R32(0x92233Cu), 0x005813FF);  // 005813F9 call [0x0092233C]
    c.esi = R32(0x921E54u);  // 005813FF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00581405 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 0058140B add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 00581411 add esp, 0x0C
    if (c.eax <= c.edi) {  // 00581416 jnbe 0x00581423
        Push(c, 0xDu);  // 00581418 push 0x0D
        Push(c, 0xAu);  // 0058141A push 0x0A
        c.ecx = c.esi;  // 0058141C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00581423);  // 0058141E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00581423 mov eax, [esi]
    c.edx = R32(c.eax + 0x24u);  // 00581425 mov edx, [eax+0x24]
    c.eax = c.eax + 0x24u;  // 00581428 add eax, 0x24
    Push(c, c.ecx);  // 0058142B push ecx
    c.ecx = c.esp;  // 0058142C mov ecx, esp
    W32(c.ecx, c.edx);  // 0058142E mov [ecx], edx
    CallAt(c, 0x0056B1B0, 0x00581435);  // 00581430 call 0x0056B1B0
    c.eax = R32(c.eax);  // 00581435 mov eax, [eax]
    Push(c, c.eax);  // 00581437 push eax
    Push(c, 0x7514E79u);  // 00581438 push 0x7514E79
    CallAt(c, R32(0x92233Cu), 0x00581443);  // 0058143D call [0x0092233C]
    c.esi = R32(0x921E54u);  // 00581443 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00581449 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 0058144F add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 00581455 add esp, 0x0C
    if (c.eax <= c.ebx) {  // 0058145A jnbe 0x00581467
        Push(c, 0x4u);  // 0058145C push 0x04
        Push(c, 0x1u);  // 0058145E push 0x01
        c.ecx = c.esi;  // 00581460 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00581467);  // 00581462 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00581467 mov esi, [esi]
    Push(c, c.ecx);  // 00581469 push ecx
    c.ecx = R32(c.esi);  // 0058146A mov ecx, [esi]
    c.eax = c.esp;  // 0058146C mov eax, esp
    W32(c.eax, c.ecx);  // 0058146E mov [eax], ecx
    CallAt(c, 0x0056BAF0, 0x00581475);  // 00581470 call 0x0056BAF0
    c.edx = R32(c.eax);  // 00581475 mov edx, [eax]
    Push(c, c.edx);  // 00581477 push edx
    Push(c, 0x19E50u);  // 00581478 push 0x19E50
    CallAt(c, R32(0x922338u), 0x00581483);  // 0058147D call [0x00922338]
    c.esi = R32(0x921E54u);  // 00581483 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00581489 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 0058148F add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 00581495 add esp, 0x0C
    if (c.eax <= 0x1u) {  // 0058149B jnbe 0x005814A8
        Push(c, 0x5u);  // 0058149D push 0x05
        Push(c, 0x2u);  // 0058149F push 0x02
        c.ecx = c.esi;  // 005814A1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005814A8);  // 005814A3 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005814A8 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 005814AA add eax, 0x04
    c.eax = R32(c.eax);  // 005814AD mov eax, [eax]
    Push(c, c.ecx);  // 005814AF push ecx
    c.ecx = c.esp;  // 005814B0 mov ecx, esp
    W32(c.ecx, c.eax);  // 005814B2 mov [ecx], eax
    CallAt(c, 0x0056BAF0, 0x005814B9);  // 005814B4 call 0x0056BAF0
    c.ecx = R32(c.eax);  // 005814B9 mov ecx, [eax]
    Push(c, c.ecx);  // 005814BB push ecx
    Push(c, 0x19E51u);  // 005814BC push 0x19E51
    CallAt(c, R32(0x922338u), 0x005814C7);  // 005814C1 call [0x00922338]
    c.esi = R32(0x921E54u);  // 005814C7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 005814CD mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005814D3 add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 005814D9 add esp, 0x0C
    if (c.eax <= 0x2u) {  // 005814DF jnbe 0x005814EC
        Push(c, 0x6u);  // 005814E1 push 0x06
        Push(c, 0x3u);  // 005814E3 push 0x03
        c.ecx = c.esi;  // 005814E5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005814EC);  // 005814E7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005814EC mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 005814EE mov edx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 005814F1 add eax, 0x08
    Push(c, c.ecx);  // 005814F4 push ecx
    c.ecx = c.esp;  // 005814F5 mov ecx, esp
    W32(c.ecx, c.edx);  // 005814F7 mov [ecx], edx
    CallAt(c, 0x0056BAF0, 0x005814FE);  // 005814F9 call 0x0056BAF0
    c.eax = R32(c.eax);  // 005814FE mov eax, [eax]
    Push(c, c.eax);  // 00581500 push eax
    Push(c, 0x19E52u);  // 00581501 push 0x19E52
    CallAt(c, R32(0x922338u), 0x0058150C);  // 00581506 call [0x00922338]
    c.esi = R32(0x921E54u);  // 0058150C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00581512 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 00581518 add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 0058151E add esp, 0x0C
    if (c.eax <= 0x3u) {  // 00581524 jnbe 0x00581530
        Push(c, c.ebp);  // 00581526 push ebp
        Push(c, 0x4u);  // 00581527 push 0x04
        c.ecx = c.esi;  // 00581529 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00581530);  // 0058152B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00581530 mov eax, [esi]
    c.edx = R32(c.eax + 0xCu);  // 00581532 mov edx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 00581535 add eax, 0x0C
    Push(c, c.ecx);  // 00581538 push ecx
    c.ecx = c.esp;  // 00581539 mov ecx, esp
    W32(c.ecx, c.edx);  // 0058153B mov [ecx], edx
    CallAt(c, 0x0056BAF0, 0x00581542);  // 0058153D call 0x0056BAF0
    c.eax = R32(c.eax);  // 00581542 mov eax, [eax]
    Push(c, c.eax);  // 00581544 push eax
    Push(c, 0x19E53u);  // 00581545 push 0x19E53
    CallAt(c, R32(0x922338u), 0x00581550);  // 0058154A call [0x00922338]
    c.esi = R32(0x921E54u);  // 00581550 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00581556 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 0058155C add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 00581562 add esp, 0x0C
    if (c.eax <= 0x4u) {  // 00581568 jnbe 0x00581575
        Push(c, 0x8u);  // 0058156A push 0x08
        Push(c, 0x5u);  // 0058156C push 0x05
        c.ecx = c.esi;  // 0058156E mov ecx, esi
        CallAt(c, 0x00015A90, 0x00581575);  // 00581570 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00581575 mov eax, [esi]
    c.edx = R32(c.eax + 0x10u);  // 00581577 mov edx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 0058157A add eax, 0x10
    Push(c, c.ecx);  // 0058157D push ecx
    c.ecx = c.esp;  // 0058157E mov ecx, esp
    W32(c.ecx, c.edx);  // 00581580 mov [ecx], edx
    CallAt(c, 0x0056BAF0, 0x00581587);  // 00581582 call 0x0056BAF0
    c.eax = R32(c.eax);  // 00581587 mov eax, [eax]
    Push(c, c.eax);  // 00581589 push eax
    Push(c, 0x19E54u);  // 0058158A push 0x19E54
    CallAt(c, R32(0x922338u), 0x00581595);  // 0058158F call [0x00922338]
    c.esi = R32(0x921E54u);  // 00581595 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 0058159B mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005815A1 add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 005815A7 add esp, 0x0C
    if (c.eax <= 0x5u) {  // 005815AD jnbe 0x005815B9
        Push(c, c.edi);  // 005815AF push edi
        Push(c, 0x6u);  // 005815B0 push 0x06
        c.ecx = c.esi;  // 005815B2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005815B9);  // 005815B4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005815B9 mov eax, [esi]
    c.edx = R32(c.eax + 0x14u);  // 005815BB mov edx, [eax+0x14]
    c.eax = c.eax + 0x14u;  // 005815BE add eax, 0x14
    Push(c, c.ecx);  // 005815C1 push ecx
    c.ecx = c.esp;  // 005815C2 mov ecx, esp
    W32(c.ecx, c.edx);  // 005815C4 mov [ecx], edx
    CallAt(c, 0x0056BAF0, 0x005815CB);  // 005815C6 call 0x0056BAF0
    c.eax = R32(c.eax);  // 005815CB mov eax, [eax]
    Push(c, c.eax);  // 005815CD push eax
    Push(c, 0x19E55u);  // 005815CE push 0x19E55
    CallAt(c, R32(0x922338u), 0x005815D9);  // 005815D3 call [0x00922338]
    c.esi = R32(0x921E54u);  // 005815D9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 005815DF mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005815E5 add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 005815EB add esp, 0x0C
    if (c.eax <= 0x6u) {  // 005815F1 jnbe 0x005815FD
        Push(c, 0xAu);  // 005815F3 push 0x0A
        Push(c, c.ebp);  // 005815F5 push ebp
        c.ecx = c.esi;  // 005815F6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005815FD);  // 005815F8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005815FD mov eax, [esi]
    c.edx = R32(c.eax + 0x18u);  // 005815FF mov edx, [eax+0x18]
    c.eax = c.eax + 0x18u;  // 00581602 add eax, 0x18
    Push(c, c.ecx);  // 00581605 push ecx
    c.ecx = c.esp;  // 00581606 mov ecx, esp
    W32(c.ecx, c.edx);  // 00581608 mov [ecx], edx
    CallAt(c, 0x0056BAF0, 0x0058160F);  // 0058160A call 0x0056BAF0
    c.eax = R32(c.eax);  // 0058160F mov eax, [eax]
    Push(c, c.eax);  // 00581611 push eax
    Push(c, 0x19E56u);  // 00581612 push 0x19E56
    CallAt(c, R32(0x922338u), 0x0058161D);  // 00581617 call [0x00922338]
    c.esi = R32(0x921E54u);  // 0058161D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00581623 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 00581629 add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 0058162F add esp, 0x0C
    if (c.eax <= c.ebp) {  // 00581634 jnbe 0x00581641
        Push(c, 0xBu);  // 00581636 push 0x0B
        Push(c, 0x8u);  // 00581638 push 0x08
        c.ecx = c.esi;  // 0058163A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00581641);  // 0058163C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00581641 mov eax, [esi]
    c.edx = R32(c.eax + 0x1Cu);  // 00581643 mov edx, [eax+0x1C]
    c.eax = c.eax + 0x1Cu;  // 00581646 add eax, 0x1C
    Push(c, c.ecx);  // 00581649 push ecx
    c.ecx = c.esp;  // 0058164A mov ecx, esp
    W32(c.ecx, c.edx);  // 0058164C mov [ecx], edx
    CallAt(c, 0x0056BAF0, 0x00581653);  // 0058164E call 0x0056BAF0
    c.eax = R32(c.eax);  // 00581653 mov eax, [eax]
    Push(c, c.eax);  // 00581655 push eax
    Push(c, 0x19E57u);  // 00581656 push 0x19E57
    CallAt(c, R32(0x922338u), 0x00581661);  // 0058165B call [0x00922338]
    c.esi = R32(0x921E54u);  // 00581661 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00581667 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 0058166D add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 00581673 add esp, 0x0C
    if (c.eax <= 0x8u) {  // 00581679 jnbe 0x00581685
        Push(c, 0xCu);  // 0058167B push 0x0C
        Push(c, c.edi);  // 0058167D push edi
        c.ecx = c.esi;  // 0058167E mov ecx, esi
        CallAt(c, 0x00015A90, 0x00581685);  // 00581680 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00581685 mov eax, [esi]
    c.edx = R32(c.eax + 0x20u);  // 00581687 mov edx, [eax+0x20]
    c.eax = c.eax + 0x20u;  // 0058168A add eax, 0x20
    Push(c, c.ecx);  // 0058168D push ecx
    c.ecx = c.esp;  // 0058168E mov ecx, esp
    W32(c.ecx, c.edx);  // 00581690 mov [ecx], edx
    CallAt(c, 0x0056BAF0, 0x00581697);  // 00581692 call 0x0056BAF0
    c.eax = R32(c.eax);  // 00581697 mov eax, [eax]
    Push(c, c.eax);  // 00581699 push eax
    Push(c, 0x19E58u);  // 0058169A push 0x19E58
    CallAt(c, R32(0x922338u), 0x005816A5);  // 0058169F call [0x00922338]
    c.esi = R32(0x921E54u);  // 005816A5 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 005816AB mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005816B1 add esi, 0xDB4
    c.esp = c.esp + 0xCu;  // 005816B7 add esp, 0x0C
    if (c.eax <= c.edi) {  // 005816BC jnbe 0x005816C9
        Push(c, 0xDu);  // 005816BE push 0x0D
        Push(c, 0xAu);  // 005816C0 push 0x0A
        c.ecx = c.esi;  // 005816C2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005816C9);  // 005816C4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005816C9 mov eax, [esi]
    c.edx = R32(c.eax + 0x24u);  // 005816CB mov edx, [eax+0x24]
    c.eax = c.eax + 0x24u;  // 005816CE add eax, 0x24
    Push(c, c.ecx);  // 005816D1 push ecx
    c.ecx = c.esp;  // 005816D2 mov ecx, esp
    W32(c.ecx, c.edx);  // 005816D4 mov [ecx], edx
    CallAt(c, 0x0056BAF0, 0x005816DB);  // 005816D6 call 0x0056BAF0
    c.eax = R32(c.eax);  // 005816DB mov eax, [eax]
    Push(c, c.eax);  // 005816DD push eax
    Push(c, 0x19E59u);  // 005816DE push 0x19E59
    CallAt(c, R32(0x922338u), 0x005816E9);  // 005816E3 call [0x00922338]
    c.ecx = R32(0x921E54u);  // 005816E9 mov ecx, [0x00921E54]
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0xD3Cu)));  // 005816EF cvtsi2ss xmm0, [ecx+0xD3C]
    c.esp = c.esp + 0x8u;  // 005816F7 add esp, 0x08
    W32(c.esp, c.xmm[0].u[0]);  // 005816FA movss [esp], xmm0
    Push(c, 0x7514E50u);  // 005816FF push 0x7514E50
    CallAt(c, R32(0x92233Cu), 0x0058170A);  // 00581704 call [0x0092233C]
    c.edx = R32(0x921E54u);  // 0058170A mov edx, [0x00921E54]
    c.xmm[0].f[0] = float(int32_t(R32(c.edx + 0xDD4u)));  // 00581710 cvtsi2ss xmm0, [edx+0xDD4]
    c.esp = c.esp + 0x4u;  // 00581718 add esp, 0x04
    W32(c.esp, c.xmm[0].u[0]);  // 0058171B movss [esp], xmm0
    Push(c, 0x7514E51u);  // 00581720 push 0x7514E51
    CallAt(c, R32(0x92233Cu), 0x0058172B);  // 00581725 call [0x0092233C]
    c.eax = R32(0x921E54u);  // 0058172B mov eax, [0x00921E54]
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x98Cu)));  // 00581730 cvtsi2ss xmm0, [eax+0x98C]
    c.esp = c.esp + 0x4u;  // 00581738 add esp, 0x04
    W32(c.esp, c.xmm[0].u[0]);  // 0058173B movss [esp], xmm0
    Push(c, 0x7514E52u);  // 00581740 push 0x7514E52
    CallAt(c, R32(0x92233Cu), 0x0058174B);  // 00581745 call [0x0092233C]
    c.ecx = R32(0x921E54u);  // 0058174B mov ecx, [0x00921E54]
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0xB2Cu)));  // 00581751 cvtsi2ss xmm0, [ecx+0xB2C]
    c.esp = c.esp + 0x4u;  // 00581759 add esp, 0x04
    W32(c.esp, c.xmm[0].u[0]);  // 0058175C movss [esp], xmm0
    Push(c, 0x7514E53u);  // 00581761 push 0x7514E53
    CallAt(c, R32(0x92233Cu), 0x0058176C);  // 00581766 call [0x0092233C]
    c.edx = R32(0x921E54u);  // 0058176C mov edx, [0x00921E54]
    c.xmm[0].f[0] = float(int32_t(R32(c.edx + 0xDC4u)));  // 00581772 cvtsi2ss xmm0, [edx+0xDC4]
    c.esp = c.esp + 0x4u;  // 0058177A add esp, 0x04
    W32(c.esp, c.xmm[0].u[0]);  // 0058177D movss [esp], xmm0
    Push(c, 0x7514E54u);  // 00581782 push 0x7514E54
    CallAt(c, R32(0x92233Cu), 0x0058178D);  // 00581787 call [0x0092233C]
    c.eax = R32(0x921E54u);  // 0058178D mov eax, [0x00921E54]
    c.ecx = uint32_t(R8(c.eax + 0x8F8u));  // 00581792 movzx ecx, byte ptr [eax+0x8F8]
    c.esp = c.esp + 0x4u;  // 00581799 add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0058179C cvtsi2ss xmm0, ecx
    W32(c.esp, c.xmm[0].u[0]);  // 005817A0 movss [esp], xmm0
    Push(c, 0x7514E55u);  // 005817A5 push 0x7514E55
    CallAt(c, R32(0x92233Cu), 0x005817B0);  // 005817AA call [0x0092233C]
    c.esp = c.esp + 0x8u;  // 005817B0 add esp, 0x08
    c.edi = Pop(c);  // 005817B3 pop edi
    c.esi = Pop(c);  // 005817B4 pop esi
    c.ebp = Pop(c);  // 005817B5 pop ebp
    c.ebx = Pop(c);  // 005817B6 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005817B7 add esp, 0x1C
    return Ret(c);  // 005817BA ret
}

// BroLvl_liberator_LookupThreadInfoByHash (0058ED20): a piece of FUN_0058e1a0 (+0xB80); the level's script thread for a name hash: its function and arguments written through the out pointers (a search tree of compares); a loop
void BroLvl_liberator_LookupThreadInfoByHash(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0058ED20 mov eax, [esp+0x04]
    if (c.eax > 0x80BDB846u) goto loc_0058FD02;  // 0058ED29 jnbe 0x0058FD02
    if (c.eax == 0x80BDB846u) goto loc_0058EE94;  // 0058ED2F jz 0x0058EE94
    if (c.eax > 0x2F31323Bu) goto loc_0058F6E6;  // 0058ED3A jnbe 0x0058F6E6
    if (c.eax == 0x2F31323Bu) goto loc_0058F6A9;  // 0058ED40 jz 0x0058F6A9
    if (c.eax > 0x1666E7CFu) goto loc_0058F36B;  // 0058ED4B jnbe 0x0058F36B
    if (c.eax == 0x1666E7CFu) goto loc_0058EFCB;  // 0058ED51 jz 0x0058EFCB
    if (c.eax > 0x6FA29A7u) goto loc_0058F15C;  // 0058ED5C jnbe 0x0058F15C
    if (c.eax == 0x6FA29A7u) goto loc_0058EE51;  // 0058ED62 jz 0x0058EE51
    if (c.eax > 0x2F1DFC6u) goto loc_0058F004;  // 0058ED6D jnbe 0x0058F004
    if (c.eax == 0x2F1DFC6u) goto loc_0058EF90;  // 0058ED73 jz 0x0058EF90
    if (c.eax > 0x3768B8u) goto loc_0058EED1;  // 0058ED7E jnbe 0x0058EED1
    if (c.eax == 0x3768B8u) goto loc_0058EF90;  // 0058ED84 jz 0x0058EF90
    if (c.eax > 0x325B53u) goto loc_0058EE34;  // 0058ED8F jnbe 0x0058EE34
    if (c.eax == 0x325B53u) goto loc_0058EDB4;  // 0058ED95 jz 0x0058EDB4
    if (c.eax == 0xC44u) goto loc_0058EF90;  // 0058ED9C jz 0x0058EF90
    if (c.eax == 0x1B227u) goto loc_0058EDF7;  // 0058EDA7 jz 0x0058EDF7
    ua = c.eax; ub = 0x30B1C2u;  // 0058EDA9 cmp eax, 0x30B1C2
loc_0058EDAE:
    if (ua != ub) goto loc_0058EFC8;  // 0058EDAE jnz 0x0058EFC8 (the zero flag of the cmp or test before each way in)
loc_0058EDB4:
    c.eax = R32(c.esp + 0x8u);  // 0058EDB4 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0058EDBA jz 0x0058EDC2
        W32(c.eax, 0x0u);  // 0058EDBC mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0058EDC2 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0058EDC8 jz 0x0058EDD0
        W32(c.eax, 0x45CFD0u);  // 0058EDCA mov dword ptr [eax], 0x45CFD0
    }
    c.eax = R32(c.esp + 0x10u);  // 0058EDD0 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0058EDD6 jz 0x0058EDDE
        W32(c.eax, 0x0u);  // 0058EDD8 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0058EDDE mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 0058EDE4 jz 0x0058EFC8
    W32(c.eax, 0x45E330u);  // 0058EDEA mov dword ptr [eax], 0x45E330
    return Ret(c);  // 0058EDF0 ret
loc_0058EDF1:
    if (ua != ub) goto loc_0058EFC8;  // 0058EDF1 jnz 0x0058EFC8 (the zero flag of the cmp or test before each way in)
loc_0058EDF7:
    c.eax = R32(c.esp + 0x8u);  // 0058EDF7 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0058EDFD jz 0x0058EE05
        W32(c.eax, 0x0u);  // 0058EDFF mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0058EE05 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0058EE0B jz 0x0058EE13
        W32(c.eax, 0x458E40u);  // 0058EE0D mov dword ptr [eax], 0x458E40
    }
    c.eax = R32(c.esp + 0x10u);  // 0058EE13 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0058EE19 jz 0x0058EE21
        W32(c.eax, 0x0u);  // 0058EE1B mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0058EE21 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 0058EE27 jz 0x0058EFC8
    W32(c.eax, 0x458F20u);  // 0058EE2D mov dword ptr [eax], 0x458F20
    return Ret(c);  // 0058EE33 ret
loc_0058EE34:
    if (c.eax == 0x339844u) goto loc_0058EE94;  // 0058EE39 jz 0x0058EE94
    if (c.eax == 0x35AAF3u) goto loc_0058EF90;  // 0058EE40 jz 0x0058EF90
    ua = c.eax; ub = 0x36B205u;  // 0058EE46 cmp eax, 0x36B205
loc_0058EE4B:
    if (ua != ub) goto loc_0058EFC8;  // 0058EE4B jnz 0x0058EFC8 (the zero flag of the cmp or test before each way in)
loc_0058EE51:
    c.eax = R32(c.esp + 0x8u);  // 0058EE51 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0058EE57 jz 0x0058EE5F
        W32(c.eax, 0x0u);  // 0058EE59 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0058EE5F mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0058EE65 jz 0x0058EE6D
        W32(c.eax, 0x458F30u);  // 0058EE67 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0058EE6D mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0058EE73 jz 0x0058EE7B
        W32(c.eax, 0x0u);  // 0058EE75 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0058EE7B mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 0058EE81 jz 0x0058EFC8
    W32(c.eax, 0x458EC0u);  // 0058EE87 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0058EE8D ret
loc_0058EE8E:
    if (ua != ub) goto loc_0058EFC8;  // 0058EE8E jnz 0x0058EFC8 (the zero flag of the cmp or test before each way in)
loc_0058EE94:
    c.eax = R32(c.esp + 0x8u);  // 0058EE94 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0058EE9A jz 0x0058EEA2
        W32(c.eax, 0x0u);  // 0058EE9C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0058EEA2 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0058EEA8 jz 0x0058EEB0
        W32(c.eax, 0x458E20u);  // 0058EEAA mov dword ptr [eax], 0x458E20
    }
    c.eax = R32(c.esp + 0x10u);  // 0058EEB0 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0058EEB6 jz 0x0058EEBE
        W32(c.eax, 0x0u);  // 0058EEB8 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0058EEBE mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 0058EEC4 jz 0x0058EFC8
    W32(c.eax, 0x458EC0u);  // 0058EECA mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0058EED0 ret
loc_0058EED1:
    if (c.eax > 0x3B894Cu) goto loc_0058EF7B;  // 0058EED6 jnbe 0x0058EF7B
    if (c.eax == 0x3B894Cu) goto loc_0058EE51;  // 0058EEDC jz 0x0058EE51
    if (c.eax == 0x382B25u) goto loc_0058EF90;  // 0058EEE7 jz 0x0058EF90
    if (c.eax == 0x38B194u) goto loc_0058EF42;  // 0058EEF2 jz 0x0058EF42
    ua = c.eax; ub = 0x398AE8u;  // 0058EEF4 cmp eax, 0x398AE8
loc_0058EEF9:
    if (ua != ub) goto loc_0058EFC8;  // 0058EEF9 jnz 0x0058EFC8 (the zero flag of the cmp or test before each way in)
loc_0058EEFF:
    c.eax = R32(c.esp + 0x8u);  // 0058EEFF mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0058EF05 jz 0x0058EF0D
        W32(c.eax, 0x0u);  // 0058EF07 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0058EF0D mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0058EF13 jz 0x0058EF1B
        W32(c.eax, 0x458F30u);  // 0058EF15 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0058EF1B mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0058EF21 jz 0x0058EF29
        W32(c.eax, 0x0u);  // 0058EF23 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0058EF29 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 0058EF2F jz 0x0058EFC8
    W32(c.eax, 0x458EC0u);  // 0058EF35 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0058EF3B ret
loc_0058EF3C:
    if (ua != ub) goto loc_0058EFC8;  // 0058EF3C jnz 0x0058EFC8 (the zero flag of the cmp or test before each way in)
loc_0058EF42:
    c.eax = R32(c.esp + 0x8u);  // 0058EF42 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0058EF48 jz 0x0058EF50
        W32(c.eax, 0x0u);  // 0058EF4A mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0058EF50 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0058EF56 jz 0x0058EF5E
        W32(c.eax, 0x458F30u);  // 0058EF58 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0058EF5E mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0058EF64 jz 0x0058EF6C
        W32(c.eax, 0x0u);  // 0058EF66 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0058EF6C mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 0058EF72 jz 0x0058EFC8
    W32(c.eax, 0x458EC0u);  // 0058EF74 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0058EF7A ret
loc_0058EF7B:
    if (c.eax == 0x1757A0Eu) goto loc_0058EFCB;  // 0058EF80 jz 0x0058EFCB
    if (c.eax == 0x26E8E55u) goto loc_0058EF90;  // 0058EF87 jz 0x0058EF90
    ua = c.eax; ub = 0x2D62A20u;  // 0058EF89 cmp eax, 0x2D62A20
loc_0058EF8E:
    if (ua != ub) goto loc_0058EFC8;  // 0058EF8E jnz 0x0058EFC8 (the zero flag of the cmp or test before each way in)
loc_0058EF90:
    c.eax = R32(c.esp + 0x8u);  // 0058EF90 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0058EF96 jz 0x0058EF9E
        W32(c.eax, 0x11DA60u);  // 0058EF98 mov dword ptr [eax], 0x11DA60
    }
    c.eax = R32(c.esp + 0xCu);  // 0058EF9E mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0058EFA4 jz 0x0058EFAC
        W32(c.eax, 0x458F30u);  // 0058EFA6 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0058EFAC mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0058EFB2 jz 0x0058EFBA
        W32(c.eax, 0x11DA70u);  // 0058EFB4 mov dword ptr [eax], 0x11DA70
    }
    c.eax = R32(c.esp + 0x14u);  // 0058EFBA mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 0058EFC0 jz 0x0058EFC8
    W32(c.eax, 0x458EC0u);  // 0058EFC2 mov dword ptr [eax], 0x458EC0
loc_0058EFC8:
    return Ret(c);  // 0058EFC8 ret
loc_0058EFC9:
    if (ua != ub) goto loc_0058EFC8;  // 0058EFC9 jnz 0x0058EFC8 (the zero flag of the cmp or test before each way in)
loc_0058EFCB:
    c.eax = R32(c.esp + 0x8u);  // 0058EFCB mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0058EFD1 jz 0x0058EFD9
        W32(c.eax, 0x11DA40u);  // 0058EFD3 mov dword ptr [eax], 0x11DA40
    }
    c.eax = R32(c.esp + 0xCu);  // 0058EFD9 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0058EFDF jz 0x0058EFE7
        W32(c.eax, 0x458ED0u);  // 0058EFE1 mov dword ptr [eax], 0x458ED0
    }
    c.eax = R32(c.esp + 0x10u);  // 0058EFE7 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0058EFED jz 0x0058EFF5
        W32(c.eax, 0x11DA90u);  // 0058EFEF mov dword ptr [eax], 0x11DA90
    }
    c.eax = R32(c.esp + 0x14u);  // 0058EFF5 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 0058EFFB jz 0x0058EFC8
    W32(c.eax, 0x458EC0u);  // 0058EFFD mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0058F003 ret
loc_0058F004:
    if (c.eax > 0x605894Eu) goto loc_0058F117;  // 0058F009 jnbe 0x0058F117
    if (c.eax == 0x605894Eu) goto loc_0058EDB4;  // 0058F00F jz 0x0058EDB4
    if (c.eax > 0x5903940u) goto loc_0058F0B9;  // 0058F01A jnbe 0x0058F0B9
    if (c.eax == 0x5903940u) goto loc_0058EF90;  // 0058F020 jz 0x0058EF90
    if (c.eax == 0x3375C37u) goto loc_0058EF90;  // 0058F02B jz 0x0058EF90
    if (c.eax == 0x5374CC6u) goto loc_0058F07C;  // 0058F036 jz 0x0058F07C
    if (c.eax != 0x53FE992u) goto loc_0058EFC8;  // 0058F03D jnz 0x0058EFC8
    c.eax = R32(c.esp + 0x8u);  // 0058F03F mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0058F045 jz 0x0058F04D
        W32(c.eax, 0x0u);  // 0058F047 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0058F04D mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0058F053 jz 0x0058F05B
        W32(c.eax, 0x45E600u);  // 0058F055 mov dword ptr [eax], 0x45E600
    }
    c.eax = R32(c.esp + 0x10u);  // 0058F05B mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0058F061 jz 0x0058F069
        W32(c.eax, 0x0u);  // 0058F063 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0058F069 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 0058F06F jz 0x0058EFC8
    W32(c.eax, 0x45E660u);  // 0058F075 mov dword ptr [eax], 0x45E660
    return Ret(c);  // 0058F07B ret
loc_0058F07C:
    c.eax = R32(c.esp + 0x8u);  // 0058F07C mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0058F082 jz 0x0058F08A
        W32(c.eax, 0x0u);  // 0058F084 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0058F08A mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0058F090 jz 0x0058F098
        W32(c.eax, 0x458F30u);  // 0058F092 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0058F098 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0058F09E jz 0x0058F0A6
        W32(c.eax, 0x0u);  // 0058F0A0 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0058F0A6 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 0058F0AC jz 0x0058EFC8
    W32(c.eax, 0x458EC0u);  // 0058F0B2 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0058F0B8 ret
loc_0058F0B9:
    if (c.eax == 0x5A82FEDu) goto loc_0058EF90;  // 0058F0BE jz 0x0058EF90
    if (c.eax == 0x5C4CEB7u) goto loc_0058EDB4;  // 0058F0C9 jz 0x0058EDB4
    ua = c.eax; ub = 0x5D2529Au;  // 0058F0CF cmp eax, 0x5D2529A
loc_0058F0D4:
    if (ua != ub) goto loc_0058EFC8;  // 0058F0D4 jnz 0x0058EFC8 (the zero flag of the cmp or test before each way in)
loc_0058F0DA:
    c.eax = R32(c.esp + 0x8u);  // 0058F0DA mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0058F0E0 jz 0x0058F0E8
        W32(c.eax, 0x11EFC0u);  // 0058F0E2 mov dword ptr [eax], 0x11EFC0
    }
    c.eax = R32(c.esp + 0xCu);  // 0058F0E8 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0058F0EE jz 0x0058F0F6
        W32(c.eax, 0x458E70u);  // 0058F0F0 mov dword ptr [eax], 0x458E70
    }
    c.eax = R32(c.esp + 0x10u);  // 0058F0F6 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0058F0FC jz 0x0058F104
        W32(c.eax, 0x11DAC0u);  // 0058F0FE mov dword ptr [eax], 0x11DAC0
    }
    c.eax = R32(c.esp + 0x14u);  // 0058F104 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 0058F10A jz 0x0058EFC8
    W32(c.eax, 0x45BC10u);  // 0058F110 mov dword ptr [eax], 0x45BC10
    return Ret(c);  // 0058F116 ret
loc_0058F117:
    if (c.eax <= 0x6ED1731u) {  // 0058F11C jnbe 0x0058F140
        if (c.eax == 0x6ED1731u) goto loc_0058EF90;  // 0058F11E jz 0x0058EF90
        if (c.eax == 0x62BEA65u) goto loc_0058F0DA;  // 0058F129 jz 0x0058F0DA
        if (c.eax == 0x648B2D0u) goto loc_0058EF90;  // 0058F130 jz 0x0058EF90
    ua = c.eax; ub = 0x6A68A23u;  // 0058F136 cmp eax, 0x6A68A23
        goto loc_0058EE8E;  // 0058F13B jmp 0x0058EE8E
    }
    ua = c.eax; ub = 0x6ED1732u;
    c.eax = c.eax - 0x6ED1732u;  // 0058F140 sub eax, 0x6ED1732
    if (ua == ub) goto loc_0058EF90;  // 0058F145 jz 0x0058EF90
    c.eax = c.eax - 1u;  // 0058F14B dec eax
    if (c.eax == 0) goto loc_0058EF90;  // 0058F14C jz 0x0058EF90
    c.eax = c.eax - 0x91B40u;  // 0058F152 sub eax, 0x91B40
    ua = c.eax; ub = 0u;  // 0058F152 sub eax, 0x91B40 (the zero flag of its result)
    goto loc_0058EF8E;  // 0058F157 jmp 0x0058EF8E
loc_0058F15C:
    if (c.eax > 0xCCEE5C1u) goto loc_0058F28B;  // 0058F161 jnbe 0x0058F28B
    if (c.eax == 0xCCEE5C1u) goto loc_0058F24E;  // 0058F167 jz 0x0058F24E
    if (c.eax <= 0x881AAD6u) {  // 0058F172 jnbe 0x0058F1C7
        if (c.eax == 0x881AAD6u) goto loc_0058EF90;  // 0058F174 jz 0x0058EF90
        if (c.eax <= 0x718B2C3u) {  // 0058F17F jnbe 0x0058F1A7
            if (c.eax == 0x718B2C3u) goto loc_0058EE94;  // 0058F181 jz 0x0058EE94
            if (c.eax == 0x70009E5u) goto loc_0058EFCB;  // 0058F18C jz 0x0058EFCB
            if (c.eax == 0x7095844u) goto loc_0058EF90;  // 0058F197 jz 0x0058EF90
    ua = c.eax; ub = 0x70B8A34u;  // 0058F19D cmp eax, 0x70B8A34
            goto loc_0058EF8E;  // 0058F1A2 jmp 0x0058EF8E
        }
        if (c.eax == 0x71A29A7u) goto loc_0058EE51;  // 0058F1AC jz 0x0058EE51
        if (c.eax == 0x7355C08u) goto loc_0058EFCB;  // 0058F1B7 jz 0x0058EFCB
    ua = c.eax; ub = 0x86550BEu;  // 0058F1BD cmp eax, 0x86550BE
        goto loc_0058EF8E;  // 0058F1C2 jmp 0x0058EF8E
    }
    if (c.eax > 0xBC3EFC4u) goto loc_0058F22D;  // 0058F1CC jnbe 0x0058F22D
    if (c.eax == 0xBC3EFC4u) goto loc_0058EF90;  // 0058F1CE jz 0x0058EF90
    if (c.eax == 0x95A5675u) goto loc_0058F1F0;  // 0058F1D9 jz 0x0058F1F0
    if (c.eax == 0xAA8C328u) goto loc_0058EE94;  // 0058F1E0 jz 0x0058EE94
    ua = c.eax; ub = 0xAEDCB08u;  // 0058F1E6 cmp eax, 0xAEDCB08
    goto loc_0058F0D4;  // 0058F1EB jmp 0x0058F0D4
loc_0058F1F0:
    c.eax = R32(c.esp + 0x8u);  // 0058F1F0 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0058F1F6 jz 0x0058F1FE
        W32(c.eax, 0x0u);  // 0058F1F8 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0058F1FE mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0058F204 jz 0x0058F20C
        W32(c.eax, 0x458F30u);  // 0058F206 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0058F20C mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0058F212 jz 0x0058F21A
        W32(c.eax, 0x0u);  // 0058F214 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0058F21A mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 0058F220 jz 0x0058EFC8
    W32(c.eax, 0x458EC0u);  // 0058F226 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0058F22C ret
loc_0058F22D:
    if (c.eax == 0xBFD0E20u) goto loc_0058EF90;  // 0058F232 jz 0x0058EF90
    if (c.eax == 0xC4D3FA0u) goto loc_0058F0DA;  // 0058F23D jz 0x0058F0DA
    ua = c.eax; ub = 0xCA29C7Fu;  // 0058F243 cmp eax, 0xCA29C7F
loc_0058F248:
    if (ua != ub) goto loc_0058EFC8;  // 0058F248 jnz 0x0058EFC8 (the zero flag of the cmp or test before each way in)
loc_0058F24E:
    c.eax = R32(c.esp + 0x8u);  // 0058F24E mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0058F254 jz 0x0058F25C
        W32(c.eax, 0x0u);  // 0058F256 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0058F25C mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0058F262 jz 0x0058F26A
        W32(c.eax, 0x458F30u);  // 0058F264 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0058F26A mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0058F270 jz 0x0058F278
        W32(c.eax, 0x0u);  // 0058F272 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0058F278 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 0058F27E jz 0x0058EFC8
    W32(c.eax, 0x458EC0u);  // 0058F284 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0058F28A ret
loc_0058F28B:
    if (c.eax <= 0xFC14A52u) {  // 0058F290 jnbe 0x0058F2E5
        if (c.eax == 0xFC14A52u) goto loc_0058EE94;  // 0058F292 jz 0x0058EE94
        if (c.eax <= 0xE22C955u) {  // 0058F29D jnbe 0x0058F2C5
            if (c.eax == 0xE22C955u) goto loc_0058EF90;  // 0058F29F jz 0x0058EF90
            if (c.eax == 0xCD4EFD7u) goto loc_0058F0DA;  // 0058F2AA jz 0x0058F0DA
            if (c.eax == 0xCE67DD8u) goto loc_0058F0DA;  // 0058F2B5 jz 0x0058F0DA
    ua = c.eax; ub = 0xD60FB3Du;  // 0058F2BB cmp eax, 0xD60FB3D
            goto loc_0058EE4B;  // 0058F2C0 jmp 0x0058EE4B
        }
        if (c.eax == 0xE297820u) goto loc_0058EF90;  // 0058F2CA jz 0x0058EF90
        if (c.eax == 0xE625B35u) goto loc_0058EF90;  // 0058F2D5 jz 0x0058EF90
    ua = c.eax; ub = 0xF865995u;  // 0058F2DB cmp eax, 0xF865995
        goto loc_0058EF8E;  // 0058F2E0 jmp 0x0058EF8E
    }
    if (c.eax <= 0x142A3D9Eu) {  // 0058F2EA jnbe 0x0058F34B
        if (c.eax == 0x142A3D9Eu) goto loc_0058F0DA;  // 0058F2EC jz 0x0058F0DA
        if (c.eax == 0xFEDDBEAu) goto loc_0058EF90;  // 0058F2F7 jz 0x0058EF90
        if (c.eax != 0x12993A44u) {  // 0058F302 jz 0x0058F30E
    ua = c.eax; ub = 0x14264808u;  // 0058F304 cmp eax, 0x14264808
            goto loc_0058EFC9;  // 0058F309 jmp 0x0058EFC9
        }
        c.eax = R32(c.esp + 0x8u);  // 0058F30E mov eax, [esp+0x08]
        if (c.eax != 0) {  // 0058F314 jz 0x0058F31C
            W32(c.eax, 0x0u);  // 0058F316 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 0058F31C mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 0058F322 jz 0x0058F32A
            W32(c.eax, 0x45BC20u);  // 0058F324 mov dword ptr [eax], 0x45BC20
        }
        c.eax = R32(c.esp + 0x10u);  // 0058F32A mov eax, [esp+0x10]
        if (c.eax != 0) {  // 0058F330 jz 0x0058F338
            W32(c.eax, 0x0u);  // 0058F332 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 0058F338 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_0058EFC8;  // 0058F33E jz 0x0058EFC8
        W32(c.eax, 0x45BC80u);  // 0058F344 mov dword ptr [eax], 0x45BC80
        return Ret(c);  // 0058F34A ret
    }
    if (c.eax == 0x147BEB00u) goto loc_0058EF90;  // 0058F350 jz 0x0058EF90
    if (c.eax == 0x14B95ADAu) goto loc_0058EE94;  // 0058F35B jz 0x0058EE94
    ua = c.eax; ub = 0x16246D58u;  // 0058F361 cmp eax, 0x16246D58
    goto loc_0058EF8E;  // 0058F366 jmp 0x0058EF8E
loc_0058F36B:
    if (c.eax <= 0x2266F963u) {  // 0058F370 jnbe 0x0058F518
        if (c.eax == 0x2266F963u) goto loc_0058EF90;  // 0058F376 jz 0x0058EF90
        if (c.eax <= 0x1CC418A4u) {  // 0058F381 jnbe 0x0058F471
            if (c.eax == 0x1CC418A4u) goto loc_0058F0DA;  // 0058F387 jz 0x0058F0DA
            if (c.eax <= 0x185DADCAu) {  // 0058F392 jnbe 0x0058F424
                if (c.eax == 0x185DADCAu) goto loc_0058EE94;  // 0058F398 jz 0x0058EE94
                if (c.eax <= 0x1751689Cu) {  // 0058F3A3 jnbe 0x0058F3CB
                    if (c.eax == 0x1751689Cu) goto loc_0058EF90;  // 0058F3A5 jz 0x0058EF90
                    if (c.eax == 0x166FE566u) goto loc_0058EFCB;  // 0058F3B0 jz 0x0058EFCB
                    if (c.eax == 0x16E6CF7Eu) goto loc_0058F0DA;  // 0058F3BB jz 0x0058F0DA
    ua = c.eax; ub = 0x17138232u;  // 0058F3C1 cmp eax, 0x17138232
                    goto loc_0058F0D4;  // 0058F3C6 jmp 0x0058F0D4
                }
                if (c.eax == 0x175567A8u) goto loc_0058F24E;  // 0058F3D0 jz 0x0058F24E
                if (c.eax != 0x1791F035u) {  // 0058F3DB jz 0x0058F3E7
    ua = c.eax; ub = 0x185CAC5Bu;  // 0058F3DD cmp eax, 0x185CAC5B
                    goto loc_0058EF8E;  // 0058F3E2 jmp 0x0058EF8E
                }
                c.eax = R32(c.esp + 0x8u);  // 0058F3E7 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 0058F3ED jz 0x0058F3F5
                    W32(c.eax, 0x0u);  // 0058F3EF mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 0058F3F5 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 0058F3FB jz 0x0058F403
                    W32(c.eax, 0x45E150u);  // 0058F3FD mov dword ptr [eax], 0x45E150
                }
                c.eax = R32(c.esp + 0x10u);  // 0058F403 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 0058F409 jz 0x0058F411
                    W32(c.eax, 0x0u);  // 0058F40B mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 0058F411 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_0058EFC8;  // 0058F417 jz 0x0058EFC8
                W32(c.eax, 0x45E330u);  // 0058F41D mov dword ptr [eax], 0x45E330
                return Ret(c);  // 0058F423 ret
            }
            if (c.eax <= 0x19738AF8u) {  // 0058F429 jnbe 0x0058F451
                if (c.eax == 0x19738AF8u) goto loc_0058EE94;  // 0058F42B jz 0x0058EE94
                if (c.eax == 0x18B0887Bu) goto loc_0058EE94;  // 0058F436 jz 0x0058EE94
                if (c.eax == 0x18CD6AF8u) goto loc_0058EF90;  // 0058F441 jz 0x0058EF90
    ua = c.eax; ub = 0x18D2A901u;  // 0058F447 cmp eax, 0x18D2A901
                goto loc_0058EE8E;  // 0058F44C jmp 0x0058EE8E
            }
            if (c.eax == 0x19A3D654u) goto loc_0058EE94;  // 0058F456 jz 0x0058EE94
            if (c.eax == 0x1A7E7545u) goto loc_0058F0DA;  // 0058F461 jz 0x0058F0DA
    ua = c.eax; ub = 0x1AA720D8u;  // 0058F467 cmp eax, 0x1AA720D8
            goto loc_0058EF8E;  // 0058F46C jmp 0x0058EF8E
        }
        if (c.eax <= 0x1EE3F374u) {  // 0058F476 jnbe 0x0058F4CB
            if (c.eax == 0x1EE3F374u) goto loc_0058EF90;  // 0058F478 jz 0x0058EF90
            if (c.eax <= 0x1DE0C645u) {  // 0058F483 jnbe 0x0058F4AB
                if (c.eax == 0x1DE0C645u) goto loc_0058F24E;  // 0058F485 jz 0x0058F24E
                if (c.eax == 0x1CC429BBu) goto loc_0058EE94;  // 0058F490 jz 0x0058EE94
                if (c.eax == 0x1CC76848u) goto loc_0058F0DA;  // 0058F49B jz 0x0058F0DA
    ua = c.eax; ub = 0x1CCAAAF3u;  // 0058F4A1 cmp eax, 0x1CCAAAF3
                goto loc_0058EF8E;  // 0058F4A6 jmp 0x0058EF8E
            }
            if (c.eax == 0x1E0D2E88u) goto loc_0058F0DA;  // 0058F4B0 jz 0x0058F0DA
            if (c.eax == 0x1E46F957u) goto loc_0058EE94;  // 0058F4BB jz 0x0058EE94
    ua = c.eax; ub = 0x1EA97196u;  // 0058F4C1 cmp eax, 0x1EA97196
            goto loc_0058EE8E;  // 0058F4C6 jmp 0x0058EE8E
        }
        if (c.eax <= 0x217D7784u) {  // 0058F4D0 jnbe 0x0058F4F8
            if (c.eax == 0x217D7784u) goto loc_0058EE94;  // 0058F4D2 jz 0x0058EE94
            if (c.eax == 0x1FBF2135u) goto loc_0058F0DA;  // 0058F4DD jz 0x0058F0DA
            if (c.eax == 0x20B11EFCu) goto loc_0058EF90;  // 0058F4E8 jz 0x0058EF90
    ua = c.eax; ub = 0x210B183Cu;  // 0058F4EE cmp eax, 0x210B183C
            goto loc_0058F0D4;  // 0058F4F3 jmp 0x0058F0D4
        }
        if (c.eax == 0x2181000Bu) goto loc_0058F24E;  // 0058F4FD jz 0x0058F24E
        if (c.eax == 0x22282CA0u) goto loc_0058F0DA;  // 0058F508 jz 0x0058F0DA
    ua = c.eax; ub = 0x2263CE3Du;  // 0058F50E cmp eax, 0x2263CE3D
        goto loc_0058EF8E;  // 0058F513 jmp 0x0058EF8E
    }
    if (c.eax <= 0x27F6BBD8u) {  // 0058F51D jnbe 0x0058F5D0
        if (c.eax == 0x27F6BBD8u) goto loc_0058EF90;  // 0058F523 jz 0x0058EF90
        if (c.eax <= 0x236FC839u) {  // 0058F52E jnbe 0x0058F583
            if (c.eax == 0x236FC839u) goto loc_0058EE51;  // 0058F530 jz 0x0058EE51
            if (c.eax <= 0x22950D34u) {  // 0058F53B jnbe 0x0058F563
                if (c.eax == 0x22950D34u) goto loc_0058F0DA;  // 0058F53D jz 0x0058F0DA
                if (c.eax == 0x226A09BFu) goto loc_0058EDF7;  // 0058F548 jz 0x0058EDF7
                if (c.eax == 0x226A4D8Bu) goto loc_0058EDF7;  // 0058F553 jz 0x0058EDF7
    ua = c.eax; ub = 0x227464A0u;  // 0058F559 cmp eax, 0x227464A0
                goto loc_0058EF8E;  // 0058F55E jmp 0x0058EF8E
            }
            if (c.eax == 0x2297B461u) goto loc_0058EFCB;  // 0058F568 jz 0x0058EFCB
            if (c.eax == 0x22CB4CDDu) goto loc_0058F0DA;  // 0058F573 jz 0x0058F0DA
    ua = c.eax; ub = 0x230139DEu;  // 0058F579 cmp eax, 0x230139DE
            goto loc_0058EF3C;  // 0058F57E jmp 0x0058EF3C
        }
        if (c.eax <= 0x2663B762u) {  // 0058F588 jnbe 0x0058F5B0
            if (c.eax == 0x2663B762u) goto loc_0058EF90;  // 0058F58A jz 0x0058EF90
            if (c.eax == 0x257ACBA4u) goto loc_0058EF90;  // 0058F595 jz 0x0058EF90
            if (c.eax == 0x25BF26C6u) goto loc_0058EFCB;  // 0058F5A0 jz 0x0058EFCB
    ua = c.eax; ub = 0x262B2A4Bu;  // 0058F5A6 cmp eax, 0x262B2A4B
            goto loc_0058EE8E;  // 0058F5AB jmp 0x0058EE8E
        }
        if (c.eax == 0x27B39948u) goto loc_0058F0DA;  // 0058F5B5 jz 0x0058F0DA
        if (c.eax == 0x27CC2178u) goto loc_0058EE51;  // 0058F5C0 jz 0x0058EE51
    ua = c.eax; ub = 0x27ED5A85u;  // 0058F5C6 cmp eax, 0x27ED5A85
        goto loc_0058EF8E;  // 0058F5CB jmp 0x0058EF8E
    }
    if (c.eax <= 0x2D4A70B5u) {  // 0058F5D5 jnbe 0x0058F667
        if (c.eax == 0x2D4A70B5u) goto loc_0058EFCB;  // 0058F5DB jz 0x0058EFCB
        if (c.eax <= 0x2A11980Eu) {  // 0058F5E6 jnbe 0x0058F60E
            if (c.eax == 0x2A11980Eu) goto loc_0058F0DA;  // 0058F5E8 jz 0x0058F0DA
            if (c.eax == 0x2861269Au) goto loc_0058EF90;  // 0058F5F3 jz 0x0058EF90
            if (c.eax == 0x28667A5Bu) goto loc_0058EE51;  // 0058F5FE jz 0x0058EE51
    ua = c.eax; ub = 0x28CE30A6u;  // 0058F604 cmp eax, 0x28CE30A6
            goto loc_0058F0D4;  // 0058F609 jmp 0x0058F0D4
        }
        if (c.eax == 0x2AFA5406u) goto loc_0058F24E;  // 0058F613 jz 0x0058F24E
        if (c.eax != 0x2CD69A2Au) {  // 0058F61E jz 0x0058F62A
    ua = c.eax; ub = 0x2CDBAAD4u;  // 0058F620 cmp eax, 0x2CDBAAD4
            goto loc_0058EE8E;  // 0058F625 jmp 0x0058EE8E
        }
        c.eax = R32(c.esp + 0x8u);  // 0058F62A mov eax, [esp+0x08]
        if (c.eax != 0) {  // 0058F630 jz 0x0058F638
            W32(c.eax, 0x0u);  // 0058F632 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 0058F638 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 0058F63E jz 0x0058F646
            W32(c.eax, 0x45E270u);  // 0058F640 mov dword ptr [eax], 0x45E270
        }
        c.eax = R32(c.esp + 0x10u);  // 0058F646 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 0058F64C jz 0x0058F654
            W32(c.eax, 0x0u);  // 0058F64E mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 0058F654 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_0058EFC8;  // 0058F65A jz 0x0058EFC8
        W32(c.eax, 0x45E330u);  // 0058F660 mov dword ptr [eax], 0x45E330
        return Ret(c);  // 0058F666 ret
    }
    if (c.eax <= 0x2EBDBC24u) {  // 0058F66C jnbe 0x0058F694
        if (c.eax == 0x2EBDBC24u) goto loc_0058EF90;  // 0058F66E jz 0x0058EF90
        if (c.eax == 0x2D7DB3F6u) goto loc_0058EF42;  // 0058F679 jz 0x0058EF42
        if (c.eax == 0x2DAE9972u) goto loc_0058F0DA;  // 0058F684 jz 0x0058F0DA
    ua = c.eax; ub = 0x2DF5BA35u;  // 0058F68A cmp eax, 0x2DF5BA35
        goto loc_0058EF8E;  // 0058F68F jmp 0x0058EF8E
    }
    if (c.eax == 0x2EECEFB8u) goto loc_0058EE94;  // 0058F699 jz 0x0058EE94
    ua = c.eax; ub = 0x2F2D9764u;  // 0058F69F cmp eax, 0x2F2D9764
    goto loc_0058EF8E;  // 0058F6A4 jmp 0x0058EF8E
loc_0058F6A9:
    c.eax = R32(c.esp + 0x8u);  // 0058F6A9 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0058F6AF jz 0x0058F6B7
        W32(c.eax, 0x0u);  // 0058F6B1 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0058F6B7 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0058F6BD jz 0x0058F6C5
        W32(c.eax, 0x458F30u);  // 0058F6BF mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0058F6C5 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0058F6CB jz 0x0058F6D3
        W32(c.eax, 0x0u);  // 0058F6CD mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0058F6D3 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 0058F6D9 jz 0x0058EFC8
    W32(c.eax, 0x458EC0u);  // 0058F6DF mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0058F6E5 ret
loc_0058F6E6:
    if (c.eax > 0x626BBA27u) goto loc_0058FA05;  // 0058F6EB jnbe 0x0058FA05
    if (c.eax == 0x626BBA27u) goto loc_0058EDB4;  // 0058F6F1 jz 0x0058EDB4
    if (c.eax > 0x4B1FAFE5u) goto loc_0058F86D;  // 0058F6FC jnbe 0x0058F86D
    if (c.eax == 0x4B1FAFE5u) goto loc_0058EF90;  // 0058F702 jz 0x0058EF90
    if (c.eax <= 0x3BFCF651u) {  // 0058F70D jnbe 0x0058F7C0
        if (c.eax == 0x3BFCF651u) goto loc_0058F0DA;  // 0058F713 jz 0x0058F0DA
        if (c.eax <= 0x33A4EA6Cu) {  // 0058F71E jnbe 0x0058F773
            if (c.eax == 0x33A4EA6Cu) goto loc_0058EF90;  // 0058F720 jz 0x0058EF90
            if (c.eax <= 0x31AAF853u) {  // 0058F72B jnbe 0x0058F753
                if (c.eax == 0x31AAF853u) goto loc_0058EE51;  // 0058F72D jz 0x0058EE51
                if (c.eax == 0x2F66B4D8u) goto loc_0058EF90;  // 0058F738 jz 0x0058EF90
                if (c.eax == 0x2F68C7A5u) goto loc_0058EE51;  // 0058F743 jz 0x0058EE51
    ua = c.eax; ub = 0x30248704u;  // 0058F749 cmp eax, 0x30248704
                goto loc_0058EF3C;  // 0058F74E jmp 0x0058EF3C
            }
            if (c.eax == 0x32222D6Eu) goto loc_0058EF90;  // 0058F758 jz 0x0058EF90
            if (c.eax == 0x32292CF8u) goto loc_0058EF90;  // 0058F763 jz 0x0058EF90
    ua = c.eax; ub = 0x33197128u;  // 0058F769 cmp eax, 0x33197128
            goto loc_0058F0D4;  // 0058F76E jmp 0x0058F0D4
        }
        if (c.eax <= 0x35F3ABC6u) {  // 0058F778 jnbe 0x0058F7A0
            if (c.eax == 0x35F3ABC6u) goto loc_0058F0DA;  // 0058F77A jz 0x0058F0DA
            if (c.eax == 0x34314719u) goto loc_0058EE94;  // 0058F785 jz 0x0058EE94
            if (c.eax == 0x358AD77Bu) goto loc_0058F24E;  // 0058F790 jz 0x0058F24E
    ua = c.eax; ub = 0x35EE66AFu;  // 0058F796 cmp eax, 0x35EE66AF
            goto loc_0058EFC9;  // 0058F79B jmp 0x0058EFC9
        }
        if (c.eax == 0x380A75C4u) goto loc_0058EF90;  // 0058F7A5 jz 0x0058EF90
        if (c.eax == 0x384AD510u) goto loc_0058F1F0;  // 0058F7B0 jz 0x0058F1F0
    ua = c.eax; ub = 0x3873520Au;  // 0058F7B6 cmp eax, 0x3873520A
        goto loc_0058EFC9;  // 0058F7BB jmp 0x0058EFC9
    }
    if (c.eax <= 0x434381BDu) {  // 0058F7C5 jnbe 0x0058F81A
        if (c.eax == 0x434381BDu) goto loc_0058EEFF;  // 0058F7C7 jz 0x0058EEFF
        if (c.eax <= 0x41A569D7u) {  // 0058F7D2 jnbe 0x0058F7FA
            if (c.eax == 0x41A569D7u) goto loc_0058EFCB;  // 0058F7D4 jz 0x0058EFCB
            if (c.eax == 0x3D130364u) goto loc_0058EF42;  // 0058F7DF jz 0x0058EF42
            if (c.eax == 0x3DBA7DEAu) goto loc_0058EFCB;  // 0058F7EA jz 0x0058EFCB
    ua = c.eax; ub = 0x3FD9BE84u;  // 0058F7F0 cmp eax, 0x3FD9BE84
            goto loc_0058F248;  // 0058F7F5 jmp 0x0058F248
        }
        if (c.eax == 0x41A849D7u) goto loc_0058F0DA;  // 0058F7FF jz 0x0058F0DA
        if (c.eax == 0x4225D5C5u) goto loc_0058EE51;  // 0058F80A jz 0x0058EE51
    ua = c.eax; ub = 0x42F377F3u;  // 0058F810 cmp eax, 0x42F377F3
        goto loc_0058F248;  // 0058F815 jmp 0x0058F248
    }
    if (c.eax > 0x484FD687u) goto loc_0058F84D;  // 0058F81F jnbe 0x0058F84D
    if (c.eax == 0x484FD687u) goto loc_0058EF90;  // 0058F821 jz 0x0058EF90
    if (c.eax == 0x460BF109u) goto loc_0058EF90;  // 0058F82C jz 0x0058EF90
    if (c.eax == 0x46861906u) goto loc_0058F0DA;  // 0058F837 jz 0x0058F0DA
    ua = c.eax; ub = 0x474F5086u;  // 0058F83D cmp eax, 0x474F5086
loc_0058F842:
    if (ua != ub) goto loc_0058EFC8;  // 0058F842 jnz 0x0058EFC8 (the zero flag of the cmp or test before each way in)
    goto loc_0058F07C;  // 0058F848 jmp 0x0058F07C
loc_0058F84D:
    if (c.eax == 0x49AA371Au) goto loc_0058EE51;  // 0058F852 jz 0x0058EE51
    if (c.eax == 0x4A3B5A6Cu) goto loc_0058EF90;  // 0058F85D jz 0x0058EF90
    ua = c.eax; ub = 0x4AF51227u;  // 0058F863 cmp eax, 0x4AF51227
    goto loc_0058EF8E;  // 0058F868 jmp 0x0058EF8E
loc_0058F86D:
    if (c.eax > 0x56615E5Cu) goto loc_0058F95E;  // 0058F872 jnbe 0x0058F95E
    if (c.eax == 0x56615E5Cu) goto loc_0058EFCB;  // 0058F878 jz 0x0058EFCB
    if (c.eax <= 0x4F7C0A56u) {  // 0058F883 jnbe 0x0058F8D8
        if (c.eax == 0x4F7C0A56u) goto loc_0058FE27;  // 0058F885 jz 0x0058FE27
        if (c.eax <= 0x4CED49F6u) {  // 0058F890 jnbe 0x0058F8B8
            if (c.eax == 0x4CED49F6u) goto loc_0058EDB4;  // 0058F892 jz 0x0058EDB4
            if (c.eax == 0x4C5A47B9u) goto loc_0058EF90;  // 0058F89D jz 0x0058EF90
            if (c.eax == 0x4C7E3571u) goto loc_0058EF90;  // 0058F8A8 jz 0x0058EF90
    ua = c.eax; ub = 0x4C9E9556u;  // 0058F8AE cmp eax, 0x4C9E9556
            goto loc_0058EE4B;  // 0058F8B3 jmp 0x0058EE4B
        }
        if (c.eax == 0x4D751CE9u) goto loc_0058EF90;  // 0058F8BD jz 0x0058EF90
        if (c.eax == 0x4D917BA7u) goto loc_0058EF90;  // 0058F8C8 jz 0x0058EF90
    ua = c.eax; ub = 0x4DE32B74u;  // 0058F8CE cmp eax, 0x4DE32B74
        goto loc_0058F248;  // 0058F8D3 jmp 0x0058F248
    }
    if (c.eax > 0x54E90118u) goto loc_0058F93E;  // 0058F8DD jnbe 0x0058F93E
    if (c.eax == 0x54E90118u) goto loc_0058EF90;  // 0058F8DF jz 0x0058EF90
    if (c.eax == 0x512D9463u) goto loc_0058F901;  // 0058F8EA jz 0x0058F901
    if (c.eax == 0x515816FAu) goto loc_0058EFCB;  // 0058F8F1 jz 0x0058EFCB
    ua = c.eax; ub = 0x521B4BF0u;  // 0058F8F7 cmp eax, 0x521B4BF0
    goto loc_0058EF8E;  // 0058F8FC jmp 0x0058EF8E
loc_0058F901:
    c.eax = R32(c.esp + 0x8u);  // 0058F901 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0058F907 jz 0x0058F90F
        W32(c.eax, 0x0u);  // 0058F909 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0058F90F mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0058F915 jz 0x0058F91D
        W32(c.eax, 0x45E1B0u);  // 0058F917 mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 0058F91D mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0058F923 jz 0x0058F92B
        W32(c.eax, 0x0u);  // 0058F925 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0058F92B mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 0058F931 jz 0x0058EFC8
    W32(c.eax, 0x45E330u);  // 0058F937 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 0058F93D ret
loc_0058F93E:
    if (c.eax == 0x552CFCABu) goto loc_0058EE94;  // 0058F943 jz 0x0058EE94
    if (c.eax == 0x5553515Du) goto loc_0058EE51;  // 0058F94E jz 0x0058EE51
    ua = c.eax; ub = 0x55576ED6u;  // 0058F954 cmp eax, 0x55576ED6
    goto loc_0058F0D4;  // 0058F959 jmp 0x0058F0D4
loc_0058F95E:
    if (c.eax <= 0x5F01D656u) {  // 0058F963 jnbe 0x0058F9B8
        if (c.eax == 0x5F01D656u) goto loc_0058EF90;  // 0058F965 jz 0x0058EF90
        if (c.eax <= 0x599FDCF6u) {  // 0058F970 jnbe 0x0058F998
            if (c.eax == 0x599FDCF6u) goto loc_0058EF90;  // 0058F972 jz 0x0058EF90
            if (c.eax == 0x56AED3DAu) goto loc_0058EF90;  // 0058F97D jz 0x0058EF90
            if (c.eax == 0x58489939u) goto loc_0058F0DA;  // 0058F988 jz 0x0058F0DA
    ua = c.eax; ub = 0x58D2A901u;  // 0058F98E cmp eax, 0x58D2A901
            goto loc_0058EE8E;  // 0058F993 jmp 0x0058EE8E
        }
        if (c.eax == 0x59CB9DD1u) goto loc_0058F24E;  // 0058F99D jz 0x0058F24E
        if (c.eax == 0x5CD3D8B8u) goto loc_0058EF90;  // 0058F9A8 jz 0x0058EF90
    ua = c.eax; ub = 0x5E1A2A0Cu;  // 0058F9AE cmp eax, 0x5E1A2A0C
        goto loc_0058EF8E;  // 0058F9B3 jmp 0x0058EF8E
    }
    if (c.eax <= 0x60A41C54u) {  // 0058F9BD jnbe 0x0058F9E5
        if (c.eax == 0x60A41C54u) goto loc_0058EF90;  // 0058F9BF jz 0x0058EF90
        if (c.eax == 0x60046515u) goto loc_0058EF90;  // 0058F9CA jz 0x0058EF90
        if (c.eax == 0x602384D4u) goto loc_0058EE94;  // 0058F9D5 jz 0x0058EE94
    ua = c.eax; ub = 0x6067ECE3u;  // 0058F9DB cmp eax, 0x6067ECE3
        goto loc_0058EF8E;  // 0058F9E0 jmp 0x0058EF8E
    }
    if (c.eax == 0x60D7DF22u) goto loc_0058EF90;  // 0058F9EA jz 0x0058EF90
    if (c.eax == 0x62271501u) goto loc_0058EF90;  // 0058F9F5 jz 0x0058EF90
    ua = c.eax; ub = 0x6229C1E2u;  // 0058F9FB cmp eax, 0x6229C1E2
    goto loc_0058F0D4;  // 0058FA00 jmp 0x0058F0D4
loc_0058FA05:
    if (c.eax <= 0x7599373Du) {  // 0058FA0A jnbe 0x0058FBAE
        if (c.eax == 0x7599373Du) goto loc_0058EF90;  // 0058FA10 jz 0x0058EF90
        if (c.eax <= 0x6C663F49u) {  // 0058FA1B jnbe 0x0058FB07
            if (c.eax == 0x6C663F49u) goto loc_0058EFCB;  // 0058FA21 jz 0x0058EFCB
            if (c.eax <= 0x66A44409u) {  // 0058FA2C jnbe 0x0058FA81
                if (c.eax == 0x66A44409u) goto loc_0058EF42;  // 0058FA2E jz 0x0058EF42
                if (c.eax <= 0x64D387A6u) {  // 0058FA39 jnbe 0x0058FA61
                    if (c.eax == 0x64D387A6u) goto loc_0058F0DA;  // 0058FA3B jz 0x0058F0DA
                    if (c.eax == 0x629AFC27u) goto loc_0058EF90;  // 0058FA46 jz 0x0058EF90
                    if (c.eax == 0x6425D7EEu) goto loc_0058EF90;  // 0058FA51 jz 0x0058EF90
    ua = c.eax; ub = 0x644536D0u;  // 0058FA57 cmp eax, 0x644536D0
                    goto loc_0058EF8E;  // 0058FA5C jmp 0x0058EF8E
                }
                if (c.eax == 0x65637EE2u) goto loc_005909BF;  // 0058FA66 jz 0x005909BF
                if (c.eax == 0x6671D055u) goto loc_0058EE51;  // 0058FA71 jz 0x0058EE51
    ua = c.eax; ub = 0x66973BEEu;  // 0058FA77 cmp eax, 0x66973BEE
                goto loc_0058EF3C;  // 0058FA7C jmp 0x0058EF3C
            }
            if (c.eax <= 0x6937C3B9u) {  // 0058FA86 jnbe 0x0058FAAE
                if (c.eax == 0x6937C3B9u) goto loc_0058EFCB;  // 0058FA88 jz 0x0058EFCB
                if (c.eax == 0x66DB43F0u) goto loc_0058EFCB;  // 0058FA93 jz 0x0058EFCB
                if (c.eax == 0x677E856Bu) goto loc_0058F901;  // 0058FA9E jz 0x0058F901
    ua = c.eax; ub = 0x682EA6E9u;  // 0058FAA4 cmp eax, 0x682EA6E9
                goto loc_0058EF3C;  // 0058FAA9 jmp 0x0058EF3C
            }
            if (c.eax == 0x6A80EC39u) goto loc_0058EFCB;  // 0058FAB3 jz 0x0058EFCB
            if (c.eax != 0x6BD99ABBu) {  // 0058FABE jz 0x0058FACA
    ua = c.eax; ub = 0x6C663E5Fu;  // 0058FAC0 cmp eax, 0x6C663E5F
                goto loc_0058EFC9;  // 0058FAC5 jmp 0x0058EFC9
            }
            c.eax = R32(c.esp + 0x8u);  // 0058FACA mov eax, [esp+0x08]
            if (c.eax != 0) {  // 0058FAD0 jz 0x0058FAD8
                W32(c.eax, 0x0u);  // 0058FAD2 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 0058FAD8 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 0058FADE jz 0x0058FAE6
                W32(c.eax, 0x458F30u);  // 0058FAE0 mov dword ptr [eax], 0x458F30
            }
            c.eax = R32(c.esp + 0x10u);  // 0058FAE6 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 0058FAEC jz 0x0058FAF4
                W32(c.eax, 0x0u);  // 0058FAEE mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 0058FAF4 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_0058EFC8;  // 0058FAFA jz 0x0058EFC8
            W32(c.eax, 0x458EC0u);  // 0058FB00 mov dword ptr [eax], 0x458EC0
            return Ret(c);  // 0058FB06 ret
        }
        if (c.eax <= 0x703296F4u) {  // 0058FB0C jnbe 0x0058FB61
            if (c.eax == 0x703296F4u) goto loc_0058EFCB;  // 0058FB0E jz 0x0058EFCB
            if (c.eax <= 0x6E62EEDDu) {  // 0058FB19 jnbe 0x0058FB41
                if (c.eax == 0x6E62EEDDu) goto loc_0058EFCB;  // 0058FB1B jz 0x0058EFCB
                if (c.eax == 0x6CFAD87Au) goto loc_0058F0DA;  // 0058FB26 jz 0x0058F0DA
                if (c.eax == 0x6D482943u) goto loc_0058F0DA;  // 0058FB31 jz 0x0058F0DA
    ua = c.eax; ub = 0x6DCB7C56u;  // 0058FB37 cmp eax, 0x6DCB7C56
                goto loc_0058F842;  // 0058FB3C jmp 0x0058F842
            }
            if (c.eax == 0x6E688ECDu) goto loc_0058EE51;  // 0058FB46 jz 0x0058EE51
            if (c.eax == 0x6F631B0Eu) goto loc_0058F24E;  // 0058FB51 jz 0x0058F24E
    ua = c.eax; ub = 0x6FF72745u;  // 0058FB57 cmp eax, 0x6FF72745
            goto loc_0058EDF1;  // 0058FB5C jmp 0x0058EDF1
        }
        if (c.eax <= 0x72E59FFDu) {  // 0058FB66 jnbe 0x0058FB8E
            if (c.eax == 0x72E59FFDu) goto loc_0058F24E;  // 0058FB68 jz 0x0058F24E
            if (c.eax == 0x70C2E5BBu) goto loc_0058EF90;  // 0058FB73 jz 0x0058EF90
            if (c.eax == 0x7212D405u) goto loc_0058EF90;  // 0058FB7E jz 0x0058EF90
    ua = c.eax; ub = 0x7212D513u;  // 0058FB84 cmp eax, 0x7212D513
            goto loc_0058EF8E;  // 0058FB89 jmp 0x0058EF8E
        }
        if (c.eax == 0x73623F0Du) goto loc_0058EF90;  // 0058FB93 jz 0x0058EF90
        if (c.eax == 0x747CDE6Cu) goto loc_0058EF90;  // 0058FB9E jz 0x0058EF90
    ua = c.eax; ub = 0x75545F54u;  // 0058FBA4 cmp eax, 0x75545F54
        goto loc_0058F0D4;  // 0058FBA9 jmp 0x0058F0D4
    }
    if (c.eax <= 0x7AB1FDF4u) {  // 0058FBB3 jnbe 0x0058FC66
        if (c.eax == 0x7AB1FDF4u) goto loc_0058EF90;  // 0058FBB9 jz 0x0058EF90
        if (c.eax <= 0x7790B9A1u) {  // 0058FBC4 jnbe 0x0058FC19
            if (c.eax == 0x7790B9A1u) goto loc_0058EF90;  // 0058FBC6 jz 0x0058EF90
            if (c.eax <= 0x766FE577u) {  // 0058FBD1 jnbe 0x0058FBF9
                if (c.eax == 0x766FE577u) goto loc_0058EFCB;  // 0058FBD3 jz 0x0058EFCB
                if (c.eax == 0x75C85F71u) goto loc_0058EE94;  // 0058FBDE jz 0x0058EE94
                if (c.eax == 0x75F8CAEAu) goto loc_0058F0DA;  // 0058FBE9 jz 0x0058F0DA
    ua = c.eax; ub = 0x764918AEu;  // 0058FBEF cmp eax, 0x764918AE
                goto loc_0058F248;  // 0058FBF4 jmp 0x0058F248
            }
            if (c.eax == 0x77123C0Fu) goto loc_0058EF90;  // 0058FBFE jz 0x0058EF90
            if (c.eax == 0x77123D19u) goto loc_0058EF90;  // 0058FC09 jz 0x0058EF90
    ua = c.eax; ub = 0x77749BE9u;  // 0058FC0F cmp eax, 0x77749BE9
            goto loc_0058EF8E;  // 0058FC14 jmp 0x0058EF8E
        }
        if (c.eax <= 0x7827B39Eu) {  // 0058FC1E jnbe 0x0058FC46
            if (c.eax == 0x7827B39Eu) goto loc_0058EE94;  // 0058FC20 jz 0x0058EE94
            if (c.eax == 0x77C745B5u) goto loc_0058EF90;  // 0058FC2B jz 0x0058EF90
            if (c.eax == 0x77F1E6FAu) goto loc_0058EF90;  // 0058FC36 jz 0x0058EF90
    ua = c.eax; ub = 0x78063481u;  // 0058FC3C cmp eax, 0x78063481
            goto loc_0058EF8E;  // 0058FC41 jmp 0x0058EF8E
        }
        if (c.eax == 0x788065EBu) goto loc_0058EE94;  // 0058FC4B jz 0x0058EE94
        if (c.eax == 0x7954A99Eu) goto loc_0058EF90;  // 0058FC56 jz 0x0058EF90
    ua = c.eax; ub = 0x7A6BF1DDu;  // 0058FC5C cmp eax, 0x7A6BF1DD
        goto loc_0058F0D4;  // 0058FC61 jmp 0x0058F0D4
    }
    if (c.eax <= 0x7FA1FC35u) {  // 0058FC6B jnbe 0x0058FCC0
        if (c.eax == 0x7FA1FC35u) goto loc_0058EF90;  // 0058FC6D jz 0x0058EF90
        if (c.eax <= 0x7BC62F6Eu) {  // 0058FC78 jnbe 0x0058FCA0
            if (c.eax == 0x7BC62F6Eu) goto loc_0058F24E;  // 0058FC7A jz 0x0058F24E
            if (c.eax == 0x7AEB941Au) goto loc_0058EDF7;  // 0058FC85 jz 0x0058EDF7
            if (c.eax == 0x7B1E85BAu) goto loc_0058EF90;  // 0058FC90 jz 0x0058EF90
    ua = c.eax; ub = 0x7B74EA2Fu;  // 0058FC96 cmp eax, 0x7B74EA2F
            goto loc_0058EF8E;  // 0058FC9B jmp 0x0058EF8E
        }
        if (c.eax == 0x7C52AC8Eu) goto loc_0058F0DA;  // 0058FCA5 jz 0x0058F0DA
        if (c.eax == 0x7D9F2C49u) goto loc_0058EE51;  // 0058FCB0 jz 0x0058EE51
    ua = c.eax; ub = 0x7F3C9F90u;  // 0058FCB6 cmp eax, 0x7F3C9F90
        goto loc_0058EF8E;  // 0058FCBB jmp 0x0058EF8E
    }
    if (c.eax <= 0x8064B64Fu) {  // 0058FCC5 jnbe 0x0058FCED
        if (c.eax == 0x8064B64Fu) goto loc_0058F0DA;  // 0058FCC7 jz 0x0058F0DA
        if (c.eax == 0x80044F23u) goto loc_0058EEFF;  // 0058FCD2 jz 0x0058EEFF
        if (c.eax == 0x8007A3D3u) goto loc_0058F0DA;  // 0058FCDD jz 0x0058F0DA
    ua = c.eax; ub = 0x8035694Du;  // 0058FCE3 cmp eax, 0x8035694D
        goto loc_0058F0D4;  // 0058FCE8 jmp 0x0058F0D4
    }
    if (c.eax == 0x80658B23u) goto loc_0058EF90;  // 0058FCF2 jz 0x0058EF90
    ua = c.eax; ub = 0x807116C4u;  // 0058FCF8 cmp eax, 0x807116C4
    goto loc_0058EFC9;  // 0058FCFD jmp 0x0058EFC9
loc_0058FD02:
    if (c.eax > 0xBB50E708u) goto loc_0059036F;  // 0058FD07 jnbe 0x0059036F
    if (c.eax == 0xBB50E708u) goto loc_0058F24E;  // 0058FD0D jz 0x0058F24E
    if (c.eax > 0x9EF08B23u) goto loc_0059006D;  // 0058FD18 jnbe 0x0059006D
    if (c.eax == 0x9EF08B23u) goto loc_00590030;  // 0058FD1E jz 0x00590030
    if (c.eax > 0x90E6CDC7u) goto loc_0058FED1;  // 0058FD29 jnbe 0x0058FED1
    if (c.eax == 0x90E6CDC7u) goto loc_0058EE51;  // 0058FD2F jz 0x0058EE51
    if (c.eax <= 0x8473DD9Du) {  // 0058FD3A jnbe 0x0058FDED
        if (c.eax == 0x8473DD9Du) goto loc_0058EF90;  // 0058FD40 jz 0x0058EF90
        if (c.eax <= 0x81EA0DD3u) {  // 0058FD4B jnbe 0x0058FDA0
            if (c.eax == 0x81EA0DD3u) goto loc_0058F0DA;  // 0058FD4D jz 0x0058F0DA
            if (c.eax <= 0x810BB259u) {  // 0058FD58 jnbe 0x0058FD80
                if (c.eax == 0x810BB259u) goto loc_0058EF90;  // 0058FD5A jz 0x0058EF90
                if (c.eax == 0x80CAB64Fu) goto loc_0058EF90;  // 0058FD65 jz 0x0058EF90
                if (c.eax == 0x81047339u) goto loc_0058F0DA;  // 0058FD70 jz 0x0058F0DA
    ua = c.eax; ub = 0x8109A0A9u;  // 0058FD76 cmp eax, 0x8109A0A9
                goto loc_0058EF8E;  // 0058FD7B jmp 0x0058EF8E
            }
            if (c.eax == 0x8135A338u) goto loc_0058EF90;  // 0058FD85 jz 0x0058EF90
            if (c.eax == 0x8166D37Cu) goto loc_0058EFCB;  // 0058FD90 jz 0x0058EFCB
    ua = c.eax; ub = 0x8177124Fu;  // 0058FD96 cmp eax, 0x8177124F
            goto loc_0058EF8E;  // 0058FD9B jmp 0x0058EF8E
        }
        if (c.eax <= 0x838D6A89u) {  // 0058FDA5 jnbe 0x0058FDCD
            if (c.eax == 0x838D6A89u) goto loc_0058EFCB;  // 0058FDA7 jz 0x0058EFCB
            if (c.eax == 0x81F1FDCBu) goto loc_0058F24E;  // 0058FDB2 jz 0x0058F24E
            if (c.eax == 0x83048760u) goto loc_0058F0DA;  // 0058FDBD jz 0x0058F0DA
    ua = c.eax; ub = 0x83353D6Bu;  // 0058FDC3 cmp eax, 0x83353D6B
            goto loc_0058EFC9;  // 0058FDC8 jmp 0x0058EFC9
        }
        if (c.eax == 0x83CCAF2Au) goto loc_0058EE94;  // 0058FDD2 jz 0x0058EE94
        if (c.eax == 0x846E35F4u) goto loc_0058EF90;  // 0058FDDD jz 0x0058EF90
    ua = c.eax; ub = 0x846E4EEAu;  // 0058FDE3 cmp eax, 0x846E4EEA
        goto loc_0058EDF1;  // 0058FDE8 jmp 0x0058EDF1
    }
    if (c.eax > 0x8B05303Fu) goto loc_0058FE84;  // 0058FDF2 jnbe 0x0058FE84
    if (c.eax == 0x8B05303Fu) goto loc_0058EDF7;  // 0058FDF8 jz 0x0058EDF7
    if (c.eax > 0x88C31FB5u) goto loc_0058FE64;  // 0058FE03 jnbe 0x0058FE64
    if (c.eax == 0x88C31FB5u) goto loc_0058EF90;  // 0058FE05 jz 0x0058EF90
    if (c.eax == 0x85644AAAu) goto loc_0058FE27;  // 0058FE10 jz 0x0058FE27
    if (c.eax == 0x872C50BFu) goto loc_0058EF90;  // 0058FE17 jz 0x0058EF90
    ua = c.eax; ub = 0x88260B0Du;  // 0058FE1D cmp eax, 0x88260B0D
    goto loc_0058EE8E;  // 0058FE22 jmp 0x0058EE8E
loc_0058FE27:
    c.eax = R32(c.esp + 0x8u);  // 0058FE27 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0058FE2D jz 0x0058FE35
        W32(c.eax, 0x0u);  // 0058FE2F mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0058FE35 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0058FE3B jz 0x0058FE43
        W32(c.eax, 0x45D030u);  // 0058FE3D mov dword ptr [eax], 0x45D030
    }
    c.eax = R32(c.esp + 0x10u);  // 0058FE43 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0058FE49 jz 0x0058FE51
        W32(c.eax, 0x0u);  // 0058FE4B mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0058FE51 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 0058FE57 jz 0x0058EFC8
    W32(c.eax, 0x45E330u);  // 0058FE5D mov dword ptr [eax], 0x45E330
    return Ret(c);  // 0058FE63 ret
loc_0058FE64:
    if (c.eax == 0x8903EF3Cu) goto loc_0058EE94;  // 0058FE69 jz 0x0058EE94
    if (c.eax == 0x890B89DEu) goto loc_0058EF90;  // 0058FE74 jz 0x0058EF90
    ua = c.eax; ub = 0x8969D6D6u;  // 0058FE7A cmp eax, 0x8969D6D6
    goto loc_0058EDAE;  // 0058FE7F jmp 0x0058EDAE
loc_0058FE84:
    if (c.eax <= 0x8CB5047Au) {  // 0058FE89 jnbe 0x0058FEB1
        if (c.eax == 0x8CB5047Au) goto loc_0058F24E;  // 0058FE8B jz 0x0058F24E
        if (c.eax == 0x8BBE4822u) goto loc_0058EF90;  // 0058FE96 jz 0x0058EF90
        if (c.eax == 0x8BBF13FEu) goto loc_0058EF90;  // 0058FEA1 jz 0x0058EF90
    ua = c.eax; ub = 0x8C05EF86u;  // 0058FEA7 cmp eax, 0x8C05EF86
        goto loc_0058EF8E;  // 0058FEAC jmp 0x0058EF8E
    }
    if (c.eax == 0x8ECBBB75u) goto loc_0058EE94;  // 0058FEB6 jz 0x0058EE94
    if (c.eax == 0x8EF2AD7Cu) goto loc_0058EF90;  // 0058FEC1 jz 0x0058EF90
    ua = c.eax; ub = 0x900ED884u;  // 0058FEC7 cmp eax, 0x900ED884
    goto loc_0058EF8E;  // 0058FECC jmp 0x0058EF8E
loc_0058FED1:
    if (c.eax <= 0x98D8D171u) {  // 0058FED6 jnbe 0x0058FF89
        if (c.eax == 0x98D8D171u) goto loc_0058EE94;  // 0058FEDC jz 0x0058EE94
        if (c.eax <= 0x95EC6A8Du) {  // 0058FEE7 jnbe 0x0058FF3C
            if (c.eax == 0x95EC6A8Du) goto loc_0058EF90;  // 0058FEE9 jz 0x0058EF90
            if (c.eax <= 0x93655872u) {  // 0058FEF4 jnbe 0x0058FF1C
                if (c.eax == 0x93655872u) goto loc_0058EFCB;  // 0058FEF6 jz 0x0058EFCB
                if (c.eax == 0x916AA46Cu) goto loc_0058EF90;  // 0058FF01 jz 0x0058EF90
                if (c.eax == 0x93348A05u) goto loc_0058EF42;  // 0058FF0C jz 0x0058EF42
    ua = c.eax; ub = 0x93572AC3u;  // 0058FF12 cmp eax, 0x93572AC3
                goto loc_0058F0D4;  // 0058FF17 jmp 0x0058F0D4
            }
            if (c.eax == 0x93C3CF6Cu) goto loc_0058EF90;  // 0058FF21 jz 0x0058EF90
            if (c.eax == 0x94CE2DCBu) goto loc_0058EF90;  // 0058FF2C jz 0x0058EF90
    ua = c.eax; ub = 0x95B9EDC3u;  // 0058FF32 cmp eax, 0x95B9EDC3
            goto loc_0058EF8E;  // 0058FF37 jmp 0x0058EF8E
        }
        if (c.eax <= 0x97C730FDu) {  // 0058FF41 jnbe 0x0058FF69
            if (c.eax == 0x97C730FDu) goto loc_0058F24E;  // 0058FF43 jz 0x0058F24E
            if (c.eax == 0x96613D9Eu) goto loc_0058EFCB;  // 0058FF4E jz 0x0058EFCB
            if (c.eax == 0x96F9883Fu) goto loc_0058EF90;  // 0058FF59 jz 0x0058EF90
    ua = c.eax; ub = 0x976440C4u;  // 0058FF5F cmp eax, 0x976440C4
            goto loc_0058F0D4;  // 0058FF64 jmp 0x0058F0D4
        }
        if (c.eax == 0x97C82B3Du) goto loc_0058EF90;  // 0058FF6E jz 0x0058EF90
        if (c.eax == 0x98B54D9Fu) goto loc_0058EFCB;  // 0058FF79 jz 0x0058EFCB
    ua = c.eax; ub = 0x98D2A901u;  // 0058FF7F cmp eax, 0x98D2A901
        goto loc_0058EE8E;  // 0058FF84 jmp 0x0058EE8E
    }
    if (c.eax <= 0x9AF3E4C4u) {  // 0058FF8E jnbe 0x0058FFE3
        if (c.eax == 0x9AF3E4C4u) goto loc_0058EF42;  // 0058FF90 jz 0x0058EF42
        if (c.eax <= 0x9A44DF1Eu) {  // 0058FF9B jnbe 0x0058FFC3
            if (c.eax == 0x9A44DF1Eu) goto loc_0058EFCB;  // 0058FF9D jz 0x0058EFCB
            if (c.eax == 0x99CA82D7u) goto loc_0058F0DA;  // 0058FFA8 jz 0x0058F0DA
            if (c.eax == 0x99CB8902u) goto loc_0058EF90;  // 0058FFB3 jz 0x0058EF90
    ua = c.eax; ub = 0x99CCF0CCu;  // 0058FFB9 cmp eax, 0x99CCF0CC
            goto loc_0058EF8E;  // 0058FFBE jmp 0x0058EF8E
        }
        if (c.eax == 0x9A652FCDu) goto loc_0058EF90;  // 0058FFC8 jz 0x0058EF90
        if (c.eax == 0x9A7145F5u) goto loc_0058EF42;  // 0058FFD3 jz 0x0058EF42
    ua = c.eax; ub = 0x9AEC9C1Au;  // 0058FFD9 cmp eax, 0x9AEC9C1A
        goto loc_0058EF8E;  // 0058FFDE jmp 0x0058EF8E
    }
    if (c.eax <= 0x9DC74345u) {  // 0058FFE8 jnbe 0x00590010
        if (c.eax == 0x9DC74345u) goto loc_0058EF42;  // 0058FFEA jz 0x0058EF42
        if (c.eax == 0x9C0E3C3Du) goto loc_0058EF90;  // 0058FFF5 jz 0x0058EF90
        if (c.eax == 0x9C1519ACu) goto loc_0058F0DA;  // 00590000 jz 0x0058F0DA
    ua = c.eax; ub = 0x9CAD0B77u;  // 00590006 cmp eax, 0x9CAD0B77
        goto loc_0058EF8E;  // 0059000B jmp 0x0058EF8E
    }
    if (c.eax == 0x9E8B61C4u) goto loc_0058F0DA;  // 00590015 jz 0x0058F0DA
    if (c.eax == 0x9EAB50E1u) goto loc_0058EF90;  // 00590020 jz 0x0058EF90
    ua = c.eax; ub = 0x9ECCE58Au;  // 00590026 cmp eax, 0x9ECCE58A
    goto loc_0058EDAE;  // 0059002B jmp 0x0058EDAE
loc_00590030:
    c.eax = R32(c.esp + 0x8u);  // 00590030 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00590036 jz 0x0059003E
        W32(c.eax, 0x0u);  // 00590038 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0059003E mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00590044 jz 0x0059004C
        W32(c.eax, 0x45E1B0u);  // 00590046 mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 0059004C mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00590052 jz 0x0059005A
        W32(c.eax, 0x0u);  // 00590054 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0059005A mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 00590060 jz 0x0058EFC8
    W32(c.eax, 0x45E330u);  // 00590066 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 0059006C ret
loc_0059006D:
    if (c.eax <= 0xAEB1527Du) {  // 00590072 jnbe 0x0059021B
        if (c.eax == 0xAEB1527Du) goto loc_0058EF42;  // 00590078 jz 0x0058EF42
        if (c.eax <= 0xA3D681E3u) {  // 00590083 jnbe 0x00590136
            if (c.eax == 0xA3D681E3u) goto loc_0058F0DA;  // 00590089 jz 0x0058F0DA
            if (c.eax <= 0xA2253FFDu) {  // 00590094 jnbe 0x005900E9
                if (c.eax == 0xA2253FFDu) goto loc_0058EE94;  // 00590096 jz 0x0058EE94
                if (c.eax <= 0xA0A79061u) {  // 005900A1 jnbe 0x005900C9
                    if (c.eax == 0xA0A79061u) goto loc_0058EF90;  // 005900A3 jz 0x0058EF90
                    if (c.eax == 0x9F19950Cu) goto loc_0058F0DA;  // 005900AE jz 0x0058F0DA
                    if (c.eax == 0xA027AABFu) goto loc_0058EF90;  // 005900B9 jz 0x0058EF90
    ua = c.eax; ub = 0xA066A2F6u;  // 005900BF cmp eax, 0xA066A2F6
                    goto loc_0058F0D4;  // 005900C4 jmp 0x0058F0D4
                }
                if (c.eax == 0xA171373Fu) goto loc_0058EFCB;  // 005900CE jz 0x0058EFCB
                if (c.eax == 0xA1763CC1u) goto loc_0058F0DA;  // 005900D9 jz 0x0058F0DA
    ua = c.eax; ub = 0xA1930943u;  // 005900DF cmp eax, 0xA1930943
                goto loc_0058EF8E;  // 005900E4 jmp 0x0058EF8E
            }
            if (c.eax <= 0xA31C116Eu) {  // 005900EE jnbe 0x00590116
                if (c.eax == 0xA31C116Eu) goto loc_0058EF90;  // 005900F0 jz 0x0058EF90
                if (c.eax == 0xA22FA6BAu) goto loc_0058EFCB;  // 005900FB jz 0x0058EFCB
                if (c.eax == 0xA264FBF5u) goto loc_0058F0DA;  // 00590106 jz 0x0058F0DA
    ua = c.eax; ub = 0xA287DC52u;  // 0059010C cmp eax, 0xA287DC52
                goto loc_0058EE8E;  // 00590111 jmp 0x0058EE8E
            }
            if (c.eax == 0xA33A251Du) goto loc_0058F07C;  // 0059011B jz 0x0058F07C
            if (c.eax == 0xA3768A5Du) goto loc_0058F0DA;  // 00590126 jz 0x0058F0DA
    ua = c.eax; ub = 0xA3B8E90Eu;  // 0059012C cmp eax, 0xA3B8E90E
            goto loc_0058EFC9;  // 00590131 jmp 0x0058EFC9
        }
        if (c.eax <= 0xAA7E54B7u) {  // 0059013B jnbe 0x00590190
            if (c.eax == 0xAA7E54B7u) goto loc_0058EF90;  // 0059013D jz 0x0058EF90
            if (c.eax <= 0xA8CD6CB7u) {  // 00590148 jnbe 0x00590170
                if (c.eax == 0xA8CD6CB7u) goto loc_0058EF90;  // 0059014A jz 0x0058EF90
                if (c.eax == 0xA6289AC2u) goto loc_0058EE51;  // 00590155 jz 0x0058EE51
                if (c.eax == 0xA78B2C24u) goto loc_005909BF;  // 00590160 jz 0x005909BF
    ua = c.eax; ub = 0xA7AD4A18u;  // 00590166 cmp eax, 0xA7AD4A18
                goto loc_0058EF8E;  // 0059016B jmp 0x0058EF8E
            }
            if (c.eax == 0xA8CE4655u) goto loc_0058EF90;  // 00590175 jz 0x0058EF90
            if (c.eax == 0xAA35A0B5u) goto loc_0058EF90;  // 00590180 jz 0x0058EF90
    ua = c.eax; ub = 0xAA3CDDDEu;  // 00590186 cmp eax, 0xAA3CDDDE
            goto loc_0058EE8E;  // 0059018B jmp 0x0058EE8E
        }
        if (c.eax <= 0xAD6D6FD5u) {  // 00590195 jnbe 0x005901BD
            if (c.eax == 0xAD6D6FD5u) goto loc_0058EF90;  // 00590197 jz 0x0058EF90
            if (c.eax == 0xABC1DF0Au) goto loc_0058EF90;  // 005901A2 jz 0x0058EF90
            if (c.eax == 0xAC835695u) goto loc_0058EE94;  // 005901AD jz 0x0058EE94
    ua = c.eax; ub = 0xAC91E5FBu;  // 005901B3 cmp eax, 0xAC91E5FB
            goto loc_0058EF8E;  // 005901B8 jmp 0x0058EF8E
        }
        if (c.eax == 0xAD8F34A0u) goto loc_0058EF90;  // 005901C2 jz 0x0058EF90
        if (c.eax == 0xAE2893A2u) goto loc_0058EE51;  // 005901CD jz 0x0058EE51
        if (c.eax != 0xAEAE4E0Bu) goto loc_0058EFC8;  // 005901D8 jnz 0x0058EFC8
        c.eax = R32(c.esp + 0x8u);  // 005901DE mov eax, [esp+0x08]
        if (c.eax != 0) {  // 005901E4 jz 0x005901EC
            W32(c.eax, 0x0u);  // 005901E6 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 005901EC mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 005901F2 jz 0x005901FA
            W32(c.eax, 0x45E2D0u);  // 005901F4 mov dword ptr [eax], 0x45E2D0
        }
        c.eax = R32(c.esp + 0x10u);  // 005901FA mov eax, [esp+0x10]
        if (c.eax != 0) {  // 00590200 jz 0x00590208
            W32(c.eax, 0x0u);  // 00590202 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 00590208 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_0058EFC8;  // 0059020E jz 0x0058EFC8
        W32(c.eax, 0x45E330u);  // 00590214 mov dword ptr [eax], 0x45E330
        return Ret(c);  // 0059021A ret
    }
    if (c.eax <= 0xB4730057u) {  // 00590220 jnbe 0x005902D3
        if (c.eax == 0xB4730057u) goto loc_0058EE51;  // 00590226 jz 0x0058EE51
        if (c.eax <= 0xB13F0C5Eu) {  // 00590231 jnbe 0x00590286
            if (c.eax == 0xB13F0C5Eu) goto loc_0058F0DA;  // 00590233 jz 0x0058F0DA
            if (c.eax <= 0xAF6FD78Fu) {  // 0059023E jnbe 0x00590266
                if (c.eax == 0xAF6FD78Fu) goto loc_0058EE51;  // 00590240 jz 0x0058EE51
                if (c.eax == 0xAEE44119u) goto loc_005909BF;  // 0059024B jz 0x005909BF
                if (c.eax == 0xAEE61F94u) goto loc_0058F0DA;  // 00590256 jz 0x0058F0DA
    ua = c.eax; ub = 0xAF656855u;  // 0059025C cmp eax, 0xAF656855
                goto loc_0058EE4B;  // 00590261 jmp 0x0058EE4B
            }
            if (c.eax == 0xAFF32D79u) goto loc_0058F0DA;  // 0059026B jz 0x0058F0DA
            if (c.eax == 0xAFF9C3B8u) goto loc_0058EFCB;  // 00590276 jz 0x0058EFCB
    ua = c.eax; ub = 0xB0996BDCu;  // 0059027C cmp eax, 0xB0996BDC
            goto loc_0058EDAE;  // 00590281 jmp 0x0058EDAE
        }
        if (c.eax <= 0xB31E91B0u) {  // 0059028B jnbe 0x005902B3
            if (c.eax == 0xB31E91B0u) goto loc_0058EF90;  // 0059028D jz 0x0058EF90
            if (c.eax == 0xB1812439u) goto loc_0058EF42;  // 00590298 jz 0x0058EF42
            if (c.eax == 0xB217897Fu) goto loc_0058EDF7;  // 005902A3 jz 0x0058EDF7
    ua = c.eax; ub = 0xB2F8556Fu;  // 005902A9 cmp eax, 0xB2F8556F
            goto loc_0058EE8E;  // 005902AE jmp 0x0058EE8E
        }
        if (c.eax == 0xB330B301u) goto loc_0058EF90;  // 005902B8 jz 0x0058EF90
        if (c.eax == 0xB3845CC4u) goto loc_0058EFCB;  // 005902C3 jz 0x0058EFCB
    ua = c.eax; ub = 0xB42C3B83u;  // 005902C9 cmp eax, 0xB42C3B83
        goto loc_0058EF8E;  // 005902CE jmp 0x0058EF8E
    }
    if (c.eax <= 0xB873524Fu) {  // 005902D8 jnbe 0x0059032D
        if (c.eax == 0xB873524Fu) goto loc_0058EFCB;  // 005902DA jz 0x0058EFCB
        if (c.eax <= 0xB61A7388u) {  // 005902E5 jnbe 0x0059030D
            if (c.eax == 0xB61A7388u) goto loc_0058EF90;  // 005902E7 jz 0x0058EF90
            if (c.eax == 0xB5B3A1F8u) goto loc_0058EF90;  // 005902F2 jz 0x0058EF90
            if (c.eax == 0xB5EA7CDFu) goto loc_0058EF90;  // 005902FD jz 0x0058EF90
    ua = c.eax; ub = 0xB5EF42C3u;  // 00590303 cmp eax, 0xB5EF42C3
            goto loc_0058EF8E;  // 00590308 jmp 0x0058EF8E
        }
        if (c.eax == 0xB66101F1u) goto loc_0058EF90;  // 00590312 jz 0x0058EF90
        if (c.eax == 0xB6ABDC5Eu) goto loc_0058F0DA;  // 0059031D jz 0x0058F0DA
    ua = c.eax; ub = 0xB7F3F874u;  // 00590323 cmp eax, 0xB7F3F874
        goto loc_0058F248;  // 00590328 jmp 0x0058F248
    }
    if (c.eax <= 0xB8EAFADDu) {  // 00590332 jnbe 0x0059035A
        if (c.eax == 0xB8EAFADDu) goto loc_0058F0DA;  // 00590334 jz 0x0058F0DA
        if (c.eax == 0xB8826C68u) goto loc_0058EF90;  // 0059033F jz 0x0058EF90
        if (c.eax == 0xB89AEC99u) goto loc_0058FE27;  // 0059034A jz 0x0058FE27
    ua = c.eax; ub = 0xB8E86881u;  // 00590350 cmp eax, 0xB8E86881
        goto loc_0058EF3C;  // 00590355 jmp 0x0058EF3C
    }
    if (c.eax == 0xB9766E80u) goto loc_0058EDF7;  // 0059035F jz 0x0058EDF7
    ua = c.eax; ub = 0xBAD1EF6Du;  // 00590365 cmp eax, 0xBAD1EF6D
    goto loc_0058F248;  // 0059036A jmp 0x0058F248
loc_0059036F:
    if (c.eax <= 0xDCE273FBu) {  // 00590374 jnbe 0x005906BE
        if (c.eax == 0xDCE273FBu) goto loc_0058F24E;  // 0059037A jz 0x0058F24E
        if (c.eax <= 0xCBFBA6D8u) {  // 00590385 jnbe 0x0059056A
            if (c.eax == 0xCBFBA6D8u) goto loc_0058EF90;  // 0059038B jz 0x0058EF90
            if (c.eax <= 0xC3F4BDFCu) {  // 00590396 jnbe 0x00590449
                if (c.eax == 0xC3F4BDFCu) goto loc_005909BF;  // 0059039C jz 0x005909BF
                if (c.eax <= 0xC07C63AAu) {  // 005903A7 jnbe 0x005903FC
                    if (c.eax == 0xC07C63AAu) goto loc_0058EF90;  // 005903A9 jz 0x0058EF90
                    if (c.eax <= 0xBE944753u) {  // 005903B4 jnbe 0x005903DC
                        if (c.eax == 0xBE944753u) goto loc_0058EE94;  // 005903B6 jz 0x0058EE94
                        if (c.eax == 0xBB86CAB1u) goto loc_0058EF90;  // 005903C1 jz 0x0058EF90
                        if (c.eax == 0xBE149B8Cu) goto loc_0058EFCB;  // 005903CC jz 0x0058EFCB
    ua = c.eax; ub = 0xBE5F9A9Fu;  // 005903D2 cmp eax, 0xBE5F9A9F
                        goto loc_0058EF8E;  // 005903D7 jmp 0x0058EF8E
                    }
                    if (c.eax == 0xBF1ECAAAu) goto loc_0058F0DA;  // 005903E1 jz 0x0058F0DA
                    if (c.eax == 0xBF9DC6E4u) goto loc_0058EF90;  // 005903EC jz 0x0058EF90
    ua = c.eax; ub = 0xBFC60F36u;  // 005903F2 cmp eax, 0xBFC60F36
                    goto loc_0058F248;  // 005903F7 jmp 0x0058F248
                }
                if (c.eax <= 0xC0F54BD3u) {  // 00590401 jnbe 0x00590429
                    if (c.eax == 0xC0F54BD3u) goto loc_0058EE94;  // 00590403 jz 0x0058EE94
                    if (c.eax == 0xC0BB2676u) goto loc_0058EE94;  // 0059040E jz 0x0058EE94
                    if (c.eax == 0xC0F54BD1u) goto loc_0058EE94;  // 00590419 jz 0x0058EE94
    ua = c.eax; ub = 0xC0F54BD2u;  // 0059041F cmp eax, 0xC0F54BD2
                    goto loc_0058EE8E;  // 00590424 jmp 0x0058EE8E
                }
                if (c.eax == 0xC0F54BD4u) goto loc_0058EE94;  // 0059042E jz 0x0058EE94
                if (c.eax == 0xC25F482Cu) goto loc_0058F0DA;  // 00590439 jz 0x0058F0DA
    ua = c.eax; ub = 0xC271A9CFu;  // 0059043F cmp eax, 0xC271A9CF
                goto loc_0058F0D4;  // 00590444 jmp 0x0058F0D4
            }
            if (c.eax <= 0xC54B0523u) {  // 0059044E jnbe 0x0059051D
                if (c.eax == 0xC54B0523u) goto loc_0058EE94;  // 00590454 jz 0x0058EE94
                if (c.eax <= 0xC51BB1A2u) {  // 0059045F jnbe 0x005904FD
                    if (c.eax == 0xC51BB1A2u) goto loc_0058EDF7;  // 00590465 jz 0x0058EDF7
                    if (c.eax != 0xC4813666u) {  // 00590470 jz 0x005904C0
                        if (c.eax != 0xC511E266u) {  // 00590477 jz 0x00590483
    ua = c.eax; ub = 0xC51219A9u;  // 00590479 cmp eax, 0xC51219A9
                            goto loc_0058EE4B;  // 0059047E jmp 0x0058EE4B
                        }
                        c.eax = R32(c.esp + 0x8u);  // 00590483 mov eax, [esp+0x08]
                        if (c.eax != 0) {  // 00590489 jz 0x00590491
                            W32(c.eax, 0x0u);  // 0059048B mov dword ptr [eax], 0x00
                        }
                        c.eax = R32(c.esp + 0xCu);  // 00590491 mov eax, [esp+0x0C]
                        if (c.eax != 0) {  // 00590497 jz 0x0059049F
                            W32(c.eax, 0x458F30u);  // 00590499 mov dword ptr [eax], 0x458F30
                        }
                        c.eax = R32(c.esp + 0x10u);  // 0059049F mov eax, [esp+0x10]
                        if (c.eax != 0) {  // 005904A5 jz 0x005904AD
                            W32(c.eax, 0x0u);  // 005904A7 mov dword ptr [eax], 0x00
                        }
                        c.eax = R32(c.esp + 0x14u);  // 005904AD mov eax, [esp+0x14]
                        if (c.eax == 0) goto loc_0058EFC8;  // 005904B3 jz 0x0058EFC8
                        W32(c.eax, 0x458EC0u);  // 005904B9 mov dword ptr [eax], 0x458EC0
                        return Ret(c);  // 005904BF ret
                    }
                    c.eax = R32(c.esp + 0x8u);  // 005904C0 mov eax, [esp+0x08]
                    if (c.eax != 0) {  // 005904C6 jz 0x005904CE
                        W32(c.eax, 0x0u);  // 005904C8 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0xCu);  // 005904CE mov eax, [esp+0x0C]
                    if (c.eax != 0) {  // 005904D4 jz 0x005904DC
                        W32(c.eax, 0x458EF0u);  // 005904D6 mov dword ptr [eax], 0x458EF0
                    }
                    c.eax = R32(c.esp + 0x10u);  // 005904DC mov eax, [esp+0x10]
                    if (c.eax != 0) {  // 005904E2 jz 0x005904EA
                        W32(c.eax, 0x0u);  // 005904E4 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0x14u);  // 005904EA mov eax, [esp+0x14]
                    if (c.eax == 0) goto loc_0058EFC8;  // 005904F0 jz 0x0058EFC8
                    W32(c.eax, 0x458F20u);  // 005904F6 mov dword ptr [eax], 0x458F20
                    return Ret(c);  // 005904FC ret
                }
                if (c.eax == 0xC51BB6D1u) goto loc_0058EF90;  // 00590502 jz 0x0058EF90
                if (c.eax == 0xC51BBE06u) goto loc_0058EDF7;  // 0059050D jz 0x0058EDF7
    ua = c.eax; ub = 0xC548BCB7u;  // 00590513 cmp eax, 0xC548BCB7
                goto loc_0058EDAE;  // 00590518 jmp 0x0058EDAE
            }
            if (c.eax <= 0xC8B639CEu) {  // 00590522 jnbe 0x0059054A
                if (c.eax == 0xC8B639CEu) goto loc_0058EFCB;  // 00590524 jz 0x0058EFCB
                if (c.eax == 0xC6C08C3Fu) goto loc_0058EF90;  // 0059052F jz 0x0058EF90
                if (c.eax == 0xC786FA48u) goto loc_0058EF90;  // 0059053A jz 0x0058EF90
    ua = c.eax; ub = 0xC8B638D8u;  // 00590540 cmp eax, 0xC8B638D8
                goto loc_0058EFC9;  // 00590545 jmp 0x0058EFC9
            }
            if (c.eax == 0xC904BB71u) goto loc_0058EF90;  // 0059054F jz 0x0058EF90
            if (c.eax == 0xCAA8A9A7u) goto loc_0058EE94;  // 0059055A jz 0x0058EE94
    ua = c.eax; ub = 0xCAEBA6A6u;  // 00590560 cmp eax, 0xCAEBA6A6
            goto loc_0058F248;  // 00590565 jmp 0x0058F248
        }
        if (c.eax <= 0xD66DCF8Cu) {  // 0059056F jnbe 0x00590622
            if (c.eax == 0xD66DCF8Cu) goto loc_0058EF90;  // 00590575 jz 0x0058EF90
            if (c.eax <= 0xCF099BA7u) {  // 00590580 jnbe 0x005905D5
                if (c.eax == 0xCF099BA7u) goto loc_0058EF90;  // 00590582 jz 0x0058EF90
                if (c.eax <= 0xCC2BACA1u) {  // 0059058D jnbe 0x005905B5
                    if (c.eax == 0xCC2BACA1u) goto loc_0058F0DA;  // 0059058F jz 0x0058F0DA
                    if (c.eax == 0xCBFFAC0Du) goto loc_0058F24E;  // 0059059A jz 0x0058F24E
                    if (c.eax == 0xCC043125u) goto loc_0058EE51;  // 005905A5 jz 0x0058EE51
    ua = c.eax; ub = 0xCC045C84u;  // 005905AB cmp eax, 0xCC045C84
                    goto loc_0058EDF1;  // 005905B0 jmp 0x0058EDF1
                }
                if (c.eax == 0xCD84C908u) goto loc_0058EF90;  // 005905BA jz 0x0058EF90
                if (c.eax == 0xCE29C482u) goto loc_0058EF90;  // 005905C5 jz 0x0058EF90
    ua = c.eax; ub = 0xCE8A66F4u;  // 005905CB cmp eax, 0xCE8A66F4
                goto loc_0058EFC9;  // 005905D0 jmp 0x0058EFC9
            }
            if (c.eax <= 0xD4133AF2u) {  // 005905DA jnbe 0x00590602
                if (c.eax == 0xD4133AF2u) goto loc_0058EF90;  // 005905DC jz 0x0058EF90
                if (c.eax == 0xCF19B2C3u) goto loc_0058EE94;  // 005905E7 jz 0x0058EE94
                if (c.eax == 0xCF1E52A5u) goto loc_0058EE51;  // 005905F2 jz 0x0058EE51
    ua = c.eax; ub = 0xD1C52A4Fu;  // 005905F8 cmp eax, 0xD1C52A4F
                goto loc_0058F0D4;  // 005905FD jmp 0x0058F0D4
            }
            if (c.eax == 0xD41BEA7Eu) goto loc_0058EF90;  // 00590607 jz 0x0058EF90
            if (c.eax == 0xD553F35Au) goto loc_0058EF90;  // 00590612 jz 0x0058EF90
    ua = c.eax; ub = 0xD57E151Du;  // 00590618 cmp eax, 0xD57E151D
            goto loc_0058EE8E;  // 0059061D jmp 0x0058EE8E
        }
        if (c.eax <= 0xD8F389A7u) {  // 00590627 jnbe 0x0059067C
            if (c.eax == 0xD8F389A7u) goto loc_0058EDF7;  // 00590629 jz 0x0058EDF7
            if (c.eax <= 0xD850F89Eu) {  // 00590634 jnbe 0x0059065C
                if (c.eax == 0xD850F89Eu) goto loc_005909BF;  // 00590636 jz 0x005909BF
                if (c.eax == 0xD6EAFAD9u) goto loc_0058F0DA;  // 00590641 jz 0x0058F0DA
                if (c.eax == 0xD70ABFB1u) goto loc_0058F0DA;  // 0059064C jz 0x0058F0DA
    ua = c.eax; ub = 0xD82F7174u;  // 00590652 cmp eax, 0xD82F7174
                goto loc_0058F248;  // 00590657 jmp 0x0058F248
            }
            if (c.eax == 0xD8D2AA25u) goto loc_0058EE94;  // 00590661 jz 0x0058EE94
            if (c.eax == 0xD8DBB2BBu) goto loc_0058F0DA;  // 0059066C jz 0x0058F0DA
    ua = c.eax; ub = 0xD8E13E71u;  // 00590672 cmp eax, 0xD8E13E71
            goto loc_0058EE8E;  // 00590677 jmp 0x0058EE8E
        }
        if (c.eax <= 0xD952B5CFu) {  // 00590681 jnbe 0x005906A9
            if (c.eax == 0xD952B5CFu) goto loc_0058EE51;  // 00590683 jz 0x0058EE51
            if (c.eax == 0xD8F3B227u) goto loc_0058EDF7;  // 0059068E jz 0x0058EDF7
            if (c.eax == 0xD91B375Du) goto loc_0058EDF7;  // 00590699 jz 0x0058EDF7
    ua = c.eax; ub = 0xD91E5C5Bu;  // 0059069F cmp eax, 0xD91E5C5B
            goto loc_0058F0D4;  // 005906A4 jmp 0x0058F0D4
        }
        if (c.eax == 0xDA24DBE7u) goto loc_0058EE51;  // 005906AE jz 0x0058EE51
    ua = c.eax; ub = 0xDBCF23C0u;  // 005906B4 cmp eax, 0xDBCF23C0
        goto loc_0058EE8E;  // 005906B9 jmp 0x0058EE8E
    }
    if (c.eax <= 0xEC02FC10u) {  // 005906C3 jnbe 0x005908AD
        if (c.eax == 0xEC02FC10u) goto loc_0058F0DA;  // 005906C9 jz 0x0058F0DA
        if (c.eax <= 0xE2A39A33u) {  // 005906D4 jnbe 0x005907C4
            if (c.eax == 0xE2A39A33u) goto loc_0058EDB4;  // 005906DA jz 0x0058EDB4
            if (c.eax <= 0xE057503Bu) {  // 005906E5 jnbe 0x00590777
                if (c.eax != 0xE057503Bu) {  // 005906EB jz 0x0059073A
                    if (c.eax <= 0xDECA7F50u) {  // 005906F2 jnbe 0x0059071A
                        if (c.eax == 0xDECA7F50u) goto loc_0058EDB4;  // 005906F4 jz 0x0058EDB4
                        if (c.eax == 0xDD7E1820u) goto loc_0058EF90;  // 005906FF jz 0x0058EF90
                        if (c.eax == 0xDDFA2C42u) goto loc_0058EE94;  // 0059070A jz 0x0058EE94
    ua = c.eax; ub = 0xDE065107u;  // 00590710 cmp eax, 0xDE065107
                        goto loc_0058EF8E;  // 00590715 jmp 0x0058EF8E
                    }
                    if (c.eax == 0xDEDBF624u) goto loc_0058EE94;  // 0059071F jz 0x0058EE94
                    if (c.eax == 0xDF09FD77u) goto loc_0058EFCB;  // 0059072A jz 0x0058EFCB
    ua = c.eax; ub = 0xDFE2186Cu;  // 00590730 cmp eax, 0xDFE2186C
                    goto loc_0058F0D4;  // 00590735 jmp 0x0058F0D4
                }
                c.eax = R32(c.esp + 0x8u);  // 0059073A mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00590740 jz 0x00590748
                    W32(c.eax, 0x0u);  // 00590742 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00590748 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 0059074E jz 0x00590756
                    W32(c.eax, 0x458F30u);  // 00590750 mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 00590756 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 0059075C jz 0x00590764
                    W32(c.eax, 0x0u);  // 0059075E mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 00590764 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_0058EFC8;  // 0059076A jz 0x0058EFC8
                W32(c.eax, 0x458EC0u);  // 00590770 mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 00590776 ret
            }
            if (c.eax <= 0xE104FD5Cu) {  // 0059077C jnbe 0x005907A4
                if (c.eax == 0xE104FD5Cu) goto loc_0058EDB4;  // 0059077E jz 0x0058EDB4
                if (c.eax == 0xE0B632E1u) goto loc_0058EF42;  // 00590789 jz 0x0058EF42
                if (c.eax == 0xE0B632E2u) goto loc_0058EF42;  // 00590794 jz 0x0058EF42
    ua = c.eax; ub = 0xE0E46B1Du;  // 0059079A cmp eax, 0xE0E46B1D
                goto loc_0058F0D4;  // 0059079F jmp 0x0058F0D4
            }
            if (c.eax == 0xE223AAD3u) goto loc_0058EF90;  // 005907A9 jz 0x0058EF90
            if (c.eax == 0xE223C6AAu) goto loc_0058EFCB;  // 005907B4 jz 0x0058EFCB
    ua = c.eax; ub = 0xE29137E5u;  // 005907BA cmp eax, 0xE29137E5
            goto loc_0058EE8E;  // 005907BF jmp 0x0058EE8E
        }
        if (c.eax <= 0xE61FE49Bu) {  // 005907C9 jnbe 0x00590860
            if (c.eax == 0xE61FE49Bu) goto loc_0058EE94;  // 005907CF jz 0x0058EE94
            if (c.eax <= 0xE33CB884u) {  // 005907DA jnbe 0x00590840
                if (c.eax == 0xE33CB884u) goto loc_0058F0DA;  // 005907DC jz 0x0058F0DA
                if (c.eax == 0xE2C9CCDDu) goto loc_0058EF90;  // 005907E7 jz 0x0058EF90
                if (c.eax == 0xE2E8D8A5u) goto loc_0058EDF7;  // 005907F2 jz 0x0058EDF7
                if (c.eax != 0xE337F297u) goto loc_0058EFC8;  // 005907FD jnz 0x0058EFC8
                c.eax = R32(c.esp + 0x8u);  // 00590803 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00590809 jz 0x00590811
                    W32(c.eax, 0x0u);  // 0059080B mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00590811 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00590817 jz 0x0059081F
                    W32(c.eax, 0x45E210u);  // 00590819 mov dword ptr [eax], 0x45E210
                }
                c.eax = R32(c.esp + 0x10u);  // 0059081F mov eax, [esp+0x10]
                if (c.eax != 0) {  // 00590825 jz 0x0059082D
                    W32(c.eax, 0x0u);  // 00590827 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 0059082D mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_0058EFC8;  // 00590833 jz 0x0058EFC8
                W32(c.eax, 0x45E330u);  // 00590839 mov dword ptr [eax], 0x45E330
                return Ret(c);  // 0059083F ret
            }
            if (c.eax == 0xE5D3774Fu) goto loc_0058F0DA;  // 00590845 jz 0x0058F0DA
            if (c.eax == 0xE5D3A68Du) goto loc_0058F0DA;  // 00590850 jz 0x0058F0DA
    ua = c.eax; ub = 0xE5F891D2u;  // 00590856 cmp eax, 0xE5F891D2
            goto loc_0058EF8E;  // 0059085B jmp 0x0058EF8E
        }
        if (c.eax <= 0xE6F61FA7u) {  // 00590865 jnbe 0x0059088D
            if (c.eax == 0xE6F61FA7u) goto loc_0058F0DA;  // 00590867 jz 0x0058F0DA
            if (c.eax == 0xE62840C4u) goto loc_0058EE94;  // 00590872 jz 0x0058EE94
            if (c.eax == 0xE6A020C4u) goto loc_0058EE94;  // 0059087D jz 0x0058EE94
    ua = c.eax; ub = 0xE6F61FA4u;  // 00590883 cmp eax, 0xE6F61FA4
            goto loc_0058F0D4;  // 00590888 jmp 0x0058F0D4
        }
        if (c.eax == 0xE6F61FF2u) goto loc_0058EE94;  // 00590892 jz 0x0058EE94
        if (c.eax == 0xE86F599Au) goto loc_0058F0DA;  // 0059089D jz 0x0058F0DA
    ua = c.eax; ub = 0xEA4A313Au;  // 005908A3 cmp eax, 0xEA4A313A
        goto loc_0058EF8E;  // 005908A8 jmp 0x0058EF8E
    }
    if (c.eax <= 0xEEB54044u) {  // 005908B2 jnbe 0x00590965
        if (c.eax == 0xEEB54044u) goto loc_0058EF90;  // 005908B8 jz 0x0058EF90
        if (c.eax <= 0xEC2BCFDDu) {  // 005908C3 jnbe 0x00590918
            if (c.eax == 0xEC2BCFDDu) goto loc_0058F0DA;  // 005908C5 jz 0x0058F0DA
            if (c.eax <= 0xEC0A1800u) {  // 005908D0 jnbe 0x005908F8
                if (c.eax == 0xEC0A1800u) goto loc_0058EFCB;  // 005908D2 jz 0x0058EFCB
                if (c.eax == 0xEC05B8E0u) goto loc_0058F0DA;  // 005908DD jz 0x0058F0DA
                if (c.eax == 0xEC070BE6u) goto loc_0058EF90;  // 005908E8 jz 0x0058EF90
    ua = c.eax; ub = 0xEC099BBCu;  // 005908EE cmp eax, 0xEC099BBC
                goto loc_0058F0D4;  // 005908F3 jmp 0x0058F0D4
            }
            if (c.eax == 0xEC0B8919u) goto loc_0058F0DA;  // 005908FD jz 0x0058F0DA
            if (c.eax == 0xEC0BD591u) goto loc_0058F0DA;  // 00590908 jz 0x0058F0DA
    ua = c.eax; ub = 0xEC299128u;  // 0059090E cmp eax, 0xEC299128
            goto loc_0058EE8E;  // 00590913 jmp 0x0058EE8E
        }
        if (c.eax <= 0xEE367AFAu) {  // 0059091D jnbe 0x00590945
            if (c.eax == 0xEE367AFAu) goto loc_0058EF90;  // 0059091F jz 0x0058EF90
            if (c.eax == 0xEC5D0F65u) goto loc_0058EF90;  // 0059092A jz 0x0058EF90
            if (c.eax == 0xED6F4CCCu) goto loc_0058EE94;  // 00590935 jz 0x0058EE94
    ua = c.eax; ub = 0xEDC6DDD3u;  // 0059093B cmp eax, 0xEDC6DDD3
            goto loc_0058EEF9;  // 00590940 jmp 0x0058EEF9
        }
        if (c.eax == 0xEE885A52u) goto loc_0058EF90;  // 0059094A jz 0x0058EF90
        if (c.eax == 0xEEAD8089u) goto loc_0058EE51;  // 00590955 jz 0x0058EE51
    ua = c.eax; ub = 0xEEADF3F2u;  // 0059095B cmp eax, 0xEEADF3F2
        goto loc_0058EE4B;  // 00590960 jmp 0x0058EE4B
    }
    if (c.eax > 0xF9364BE7u) goto loc_005909FC;  // 0059096A jnbe 0x005909FC
    if (c.eax == 0xF9364BE7u) goto loc_0058EDB4;  // 00590970 jz 0x0058EDB4
    if (c.eax <= 0xF3B8DCE5u) {  // 0059097B jnbe 0x005909A3
        if (c.eax == 0xF3B8DCE5u) goto loc_0058EF90;  // 0059097D jz 0x0058EF90
        if (c.eax == 0xEF260D98u) goto loc_0058EDB4;  // 00590988 jz 0x0058EDB4
        if (c.eax == 0xEF6522F9u) goto loc_0058EE51;  // 00590993 jz 0x0058EE51
    ua = c.eax; ub = 0xF203DF5Eu;  // 00590999 cmp eax, 0xF203DF5E
        goto loc_0058F0D4;  // 0059099E jmp 0x0058F0D4
    }
    if (c.eax == 0xF56955A1u) goto loc_0058EF90;  // 005909A8 jz 0x0058EF90
    if (c.eax == 0xF8B8E073u) goto loc_005909BF;  // 005909B3 jz 0x005909BF
    ua = c.eax; ub = 0xF8CB7452u;  // 005909B5 cmp eax, 0xF8CB7452
    goto loc_0058F0D4;  // 005909BA jmp 0x0058F0D4
loc_005909BF:
    c.eax = R32(c.esp + 0x8u);  // 005909BF mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005909C5 jz 0x005909CD
        W32(c.eax, 0x0u);  // 005909C7 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 005909CD mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005909D3 jz 0x005909DB
        W32(c.eax, 0x458F30u);  // 005909D5 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 005909DB mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005909E1 jz 0x005909E9
        W32(c.eax, 0x0u);  // 005909E3 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 005909E9 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0058EFC8;  // 005909EF jz 0x0058EFC8
    W32(c.eax, 0x458EC0u);  // 005909F5 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 005909FB ret
loc_005909FC:
    if (c.eax <= 0xFD2768EAu) {  // 00590A01 jnbe 0x00590A29
        if (c.eax == 0xFD2768EAu) goto loc_0058EEFF;  // 00590A03 jz 0x0058EEFF
        if (c.eax == 0xFA79D674u) goto loc_0058F24E;  // 00590A0E jz 0x0058F24E
        if (c.eax == 0xFA9A8384u) goto loc_0058EF90;  // 00590A19 jz 0x0058EF90
    ua = c.eax; ub = 0xFBAC8485u;  // 00590A1F cmp eax, 0xFBAC8485
        goto loc_0058EF8E;  // 00590A24 jmp 0x0058EF8E
    }
    if (c.eax == 0xFD6181BDu) goto loc_0058EF90;  // 00590A2E jz 0x0058EF90
    ua = c.eax; ub = 0xFF7C2A57u;  // 00590A34 cmp eax, 0xFF7C2A57
    goto loc_0058F0D4;  // 00590A39 jmp 0x0058F0D4
}

// BroLvl_liberator_BomberDamageZones (00595C00): the texts rwing, nose, tail, lwing, nose right, wing right, bomb bay right, waist right, tail right, wing left, tail left, nose left, bomb bay left, waist left, v_me323_nose.xmp, v_me323_wingl.xmp, v_me323_wingr.xmp, v_me323_body.xmp, v_me323_nose_d1.xmp, v_me323_wingl_d1.xmp, v_me323_wingr_d1.xmp, v_me323_body_d1.xmp, v_me323_nose_d2.xmp, v_me323_wingl_d2.xmp, v_me323_wingr_d2.xmp, v_me323_body_d2.xmp, v_g_me109nose.xmp, v_g_me109wingleft.xmp, v_g_me109wingright.xmp, v_g_me109tail.xmp, v_fw190_nose.xmp, v_fw190_wingl.xmp, v_fw190_wingr.xmp, v_fw190_tail.xmp, v_fw190_nose_d1.xmp, v_fw190_wingl_d1.xmp, v_fw190_wingr_d1.xmp, v_fw190_tail_d1.xmp, v_fw190_nose_d2.xmp, v_fw190_wingl_d2.xmp, v_fw190_wingr_d2.xmp, v_fw190_tail_d2.xmp, v_p38.xmp, v_p51.xmp; calls HashMap_Index_LIBEATOR_5B6310, HashMap_LowerBound_LIBEATOR, HashMap_InsertSigned_LIBEATOR, DynArray_Resize4_PROLOGUE, HashMap_Index_LIBEATOR_5B63E0, StringMap_Index_PROLOGUE_461230, ScriptString_SetText, DynArray_Resize, DynArray_ReserveString_PROLOGUE
void BroLvl_liberator_BomberDamageZones(X86Context& c) {
    Push(c, c.ebp);  // 00595C00 push ebp
    c.ebp = c.esp;  // 00595C01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00595C03 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 00595C06 sub esp, 0x10
    c.ecx = R32(0x921E54u);  // 00595C09 mov ecx, [0x00921E54]
    Push(c, c.ebx);  // 00595C0F push ebx
    Push(c, c.ebp);  // 00595C10 push ebp
    Push(c, c.esi);  // 00595C11 push esi
    Push(c, c.edi);  // 00595C12 push edi
    c.eax = c.esp + 0x10u;  // 00595C13 lea eax, [esp+0x10]
    c.edi = 0u;  // 00595C17 xor edi, edi
    c.ebx = 0x3u;  // 00595C19 mov ebx, 0x03
    Push(c, c.eax);  // 00595C1E push eax
    c.ecx = c.ecx + 0x91Cu;  // 00595C1F add ecx, 0x91C
    W32(c.esp + 0x1Cu, c.edi);  // 00595C25 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, c.ebx);  // 00595C29 mov [esp+0x14], ebx
    CallAt(c, 0x005B6310, 0x00595C32);  // 00595C2D call 0x005B6310
    c.ecx = c.esp + 0x18u;  // 00595C32 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00595C36 push ecx
    c.esi = c.eax;  // 00595C37 mov esi, eax
    c.edx = c.esp + 0x14u;  // 00595C39 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00595C3D push edx
    c.ecx = c.esi;  // 00595C3E mov ecx, esi
    CallAt(c, 0x005B4E50, 0x00595C45);  // 00595C40 call 0x005B4E50
    c.eax = R32(c.esp + 0x10u);  // 00595C45 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00595C4C jnz 0x00595C6E
        c.eax = R32(0x922EC0u);  // 00595C4E mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 00595C53 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00595C57 push ecx
        c.edx = c.esp + 0x14u;  // 00595C58 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00595C5C push edx
        c.ecx = c.esi;  // 00595C5D mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00595C5F mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 00595C63 mov [esp+0x24], eax
        CallAt(c, 0x005B57F0, 0x00595C6C);  // 00595C67 call 0x005B57F0
        c.eax = R32(c.eax);  // 00595C6C mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.edi);  // 00595C6E mov [eax+0x0C], edi
    c.ecx = R32(0x921E54u);  // 00595C71 mov ecx, [0x00921E54]
    c.eax = c.esp + 0x18u;  // 00595C77 lea eax, [esp+0x18]
    c.ebp = 0x1u;  // 00595C7B mov ebp, 0x01
    Push(c, c.eax);  // 00595C80 push eax
    c.ecx = c.ecx + 0x91Cu;  // 00595C81 add ecx, 0x91C
    W32(c.esp + 0x14u, c.ebp);  // 00595C87 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.ebx);  // 00595C8B mov [esp+0x1C], ebx
    CallAt(c, 0x005B6310, 0x00595C94);  // 00595C8F call 0x005B6310
    c.ecx = c.esp + 0x10u;  // 00595C94 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00595C98 push ecx
    c.esi = c.eax;  // 00595C99 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00595C9B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00595C9F push edx
    c.ecx = c.esi;  // 00595CA0 mov ecx, esi
    CallAt(c, 0x005B4E50, 0x00595CA7);  // 00595CA2 call 0x005B4E50
    c.eax = R32(c.esp + 0x18u);  // 00595CA7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00595CAE jnz 0x00595CD0
        c.eax = R32(0x922EC0u);  // 00595CB0 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 00595CB5 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00595CB9 push ecx
        c.edx = c.esp + 0x14u;  // 00595CBA lea edx, [esp+0x14]
        Push(c, c.edx);  // 00595CBE push edx
        c.ecx = c.esi;  // 00595CBF mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00595CC1 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.eax);  // 00595CC5 mov [esp+0x24], eax
        CallAt(c, 0x005B57F0, 0x00595CCE);  // 00595CC9 call 0x005B57F0
        c.eax = R32(c.eax);  // 00595CCE mov eax, [eax]
    }
    c.ebp = 0x2u;  // 00595CD0 mov ebp, 0x02
    W32(c.eax + 0xCu, c.ebp);  // 00595CD5 mov [eax+0x0C], ebp
    c.ecx = R32(0x921E54u);  // 00595CD8 mov ecx, [0x00921E54]
    c.eax = c.esp + 0x18u;  // 00595CDE lea eax, [esp+0x18]
    Push(c, c.eax);  // 00595CE2 push eax
    c.ecx = c.ecx + 0x91Cu;  // 00595CE3 add ecx, 0x91C
    W32(c.esp + 0x14u, c.ebp);  // 00595CE9 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.ebx);  // 00595CED mov [esp+0x1C], ebx
    CallAt(c, 0x005B6310, 0x00595CF6);  // 00595CF1 call 0x005B6310
    c.ecx = c.esp + 0x10u;  // 00595CF6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00595CFA push ecx
    c.esi = c.eax;  // 00595CFB mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00595CFD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00595D01 push edx
    c.ecx = c.esi;  // 00595D02 mov ecx, esi
    CallAt(c, 0x005B4E50, 0x00595D09);  // 00595D04 call 0x005B4E50
    c.eax = R32(c.esp + 0x18u);  // 00595D09 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00595D10 jnz 0x00595D32
        c.eax = R32(0x922EC0u);  // 00595D12 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 00595D17 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00595D1B push ecx
        c.edx = c.esp + 0x14u;  // 00595D1C lea edx, [esp+0x14]
        Push(c, c.edx);  // 00595D20 push edx
        c.ecx = c.esi;  // 00595D21 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 00595D23 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.eax);  // 00595D27 mov [esp+0x24], eax
        CallAt(c, 0x005B57F0, 0x00595D30);  // 00595D2B call 0x005B57F0
        c.eax = R32(c.eax);  // 00595D30 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x4u);  // 00595D32 mov dword ptr [eax+0x0C], 0x04
    c.ecx = R32(0x921E54u);  // 00595D39 mov ecx, [0x00921E54]
    c.eax = c.esp + 0x18u;  // 00595D3F lea eax, [esp+0x18]
    c.ebp = 0x6u;  // 00595D43 mov ebp, 0x06
    Push(c, c.eax);  // 00595D48 push eax
    c.ecx = c.ecx + 0x91Cu;  // 00595D49 add ecx, 0x91C
    W32(c.esp + 0x14u, c.edi);  // 00595D4F mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 00595D53 mov [esp+0x1C], ebp
    CallAt(c, 0x005B6310, 0x00595D5C);  // 00595D57 call 0x005B6310
    c.ecx = c.esp + 0x10u;  // 00595D5C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00595D60 push ecx
    c.esi = c.eax;  // 00595D61 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00595D63 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00595D67 push edx
    c.ecx = c.esi;  // 00595D68 mov ecx, esi
    CallAt(c, 0x005B4E50, 0x00595D6F);  // 00595D6A call 0x005B4E50
    c.eax = R32(c.esp + 0x18u);  // 00595D6F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00595D76 jnz 0x00595D98
        c.eax = R32(0x922EC0u);  // 00595D78 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 00595D7D lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00595D81 push ecx
        c.edx = c.esp + 0x14u;  // 00595D82 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00595D86 push edx
        c.ecx = c.esi;  // 00595D87 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00595D89 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 00595D8D mov [esp+0x24], eax
        CallAt(c, 0x005B57F0, 0x00595D96);  // 00595D91 call 0x005B57F0
        c.eax = R32(c.eax);  // 00595D96 mov eax, [eax]
    }
    c.ecx = 0x1u;  // 00595D98 mov ecx, 0x01
    W32(c.eax + 0xCu, c.ecx);  // 00595D9D mov [eax+0x0C], ecx
    W32(c.esp + 0x10u, c.ecx);  // 00595DA0 mov [esp+0x10], ecx
    c.ecx = R32(0x921E54u);  // 00595DA4 mov ecx, [0x00921E54]
    c.eax = c.esp + 0x18u;  // 00595DAA lea eax, [esp+0x18]
    Push(c, c.eax);  // 00595DAE push eax
    c.ecx = c.ecx + 0x91Cu;  // 00595DAF add ecx, 0x91C
    W32(c.esp + 0x1Cu, c.ebp);  // 00595DB5 mov [esp+0x1C], ebp
    CallAt(c, 0x005B6310, 0x00595DBE);  // 00595DB9 call 0x005B6310
    c.ecx = c.esp + 0x10u;  // 00595DBE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00595DC2 push ecx
    c.esi = c.eax;  // 00595DC3 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00595DC5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00595DC9 push edx
    c.ecx = c.esi;  // 00595DCA mov ecx, esi
    CallAt(c, 0x005B4E50, 0x00595DD1);  // 00595DCC call 0x005B4E50
    c.eax = R32(c.esp + 0x18u);  // 00595DD1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00595DD8 jnz 0x00595DFE
        c.eax = R32(0x922EC0u);  // 00595DDA mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 00595DDF lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00595DE3 push ecx
        c.edx = c.esp + 0x14u;  // 00595DE4 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00595DE8 push edx
        c.ecx = c.esi;  // 00595DE9 mov ecx, esi
        W32(c.esp + 0x20u, 0x1u);  // 00595DEB mov dword ptr [esp+0x20], 0x01
        W32(c.esp + 0x24u, c.eax);  // 00595DF3 mov [esp+0x24], eax
        CallAt(c, 0x005B57F0, 0x00595DFC);  // 00595DF7 call 0x005B57F0
        c.eax = R32(c.eax);  // 00595DFC mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 00595DFE mov [eax+0x0C], ebx
    c.ecx = R32(0x921E54u);  // 00595E01 mov ecx, [0x00921E54]
    c.eax = c.esp + 0x18u;  // 00595E07 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00595E0B push eax
    c.ecx = c.ecx + 0x91Cu;  // 00595E0C add ecx, 0x91C
    W32(c.esp + 0x14u, 0x2u);  // 00595E12 mov dword ptr [esp+0x14], 0x02
    W32(c.esp + 0x1Cu, c.ebp);  // 00595E1A mov [esp+0x1C], ebp
    CallAt(c, 0x005B6310, 0x00595E23);  // 00595E1E call 0x005B6310
    c.ecx = c.esp + 0x10u;  // 00595E23 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00595E27 push ecx
    c.esi = c.eax;  // 00595E28 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00595E2A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00595E2E push edx
    c.ecx = c.esi;  // 00595E2F mov ecx, esi
    CallAt(c, 0x005B4E50, 0x00595E36);  // 00595E31 call 0x005B4E50
    c.eax = R32(c.esp + 0x18u);  // 00595E36 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00595E3D jnz 0x00595E63
        c.eax = R32(0x922EC0u);  // 00595E3F mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 00595E44 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00595E48 push ecx
        c.edx = c.esp + 0x14u;  // 00595E49 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00595E4D push edx
        c.ecx = c.esi;  // 00595E4E mov ecx, esi
        W32(c.esp + 0x20u, 0x2u);  // 00595E50 mov dword ptr [esp+0x20], 0x02
        W32(c.esp + 0x24u, c.eax);  // 00595E58 mov [esp+0x24], eax
        CallAt(c, 0x005B57F0, 0x00595E61);  // 00595E5C call 0x005B57F0
        c.eax = R32(c.eax);  // 00595E61 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x4u);  // 00595E63 mov dword ptr [eax+0x0C], 0x04
    c.ecx = R32(0x921E54u);  // 00595E6A mov ecx, [0x00921E54]
    c.eax = c.esp + 0x18u;  // 00595E70 lea eax, [esp+0x18]
    c.ebp = 0x9u;  // 00595E74 mov ebp, 0x09
    Push(c, c.eax);  // 00595E79 push eax
    c.ecx = c.ecx + 0x91Cu;  // 00595E7A add ecx, 0x91C
    W32(c.esp + 0x14u, c.edi);  // 00595E80 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 00595E84 mov [esp+0x1C], ebp
    CallAt(c, 0x005B6310, 0x00595E8D);  // 00595E88 call 0x005B6310
    c.ecx = c.esp + 0x10u;  // 00595E8D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00595E91 push ecx
    c.esi = c.eax;  // 00595E92 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00595E94 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00595E98 push edx
    c.ecx = c.esi;  // 00595E99 mov ecx, esi
    CallAt(c, 0x005B4E50, 0x00595EA0);  // 00595E9B call 0x005B4E50
    c.eax = R32(c.esp + 0x18u);  // 00595EA0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00595EA7 jnz 0x00595EC9
        c.eax = R32(0x922EC0u);  // 00595EA9 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 00595EAE lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00595EB2 push ecx
        c.edx = c.esp + 0x14u;  // 00595EB3 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00595EB7 push edx
        c.ecx = c.esi;  // 00595EB8 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00595EBA mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 00595EBE mov [esp+0x24], eax
        CallAt(c, 0x005B57F0, 0x00595EC7);  // 00595EC2 call 0x005B57F0
        c.eax = R32(c.eax);  // 00595EC7 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.edi);  // 00595EC9 mov [eax+0x0C], edi
    c.ecx = R32(0x921E54u);  // 00595ECC mov ecx, [0x00921E54]
    c.eax = c.esp + 0x18u;  // 00595ED2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00595ED6 push eax
    c.ecx = c.ecx + 0x91Cu;  // 00595ED7 add ecx, 0x91C
    W32(c.esp + 0x14u, 0x1u);  // 00595EDD mov dword ptr [esp+0x14], 0x01
    W32(c.esp + 0x1Cu, c.ebp);  // 00595EE5 mov [esp+0x1C], ebp
    CallAt(c, 0x005B6310, 0x00595EEE);  // 00595EE9 call 0x005B6310
    c.ecx = c.esp + 0x10u;  // 00595EEE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00595EF2 push ecx
    c.esi = c.eax;  // 00595EF3 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00595EF5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00595EF9 push edx
    c.ecx = c.esi;  // 00595EFA mov ecx, esi
    CallAt(c, 0x005B4E50, 0x00595F01);  // 00595EFC call 0x005B4E50
    c.eax = R32(c.esp + 0x18u);  // 00595F01 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00595F08 jnz 0x00595F2E
        c.eax = R32(0x922EC0u);  // 00595F0A mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 00595F0F lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00595F13 push ecx
        c.edx = c.esp + 0x14u;  // 00595F14 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00595F18 push edx
        c.ecx = c.esi;  // 00595F19 mov ecx, esi
        W32(c.esp + 0x20u, 0x1u);  // 00595F1B mov dword ptr [esp+0x20], 0x01
        W32(c.esp + 0x24u, c.eax);  // 00595F23 mov [esp+0x24], eax
        CallAt(c, 0x005B57F0, 0x00595F2C);  // 00595F27 call 0x005B57F0
        c.eax = R32(c.eax);  // 00595F2C mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x1u);  // 00595F2E mov dword ptr [eax+0x0C], 0x01
    c.ecx = R32(0x921E54u);  // 00595F35 mov ecx, [0x00921E54]
    c.eax = c.esp + 0x18u;  // 00595F3B lea eax, [esp+0x18]
    Push(c, c.eax);  // 00595F3F push eax
    c.ecx = c.ecx + 0x91Cu;  // 00595F40 add ecx, 0x91C
    W32(c.esp + 0x14u, 0x2u);  // 00595F46 mov dword ptr [esp+0x14], 0x02
    W32(c.esp + 0x1Cu, c.ebp);  // 00595F4E mov [esp+0x1C], ebp
    CallAt(c, 0x005B6310, 0x00595F57);  // 00595F52 call 0x005B6310
    c.ecx = c.esp + 0x10u;  // 00595F57 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00595F5B push ecx
    c.esi = c.eax;  // 00595F5C mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00595F5E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00595F62 push edx
    c.ecx = c.esi;  // 00595F63 mov ecx, esi
    CallAt(c, 0x005B4E50, 0x00595F6A);  // 00595F65 call 0x005B4E50
    c.eax = R32(c.esp + 0x18u);  // 00595F6A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00595F71 jnz 0x00595F97
        c.eax = R32(0x922EC0u);  // 00595F73 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 00595F78 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00595F7C push ecx
        c.edx = c.esp + 0x14u;  // 00595F7D lea edx, [esp+0x14]
        Push(c, c.edx);  // 00595F81 push edx
        c.ecx = c.esi;  // 00595F82 mov ecx, esi
        W32(c.esp + 0x20u, 0x2u);  // 00595F84 mov dword ptr [esp+0x20], 0x02
        W32(c.esp + 0x24u, c.eax);  // 00595F8C mov [esp+0x24], eax
        CallAt(c, 0x005B57F0, 0x00595F95);  // 00595F90 call 0x005B57F0
        c.eax = R32(c.eax);  // 00595F95 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 00595F97 mov [eax+0x0C], ebx
    c.ecx = R32(0x921E54u);  // 00595F9A mov ecx, [0x00921E54]
    c.eax = c.esp + 0x18u;  // 00595FA0 lea eax, [esp+0x18]
    c.ebp = 0xCu;  // 00595FA4 mov ebp, 0x0C
    Push(c, c.eax);  // 00595FA9 push eax
    c.ecx = c.ecx + 0x91Cu;  // 00595FAA add ecx, 0x91C
    W32(c.esp + 0x14u, c.edi);  // 00595FB0 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 00595FB4 mov [esp+0x1C], ebp
    CallAt(c, 0x005B6310, 0x00595FBD);  // 00595FB8 call 0x005B6310
    c.ecx = c.esp + 0x10u;  // 00595FBD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00595FC1 push ecx
    c.esi = c.eax;  // 00595FC2 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00595FC4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00595FC8 push edx
    c.ecx = c.esi;  // 00595FC9 mov ecx, esi
    CallAt(c, 0x005B4E50, 0x00595FD0);  // 00595FCB call 0x005B4E50
    c.eax = R32(c.esp + 0x18u);  // 00595FD0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00595FD7 jnz 0x00595FF9
        c.eax = R32(0x922EC0u);  // 00595FD9 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 00595FDE lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00595FE2 push ecx
        c.edx = c.esp + 0x14u;  // 00595FE3 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00595FE7 push edx
        c.ecx = c.esi;  // 00595FE8 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00595FEA mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 00595FEE mov [esp+0x24], eax
        CallAt(c, 0x005B57F0, 0x00595FF7);  // 00595FF2 call 0x005B57F0
        c.eax = R32(c.eax);  // 00595FF7 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.edi);  // 00595FF9 mov [eax+0x0C], edi
    c.ecx = R32(0x921E54u);  // 00595FFC mov ecx, [0x00921E54]
    c.eax = c.esp + 0x18u;  // 00596002 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00596006 push eax
    c.ecx = c.ecx + 0x91Cu;  // 00596007 add ecx, 0x91C
    W32(c.esp + 0x14u, 0x1u);  // 0059600D mov dword ptr [esp+0x14], 0x01
    W32(c.esp + 0x1Cu, c.ebp);  // 00596015 mov [esp+0x1C], ebp
    CallAt(c, 0x005B6310, 0x0059601E);  // 00596019 call 0x005B6310
    c.ecx = c.esp + 0x10u;  // 0059601E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00596022 push ecx
    c.esi = c.eax;  // 00596023 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00596025 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00596029 push edx
    c.ecx = c.esi;  // 0059602A mov ecx, esi
    CallAt(c, 0x005B4E50, 0x00596031);  // 0059602C call 0x005B4E50
    c.eax = R32(c.esp + 0x18u);  // 00596031 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00596038 jnz 0x0059605E
        c.eax = R32(0x922EC0u);  // 0059603A mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 0059603F lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00596043 push ecx
        c.edx = c.esp + 0x14u;  // 00596044 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00596048 push edx
        c.ecx = c.esi;  // 00596049 mov ecx, esi
        W32(c.esp + 0x20u, 0x1u);  // 0059604B mov dword ptr [esp+0x20], 0x01
        W32(c.esp + 0x24u, c.eax);  // 00596053 mov [esp+0x24], eax
        CallAt(c, 0x005B57F0, 0x0059605C);  // 00596057 call 0x005B57F0
        c.eax = R32(c.eax);  // 0059605C mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x1u);  // 0059605E mov dword ptr [eax+0x0C], 0x01
    c.ecx = R32(0x921E54u);  // 00596065 mov ecx, [0x00921E54]
    c.eax = c.esp + 0x18u;  // 0059606B lea eax, [esp+0x18]
    Push(c, c.eax);  // 0059606F push eax
    c.ecx = c.ecx + 0x91Cu;  // 00596070 add ecx, 0x91C
    W32(c.esp + 0x14u, 0x2u);  // 00596076 mov dword ptr [esp+0x14], 0x02
    W32(c.esp + 0x1Cu, c.ebp);  // 0059607E mov [esp+0x1C], ebp
    CallAt(c, 0x005B6310, 0x00596087);  // 00596082 call 0x005B6310
    c.ecx = c.esp + 0x10u;  // 00596087 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0059608B push ecx
    c.esi = c.eax;  // 0059608C mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0059608E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00596092 push edx
    c.ecx = c.esi;  // 00596093 mov ecx, esi
    CallAt(c, 0x005B4E50, 0x0059609A);  // 00596095 call 0x005B4E50
    c.eax = R32(c.esp + 0x18u);  // 0059609A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005960A1 jnz 0x005960C7
        c.eax = R32(0x922EC0u);  // 005960A3 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 005960A8 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 005960AC push ecx
        c.edx = c.esp + 0x14u;  // 005960AD lea edx, [esp+0x14]
        Push(c, c.edx);  // 005960B1 push edx
        c.ecx = c.esi;  // 005960B2 mov ecx, esi
        W32(c.esp + 0x20u, 0x2u);  // 005960B4 mov dword ptr [esp+0x20], 0x02
        W32(c.esp + 0x24u, c.eax);  // 005960BC mov [esp+0x24], eax
        CallAt(c, 0x005B57F0, 0x005960C5);  // 005960C0 call 0x005B57F0
        c.eax = R32(c.eax);  // 005960C5 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x2u);  // 005960C7 mov dword ptr [eax+0x0C], 0x02
    c.esi = R32(0x921E54u);  // 005960CE mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA3Cu);  // 005960D4 mov eax, [esi+0xA3C]
    c.esi = c.esi + 0xA34u;  // 005960DA add esi, 0xA34
    if (c.eax <= c.edi) {  // 005960E2 jnbe 0x005960EF
        Push(c, 0x4u);  // 005960E4 push 0x04
        Push(c, 0x1u);  // 005960E6 push 0x01
        c.ecx = c.esi;  // 005960E8 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005960EF);  // 005960EA call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 005960EF mov esi, [esi]
    LoadSS(c, 0, R32(0x83EB24u));  // 005960F1 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esi, c.xmm[0].u[0]);  // 005960F9 movss [esi], xmm0
    c.esi = R32(0x921E54u);  // 005960FD mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA3Cu);  // 00596103 mov eax, [esi+0xA3C]
    c.esi = c.esi + 0xA34u;  // 00596109 add esi, 0xA34
    if (c.eax <= 0x1u) {  // 00596112 jnbe 0x0059611F
        Push(c, 0x5u);  // 00596114 push 0x05
        Push(c, 0x2u);  // 00596116 push 0x02
        c.ecx = c.esi;  // 00596118 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0059611F);  // 0059611A call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0059611F mov eax, [esi]
    LoadSS(c, 0, R32(0x83ECA0u));  // 00596121 movss xmm0, dword ptr [0x0083ECA0]
    c.eax = c.eax + 0x4u;  // 00596129 add eax, 0x04
    W32(c.eax, c.xmm[0].u[0]);  // 0059612C movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 00596130 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA3Cu);  // 00596136 mov eax, [esi+0xA3C]
    c.esi = c.esi + 0xA34u;  // 0059613C add esi, 0xA34
    if (c.eax <= 0x2u) {  // 00596145 jnbe 0x00596151
        Push(c, 0x6u);  // 00596147 push 0x06
        Push(c, c.ebx);  // 00596149 push ebx
        c.ecx = c.esi;  // 0059614A mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00596151);  // 0059614C call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 00596151 mov eax, [esi]
    LoadSS(c, 0, R32(0x83ECA0u));  // 00596153 movss xmm0, dword ptr [0x0083ECA0]
    c.eax = c.eax + 0x8u;  // 0059615B add eax, 0x08
    W32(c.eax, c.xmm[0].u[0]);  // 0059615E movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 00596162 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xA3Cu);  // 00596168 mov eax, [esi+0xA3C]
    c.esi = c.esi + 0xA34u;  // 0059616E add esi, 0xA34
    if (c.eax <= c.ebx) {  // 00596176 jnbe 0x00596183
        Push(c, 0x7u);  // 00596178 push 0x07
        Push(c, 0x4u);  // 0059617A push 0x04
        c.ecx = c.esi;  // 0059617C mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00596183);  // 0059617E call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 00596183 mov eax, [esi]
    LoadSS(c, 0, R32(0x83EBF8u));  // 00596185 movss xmm0, dword ptr [0x0083EBF8]
    c.eax = c.eax + c.ebp;  // 0059618D add eax, ebp
    W32(c.eax, c.xmm[0].u[0]);  // 0059618F movss [eax], xmm0
    Push(c, 0x82D8D4u);  // 00596193 push 0x82D8D4
    c.eax = c.esp + 0x1Cu;  // 00596198 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0059619C push eax
    c.ecx = c.esp + 0x18u;  // 0059619D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005961A1 push ecx
    c.ecx = R32(0x921E54u);  // 005961A2 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xCA4u;  // 005961A8 add ecx, 0xCA4
    W32(c.esp + 0x24u, c.edi);  // 005961AE mov [esp+0x24], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 005961B2 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x005961BB);  // 005961B6 call 0x005B63E0
    c.ecx = c.eax;  // 005961BB mov ecx, eax
    CallAt(c, 0x00461230, 0x005961C2);  // 005961BD call 0x00461230
    c.ecx = c.eax;  // 005961C2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005961C9);  // 005961C4 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 005961C9 mov ecx, [0x00921E54]
    Push(c, 0x807474u);  // 005961CF push 0x807474
    c.edx = c.esp + 0x1Cu;  // 005961D4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005961D8 push edx
    c.eax = c.esp + 0x18u;  // 005961D9 lea eax, [esp+0x18]
    c.esi = 0x1u;  // 005961DD mov esi, 0x01
    Push(c, c.eax);  // 005961E2 push eax
    c.ecx = c.ecx + 0xCA4u;  // 005961E3 add ecx, 0xCA4
    W32(c.esp + 0x24u, c.esi);  // 005961E9 mov [esp+0x24], esi
    W32(c.esp + 0x1Cu, c.ebx);  // 005961ED mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x005961F6);  // 005961F1 call 0x005B63E0
    c.ecx = c.eax;  // 005961F6 mov ecx, eax
    CallAt(c, 0x00461230, 0x005961FD);  // 005961F8 call 0x00461230
    c.ecx = c.eax;  // 005961FD mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596204);  // 005961FF call 0x0011DD20
    Push(c, 0x80746Cu);  // 00596204 push 0x80746C
    c.ecx = c.esp + 0x1Cu;  // 00596209 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0059620D push ecx
    c.ecx = R32(0x921E54u);  // 0059620E mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00596214 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00596218 push edx
    c.ecx = c.ecx + 0xCA4u;  // 00596219 add ecx, 0xCA4
    W32(c.esp + 0x24u, 0x2u);  // 0059621F mov dword ptr [esp+0x24], 0x02
    W32(c.esp + 0x1Cu, c.ebx);  // 00596227 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x00596230);  // 0059622B call 0x005B63E0
    c.ecx = c.eax;  // 00596230 mov ecx, eax
    CallAt(c, 0x00461230, 0x00596237);  // 00596232 call 0x00461230
    c.ecx = c.eax;  // 00596237 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059623E);  // 00596239 call 0x0011DD20
    Push(c, 0x82D8DCu);  // 0059623E push 0x82D8DC
    c.eax = c.esp + 0x1Cu;  // 00596243 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00596247 push eax
    c.ecx = c.esp + 0x18u;  // 00596248 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059624C push ecx
    c.ecx = R32(0x921E54u);  // 0059624D mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xCA4u;  // 00596253 add ecx, 0xCA4
    W32(c.esp + 0x24u, c.ebx);  // 00596259 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0059625D mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x00596266);  // 00596261 call 0x005B63E0
    c.ecx = c.eax;  // 00596266 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059626D);  // 00596268 call 0x00461230
    c.ecx = c.eax;  // 0059626D mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596274);  // 0059626F call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00596274 mov ecx, [0x00921E54]
    Push(c, 0x80746Cu);  // 0059627A push 0x80746C
    c.edx = c.esp + 0x1Cu;  // 0059627F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00596283 push edx
    c.eax = c.esp + 0x18u;  // 00596284 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00596288 push eax
    c.ecx = c.ecx + 0xCA4u;  // 00596289 add ecx, 0xCA4
    W32(c.esp + 0x24u, c.edi);  // 0059628F mov [esp+0x24], edi
    W32(c.esp + 0x1Cu, 0x6u);  // 00596293 mov dword ptr [esp+0x1C], 0x06
    CallAt(c, 0x005B63E0, 0x005962A0);  // 0059629B call 0x005B63E0
    c.ecx = c.eax;  // 005962A0 mov ecx, eax
    CallAt(c, 0x00461230, 0x005962A7);  // 005962A2 call 0x00461230
    c.ecx = c.eax;  // 005962A7 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005962AE);  // 005962A9 call 0x0011DD20
    Push(c, 0x82D8DCu);  // 005962AE push 0x82D8DC
    c.ecx = c.esp + 0x1Cu;  // 005962B3 lea ecx, [esp+0x1C]
    W32(c.esp + 0x1Cu, c.esi);  // 005962B7 mov [esp+0x1C], esi
    W32(c.esp + 0x14u, 0x6u);  // 005962BB mov dword ptr [esp+0x14], 0x06
    Push(c, c.ecx);  // 005962C3 push ecx
    c.edx = c.esp + 0x18u;  // 005962C4 lea edx, [esp+0x18]
    c.ecx = R32(0x921E54u);  // 005962C8 mov ecx, [0x00921E54]
    Push(c, c.edx);  // 005962CE push edx
    c.ecx = c.ecx + 0xCA4u;  // 005962CF add ecx, 0xCA4
    CallAt(c, 0x005B63E0, 0x005962DA);  // 005962D5 call 0x005B63E0
    c.ecx = c.eax;  // 005962DA mov ecx, eax
    CallAt(c, 0x00461230, 0x005962E1);  // 005962DC call 0x00461230
    c.ecx = c.eax;  // 005962E1 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005962E8);  // 005962E3 call 0x0011DD20
    Push(c, 0x82D8D4u);  // 005962E8 push 0x82D8D4
    c.eax = c.esp + 0x1Cu;  // 005962ED lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005962F1 push eax
    c.ecx = c.esp + 0x18u;  // 005962F2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005962F6 push ecx
    c.ecx = R32(0x921E54u);  // 005962F7 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xCA4u;  // 005962FD add ecx, 0xCA4
    W32(c.esp + 0x24u, 0x2u);  // 00596303 mov dword ptr [esp+0x24], 0x02
    W32(c.esp + 0x1Cu, 0x6u);  // 0059630B mov dword ptr [esp+0x1C], 0x06
    CallAt(c, 0x005B63E0, 0x00596318);  // 00596313 call 0x005B63E0
    c.ecx = c.eax;  // 00596318 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059631F);  // 0059631A call 0x00461230
    c.ecx = c.eax;  // 0059631F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596326);  // 00596321 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00596326 mov ecx, [0x00921E54]
    Push(c, 0x807474u);  // 0059632C push 0x807474
    c.edx = c.esp + 0x1Cu;  // 00596331 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00596335 push edx
    c.eax = c.esp + 0x18u;  // 00596336 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0059633A push eax
    c.ecx = c.ecx + 0xCA4u;  // 0059633B add ecx, 0xCA4
    W32(c.esp + 0x24u, c.ebx);  // 00596341 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, 0x6u);  // 00596345 mov dword ptr [esp+0x1C], 0x06
    CallAt(c, 0x005B63E0, 0x00596352);  // 0059634D call 0x005B63E0
    c.ecx = c.eax;  // 00596352 mov ecx, eax
    CallAt(c, 0x00461230, 0x00596359);  // 00596354 call 0x00461230
    c.ecx = c.eax;  // 00596359 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596360);  // 0059635B call 0x0011DD20
    Push(c, 0x82D8DCu);  // 00596360 push 0x82D8DC
    c.ecx = c.esp + 0x1Cu;  // 00596365 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00596369 push ecx
    c.ecx = R32(0x921E54u);  // 0059636A mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00596370 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00596374 push edx
    c.ecx = c.ecx + 0xCA4u;  // 00596375 add ecx, 0xCA4
    W32(c.esp + 0x24u, c.edi);  // 0059637B mov [esp+0x24], edi
    W32(c.esp + 0x1Cu, 0x9u);  // 0059637F mov dword ptr [esp+0x1C], 0x09
    CallAt(c, 0x005B63E0, 0x0059638C);  // 00596387 call 0x005B63E0
    c.ecx = c.eax;  // 0059638C mov ecx, eax
    CallAt(c, 0x00461230, 0x00596393);  // 0059638E call 0x00461230
    c.ecx = c.eax;  // 00596393 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059639A);  // 00596395 call 0x0011DD20
    Push(c, 0x807474u);  // 0059639A push 0x807474
    c.eax = c.esp + 0x1Cu;  // 0059639F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005963A3 push eax
    c.ecx = c.esp + 0x18u;  // 005963A4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005963A8 push ecx
    c.ecx = R32(0x921E54u);  // 005963A9 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xCA4u;  // 005963AF add ecx, 0xCA4
    W32(c.esp + 0x24u, c.esi);  // 005963B5 mov [esp+0x24], esi
    W32(c.esp + 0x1Cu, 0x9u);  // 005963B9 mov dword ptr [esp+0x1C], 0x09
    CallAt(c, 0x005B63E0, 0x005963C6);  // 005963C1 call 0x005B63E0
    c.ecx = c.eax;  // 005963C6 mov ecx, eax
    CallAt(c, 0x00461230, 0x005963CD);  // 005963C8 call 0x00461230
    c.ecx = c.eax;  // 005963CD mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005963D4);  // 005963CF call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 005963D4 mov ecx, [0x00921E54]
    Push(c, 0x80746Cu);  // 005963DA push 0x80746C
    c.edx = c.esp + 0x1Cu;  // 005963DF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005963E3 push edx
    c.eax = c.esp + 0x18u;  // 005963E4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005963E8 push eax
    c.ecx = c.ecx + 0xCA4u;  // 005963E9 add ecx, 0xCA4
    W32(c.esp + 0x24u, 0x2u);  // 005963EF mov dword ptr [esp+0x24], 0x02
    W32(c.esp + 0x1Cu, 0x9u);  // 005963F7 mov dword ptr [esp+0x1C], 0x09
    CallAt(c, 0x005B63E0, 0x00596404);  // 005963FF call 0x005B63E0
    c.ecx = c.eax;  // 00596404 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059640B);  // 00596406 call 0x00461230
    c.ecx = c.eax;  // 0059640B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596412);  // 0059640D call 0x0011DD20
    W32(c.esp + 0x18u, c.ebx);  // 00596412 mov [esp+0x18], ebx
    W32(c.esp + 0x10u, 0x9u);  // 00596416 mov dword ptr [esp+0x10], 0x09
    Push(c, 0x82D8D4u);  // 0059641E push 0x82D8D4
    c.ecx = c.esp + 0x1Cu;  // 00596423 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00596427 push ecx
    c.ecx = R32(0x921E54u);  // 00596428 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 0059642E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00596432 push edx
    c.ecx = c.ecx + 0xCA4u;  // 00596433 add ecx, 0xCA4
    CallAt(c, 0x005B63E0, 0x0059643E);  // 00596439 call 0x005B63E0
    c.ecx = c.eax;  // 0059643E mov ecx, eax
    CallAt(c, 0x00461230, 0x00596445);  // 00596440 call 0x00461230
    c.ecx = c.eax;  // 00596445 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059644C);  // 00596447 call 0x0011DD20
    Push(c, 0x807474u);  // 0059644C push 0x807474
    c.eax = c.esp + 0x1Cu;  // 00596451 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00596455 push eax
    c.ecx = c.esp + 0x18u;  // 00596456 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059645A push ecx
    c.ecx = R32(0x921E54u);  // 0059645B mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xCA4u;  // 00596461 add ecx, 0xCA4
    W32(c.esp + 0x24u, c.edi);  // 00596467 mov [esp+0x24], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 0059646B mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00596474);  // 0059646F call 0x005B63E0
    c.ecx = c.eax;  // 00596474 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059647B);  // 00596476 call 0x00461230
    c.ecx = c.eax;  // 0059647B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596482);  // 0059647D call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00596482 mov ecx, [0x00921E54]
    Push(c, 0x82D8DCu);  // 00596488 push 0x82D8DC
    c.edx = c.esp + 0x1Cu;  // 0059648D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00596491 push edx
    c.eax = c.esp + 0x18u;  // 00596492 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00596496 push eax
    c.ecx = c.ecx + 0xCA4u;  // 00596497 add ecx, 0xCA4
    W32(c.esp + 0x24u, c.esi);  // 0059649D mov [esp+0x24], esi
    W32(c.esp + 0x1Cu, c.ebp);  // 005964A1 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x005964AA);  // 005964A5 call 0x005B63E0
    c.ecx = c.eax;  // 005964AA mov ecx, eax
    CallAt(c, 0x00461230, 0x005964B1);  // 005964AC call 0x00461230
    c.ecx = c.eax;  // 005964B1 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005964B8);  // 005964B3 call 0x0011DD20
    Push(c, 0x82D8D4u);  // 005964B8 push 0x82D8D4
    c.ecx = c.esp + 0x1Cu;  // 005964BD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005964C1 push ecx
    c.ecx = R32(0x921E54u);  // 005964C2 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 005964C8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005964CC push edx
    c.ecx = c.ecx + 0xCA4u;  // 005964CD add ecx, 0xCA4
    W32(c.esp + 0x24u, 0x2u);  // 005964D3 mov dword ptr [esp+0x24], 0x02
    W32(c.esp + 0x1Cu, c.ebp);  // 005964DB mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x005964E4);  // 005964DF call 0x005B63E0
    c.ecx = c.eax;  // 005964E4 mov ecx, eax
    CallAt(c, 0x00461230, 0x005964EB);  // 005964E6 call 0x00461230
    c.ecx = c.eax;  // 005964EB mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005964F2);  // 005964ED call 0x0011DD20
    Push(c, 0x80746Cu);  // 005964F2 push 0x80746C
    c.eax = c.esp + 0x1Cu;  // 005964F7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005964FB push eax
    c.ecx = c.esp + 0x18u;  // 005964FC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00596500 push ecx
    c.ecx = R32(0x921E54u);  // 00596501 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xCA4u;  // 00596507 add ecx, 0xCA4
    W32(c.esp + 0x24u, c.ebx);  // 0059650D mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.ebp);  // 00596511 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x0059651A);  // 00596515 call 0x005B63E0
    c.ecx = c.eax;  // 0059651A mov ecx, eax
    CallAt(c, 0x00461230, 0x00596521);  // 0059651C call 0x00461230
    c.ecx = c.eax;  // 00596521 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596528);  // 00596523 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00596528 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC14u);  // 0059652E mov eax, [esi+0xC14]
    c.esi = c.esi + 0xC0Cu;  // 00596534 add esi, 0xC0C
    if (c.eax <= c.edi) {  // 0059653C jnbe 0x00596549
        Push(c, 0x4u);  // 0059653E push 0x04
        Push(c, 0x1u);  // 00596540 push 0x01
        c.ecx = c.esi;  // 00596542 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00596549);  // 00596544 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00596549 mov esi, [esi]
    LoadSS(c, 0, R32(0x7C6490u));  // 0059654B movss xmm0, dword ptr [0x007C6490]
    W32(c.esi, c.xmm[0].u[0]);  // 00596553 movss [esi], xmm0
    c.esi = R32(0x921E54u);  // 00596557 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC14u);  // 0059655D mov eax, [esi+0xC14]
    c.esi = c.esi + 0xC0Cu;  // 00596563 add esi, 0xC0C
    if (c.eax <= 0x1u) {  // 0059656C jnbe 0x00596579
        Push(c, 0x5u);  // 0059656E push 0x05
        Push(c, 0x2u);  // 00596570 push 0x02
        c.ecx = c.esi;  // 00596572 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00596579);  // 00596574 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 00596579 mov eax, [esi]
    LoadSS(c, 0, R32(0x7C6490u));  // 0059657B movss xmm0, dword ptr [0x007C6490]
    c.eax = c.eax + 0x4u;  // 00596583 add eax, 0x04
    W32(c.eax, c.xmm[0].u[0]);  // 00596586 movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 0059658A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC14u);  // 00596590 mov eax, [esi+0xC14]
    c.esi = c.esi + 0xC0Cu;  // 00596596 add esi, 0xC0C
    if (c.eax <= 0x2u) {  // 0059659F jnbe 0x005965AB
        Push(c, 0x6u);  // 005965A1 push 0x06
        Push(c, c.ebx);  // 005965A3 push ebx
        c.ecx = c.esi;  // 005965A4 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005965AB);  // 005965A6 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005965AB mov eax, [esi]
    LoadSS(c, 0, R32(0x83ECA0u));  // 005965AD movss xmm0, dword ptr [0x0083ECA0]
    c.eax = c.eax + 0x8u;  // 005965B5 add eax, 0x08
    W32(c.eax, c.xmm[0].u[0]);  // 005965B8 movss [eax], xmm0
    c.esi = R32(0x921E54u);  // 005965BC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC14u);  // 005965C2 mov eax, [esi+0xC14]
    c.esi = c.esi + 0xC0Cu;  // 005965C8 add esi, 0xC0C
    if (c.eax <= c.ebx) {  // 005965D0 jnbe 0x005965DD
        Push(c, 0x7u);  // 005965D2 push 0x07
        Push(c, 0x4u);  // 005965D4 push 0x04
        c.ecx = c.esi;  // 005965D6 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005965DD);  // 005965D8 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005965DD mov eax, [esi]
    LoadSS(c, 0, R32(0x83ECA0u));  // 005965DF movss xmm0, dword ptr [0x0083ECA0]
    c.eax = c.eax + c.ebp;  // 005965E7 add eax, ebp
    Push(c, 0x807460u);  // 005965E9 push 0x807460
    W32(c.eax, c.xmm[0].u[0]);  // 005965EE movss [eax], xmm0
    c.ecx = R32(0x921E54u);  // 005965F2 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x1Cu;  // 005965F8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005965FC push edx
    c.eax = c.esp + 0x18u;  // 005965FD lea eax, [esp+0x18]
    Push(c, c.eax);  // 00596601 push eax
    c.ecx = c.ecx + 0xBE0u;  // 00596602 add ecx, 0xBE0
    W32(c.esp + 0x24u, c.edi);  // 00596608 mov [esp+0x24], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 0059660C mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x00596615);  // 00596610 call 0x005B63E0
    c.ecx = c.eax;  // 00596615 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059661C);  // 00596617 call 0x00461230
    c.ecx = c.eax;  // 0059661C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596623);  // 0059661E call 0x0011DD20
    Push(c, 0x807454u);  // 00596623 push 0x807454
    c.ecx = c.esp + 0x1Cu;  // 00596628 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0059662C push ecx
    c.ecx = R32(0x921E54u);  // 0059662D mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00596633 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00596637 push edx
    c.ecx = c.ecx + 0xBE0u;  // 00596638 add ecx, 0xBE0
    W32(c.esp + 0x24u, 0x1u);  // 0059663E mov dword ptr [esp+0x24], 0x01
    W32(c.esp + 0x1Cu, c.ebx);  // 00596646 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x0059664F);  // 0059664A call 0x005B63E0
    c.ecx = c.eax;  // 0059664F mov ecx, eax
    CallAt(c, 0x00461230, 0x00596656);  // 00596651 call 0x00461230
    c.ecx = c.eax;  // 00596656 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059665D);  // 00596658 call 0x0011DD20
    Push(c, 0x807444u);  // 0059665D push 0x807444
    c.eax = c.esp + 0x1Cu;  // 00596662 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00596666 push eax
    c.ecx = c.esp + 0x18u;  // 00596667 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059666B push ecx
    c.ecx = R32(0x921E54u);  // 0059666C mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xBE0u;  // 00596672 add ecx, 0xBE0
    W32(c.esp + 0x24u, 0x2u);  // 00596678 mov dword ptr [esp+0x24], 0x02
    W32(c.esp + 0x1Cu, c.ebx);  // 00596680 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x00596689);  // 00596684 call 0x005B63E0
    c.ecx = c.eax;  // 00596689 mov ecx, eax
    CallAt(c, 0x00461230, 0x00596690);  // 0059668B call 0x00461230
    c.ecx = c.eax;  // 00596690 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596697);  // 00596692 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00596697 mov ecx, [0x00921E54]
    Push(c, 0x807438u);  // 0059669D push 0x807438
    c.edx = c.esp + 0x1Cu;  // 005966A2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005966A6 push edx
    c.eax = c.esp + 0x18u;  // 005966A7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005966AB push eax
    c.ecx = c.ecx + 0xBE0u;  // 005966AC add ecx, 0xBE0
    W32(c.esp + 0x24u, c.ebx);  // 005966B2 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005966B6 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x005966BF);  // 005966BA call 0x005B63E0
    c.ecx = c.eax;  // 005966BF mov ecx, eax
    CallAt(c, 0x00461230, 0x005966C6);  // 005966C1 call 0x00461230
    c.ecx = c.eax;  // 005966C6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005966CD);  // 005966C8 call 0x0011DD20
    Push(c, 0x807438u);  // 005966CD push 0x807438
    c.ecx = c.esp + 0x1Cu;  // 005966D2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005966D6 push ecx
    c.ecx = R32(0x921E54u);  // 005966D7 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 005966DD lea edx, [esp+0x18]
    Push(c, c.edx);  // 005966E1 push edx
    c.ecx = c.ecx + 0xBE0u;  // 005966E2 add ecx, 0xBE0
    W32(c.esp + 0x24u, 0x4u);  // 005966E8 mov dword ptr [esp+0x24], 0x04
    W32(c.esp + 0x1Cu, c.ebx);  // 005966F0 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x005966F9);  // 005966F4 call 0x005B63E0
    c.ecx = c.eax;  // 005966F9 mov ecx, eax
    CallAt(c, 0x00461230, 0x00596700);  // 005966FB call 0x00461230
    c.ecx = c.eax;  // 00596700 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596707);  // 00596702 call 0x0011DD20
    Push(c, 0x80742Cu);  // 00596707 push 0x80742C
    c.eax = c.esp + 0x1Cu;  // 0059670C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00596710 push eax
    c.ecx = c.esp + 0x18u;  // 00596711 lea ecx, [esp+0x18]
    W32(c.esp + 0x20u, 0x5u);  // 00596715 mov dword ptr [esp+0x20], 0x05
    W32(c.esp + 0x18u, c.ebx);  // 0059671D mov [esp+0x18], ebx
    Push(c, c.ecx);  // 00596721 push ecx
    c.ecx = R32(0x921E54u);  // 00596722 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xBE0u;  // 00596728 add ecx, 0xBE0
    CallAt(c, 0x005B63E0, 0x00596733);  // 0059672E call 0x005B63E0
    c.ecx = c.eax;  // 00596733 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059673A);  // 00596735 call 0x00461230
    c.ecx = c.eax;  // 0059673A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596741);  // 0059673C call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00596741 mov ecx, [0x00921E54]
    Push(c, 0x807420u);  // 00596747 push 0x807420
    c.edx = c.esp + 0x1Cu;  // 0059674C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00596750 push edx
    c.eax = c.esp + 0x18u;  // 00596751 lea eax, [esp+0x18]
    c.esi = 0x6u;  // 00596755 mov esi, 0x06
    Push(c, c.eax);  // 0059675A push eax
    c.ecx = c.ecx + 0xBE0u;  // 0059675B add ecx, 0xBE0
    W32(c.esp + 0x24u, c.edi);  // 00596761 mov [esp+0x24], edi
    W32(c.esp + 0x1Cu, c.esi);  // 00596765 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x0059676E);  // 00596769 call 0x005B63E0
    c.ecx = c.eax;  // 0059676E mov ecx, eax
    CallAt(c, 0x00461230, 0x00596775);  // 00596770 call 0x00461230
    c.ecx = c.eax;  // 00596775 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059677C);  // 00596777 call 0x0011DD20
    Push(c, 0x807454u);  // 0059677C push 0x807454
    c.ecx = c.esp + 0x1Cu;  // 00596781 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00596785 push ecx
    c.ecx = R32(0x921E54u);  // 00596786 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 0059678C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00596790 push edx
    c.ecx = c.ecx + 0xBE0u;  // 00596791 add ecx, 0xBE0
    W32(c.esp + 0x24u, 0x1u);  // 00596797 mov dword ptr [esp+0x24], 0x01
    W32(c.esp + 0x1Cu, c.esi);  // 0059679F mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005967A8);  // 005967A3 call 0x005B63E0
    c.ecx = c.eax;  // 005967A8 mov ecx, eax
    CallAt(c, 0x00461230, 0x005967AF);  // 005967AA call 0x00461230
    c.ecx = c.eax;  // 005967AF mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005967B6);  // 005967B1 call 0x0011DD20
    Push(c, 0x807414u);  // 005967B6 push 0x807414
    c.eax = c.esp + 0x1Cu;  // 005967BB lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005967BF push eax
    c.ecx = c.esp + 0x18u;  // 005967C0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005967C4 push ecx
    c.ecx = R32(0x921E54u);  // 005967C5 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xBE0u;  // 005967CB add ecx, 0xBE0
    W32(c.esp + 0x24u, 0x2u);  // 005967D1 mov dword ptr [esp+0x24], 0x02
    W32(c.esp + 0x1Cu, c.esi);  // 005967D9 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005967E2);  // 005967DD call 0x005B63E0
    c.ecx = c.eax;  // 005967E2 mov ecx, eax
    CallAt(c, 0x00461230, 0x005967E9);  // 005967E4 call 0x00461230
    c.ecx = c.eax;  // 005967E9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005967F0);  // 005967EB call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 005967F0 mov ecx, [0x00921E54]
    Push(c, 0x80742Cu);  // 005967F6 push 0x80742C
    c.edx = c.esp + 0x1Cu;  // 005967FB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005967FF push edx
    c.eax = c.esp + 0x18u;  // 00596800 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00596804 push eax
    c.ecx = c.ecx + 0xBE0u;  // 00596805 add ecx, 0xBE0
    W32(c.esp + 0x24u, c.ebx);  // 0059680B mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 0059680F mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00596818);  // 00596813 call 0x005B63E0
    c.ecx = c.eax;  // 00596818 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059681F);  // 0059681A call 0x00461230
    c.ecx = c.eax;  // 0059681F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596826);  // 00596821 call 0x0011DD20
    Push(c, 0x807414u);  // 00596826 push 0x807414
    c.ecx = c.esp + 0x1Cu;  // 0059682B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0059682F push ecx
    c.ecx = R32(0x921E54u);  // 00596830 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00596836 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059683A push edx
    c.ecx = c.ecx + 0xBE0u;  // 0059683B add ecx, 0xBE0
    W32(c.esp + 0x24u, 0x4u);  // 00596841 mov dword ptr [esp+0x24], 0x04
    W32(c.esp + 0x1Cu, c.esi);  // 00596849 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00596852);  // 0059684D call 0x005B63E0
    c.ecx = c.eax;  // 00596852 mov ecx, eax
    CallAt(c, 0x00461230, 0x00596859);  // 00596854 call 0x00461230
    c.ecx = c.eax;  // 00596859 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596860);  // 0059685B call 0x0011DD20
    W32(c.esp + 0x18u, 0x5u);  // 00596860 mov dword ptr [esp+0x18], 0x05
    W32(c.esp + 0x10u, c.esi);  // 00596868 mov [esp+0x10], esi
    Push(c, 0x80742Cu);  // 0059686C push 0x80742C
    c.eax = c.esp + 0x1Cu;  // 00596871 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00596875 push eax
    c.ecx = c.esp + 0x18u;  // 00596876 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059687A push ecx
    c.ecx = R32(0x921E54u);  // 0059687B mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xBE0u;  // 00596881 add ecx, 0xBE0
    CallAt(c, 0x005B63E0, 0x0059688C);  // 00596887 call 0x005B63E0
    c.ecx = c.eax;  // 0059688C mov ecx, eax
    CallAt(c, 0x00461230, 0x00596893);  // 0059688E call 0x00461230
    c.ecx = c.eax;  // 00596893 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059689A);  // 00596895 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 0059689A mov ecx, [0x00921E54]
    Push(c, 0x807408u);  // 005968A0 push 0x807408
    c.edx = c.esp + 0x1Cu;  // 005968A5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005968A9 push edx
    c.eax = c.esp + 0x18u;  // 005968AA lea eax, [esp+0x18]
    c.esi = 0x9u;  // 005968AE mov esi, 0x09
    Push(c, c.eax);  // 005968B3 push eax
    c.ecx = c.ecx + 0xBE0u;  // 005968B4 add ecx, 0xBE0
    W32(c.esp + 0x24u, c.edi);  // 005968BA mov [esp+0x24], edi
    W32(c.esp + 0x1Cu, c.esi);  // 005968BE mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005968C7);  // 005968C2 call 0x005B63E0
    c.ecx = c.eax;  // 005968C7 mov ecx, eax
    CallAt(c, 0x00461230, 0x005968CE);  // 005968C9 call 0x00461230
    c.ecx = c.eax;  // 005968CE mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005968D5);  // 005968D0 call 0x0011DD20
    Push(c, 0x807420u);  // 005968D5 push 0x807420
    c.ecx = c.esp + 0x1Cu;  // 005968DA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005968DE push ecx
    c.ecx = R32(0x921E54u);  // 005968DF mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 005968E5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005968E9 push edx
    c.ecx = c.ecx + 0xBE0u;  // 005968EA add ecx, 0xBE0
    W32(c.esp + 0x24u, 0x1u);  // 005968F0 mov dword ptr [esp+0x24], 0x01
    W32(c.esp + 0x1Cu, c.esi);  // 005968F8 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00596901);  // 005968FC call 0x005B63E0
    c.ecx = c.eax;  // 00596901 mov ecx, eax
    CallAt(c, 0x00461230, 0x00596908);  // 00596903 call 0x00461230
    c.ecx = c.eax;  // 00596908 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059690F);  // 0059690A call 0x0011DD20
    Push(c, 0x8073F8u);  // 0059690F push 0x8073F8
    c.eax = c.esp + 0x1Cu;  // 00596914 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00596918 push eax
    c.ecx = c.esp + 0x18u;  // 00596919 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059691D push ecx
    c.ecx = R32(0x921E54u);  // 0059691E mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xBE0u;  // 00596924 add ecx, 0xBE0
    W32(c.esp + 0x24u, 0x2u);  // 0059692A mov dword ptr [esp+0x24], 0x02
    W32(c.esp + 0x1Cu, c.esi);  // 00596932 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x0059693B);  // 00596936 call 0x005B63E0
    c.ecx = c.eax;  // 0059693B mov ecx, eax
    CallAt(c, 0x00461230, 0x00596942);  // 0059693D call 0x00461230
    c.ecx = c.eax;  // 00596942 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596949);  // 00596944 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00596949 mov ecx, [0x00921E54]
    Push(c, 0x8073ECu);  // 0059694F push 0x8073EC
    c.edx = c.esp + 0x1Cu;  // 00596954 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00596958 push edx
    c.eax = c.esp + 0x18u;  // 00596959 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0059695D push eax
    c.ecx = c.ecx + 0xBE0u;  // 0059695E add ecx, 0xBE0
    W32(c.esp + 0x24u, c.ebx);  // 00596964 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 00596968 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00596971);  // 0059696C call 0x005B63E0
    c.ecx = c.eax;  // 00596971 mov ecx, eax
    CallAt(c, 0x00461230, 0x00596978);  // 00596973 call 0x00461230
    c.ecx = c.eax;  // 00596978 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059697F);  // 0059697A call 0x0011DD20
    Push(c, 0x8073ECu);  // 0059697F push 0x8073EC
    c.ecx = c.esp + 0x1Cu;  // 00596984 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00596988 push ecx
    c.ecx = R32(0x921E54u);  // 00596989 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 0059698F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00596993 push edx
    c.ecx = c.ecx + 0xBE0u;  // 00596994 add ecx, 0xBE0
    W32(c.esp + 0x24u, 0x4u);  // 0059699A mov dword ptr [esp+0x24], 0x04
    W32(c.esp + 0x1Cu, c.esi);  // 005969A2 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005969AB);  // 005969A6 call 0x005B63E0
    c.ecx = c.eax;  // 005969AB mov ecx, eax
    CallAt(c, 0x00461230, 0x005969B2);  // 005969AD call 0x00461230
    c.ecx = c.eax;  // 005969B2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005969B9);  // 005969B4 call 0x0011DD20
    Push(c, 0x807414u);  // 005969B9 push 0x807414
    c.eax = c.esp + 0x1Cu;  // 005969BE lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005969C2 push eax
    c.ecx = c.esp + 0x18u;  // 005969C3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005969C7 push ecx
    c.ecx = R32(0x921E54u);  // 005969C8 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xBE0u;  // 005969CE add ecx, 0xBE0
    W32(c.esp + 0x24u, 0x5u);  // 005969D4 mov dword ptr [esp+0x24], 0x05
    W32(c.esp + 0x1Cu, c.esi);  // 005969DC mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005969E5);  // 005969E0 call 0x005B63E0
    c.ecx = c.eax;  // 005969E5 mov ecx, eax
    CallAt(c, 0x00461230, 0x005969EC);  // 005969E7 call 0x00461230
    c.ecx = c.eax;  // 005969EC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005969F3);  // 005969EE call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 005969F3 mov ecx, [0x00921E54]
    Push(c, 0x807408u);  // 005969F9 push 0x807408
    c.edx = c.esp + 0x1Cu;  // 005969FE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00596A02 push edx
    c.eax = c.esp + 0x18u;  // 00596A03 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00596A07 push eax
    c.ecx = c.ecx + 0xBE0u;  // 00596A08 add ecx, 0xBE0
    W32(c.esp + 0x24u, c.edi);  // 00596A0E mov [esp+0x24], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 00596A12 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00596A1B);  // 00596A16 call 0x005B63E0
    c.ecx = c.eax;  // 00596A1B mov ecx, eax
    CallAt(c, 0x00461230, 0x00596A22);  // 00596A1D call 0x00461230
    c.ecx = c.eax;  // 00596A22 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596A29);  // 00596A24 call 0x0011DD20
    Push(c, 0x807460u);  // 00596A29 push 0x807460
    c.ecx = c.esp + 0x1Cu;  // 00596A2E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00596A32 push ecx
    c.ecx = R32(0x921E54u);  // 00596A33 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00596A39 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00596A3D push edx
    c.ecx = c.ecx + 0xBE0u;  // 00596A3E add ecx, 0xBE0
    W32(c.esp + 0x24u, 0x1u);  // 00596A44 mov dword ptr [esp+0x24], 0x01
    W32(c.esp + 0x1Cu, c.ebp);  // 00596A4C mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00596A55);  // 00596A50 call 0x005B63E0
    c.ecx = c.eax;  // 00596A55 mov ecx, eax
    CallAt(c, 0x00461230, 0x00596A5C);  // 00596A57 call 0x00461230
    c.ecx = c.eax;  // 00596A5C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596A63);  // 00596A5E call 0x0011DD20
    Push(c, 0x807420u);  // 00596A63 push 0x807420
    c.eax = c.esp + 0x1Cu;  // 00596A68 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00596A6C push eax
    c.ecx = c.esp + 0x18u;  // 00596A6D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00596A71 push ecx
    c.ecx = R32(0x921E54u);  // 00596A72 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xBE0u;  // 00596A78 add ecx, 0xBE0
    W32(c.esp + 0x24u, 0x2u);  // 00596A7E mov dword ptr [esp+0x24], 0x02
    W32(c.esp + 0x1Cu, c.ebp);  // 00596A86 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00596A8F);  // 00596A8A call 0x005B63E0
    c.ecx = c.eax;  // 00596A8F mov ecx, eax
    CallAt(c, 0x00461230, 0x00596A96);  // 00596A91 call 0x00461230
    c.ecx = c.eax;  // 00596A96 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596A9D);  // 00596A98 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00596A9D mov ecx, [0x00921E54]
    Push(c, 0x807454u);  // 00596AA3 push 0x807454
    c.edx = c.esp + 0x1Cu;  // 00596AA8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00596AAC push edx
    c.eax = c.esp + 0x18u;  // 00596AAD lea eax, [esp+0x18]
    Push(c, c.eax);  // 00596AB1 push eax
    c.ecx = c.ecx + 0xBE0u;  // 00596AB2 add ecx, 0xBE0
    W32(c.esp + 0x24u, c.ebx);  // 00596AB8 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.ebp);  // 00596ABC mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00596AC5);  // 00596AC0 call 0x005B63E0
    c.ecx = c.eax;  // 00596AC5 mov ecx, eax
    CallAt(c, 0x00461230, 0x00596ACC);  // 00596AC7 call 0x00461230
    c.ecx = c.eax;  // 00596ACC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596AD3);  // 00596ACE call 0x0011DD20
    Push(c, 0x807420u);  // 00596AD3 push 0x807420
    c.ecx = c.esp + 0x1Cu;  // 00596AD8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00596ADC push ecx
    c.ecx = R32(0x921E54u);  // 00596ADD mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00596AE3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00596AE7 push edx
    c.ecx = c.ecx + 0xBE0u;  // 00596AE8 add ecx, 0xBE0
    W32(c.esp + 0x24u, 0x4u);  // 00596AEE mov dword ptr [esp+0x24], 0x04
    W32(c.esp + 0x1Cu, c.ebp);  // 00596AF6 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00596AFF);  // 00596AFA call 0x005B63E0
    c.ecx = c.eax;  // 00596AFF mov ecx, eax
    CallAt(c, 0x00461230, 0x00596B06);  // 00596B01 call 0x00461230
    c.ecx = c.eax;  // 00596B06 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596B0D);  // 00596B08 call 0x0011DD20
    Push(c, 0x807454u);  // 00596B0D push 0x807454
    c.eax = c.esp + 0x1Cu;  // 00596B12 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00596B16 push eax
    c.ecx = c.esp + 0x18u;  // 00596B17 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00596B1B push ecx
    c.ecx = R32(0x921E54u);  // 00596B1C mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xBE0u;  // 00596B22 add ecx, 0xBE0
    W32(c.esp + 0x24u, 0x5u);  // 00596B28 mov dword ptr [esp+0x24], 0x05
    W32(c.esp + 0x1Cu, c.ebp);  // 00596B30 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00596B39);  // 00596B34 call 0x005B63E0
    c.ecx = c.eax;  // 00596B39 mov ecx, eax
    CallAt(c, 0x00461230, 0x00596B40);  // 00596B3B call 0x00461230
    c.ecx = c.eax;  // 00596B40 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00596B47);  // 00596B42 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00596B47 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x918u);  // 00596B4D mov eax, [esi+0x918]
    c.esi = c.esi + 0x910u;  // 00596B53 add esi, 0x910
    if (c.eax <= c.edi) {  // 00596B5B jnbe 0x00596B68
        Push(c, 0x4u);  // 00596B5D push 0x04
        Push(c, 0x1u);  // 00596B5F push 0x01
        c.ecx = c.esi;  // 00596B61 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00596B68);  // 00596B63 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00596B68 mov esi, [esi]
    c.edi = 0x1u;  // 00596B6A mov edi, 0x01
    W32(c.esi, c.edi);  // 00596B6F mov [esi], edi
    c.esi = R32(0x921E54u);  // 00596B71 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x918u);  // 00596B77 mov eax, [esi+0x918]
    c.esi = c.esi + 0x910u;  // 00596B7D add esi, 0x910
    if (c.eax <= c.edi) {  // 00596B85 jnbe 0x00596B92
        Push(c, 0x5u);  // 00596B87 push 0x05
        Push(c, 0x2u);  // 00596B89 push 0x02
        c.ecx = c.esi;  // 00596B8B mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00596B92);  // 00596B8D call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 00596B92 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 00596B94 add eax, 0x04
    W32(c.eax, 0x2u);  // 00596B97 mov dword ptr [eax], 0x02
    c.esi = R32(0x921E54u);  // 00596B9D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x918u);  // 00596BA3 mov eax, [esi+0x918]
    c.esi = c.esi + 0x910u;  // 00596BA9 add esi, 0x910
    if (c.eax <= 0x2u) {  // 00596BB2 jnbe 0x00596BBE
        Push(c, 0x6u);  // 00596BB4 push 0x06
        Push(c, c.ebx);  // 00596BB6 push ebx
        c.ecx = c.esi;  // 00596BB7 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00596BBE);  // 00596BB9 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 00596BBE mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 00596BC0 add eax, 0x08
    W32(c.eax, c.ebx);  // 00596BC3 mov [eax], ebx
    c.esi = R32(0x921E54u);  // 00596BC5 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x918u);  // 00596BCB mov eax, [esi+0x918]
    c.esi = c.esi + 0x910u;  // 00596BD1 add esi, 0x910
    if (c.eax <= c.ebx) {  // 00596BD9 jnbe 0x00596BE6
        Push(c, 0x7u);  // 00596BDB push 0x07
        Push(c, 0x4u);  // 00596BDD push 0x04
        c.ecx = c.esi;  // 00596BDF mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00596BE6);  // 00596BE1 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 00596BE6 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 00596BE8 add eax, ebp
    W32(c.eax, 0x4u);  // 00596BEA mov dword ptr [eax], 0x04
    c.esi = R32(0x921E54u);  // 00596BF0 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x918u);  // 00596BF6 mov eax, [esi+0x918]
    c.esi = c.esi + 0x910u;  // 00596BFC add esi, 0x910
    if (c.eax <= 0x4u) {  // 00596C05 jnbe 0x00596C12
        Push(c, 0x8u);  // 00596C07 push 0x08
        Push(c, 0x5u);  // 00596C09 push 0x05
        c.ecx = c.esi;  // 00596C0B mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00596C12);  // 00596C0D call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 00596C12 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 00596C14 add eax, 0x10
    W32(c.eax, 0x5u);  // 00596C17 mov dword ptr [eax], 0x05
    c.esi = R32(0x921E54u);  // 00596C1D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x918u);  // 00596C23 mov eax, [esi+0x918]
    c.esi = c.esi + 0x910u;  // 00596C29 add esi, 0x910
    if (c.eax <= 0x5u) {  // 00596C32 jnbe 0x00596C3F
        Push(c, 0x9u);  // 00596C34 push 0x09
        Push(c, 0x6u);  // 00596C36 push 0x06
        c.ecx = c.esi;  // 00596C38 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00596C3F);  // 00596C3A call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 00596C3F mov eax, [esi]
    LoadSS(c, 0, R32(0x83EE38u));  // 00596C41 movss xmm0, dword ptr [0x0083EE38]
    c.eax = c.eax + 0x14u;  // 00596C49 add eax, 0x14
    W32(c.eax, c.ebx);  // 00596C4C mov [eax], ebx
    c.edx = R32(0x921E54u);  // 00596C4E mov edx, [0x00921E54]
    W32(c.edx + 0xBB8u, c.xmm[0].u[0]);  // 00596C54 movss [edx+0xBB8], xmm0
    c.esi = R32(0x921E54u);  // 00596C5C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 00596C62 mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00596C68 add esi, 0x964
    if (c.eax <= c.edi) {  // 00596C70 jnbe 0x00596C7D
        Push(c, 0x5u);  // 00596C72 push 0x05
        Push(c, 0x2u);  // 00596C74 push 0x02
        c.ecx = c.esi;  // 00596C76 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00596C7D);  // 00596C78 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00596C7D mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00596C83 mov esi, [esi]
    c.eax = R32(c.edi + 0x9A0u);  // 00596C85 mov eax, [edi+0x9A0]
    c.edi = c.edi + 0x998u;  // 00596C8B add edi, 0x998
    c.esi = c.esi + 0x4u;  // 00596C91 add esi, 0x04
    if (int32_t(c.eax) == 0) {  // 00596C96 jnbe 0x00596CA3
        Push(c, 0x4u);  // 00596C98 push 0x04
        Push(c, 0x1u);  // 00596C9A push 0x01
        c.ecx = c.edi;  // 00596C9C mov ecx, edi
        CallAt(c, 0x00015A90, 0x00596CA3);  // 00596C9E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00596CA3 mov eax, [esi]
    c.edi = R32(c.edi);  // 00596CA5 mov edi, [edi]
    W32(c.edi, c.eax);  // 00596CA7 mov [edi], eax
    c.esi = R32(0x921E54u);  // 00596CA9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 00596CAF mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00596CB5 add esi, 0x964
    if (c.eax <= c.ebx) {  // 00596CBD jnbe 0x00596CCA
        Push(c, 0x7u);  // 00596CBF push 0x07
        Push(c, 0x4u);  // 00596CC1 push 0x04
        c.ecx = c.esi;  // 00596CC3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00596CCA);  // 00596CC5 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00596CCA mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00596CD0 mov esi, [esi]
    c.eax = R32(c.edi + 0x9A0u);  // 00596CD2 mov eax, [edi+0x9A0]
    c.edi = c.edi + 0x998u;  // 00596CD8 add edi, 0x998
    c.esi = c.esi + c.ebp;  // 00596CDE add esi, ebp
    if (c.eax <= 0x1u) {  // 00596CE3 jnbe 0x00596CF0
        Push(c, 0x5u);  // 00596CE5 push 0x05
        Push(c, 0x2u);  // 00596CE7 push 0x02
        c.ecx = c.edi;  // 00596CE9 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00596CF0);  // 00596CEB call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00596CF0 mov eax, [edi]
    c.ecx = R32(c.esi);  // 00596CF2 mov ecx, [esi]
    c.eax = c.eax + 0x4u;  // 00596CF4 add eax, 0x04
    W32(c.eax, c.ecx);  // 00596CF7 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 00596CF9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 00596CFF mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00596D05 add esi, 0x964
    if (c.eax <= 0x5u) {  // 00596D0E jnbe 0x00596D1B
        Push(c, 0x9u);  // 00596D10 push 0x09
        Push(c, 0x6u);  // 00596D12 push 0x06
        c.ecx = c.esi;  // 00596D14 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00596D1B);  // 00596D16 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00596D1B mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00596D21 mov esi, [esi]
    c.eax = R32(c.edi + 0x9A0u);  // 00596D23 mov eax, [edi+0x9A0]
    c.edi = c.edi + 0x998u;  // 00596D29 add edi, 0x998
    c.esi = c.esi + 0x14u;  // 00596D2F add esi, 0x14
    if (c.eax <= 0x2u) {  // 00596D35 jnbe 0x00596D41
        Push(c, 0x6u);  // 00596D37 push 0x06
        Push(c, c.ebx);  // 00596D39 push ebx
        c.ecx = c.edi;  // 00596D3A mov ecx, edi
        CallAt(c, 0x00015A90, 0x00596D41);  // 00596D3C call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00596D41 mov eax, [edi]
    c.edx = R32(c.esi);  // 00596D43 mov edx, [esi]
    c.eax = c.eax + 0x8u;  // 00596D45 add eax, 0x08
    W32(c.eax, c.edx);  // 00596D48 mov [eax], edx
    c.esi = R32(0x921E54u);  // 00596D4A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 00596D50 mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00596D56 add esi, 0x964
    if (c.eax <= 0x7u) {  // 00596D5F jnbe 0x00596D6C
        Push(c, 0xBu);  // 00596D61 push 0x0B
        Push(c, 0x8u);  // 00596D63 push 0x08
        c.ecx = c.esi;  // 00596D65 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00596D6C);  // 00596D67 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00596D6C mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00596D72 mov esi, [esi]
    c.eax = R32(c.edi + 0x9A0u);  // 00596D74 mov eax, [edi+0x9A0]
    c.edi = c.edi + 0x998u;  // 00596D7A add edi, 0x998
    c.esi = c.esi + 0x1Cu;  // 00596D80 add esi, 0x1C
    if (c.eax <= c.ebx) {  // 00596D85 jnbe 0x00596D92
        Push(c, 0x7u);  // 00596D87 push 0x07
        Push(c, 0x4u);  // 00596D89 push 0x04
        c.ecx = c.edi;  // 00596D8B mov ecx, edi
        CallAt(c, 0x00015A90, 0x00596D92);  // 00596D8D call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00596D92 mov eax, [edi]
    c.ecx = R32(c.esi);  // 00596D94 mov ecx, [esi]
    c.eax = c.eax + c.ebp;  // 00596D96 add eax, ebp
    W32(c.eax, c.ecx);  // 00596D98 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 00596D9A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 00596DA0 mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00596DA6 add esi, 0x964
    if (c.eax <= 0x7u) {  // 00596DAF jnbe 0x00596DBC
        Push(c, 0xBu);  // 00596DB1 push 0x0B
        Push(c, 0x8u);  // 00596DB3 push 0x08
        c.ecx = c.esi;  // 00596DB5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00596DBC);  // 00596DB7 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00596DBC mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00596DC2 mov esi, [esi]
    c.eax = R32(c.edi + 0x9A0u);  // 00596DC4 mov eax, [edi+0x9A0]
    c.edi = c.edi + 0x998u;  // 00596DCA add edi, 0x998
    c.esi = c.esi + 0x1Cu;  // 00596DD0 add esi, 0x1C
    if (c.eax <= 0x4u) {  // 00596DD6 jnbe 0x00596DE3
        Push(c, 0x8u);  // 00596DD8 push 0x08
        Push(c, 0x5u);  // 00596DDA push 0x05
        c.ecx = c.edi;  // 00596DDC mov ecx, edi
        CallAt(c, 0x00015A90, 0x00596DE3);  // 00596DDE call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00596DE3 mov eax, [edi]
    c.edx = R32(c.esi);  // 00596DE5 mov edx, [esi]
    c.eax = c.eax + 0x10u;  // 00596DE7 add eax, 0x10
    W32(c.eax, c.edx);  // 00596DEA mov [eax], edx
    c.esi = R32(0x921E54u);  // 00596DEC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 00596DF2 mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00596DF8 add esi, 0x964
    if (c.eax <= 0x9u) {  // 00596E01 jnbe 0x00596E0E
        Push(c, 0xDu);  // 00596E03 push 0x0D
        Push(c, 0xAu);  // 00596E05 push 0x0A
        c.ecx = c.esi;  // 00596E07 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00596E0E);  // 00596E09 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00596E0E mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00596E14 mov esi, [esi]
    c.eax = R32(c.edi + 0x9A0u);  // 00596E16 mov eax, [edi+0x9A0]
    c.edi = c.edi + 0x998u;  // 00596E1C add edi, 0x998
    c.esi = c.esi + 0x24u;  // 00596E22 add esi, 0x24
    if (c.eax <= 0x5u) {  // 00596E28 jnbe 0x00596E35
        Push(c, 0x9u);  // 00596E2A push 0x09
        Push(c, 0x6u);  // 00596E2C push 0x06
        c.ecx = c.edi;  // 00596E2E mov ecx, edi
        CallAt(c, 0x00015A90, 0x00596E35);  // 00596E30 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00596E35 mov eax, [edi]
    c.ecx = R32(c.esi);  // 00596E37 mov ecx, [esi]
    c.eax = c.eax + 0x14u;  // 00596E39 add eax, 0x14
    W32(c.eax, c.ecx);  // 00596E3C mov [eax], ecx
    c.esi = R32(0x921E54u);  // 00596E3E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 00596E44 mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00596E4A add esi, 0x964
    if (c.eax <= 0x2u) {  // 00596E53 jnbe 0x00596E5F
        Push(c, 0x6u);  // 00596E55 push 0x06
        Push(c, c.ebx);  // 00596E57 push ebx
        c.ecx = c.esi;  // 00596E58 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00596E5F);  // 00596E5A call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00596E5F mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00596E65 mov esi, [esi]
    c.eax = R32(c.edi + 0xDD0u);  // 00596E67 mov eax, [edi+0xDD0]
    c.edi = c.edi + 0xDC8u;  // 00596E6D add edi, 0xDC8
    c.esi = c.esi + 0x8u;  // 00596E73 add esi, 0x08
    if (int32_t(c.eax) == 0) {  // 00596E78 jnbe 0x00596E85
        Push(c, 0x4u);  // 00596E7A push 0x04
        Push(c, 0x1u);  // 00596E7C push 0x01
        c.ecx = c.edi;  // 00596E7E mov ecx, edi
        CallAt(c, 0x00015A90, 0x00596E85);  // 00596E80 call 0x00015A90
    }
    c.edx = R32(c.esi);  // 00596E85 mov edx, [esi]
    c.edi = R32(c.edi);  // 00596E87 mov edi, [edi]
    W32(c.edi, c.edx);  // 00596E89 mov [edi], edx
    c.esi = R32(0x921E54u);  // 00596E8B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 00596E91 mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00596E97 add esi, 0x964
    if (c.eax <= c.ebx) {  // 00596E9F jnbe 0x00596EAC
        Push(c, 0x7u);  // 00596EA1 push 0x07
        Push(c, 0x4u);  // 00596EA3 push 0x04
        c.ecx = c.esi;  // 00596EA5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00596EAC);  // 00596EA7 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00596EAC mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00596EB2 mov esi, [esi]
    c.eax = R32(c.edi + 0xDD0u);  // 00596EB4 mov eax, [edi+0xDD0]
    c.edi = c.edi + 0xDC8u;  // 00596EBA add edi, 0xDC8
    c.esi = c.esi + c.ebp;  // 00596EC0 add esi, ebp
    if (c.eax <= 0x1u) {  // 00596EC5 jnbe 0x00596ED2
        Push(c, 0x5u);  // 00596EC7 push 0x05
        Push(c, 0x2u);  // 00596EC9 push 0x02
        c.ecx = c.edi;  // 00596ECB mov ecx, edi
        CallAt(c, 0x00015A90, 0x00596ED2);  // 00596ECD call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00596ED2 mov eax, [edi]
    c.ecx = R32(c.esi);  // 00596ED4 mov ecx, [esi]
    c.eax = c.eax + 0x4u;  // 00596ED6 add eax, 0x04
    W32(c.eax, c.ecx);  // 00596ED9 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 00596EDB mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 00596EE1 mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00596EE7 add esi, 0x964
    if (c.eax <= 0x8u) {  // 00596EF0 jnbe 0x00596EFC
        Push(c, c.ebp);  // 00596EF2 push ebp
        Push(c, 0x9u);  // 00596EF3 push 0x09
        c.ecx = c.esi;  // 00596EF5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00596EFC);  // 00596EF7 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00596EFC mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00596F02 mov esi, [esi]
    c.eax = R32(c.edi + 0xDD0u);  // 00596F04 mov eax, [edi+0xDD0]
    c.edi = c.edi + 0xDC8u;  // 00596F0A add edi, 0xDC8
    c.esi = c.esi + 0x20u;  // 00596F10 add esi, 0x20
    if (c.eax <= 0x2u) {  // 00596F16 jnbe 0x00596F22
        Push(c, 0x6u);  // 00596F18 push 0x06
        Push(c, c.ebx);  // 00596F1A push ebx
        c.ecx = c.edi;  // 00596F1B mov ecx, edi
        CallAt(c, 0x00015A90, 0x00596F22);  // 00596F1D call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00596F22 mov eax, [edi]
    c.edx = R32(c.esi);  // 00596F24 mov edx, [esi]
    c.eax = c.eax + 0x8u;  // 00596F26 add eax, 0x08
    W32(c.eax, c.edx);  // 00596F29 mov [eax], edx
    c.esi = R32(0x921E54u);  // 00596F2B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 00596F31 mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00596F37 add esi, 0x964
    if (c.eax <= 0x9u) {  // 00596F40 jnbe 0x00596F4D
        Push(c, 0xDu);  // 00596F42 push 0x0D
        Push(c, 0xAu);  // 00596F44 push 0x0A
        c.ecx = c.esi;  // 00596F46 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00596F4D);  // 00596F48 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00596F4D mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00596F53 mov esi, [esi]
    c.eax = R32(c.edi + 0xDD0u);  // 00596F55 mov eax, [edi+0xDD0]
    c.edi = c.edi + 0xDC8u;  // 00596F5B add edi, 0xDC8
    c.esi = c.esi + 0x24u;  // 00596F61 add esi, 0x24
    if (c.eax <= c.ebx) {  // 00596F66 jnbe 0x00596F73
        Push(c, 0x7u);  // 00596F68 push 0x07
        Push(c, 0x4u);  // 00596F6A push 0x04
        c.ecx = c.edi;  // 00596F6C mov ecx, edi
        CallAt(c, 0x00015A90, 0x00596F73);  // 00596F6E call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00596F73 mov eax, [edi]
    c.ecx = R32(c.esi);  // 00596F75 mov ecx, [esi]
    c.eax = c.eax + c.ebp;  // 00596F77 add eax, ebp
    W32(c.eax, c.ecx);  // 00596F79 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 00596F7B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 00596F81 mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00596F87 add esi, 0x964
    if (c.eax <= 0x8u) {  // 00596F90 jnbe 0x00596F9C
        Push(c, c.ebp);  // 00596F92 push ebp
        Push(c, 0x9u);  // 00596F93 push 0x09
        c.ecx = c.esi;  // 00596F95 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00596F9C);  // 00596F97 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00596F9C mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00596FA2 mov esi, [esi]
    c.eax = R32(c.edi + 0xDD0u);  // 00596FA4 mov eax, [edi+0xDD0]
    c.edi = c.edi + 0xDC8u;  // 00596FAA add edi, 0xDC8
    c.esi = c.esi + 0x20u;  // 00596FB0 add esi, 0x20
    if (c.eax <= 0x4u) {  // 00596FB6 jnbe 0x00596FC3
        Push(c, 0x8u);  // 00596FB8 push 0x08
        Push(c, 0x5u);  // 00596FBA push 0x05
        c.ecx = c.edi;  // 00596FBC mov ecx, edi
        CallAt(c, 0x00015A90, 0x00596FC3);  // 00596FBE call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00596FC3 mov eax, [edi]
    c.edx = R32(c.esi);  // 00596FC5 mov edx, [esi]
    c.eax = c.eax + 0x10u;  // 00596FC7 add eax, 0x10
    W32(c.eax, c.edx);  // 00596FCA mov [eax], edx
    c.esi = R32(0x921E54u);  // 00596FCC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 00596FD2 mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00596FD8 add esi, 0x964
    if (c.eax <= 0x9u) {  // 00596FE1 jnbe 0x00596FEE
        Push(c, 0xDu);  // 00596FE3 push 0x0D
        Push(c, 0xAu);  // 00596FE5 push 0x0A
        c.ecx = c.esi;  // 00596FE7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00596FEE);  // 00596FE9 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00596FEE mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00596FF4 mov esi, [esi]
    c.eax = R32(c.edi + 0xDD0u);  // 00596FF6 mov eax, [edi+0xDD0]
    c.edi = c.edi + 0xDC8u;  // 00596FFC add edi, 0xDC8
    c.esi = c.esi + 0x24u;  // 00597002 add esi, 0x24
    if (c.eax <= 0x5u) {  // 00597008 jnbe 0x00597015
        Push(c, 0x9u);  // 0059700A push 0x09
        Push(c, 0x6u);  // 0059700C push 0x06
        c.ecx = c.edi;  // 0059700E mov ecx, edi
        CallAt(c, 0x00015A90, 0x00597015);  // 00597010 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00597015 mov eax, [edi]
    c.ecx = R32(c.esi);  // 00597017 mov ecx, [esi]
    c.eax = c.eax + 0x14u;  // 00597019 add eax, 0x14
    W32(c.eax, c.ecx);  // 0059701C mov [eax], ecx
    c.esi = R32(0x921E54u);  // 0059701E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 00597024 mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 0059702A add esi, 0x964
    if (int32_t(c.eax) == 0) {  // 00597032 jnbe 0x0059703F
        Push(c, 0x4u);  // 00597034 push 0x04
        Push(c, 0x1u);  // 00597036 push 0x01
        c.ecx = c.esi;  // 00597038 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059703F);  // 0059703A call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 0059703F mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xC4Cu);  // 00597045 mov eax, [edi+0xC4C]
    c.esi = R32(c.esi);  // 0059704B mov esi, [esi]
    c.edi = c.edi + 0xC44u;  // 0059704D add edi, 0xC44
    if (int32_t(c.eax) == 0) {  // 00597055 jnbe 0x00597062
        Push(c, 0x4u);  // 00597057 push 0x04
        Push(c, 0x1u);  // 00597059 push 0x01
        c.ecx = c.edi;  // 0059705B mov ecx, edi
        CallAt(c, 0x00015A90, 0x00597062);  // 0059705D call 0x00015A90
    }
    c.edx = R32(c.esi);  // 00597062 mov edx, [esi]
    c.edi = R32(c.edi);  // 00597064 mov edi, [edi]
    W32(c.edi, c.edx);  // 00597066 mov [edi], edx
    c.esi = R32(0x921E54u);  // 00597068 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 0059706E mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00597074 add esi, 0x964
    if (c.eax <= 0x2u) {  // 0059707D jnbe 0x00597089
        Push(c, 0x6u);  // 0059707F push 0x06
        Push(c, c.ebx);  // 00597081 push ebx
        c.ecx = c.esi;  // 00597082 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00597089);  // 00597084 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00597089 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 0059708F mov esi, [esi]
    c.eax = R32(c.edi + 0xC4Cu);  // 00597091 mov eax, [edi+0xC4C]
    c.edi = c.edi + 0xC44u;  // 00597097 add edi, 0xC44
    c.esi = c.esi + 0x8u;  // 0059709D add esi, 0x08
    if (c.eax <= 0x1u) {  // 005970A3 jnbe 0x005970B0
        Push(c, 0x5u);  // 005970A5 push 0x05
        Push(c, 0x2u);  // 005970A7 push 0x02
        c.ecx = c.edi;  // 005970A9 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005970B0);  // 005970AB call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005970B0 mov eax, [edi]
    c.ecx = R32(c.esi);  // 005970B2 mov ecx, [esi]
    c.eax = c.eax + 0x4u;  // 005970B4 add eax, 0x04
    W32(c.eax, c.ecx);  // 005970B7 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005970B9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 005970BF mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 005970C5 add esi, 0x964
    if (c.eax <= 0x4u) {  // 005970CE jnbe 0x005970DB
        Push(c, 0x8u);  // 005970D0 push 0x08
        Push(c, 0x5u);  // 005970D2 push 0x05
        c.ecx = c.esi;  // 005970D4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005970DB);  // 005970D6 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005970DB mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005970E1 mov esi, [esi]
    c.eax = R32(c.edi + 0xC4Cu);  // 005970E3 mov eax, [edi+0xC4C]
    c.edi = c.edi + 0xC44u;  // 005970E9 add edi, 0xC44
    c.esi = c.esi + 0x10u;  // 005970EF add esi, 0x10
    if (c.eax <= 0x2u) {  // 005970F5 jnbe 0x00597101
        Push(c, 0x6u);  // 005970F7 push 0x06
        Push(c, c.ebx);  // 005970F9 push ebx
        c.ecx = c.edi;  // 005970FA mov ecx, edi
        CallAt(c, 0x00015A90, 0x00597101);  // 005970FC call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00597101 mov eax, [edi]
    c.edx = R32(c.esi);  // 00597103 mov edx, [esi]
    c.eax = c.eax + 0x8u;  // 00597105 add eax, 0x08
    W32(c.eax, c.edx);  // 00597108 mov [eax], edx
    c.esi = R32(0x921E54u);  // 0059710A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 00597110 mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00597116 add esi, 0x964
    if (c.eax <= 0x6u) {  // 0059711F jnbe 0x0059712C
        Push(c, 0xAu);  // 00597121 push 0x0A
        Push(c, 0x7u);  // 00597123 push 0x07
        c.ecx = c.esi;  // 00597125 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059712C);  // 00597127 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 0059712C mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00597132 mov esi, [esi]
    c.eax = R32(c.edi + 0xC4Cu);  // 00597134 mov eax, [edi+0xC4C]
    c.edi = c.edi + 0xC44u;  // 0059713A add edi, 0xC44
    c.esi = c.esi + 0x18u;  // 00597140 add esi, 0x18
    if (c.eax <= c.ebx) {  // 00597145 jnbe 0x00597152
        Push(c, 0x7u);  // 00597147 push 0x07
        Push(c, 0x4u);  // 00597149 push 0x04
        c.ecx = c.edi;  // 0059714B mov ecx, edi
        CallAt(c, 0x00015A90, 0x00597152);  // 0059714D call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00597152 mov eax, [edi]
    c.ecx = R32(c.esi);  // 00597154 mov ecx, [esi]
    c.eax = c.eax + c.ebp;  // 00597156 add eax, ebp
    W32(c.eax, c.ecx);  // 00597158 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 0059715A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 00597160 mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00597166 add esi, 0x964
    if (c.eax <= 0x6u) {  // 0059716F jnbe 0x0059717C
        Push(c, 0xAu);  // 00597171 push 0x0A
        Push(c, 0x7u);  // 00597173 push 0x07
        c.ecx = c.esi;  // 00597175 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059717C);  // 00597177 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 0059717C mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00597182 mov esi, [esi]
    c.eax = R32(c.edi + 0xC4Cu);  // 00597184 mov eax, [edi+0xC4C]
    c.edi = c.edi + 0xC44u;  // 0059718A add edi, 0xC44
    c.esi = c.esi + 0x18u;  // 00597190 add esi, 0x18
    if (c.eax <= 0x4u) {  // 00597196 jnbe 0x005971A3
        Push(c, 0x8u);  // 00597198 push 0x08
        Push(c, 0x5u);  // 0059719A push 0x05
        c.ecx = c.edi;  // 0059719C mov ecx, edi
        CallAt(c, 0x00015A90, 0x005971A3);  // 0059719E call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005971A3 mov eax, [edi]
    c.edx = R32(c.esi);  // 005971A5 mov edx, [esi]
    c.eax = c.eax + 0x10u;  // 005971A7 add eax, 0x10
    W32(c.eax, c.edx);  // 005971AA mov [eax], edx
    c.esi = R32(0x921E54u);  // 005971AC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 005971B2 mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 005971B8 add esi, 0x964
    if (c.eax <= 0x8u) {  // 005971C1 jnbe 0x005971CD
        Push(c, c.ebp);  // 005971C3 push ebp
        Push(c, 0x9u);  // 005971C4 push 0x09
        c.ecx = c.esi;  // 005971C6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005971CD);  // 005971C8 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005971CD mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005971D3 mov esi, [esi]
    c.eax = R32(c.edi + 0xC4Cu);  // 005971D5 mov eax, [edi+0xC4C]
    c.edi = c.edi + 0xC44u;  // 005971DB add edi, 0xC44
    c.esi = c.esi + 0x20u;  // 005971E1 add esi, 0x20
    if (c.eax <= 0x5u) {  // 005971E7 jnbe 0x005971F4
        Push(c, 0x9u);  // 005971E9 push 0x09
        Push(c, 0x6u);  // 005971EB push 0x06
        c.ecx = c.edi;  // 005971ED mov ecx, edi
        CallAt(c, 0x00015A90, 0x005971F4);  // 005971EF call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005971F4 mov eax, [edi]
    c.ecx = R32(c.esi);  // 005971F6 mov ecx, [esi]
    c.eax = c.eax + 0x14u;  // 005971F8 add eax, 0x14
    W32(c.eax, c.ecx);  // 005971FB mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005971FD mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 00597203 mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00597209 add esi, 0x964
    if (int32_t(c.eax) == 0) {  // 00597211 jnbe 0x0059721E
        Push(c, 0x4u);  // 00597213 push 0x04
        Push(c, 0x1u);  // 00597215 push 0x01
        c.ecx = c.esi;  // 00597217 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059721E);  // 00597219 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 0059721E mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xA04u);  // 00597224 mov eax, [edi+0xA04]
    c.esi = R32(c.esi);  // 0059722A mov esi, [esi]
    c.edi = c.edi + 0x9FCu;  // 0059722C add edi, 0x9FC
    if (int32_t(c.eax) == 0) {  // 00597234 jnbe 0x00597241
        Push(c, 0x4u);  // 00597236 push 0x04
        Push(c, 0x1u);  // 00597238 push 0x01
        c.ecx = c.edi;  // 0059723A mov ecx, edi
        CallAt(c, 0x00015A90, 0x00597241);  // 0059723C call 0x00015A90
    }
    c.edx = R32(c.esi);  // 00597241 mov edx, [esi]
    c.edi = R32(c.edi);  // 00597243 mov edi, [edi]
    W32(c.edi, c.edx);  // 00597245 mov [edi], edx
    c.esi = R32(0x921E54u);  // 00597247 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 0059724D mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00597253 add esi, 0x964
    if (c.eax <= 0x1u) {  // 0059725C jnbe 0x00597269
        Push(c, 0x5u);  // 0059725E push 0x05
        Push(c, 0x2u);  // 00597260 push 0x02
        c.ecx = c.esi;  // 00597262 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00597269);  // 00597264 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00597269 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 0059726F mov esi, [esi]
    c.eax = R32(c.edi + 0xA04u);  // 00597271 mov eax, [edi+0xA04]
    c.edi = c.edi + 0x9FCu;  // 00597277 add edi, 0x9FC
    c.esi = c.esi + 0x4u;  // 0059727D add esi, 0x04
    if (c.eax <= 0x1u) {  // 00597283 jnbe 0x00597290
        Push(c, 0x5u);  // 00597285 push 0x05
        Push(c, 0x2u);  // 00597287 push 0x02
        c.ecx = c.edi;  // 00597289 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00597290);  // 0059728B call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00597290 mov eax, [edi]
    c.ecx = R32(c.esi);  // 00597292 mov ecx, [esi]
    c.eax = c.eax + 0x4u;  // 00597294 add eax, 0x04
    W32(c.eax, c.ecx);  // 00597297 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 00597299 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 0059729F mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 005972A5 add esi, 0x964
    if (int32_t(c.eax) == 0) {  // 005972AD jnbe 0x005972BA
        Push(c, 0x4u);  // 005972AF push 0x04
        Push(c, 0x1u);  // 005972B1 push 0x01
        c.ecx = c.esi;  // 005972B3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005972BA);  // 005972B5 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005972BA mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xA04u);  // 005972C0 mov eax, [edi+0xA04]
    c.esi = R32(c.esi);  // 005972C6 mov esi, [esi]
    c.edi = c.edi + 0x9FCu;  // 005972C8 add edi, 0x9FC
    if (c.eax <= 0x2u) {  // 005972D1 jnbe 0x005972DD
        Push(c, 0x6u);  // 005972D3 push 0x06
        Push(c, c.ebx);  // 005972D5 push ebx
        c.ecx = c.edi;  // 005972D6 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005972DD);  // 005972D8 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005972DD mov eax, [edi]
    c.edx = R32(c.esi);  // 005972DF mov edx, [esi]
    c.eax = c.eax + 0x8u;  // 005972E1 add eax, 0x08
    W32(c.eax, c.edx);  // 005972E4 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005972E6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 005972EC mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 005972F2 add esi, 0x964
    if (c.eax <= 0x1u) {  // 005972FB jnbe 0x00597308
        Push(c, 0x5u);  // 005972FD push 0x05
        Push(c, 0x2u);  // 005972FF push 0x02
        c.ecx = c.esi;  // 00597301 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00597308);  // 00597303 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00597308 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 0059730E mov esi, [esi]
    c.eax = R32(c.edi + 0xA04u);  // 00597310 mov eax, [edi+0xA04]
    c.edi = c.edi + 0x9FCu;  // 00597316 add edi, 0x9FC
    c.esi = c.esi + 0x4u;  // 0059731C add esi, 0x04
    if (c.eax <= c.ebx) {  // 00597321 jnbe 0x0059732E
        Push(c, 0x7u);  // 00597323 push 0x07
        Push(c, 0x4u);  // 00597325 push 0x04
        c.ecx = c.edi;  // 00597327 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0059732E);  // 00597329 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0059732E mov eax, [edi]
    c.ecx = R32(c.esi);  // 00597330 mov ecx, [esi]
    c.eax = c.eax + c.ebp;  // 00597332 add eax, ebp
    W32(c.eax, c.ecx);  // 00597334 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 00597336 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 0059733C mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00597342 add esi, 0x964
    if (c.eax <= 0x2u) {  // 0059734B jnbe 0x00597357
        Push(c, 0x6u);  // 0059734D push 0x06
        Push(c, c.ebx);  // 0059734F push ebx
        c.ecx = c.esi;  // 00597350 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00597357);  // 00597352 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00597357 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 0059735D mov esi, [esi]
    c.eax = R32(c.edi + 0xA04u);  // 0059735F mov eax, [edi+0xA04]
    c.edi = c.edi + 0x9FCu;  // 00597365 add edi, 0x9FC
    c.esi = c.esi + 0x8u;  // 0059736B add esi, 0x08
    if (c.eax <= 0x4u) {  // 00597371 jnbe 0x0059737E
        Push(c, 0x8u);  // 00597373 push 0x08
        Push(c, 0x5u);  // 00597375 push 0x05
        c.ecx = c.edi;  // 00597377 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0059737E);  // 00597379 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0059737E mov eax, [edi]
    c.edx = R32(c.esi);  // 00597380 mov edx, [esi]
    c.eax = c.eax + 0x10u;  // 00597382 add eax, 0x10
    W32(c.eax, c.edx);  // 00597385 mov [eax], edx
    c.esi = R32(0x921E54u);  // 00597387 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x96Cu);  // 0059738D mov eax, [esi+0x96C]
    c.esi = c.esi + 0x964u;  // 00597393 add esi, 0x964
    if (c.eax <= c.ebx) {  // 0059739B jnbe 0x005973A8
        Push(c, 0x7u);  // 0059739D push 0x07
        Push(c, 0x4u);  // 0059739F push 0x04
        c.ecx = c.esi;  // 005973A1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005973A8);  // 005973A3 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005973A8 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005973AE mov esi, [esi]
    c.eax = R32(c.edi + 0xA04u);  // 005973B0 mov eax, [edi+0xA04]
    c.edi = c.edi + 0x9FCu;  // 005973B6 add edi, 0x9FC
    c.esi = c.esi + c.ebp;  // 005973BC add esi, ebp
    if (c.eax <= 0x5u) {  // 005973C1 jnbe 0x005973CE
        Push(c, 0x9u);  // 005973C3 push 0x09
        Push(c, 0x6u);  // 005973C5 push 0x06
        c.ecx = c.edi;  // 005973C7 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005973CE);  // 005973C9 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005973CE mov eax, [edi]
    c.ecx = R32(c.esi);  // 005973D0 mov ecx, [esi]
    c.eax = c.eax + 0x14u;  // 005973D2 add eax, 0x14
    W32(c.eax, c.ecx);  // 005973D5 mov [eax], ecx
    c.eax = R32(0x921E54u);  // 005973D7 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 005973DC mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 005973E2 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 005973EB jb 0x005973FC
        c.eax = c.esi + 0x4u;  // 005973ED lea eax, [esi+0x04]
        Push(c, c.eax);  // 005973F0 push eax
        c.ecx = c.esi + 0x1u;  // 005973F1 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005973F4 push ecx
        c.ecx = c.edi;  // 005973F5 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x005973FC);  // 005973F7 call 0x0045C2E0
    }
    c.edx = R32(c.edi);  // 005973FC mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 005973FE lea ecx, [edx+esi*4]
    Push(c, 0x8073D8u);  // 00597401 push 0x8073D8
    CallAt(c, 0x0011DD20, 0x0059740B);  // 00597406 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 0059740B mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597410 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 00597416 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 0059741F jb 0x00597430
        c.ecx = c.esi + 0x4u;  // 00597421 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00597424 push ecx
        c.edx = c.esi + 0x1u;  // 00597425 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00597428 push edx
        c.ecx = c.edi;  // 00597429 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597430);  // 0059742B call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 00597430 mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 00597432 lea ecx, [eax+esi*4]
    Push(c, 0x8073C4u);  // 00597435 push 0x8073C4
    CallAt(c, 0x0011DD20, 0x0059743F);  // 0059743A call 0x0011DD20
    c.eax = R32(0x921E54u);  // 0059743F mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597444 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 0059744A lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597453 jb 0x00597464
        c.edx = c.esi + 0x4u;  // 00597455 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00597458 push edx
        c.eax = c.esi + 0x1u;  // 00597459 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0059745C push eax
        c.ecx = c.edi;  // 0059745D mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597464);  // 0059745F call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 00597464 mov ecx, [edi]
    c.ecx = c.ecx + c.esi * 4;  // 00597466 lea ecx, [ecx+esi*4]
    Push(c, 0x8073B0u);  // 00597469 push 0x8073B0
    CallAt(c, 0x0011DD20, 0x00597473);  // 0059746E call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597473 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597478 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 0059747E lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597487 jb 0x00597498
        c.eax = c.esi + 0x4u;  // 00597489 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0059748C push eax
        c.ecx = c.esi + 0x1u;  // 0059748D lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00597490 push ecx
        c.ecx = c.edi;  // 00597491 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597498);  // 00597493 call 0x0045C2E0
    }
    c.edx = R32(c.edi);  // 00597498 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 0059749A lea ecx, [edx+esi*4]
    Push(c, 0x80739Cu);  // 0059749D push 0x80739C
    CallAt(c, 0x0011DD20, 0x005974A7);  // 005974A2 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 005974A7 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 005974AC mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 005974B2 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 005974BB jb 0x005974CC
        c.ecx = c.esi + 0x4u;  // 005974BD lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005974C0 push ecx
        c.edx = c.esi + 0x1u;  // 005974C1 lea edx, [esi+0x01]
        Push(c, c.edx);  // 005974C4 push edx
        c.ecx = c.edi;  // 005974C5 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x005974CC);  // 005974C7 call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 005974CC mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 005974CE lea ecx, [eax+esi*4]
    Push(c, 0x807388u);  // 005974D1 push 0x807388
    CallAt(c, 0x0011DD20, 0x005974DB);  // 005974D6 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 005974DB mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 005974E0 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 005974E6 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 005974EF jb 0x00597500
        c.edx = c.esi + 0x4u;  // 005974F1 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005974F4 push edx
        c.eax = c.esi + 0x1u;  // 005974F5 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005974F8 push eax
        c.ecx = c.edi;  // 005974F9 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597500);  // 005974FB call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 00597500 mov ecx, [edi]
    c.ecx = c.ecx + c.esi * 4;  // 00597502 lea ecx, [ecx+esi*4]
    Push(c, 0x807370u);  // 00597505 push 0x807370
    CallAt(c, 0x0011DD20, 0x0059750F);  // 0059750A call 0x0011DD20
    c.eax = R32(0x921E54u);  // 0059750F mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597514 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 0059751A lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597523 jb 0x00597534
        c.eax = c.esi + 0x4u;  // 00597525 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00597528 push eax
        c.ecx = c.esi + 0x1u;  // 00597529 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0059752C push ecx
        c.ecx = c.edi;  // 0059752D mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597534);  // 0059752F call 0x0045C2E0
    }
    c.edx = R32(c.edi);  // 00597534 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 00597536 lea ecx, [edx+esi*4]
    Push(c, 0x807358u);  // 00597539 push 0x807358
    CallAt(c, 0x0011DD20, 0x00597543);  // 0059753E call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597543 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597548 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 0059754E lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597557 jb 0x00597568
        c.ecx = c.esi + 0x4u;  // 00597559 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0059755C push ecx
        c.edx = c.esi + 0x1u;  // 0059755D lea edx, [esi+0x01]
        Push(c, c.edx);  // 00597560 push edx
        c.ecx = c.edi;  // 00597561 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597568);  // 00597563 call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 00597568 mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 0059756A lea ecx, [eax+esi*4]
    Push(c, 0x807344u);  // 0059756D push 0x807344
    CallAt(c, 0x0011DD20, 0x00597577);  // 00597572 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597577 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 0059757C mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 00597582 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 0059758B jb 0x0059759C
        c.edx = c.esi + 0x4u;  // 0059758D lea edx, [esi+0x04]
        Push(c, c.edx);  // 00597590 push edx
        c.eax = c.esi + 0x1u;  // 00597591 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00597594 push eax
        c.ecx = c.edi;  // 00597595 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x0059759C);  // 00597597 call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 0059759C mov ecx, [edi]
    c.ecx = c.ecx + c.esi * 4;  // 0059759E lea ecx, [ecx+esi*4]
    Push(c, 0x807330u);  // 005975A1 push 0x807330
    CallAt(c, 0x0011DD20, 0x005975AB);  // 005975A6 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 005975AB mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 005975B0 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 005975B6 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 005975BF jb 0x005975D0
        c.eax = c.esi + 0x4u;  // 005975C1 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005975C4 push eax
        c.ecx = c.esi + 0x1u;  // 005975C5 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005975C8 push ecx
        c.ecx = c.edi;  // 005975C9 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x005975D0);  // 005975CB call 0x0045C2E0
    }
    c.edx = R32(c.edi);  // 005975D0 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 005975D2 lea ecx, [edx+esi*4]
    Push(c, 0x807318u);  // 005975D5 push 0x807318
    CallAt(c, 0x0011DD20, 0x005975DF);  // 005975DA call 0x0011DD20
    c.eax = R32(0x921E54u);  // 005975DF mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 005975E4 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 005975EA lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 005975F3 jb 0x00597604
        c.ecx = c.esi + 0x4u;  // 005975F5 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005975F8 push ecx
        c.edx = c.esi + 0x1u;  // 005975F9 lea edx, [esi+0x01]
        Push(c, c.edx);  // 005975FC push edx
        c.ecx = c.edi;  // 005975FD mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597604);  // 005975FF call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 00597604 mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 00597606 lea ecx, [eax+esi*4]
    Push(c, 0x807300u);  // 00597609 push 0x807300
    CallAt(c, 0x0011DD20, 0x00597613);  // 0059760E call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597613 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597618 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 0059761E lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597627 jb 0x00597638
        c.edx = c.esi + 0x4u;  // 00597629 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0059762C push edx
        c.eax = c.esi + 0x1u;  // 0059762D lea eax, [esi+0x01]
        Push(c, c.eax);  // 00597630 push eax
        c.ecx = c.edi;  // 00597631 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597638);  // 00597633 call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 00597638 mov ecx, [edi]
    c.ecx = c.ecx + c.esi * 4;  // 0059763A lea ecx, [ecx+esi*4]
    Push(c, 0x8072ECu);  // 0059763D push 0x8072EC
    CallAt(c, 0x0011DD20, 0x00597647);  // 00597642 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597647 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 0059764C mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 00597652 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 0059765B jb 0x0059766C
        c.eax = c.esi + 0x4u;  // 0059765D lea eax, [esi+0x04]
        Push(c, c.eax);  // 00597660 push eax
        c.ecx = c.esi + 0x1u;  // 00597661 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00597664 push ecx
        c.ecx = c.edi;  // 00597665 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x0059766C);  // 00597667 call 0x0045C2E0
    }
    c.edx = R32(c.edi);  // 0059766C mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 0059766E lea ecx, [edx+esi*4]
    Push(c, 0x8072D8u);  // 00597671 push 0x8072D8
    CallAt(c, 0x0011DD20, 0x0059767B);  // 00597676 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 0059767B mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597680 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 00597686 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 0059768F jb 0x005976A0
        c.ecx = c.esi + 0x4u;  // 00597691 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00597694 push ecx
        c.edx = c.esi + 0x1u;  // 00597695 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00597698 push edx
        c.ecx = c.edi;  // 00597699 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x005976A0);  // 0059769B call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 005976A0 mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 005976A2 lea ecx, [eax+esi*4]
    Push(c, 0x8072C0u);  // 005976A5 push 0x8072C0
    CallAt(c, 0x0011DD20, 0x005976AF);  // 005976AA call 0x0011DD20
    c.eax = R32(0x921E54u);  // 005976AF mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 005976B4 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 005976BA lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 005976C3 jb 0x005976D4
        c.edx = c.esi + 0x4u;  // 005976C5 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005976C8 push edx
        c.eax = c.esi + 0x1u;  // 005976C9 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005976CC push eax
        c.ecx = c.edi;  // 005976CD mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x005976D4);  // 005976CF call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 005976D4 mov ecx, [edi]
    c.ecx = c.ecx + c.esi * 4;  // 005976D6 lea ecx, [ecx+esi*4]
    Push(c, 0x8072A8u);  // 005976D9 push 0x8072A8
    CallAt(c, 0x0011DD20, 0x005976E3);  // 005976DE call 0x0011DD20
    c.eax = R32(0x921E54u);  // 005976E3 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 005976E8 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 005976EE lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 005976F7 jb 0x00597708
        c.eax = c.esi + 0x4u;  // 005976F9 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005976FC push eax
        c.ecx = c.esi + 0x1u;  // 005976FD lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00597700 push ecx
        c.ecx = c.edi;  // 00597701 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597708);  // 00597703 call 0x0045C2E0
    }
    c.edx = R32(c.edi);  // 00597708 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 0059770A lea ecx, [edx+esi*4]
    Push(c, 0x807294u);  // 0059770D push 0x807294
    CallAt(c, 0x0011DD20, 0x00597717);  // 00597712 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597717 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 0059771C mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 00597722 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 0059772B jb 0x0059773C
        c.ecx = c.esi + 0x4u;  // 0059772D lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00597730 push ecx
        c.edx = c.esi + 0x1u;  // 00597731 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00597734 push edx
        c.ecx = c.edi;  // 00597735 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x0059773C);  // 00597737 call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 0059773C mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 0059773E lea ecx, [eax+esi*4]
    Push(c, 0x8072D8u);  // 00597741 push 0x8072D8
    CallAt(c, 0x0011DD20, 0x0059774B);  // 00597746 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 0059774B mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597750 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 00597756 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 0059775F jb 0x00597770
        c.edx = c.esi + 0x4u;  // 00597761 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00597764 push edx
        c.eax = c.esi + 0x1u;  // 00597765 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00597768 push eax
        c.ecx = c.edi;  // 00597769 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597770);  // 0059776B call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 00597770 mov ecx, [edi]
    c.ecx = c.ecx + c.esi * 4;  // 00597772 lea ecx, [ecx+esi*4]
    Push(c, 0x8072C0u);  // 00597775 push 0x8072C0
    CallAt(c, 0x0011DD20, 0x0059777F);  // 0059777A call 0x0011DD20
    c.eax = R32(0x921E54u);  // 0059777F mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597784 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 0059778A lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597793 jb 0x005977A4
        c.eax = c.esi + 0x4u;  // 00597795 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00597798 push eax
        c.ecx = c.esi + 0x1u;  // 00597799 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0059779C push ecx
        c.ecx = c.edi;  // 0059779D mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x005977A4);  // 0059779F call 0x0045C2E0
    }
    c.edx = R32(c.edi);  // 005977A4 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 005977A6 lea ecx, [edx+esi*4]
    Push(c, 0x8072A8u);  // 005977A9 push 0x8072A8
    CallAt(c, 0x0011DD20, 0x005977B3);  // 005977AE call 0x0011DD20
    c.eax = R32(0x921E54u);  // 005977B3 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 005977B8 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 005977BE lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 005977C7 jb 0x005977D8
        c.ecx = c.esi + 0x4u;  // 005977C9 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005977CC push ecx
        c.edx = c.esi + 0x1u;  // 005977CD lea edx, [esi+0x01]
        Push(c, c.edx);  // 005977D0 push edx
        c.ecx = c.edi;  // 005977D1 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x005977D8);  // 005977D3 call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 005977D8 mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 005977DA lea ecx, [eax+esi*4]
    Push(c, 0x807294u);  // 005977DD push 0x807294
    CallAt(c, 0x0011DD20, 0x005977E7);  // 005977E2 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 005977E7 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 005977EC mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 005977F2 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 005977FB jb 0x0059780C
        c.edx = c.esi + 0x4u;  // 005977FD lea edx, [esi+0x04]
        Push(c, c.edx);  // 00597800 push edx
        c.eax = c.esi + 0x1u;  // 00597801 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00597804 push eax
        c.ecx = c.edi;  // 00597805 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x0059780C);  // 00597807 call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 0059780C mov ecx, [edi]
    c.ecx = c.ecx + c.esi * 4;  // 0059780E lea ecx, [ecx+esi*4]
    Push(c, 0x8072D8u);  // 00597811 push 0x8072D8
    CallAt(c, 0x0011DD20, 0x0059781B);  // 00597816 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 0059781B mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597820 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 00597826 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 0059782F jb 0x00597840
        c.eax = c.esi + 0x4u;  // 00597831 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00597834 push eax
        c.ecx = c.esi + 0x1u;  // 00597835 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00597838 push ecx
        c.ecx = c.edi;  // 00597839 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597840);  // 0059783B call 0x0045C2E0
    }
    c.edx = R32(c.edi);  // 00597840 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 00597842 lea ecx, [edx+esi*4]
    Push(c, 0x8072C0u);  // 00597845 push 0x8072C0
    CallAt(c, 0x0011DD20, 0x0059784F);  // 0059784A call 0x0011DD20
    c.eax = R32(0x921E54u);  // 0059784F mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597854 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 0059785A lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597863 jb 0x00597874
        c.ecx = c.esi + 0x4u;  // 00597865 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00597868 push ecx
        c.edx = c.esi + 0x1u;  // 00597869 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0059786C push edx
        c.ecx = c.edi;  // 0059786D mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597874);  // 0059786F call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 00597874 mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 00597876 lea ecx, [eax+esi*4]
    Push(c, 0x8072A8u);  // 00597879 push 0x8072A8
    CallAt(c, 0x0011DD20, 0x00597883);  // 0059787E call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597883 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597888 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 0059788E lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597897 jb 0x005978A8
        c.edx = c.esi + 0x4u;  // 00597899 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0059789C push edx
        c.eax = c.esi + 0x1u;  // 0059789D lea eax, [esi+0x01]
        Push(c, c.eax);  // 005978A0 push eax
        c.ecx = c.edi;  // 005978A1 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x005978A8);  // 005978A3 call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 005978A8 mov ecx, [edi]
    c.ecx = c.ecx + c.esi * 4;  // 005978AA lea ecx, [ecx+esi*4]
    Push(c, 0x807294u);  // 005978AD push 0x807294
    CallAt(c, 0x0011DD20, 0x005978B7);  // 005978B2 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 005978B7 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 005978BC mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 005978C2 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 005978CB jb 0x005978DC
        c.eax = c.esi + 0x4u;  // 005978CD lea eax, [esi+0x04]
        Push(c, c.eax);  // 005978D0 push eax
        c.ecx = c.esi + 0x1u;  // 005978D1 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005978D4 push ecx
        c.ecx = c.edi;  // 005978D5 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x005978DC);  // 005978D7 call 0x0045C2E0
    }
    c.edx = R32(c.edi);  // 005978DC mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 005978DE lea ecx, [edx+esi*4]
    Push(c, 0x807280u);  // 005978E1 push 0x807280
    CallAt(c, 0x0011DD20, 0x005978EB);  // 005978E6 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 005978EB mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 005978F0 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 005978F6 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 005978FF jb 0x00597910
        c.ecx = c.esi + 0x4u;  // 00597901 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00597904 push ecx
        c.edx = c.esi + 0x1u;  // 00597905 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00597908 push edx
        c.ecx = c.edi;  // 00597909 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597910);  // 0059790B call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 00597910 mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 00597912 lea ecx, [eax+esi*4]
    Push(c, 0x80726Cu);  // 00597915 push 0x80726C
    CallAt(c, 0x0011DD20, 0x0059791F);  // 0059791A call 0x0011DD20
    c.eax = R32(0x921E54u);  // 0059791F mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597924 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 0059792A lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597933 jb 0x00597944
        c.edx = c.esi + 0x4u;  // 00597935 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00597938 push edx
        c.eax = c.esi + 0x1u;  // 00597939 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0059793C push eax
        c.ecx = c.edi;  // 0059793D mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597944);  // 0059793F call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 00597944 mov ecx, [edi]
    c.ecx = c.ecx + c.esi * 4;  // 00597946 lea ecx, [ecx+esi*4]
    Push(c, 0x807258u);  // 00597949 push 0x807258
    CallAt(c, 0x0011DD20, 0x00597953);  // 0059794E call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597953 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597958 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 0059795E lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597967 jb 0x00597978
        c.eax = c.esi + 0x4u;  // 00597969 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0059796C push eax
        c.ecx = c.esi + 0x1u;  // 0059796D lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00597970 push ecx
        c.ecx = c.edi;  // 00597971 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597978);  // 00597973 call 0x0045C2E0
    }
    c.edx = R32(c.edi);  // 00597978 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 0059797A lea ecx, [edx+esi*4]
    Push(c, 0x807244u);  // 0059797D push 0x807244
    CallAt(c, 0x0011DD20, 0x00597987);  // 00597982 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597987 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 0059798C mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 00597992 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 0059799B jb 0x005979AC
        c.ecx = c.esi + 0x4u;  // 0059799D lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005979A0 push ecx
        c.edx = c.esi + 0x1u;  // 005979A1 lea edx, [esi+0x01]
        Push(c, c.edx);  // 005979A4 push edx
        c.ecx = c.edi;  // 005979A5 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x005979AC);  // 005979A7 call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 005979AC mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 005979AE lea ecx, [eax+esi*4]
    Push(c, 0x807230u);  // 005979B1 push 0x807230
    CallAt(c, 0x0011DD20, 0x005979BB);  // 005979B6 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 005979BB mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 005979C0 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 005979C6 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 005979CF jb 0x005979E0
        c.edx = c.esi + 0x4u;  // 005979D1 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005979D4 push edx
        c.eax = c.esi + 0x1u;  // 005979D5 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005979D8 push eax
        c.ecx = c.edi;  // 005979D9 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x005979E0);  // 005979DB call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 005979E0 mov ecx, [edi]
    c.ecx = c.ecx + c.esi * 4;  // 005979E2 lea ecx, [ecx+esi*4]
    Push(c, 0x807218u);  // 005979E5 push 0x807218
    CallAt(c, 0x0011DD20, 0x005979EF);  // 005979EA call 0x0011DD20
    c.eax = R32(0x921E54u);  // 005979EF mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 005979F4 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 005979FA lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597A03 jb 0x00597A14
        c.eax = c.esi + 0x4u;  // 00597A05 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00597A08 push eax
        c.ecx = c.esi + 0x1u;  // 00597A09 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00597A0C push ecx
        c.ecx = c.edi;  // 00597A0D mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597A14);  // 00597A0F call 0x0045C2E0
    }
    c.edx = R32(c.edi);  // 00597A14 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 00597A16 lea ecx, [edx+esi*4]
    Push(c, 0x807200u);  // 00597A19 push 0x807200
    CallAt(c, 0x0011DD20, 0x00597A23);  // 00597A1E call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597A23 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597A28 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 00597A2E lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597A37 jb 0x00597A48
        c.ecx = c.esi + 0x4u;  // 00597A39 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00597A3C push ecx
        c.edx = c.esi + 0x1u;  // 00597A3D lea edx, [esi+0x01]
        Push(c, c.edx);  // 00597A40 push edx
        c.ecx = c.edi;  // 00597A41 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597A48);  // 00597A43 call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 00597A48 mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 00597A4A lea ecx, [eax+esi*4]
    Push(c, 0x8071ECu);  // 00597A4D push 0x8071EC
    CallAt(c, 0x0011DD20, 0x00597A57);  // 00597A52 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597A57 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597A5C mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 00597A62 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597A6B jb 0x00597A7C
        c.edx = c.esi + 0x4u;  // 00597A6D lea edx, [esi+0x04]
        Push(c, c.edx);  // 00597A70 push edx
        c.eax = c.esi + 0x1u;  // 00597A71 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00597A74 push eax
        c.ecx = c.edi;  // 00597A75 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597A7C);  // 00597A77 call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 00597A7C mov ecx, [edi]
    c.ecx = c.ecx + c.esi * 4;  // 00597A7E lea ecx, [ecx+esi*4]
    Push(c, 0x8071D8u);  // 00597A81 push 0x8071D8
    CallAt(c, 0x0011DD20, 0x00597A8B);  // 00597A86 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597A8B mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597A90 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 00597A96 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597A9F jb 0x00597AB0
        c.eax = c.esi + 0x4u;  // 00597AA1 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00597AA4 push eax
        c.ecx = c.esi + 0x1u;  // 00597AA5 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00597AA8 push ecx
        c.ecx = c.edi;  // 00597AA9 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597AB0);  // 00597AAB call 0x0045C2E0
    }
    c.edx = R32(c.edi);  // 00597AB0 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 00597AB2 lea ecx, [edx+esi*4]
    Push(c, 0x8071C0u);  // 00597AB5 push 0x8071C0
    CallAt(c, 0x0011DD20, 0x00597ABF);  // 00597ABA call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597ABF mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597AC4 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 00597ACA lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597AD3 jb 0x00597AE4
        c.ecx = c.esi + 0x4u;  // 00597AD5 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00597AD8 push ecx
        c.edx = c.esi + 0x1u;  // 00597AD9 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00597ADC push edx
        c.ecx = c.edi;  // 00597ADD mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597AE4);  // 00597ADF call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 00597AE4 mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 00597AE6 lea ecx, [eax+esi*4]
    Push(c, 0x8071A8u);  // 00597AE9 push 0x8071A8
    CallAt(c, 0x0011DD20, 0x00597AF3);  // 00597AEE call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597AF3 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597AF8 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 00597AFE lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597B07 jb 0x00597B18
        c.edx = c.esi + 0x4u;  // 00597B09 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00597B0C push edx
        c.eax = c.esi + 0x1u;  // 00597B0D lea eax, [esi+0x01]
        Push(c, c.eax);  // 00597B10 push eax
        c.ecx = c.edi;  // 00597B11 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597B18);  // 00597B13 call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 00597B18 mov ecx, [edi]
    c.ecx = c.ecx + c.esi * 4;  // 00597B1A lea ecx, [ecx+esi*4]
    Push(c, 0x807194u);  // 00597B1D push 0x807194
    CallAt(c, 0x0011DD20, 0x00597B27);  // 00597B22 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597B27 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597B2C mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 00597B32 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597B3B jb 0x00597B4C
        c.eax = c.esi + 0x4u;  // 00597B3D lea eax, [esi+0x04]
        Push(c, c.eax);  // 00597B40 push eax
        c.ecx = c.esi + 0x1u;  // 00597B41 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00597B44 push ecx
        c.ecx = c.edi;  // 00597B45 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597B4C);  // 00597B47 call 0x0045C2E0
    }
    c.edx = R32(c.edi);  // 00597B4C mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 00597B4E lea ecx, [edx+esi*4]
    Push(c, 0x807188u);  // 00597B51 push 0x807188
    CallAt(c, 0x0011DD20, 0x00597B5B);  // 00597B56 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597B5B mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597B60 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 00597B66 lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597B6F jb 0x00597B80
        c.ecx = c.esi + 0x4u;  // 00597B71 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00597B74 push ecx
        c.edx = c.esi + 0x1u;  // 00597B75 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00597B78 push edx
        c.ecx = c.edi;  // 00597B79 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597B80);  // 00597B7B call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 00597B80 mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 00597B82 lea ecx, [eax+esi*4]
    Push(c, 0x807188u);  // 00597B85 push 0x807188
    CallAt(c, 0x0011DD20, 0x00597B8F);  // 00597B8A call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597B8F mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597B94 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 00597B9A lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597BA3 jb 0x00597BB4
        c.edx = c.esi + 0x4u;  // 00597BA5 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00597BA8 push edx
        c.eax = c.esi + 0x1u;  // 00597BA9 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00597BAC push eax
        c.ecx = c.edi;  // 00597BAD mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597BB4);  // 00597BAF call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 00597BB4 mov ecx, [edi]
    c.ecx = c.ecx + c.esi * 4;  // 00597BB6 lea ecx, [ecx+esi*4]
    Push(c, 0x80717Cu);  // 00597BB9 push 0x80717C
    CallAt(c, 0x0011DD20, 0x00597BC3);  // 00597BBE call 0x0011DD20
    c.eax = R32(0x921E54u);  // 00597BC3 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xD30u);  // 00597BC8 mov esi, [eax+0xD30]
    c.edi = c.eax + 0xD28u;  // 00597BCE lea edi, [eax+0xD28]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00597BD7 jb 0x00597BE8
        c.eax = c.esi + 0x4u;  // 00597BD9 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00597BDC push eax
        c.ecx = c.esi + 0x1u;  // 00597BDD lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00597BE0 push ecx
        c.ecx = c.edi;  // 00597BE1 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00597BE8);  // 00597BE3 call 0x0045C2E0
    }
    c.edx = R32(c.edi);  // 00597BE8 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 00597BEA lea ecx, [edx+esi*4]
    Push(c, 0x80717Cu);  // 00597BED push 0x80717C
    CallAt(c, 0x0011DD20, 0x00597BF7);  // 00597BF2 call 0x0011DD20
    c.edi = Pop(c);  // 00597BF7 pop edi
    c.esi = Pop(c);  // 00597BF8 pop esi
    c.ebp = Pop(c);  // 00597BF9 pop ebp
    c.ebx = Pop(c);  // 00597BFA pop ebx
    c.esp = c.ebp;  // 00597BFB mov esp, ebp
    c.ebp = Pop(c);  // 00597BFD pop ebp
    return Ret(c);  // 00597BFE ret
}

// BroLvl_liberator_SetupBomberCrew (005A84DA): a piece of BroLvl_liberator_SetupBomberParts (+0x5B6A); the texts tag_dorsalGunner, elliot, Dunne, Roberts, Johnson, Van, Squadron Commander, 'B' Flight Bomber #2, 'B' Flight Bomber #3, Schreibner, 500000, r_zfar, 120, g_speed, bg_viewheight_standing, bombbay_wind; calls DynArray_Resize, ScriptString_FromText, ScriptString_Release, ScrField_deathanim, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_SetText, ScrField_h226a4d8b_LIBEATOR_56B5D0; the script interface's 0x9224FC, 0x922620, 0x92261C, 0x9226F8, 0x9224F4, 0x922928, 0x92216C, 0x922B20, 0x9221A4, 0x92235C, 0x922360, 0x922A08, 0x922A10, 0x9222E4, 0x9222E8, 0x9221C4; a loop
void BroLvl_liberator_SetupBomberCrew(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 005A84DA lea ebx, [ebx]
loc_005A84E0:
    c.edi = R32(0x921E54u);  // 005A84E0 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xD04u);  // 005A84E6 mov eax, [edi+0xD04]
    c.edi = c.edi + 0xCFCu;  // 005A84EC add edi, 0xCFC
    ua = c.esi; ub = c.eax;
    c.ecx = c.esi * 4;  // 005A84F4 lea ecx, [esi*4]
    c.ebx = c.ecx;  // 005A84FB mov ebx, ecx
    if (ua < ub) {  // 005A84FD jnb 0x005A8505
        c.eax = R32(c.edi);  // 005A84FF mov eax, [edi]
        c.eax = c.eax + c.ecx;  // 005A8501 add eax, ecx
        goto loc_005A8518;  // 005A8503 jmp 0x005A8518
    }
    c.eax = c.esi + 0x1u;  // 005A8505 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005A8508 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005A850B push edx
    Push(c, c.eax);  // 005A850C push eax
    c.ecx = c.edi;  // 005A850D mov ecx, edi
    CallAt(c, 0x00015A90, 0x005A8514);  // 005A850F call 0x00015A90
    c.eax = R32(c.edi);  // 005A8514 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 005A8516 add eax, ebx
loc_005A8518:
    c.ecx = R32(0x921E54u);  // 005A8518 mov ecx, [0x00921E54]
    c.ecx = R32(c.ecx + 0xA20u);  // 005A851E mov ecx, [ecx+0xA20]
    c.eax = R32(c.eax);  // 005A8524 mov eax, [eax]
    Push(c, c.ecx);  // 005A8526 push ecx
    Push(c, c.eax);  // 005A8527 push eax
    CallAt(c, R32(0x9224FCu), 0x005A852E);  // 005A8528 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 005A852E add esp, 0x08
    c.esi = c.esi + 1u;  // 005A8531 inc esi
    c.eax = 0u;  // 005A8532 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x6u)) ? 1u : 0u);  // 005A8537 setl al
    if (c.eax != 0) goto loc_005A84E0;  // 005A853C jnz 0x005A84E0
    Push(c, 0x8077A8u);  // 005A853E push 0x8077A8
    c.ecx = c.esp + 0x104u;  // 005A8543 lea ecx, [esp+0x104]
    CallAt(c, 0x0011EB50, 0x005A854F);  // 005A854A call 0x0011EB50
    Push(c, 0x8077A8u);  // 005A854F push 0x8077A8
    c.ecx = c.esp + 0xFCu;  // 005A8554 lea ecx, [esp+0xFC]
    W32(c.esp + 0x55Cu, 0x7Cu);  // 005A855B mov dword ptr [esp+0x55C], 0x7C
    CallAt(c, 0x0011EB50, 0x005A856B);  // 005A8566 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 005A856B movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(0x921E54u);  // 005A8573 mov edx, [0x00921E54]
    W8(c.esp + 0x558u, uint8_t(0x7Du));  // 005A8579 mov byte ptr [esp+0x558], 0x7D
    W32(c.esp + 0x2B8u, c.xmm[0].u[0]);  // 005A8581 movss [esp+0x2B8], xmm0
    W32(c.esp + 0x2BCu, c.xmm[0].u[0]);  // 005A858A movss [esp+0x2BC], xmm0
    W32(c.esp + 0x2C0u, c.xmm[0].u[0]);  // 005A8593 movss [esp+0x2C0], xmm0
    c.eax = R32(c.edx + 0x8ACu);  // 005A859C mov eax, [edx+0x8AC]
    c.ecx = c.esp + 0x100u;  // 005A85A2 lea ecx, [esp+0x100]
    Push(c, c.ecx);  // 005A85A9 push ecx
    c.edx = c.esp + 0x2BCu;  // 005A85AA lea edx, [esp+0x2BC]
    Push(c, c.edx);  // 005A85B1 push edx
    Push(c, c.eax);  // 005A85B2 push eax
    CallAt(c, R32(0x922620u), 0x005A85B9);  // 005A85B3 call [0x00922620]
    c.ecx = R32(c.esp + 0x2C8u);  // 005A85B9 mov ecx, [esp+0x2C8]
    c.eax = R32(c.esp + 0x2C4u);  // 005A85C0 mov eax, [esp+0x2C4]
    c.edx = R32(c.esp + 0x2CCu);  // 005A85C7 mov edx, [esp+0x2CC]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A85CE movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x46Cu, c.ecx);  // 005A85D6 mov [esp+0x46C], ecx
    W32(c.esp + 0x468u, c.eax);  // 005A85DD mov [esp+0x468], eax
    c.eax = R32(0x921E54u);  // 005A85E4 mov eax, [0x00921E54]
    W32(c.esp + 0x470u, c.edx);  // 005A85E9 mov [esp+0x470], edx
    c.ecx = c.esp + 0x104u;  // 005A85F0 lea ecx, [esp+0x104]
    Push(c, c.ecx);  // 005A85F7 push ecx
    c.edx = c.esp + 0x28Cu;  // 005A85F8 lea edx, [esp+0x28C]
    W32(c.esp + 0x28Cu, c.xmm[0].u[0]);  // 005A85FF movss [esp+0x28C], xmm0
    W32(c.esp + 0x290u, c.xmm[0].u[0]);  // 005A8608 movss [esp+0x290], xmm0
    W32(c.esp + 0x294u, c.xmm[0].u[0]);  // 005A8611 movss [esp+0x294], xmm0
    c.eax = R32(c.eax + 0x8ACu);  // 005A861A mov eax, [eax+0x8AC]
    Push(c, c.edx);  // 005A8620 push edx
    Push(c, c.eax);  // 005A8621 push eax
    CallAt(c, R32(0x92261Cu), 0x005A8628);  // 005A8622 call [0x0092261C]
    c.eax = R32(c.esp + 0x294u);  // 005A8628 mov eax, [esp+0x294]
    c.esi = R32(0x921E54u);  // 005A862F mov esi, [0x00921E54]
    c.ecx = R32(c.esp + 0x298u);  // 005A8635 mov ecx, [esp+0x298]
    c.edx = R32(c.esp + 0x29Cu);  // 005A863C mov edx, [esp+0x29C]
    c.esi = c.esi + 0xCFCu;  // 005A8643 add esi, 0xCFC
    W32(c.esp + 0x48Cu, c.eax);  // 005A8649 mov [esp+0x48C], eax
    W32(c.esp + 0x490u, c.ecx);  // 005A8650 mov [esp+0x490], ecx
    W32(c.esp + 0x494u, c.edx);  // 005A8657 mov [esp+0x494], edx
    c.eax = R32(c.esi + 0x8u);  // 005A865E mov eax, [esi+0x08]
    c.ebp = 0x4u;  // 005A8661 mov ebp, 0x04
    c.esp = c.esp + 0x18u;  // 005A8666 add esp, 0x18
    ua = c.eax; ub = c.ebp;
    c.ebx = 0x5u;  // 005A866B mov ebx, 0x05
    if (ua <= ub) {  // 005A8670 jnbe 0x005A867C
        Push(c, 0x8u);  // 005A8672 push 0x08
        Push(c, c.ebx);  // 005A8674 push ebx
        c.ecx = c.esi;  // 005A8675 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A867C);  // 005A8677 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A867C mov eax, [esi]
    Push(c, 0x1u);  // 005A867E push 0x01
    c.ecx = c.esp + 0x460u;  // 005A8680 lea ecx, [esp+0x460]
    Push(c, c.ecx);  // 005A8687 push ecx
    c.eax = c.eax + 0x10u;  // 005A8688 add eax, 0x10
    c.eax = R32(c.eax);  // 005A868B mov eax, [eax]
    c.edx = c.esp + 0x47Cu;  // 005A868D lea edx, [esp+0x47C]
    Push(c, c.edx);  // 005A8694 push edx
    Push(c, c.eax);  // 005A8695 push eax
    CallAt(c, R32(0x9226F8u), 0x005A869C);  // 005A8696 call [0x009226F8]
    c.esp = c.esp + 0x10u;  // 005A869C add esp, 0x10
    c.ecx = c.esp + 0xF8u;  // 005A869F lea ecx, [esp+0xF8]
    W8(c.esp + 0x558u, uint8_t(0x7Cu));  // 005A86A6 mov byte ptr [esp+0x558], 0x7C
    CallAt(c, 0x0011D640, 0x005A86B3);  // 005A86AE call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 005A86B3 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x100u;  // 005A86B6 lea ecx, [esp+0x100]
    W32(c.esp + 0x558u, c.edi);  // 005A86BD mov [esp+0x558], edi
    CallAt(c, 0x0011D640, 0x005A86C9);  // 005A86C4 call 0x0011D640
    Push(c, 0x8077A8u);  // 005A86C9 push 0x8077A8
    c.ecx = c.esp + 0x10Cu;  // 005A86CE lea ecx, [esp+0x10C]
    CallAt(c, 0x0011EB50, 0x005A86DA);  // 005A86D5 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005A86DA xorps xmm0, xmm0
    c.esi = R32(0x921E54u);  // 005A86DD mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A86E3 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x7Eu);  // 005A86E9 mov dword ptr [esp+0x558], 0x7E
    W32(c.esp + 0x48Cu, c.xmm[0].u[0]);  // 005A86F4 movss [esp+0x48C], xmm0
    W32(c.esp + 0x490u, c.xmm[0].u[0]);  // 005A86FD movss [esp+0x490], xmm0
    W32(c.esp + 0x494u, c.xmm[0].u[0]);  // 005A8706 movss [esp+0x494], xmm0
    W32(c.esp + 0x3FCu, c.xmm[0].u[0]);  // 005A870F movss [esp+0x3FC], xmm0
    W32(c.esp + 0x400u, c.xmm[0].u[0]);  // 005A8718 movss [esp+0x400], xmm0
    W32(c.esp + 0x404u, c.xmm[0].u[0]);  // 005A8721 movss [esp+0x404], xmm0
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 005A872D jnbe 0x005A8739
        Push(c, 0x8u);  // 005A872F push 0x08
        Push(c, c.ebx);  // 005A8731 push ebx
        c.ecx = c.esi;  // 005A8732 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8739);  // 005A8734 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8739 mov eax, [esi]
    c.ecx = R32(0x921E54u);  // 005A873B mov ecx, [0x00921E54]
    c.ecx = R32(c.ecx + 0x8ACu);  // 005A8741 mov ecx, [ecx+0x8AC]
    Push(c, 0x1u);  // 005A8747 push 0x01
    c.edx = c.esp + 0x490u;  // 005A8749 lea edx, [esp+0x490]
    Push(c, c.edx);  // 005A8750 push edx
    c.edx = c.esp + 0x404u;  // 005A8751 lea edx, [esp+0x404]
    Push(c, c.edx);  // 005A8758 push edx
    c.edx = c.esp + 0x114u;  // 005A8759 lea edx, [esp+0x114]
    Push(c, c.edx);  // 005A8760 push edx
    c.eax = c.eax + 0x10u;  // 005A8761 add eax, 0x10
    c.eax = R32(c.eax);  // 005A8764 mov eax, [eax]
    Push(c, c.ecx);  // 005A8766 push ecx
    Push(c, c.eax);  // 005A8767 push eax
    CallAt(c, R32(0x9224F4u), 0x005A876E);  // 005A8768 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005A876E add esp, 0x18
    c.ecx = c.esp + 0x108u;  // 005A8771 lea ecx, [esp+0x108]
    W32(c.esp + 0x558u, c.edi);  // 005A8778 mov [esp+0x558], edi
    CallAt(c, 0x0011D640, 0x005A8784);  // 005A877F call 0x0011D640
    c.esi = R32(0x921E54u);  // 005A8784 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A878A mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8790 add esi, 0xCFC
    c.edi = 0x2u;  // 005A8796 mov edi, 0x02
    if (c.eax <= c.edi) {  // 005A879D jnbe 0x005A87AA
        Push(c, 0x6u);  // 005A879F push 0x06
        Push(c, 0x3u);  // 005A87A1 push 0x03
        c.ecx = c.esi;  // 005A87A3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A87AA);  // 005A87A5 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A87AA mov esi, [esi]
    Push(c, c.ecx);  // 005A87AC push ecx
    c.esi = c.esi + 0x8u;  // 005A87AD add esi, 0x08
    W32(c.esp + 0x14u, c.esp);  // 005A87B0 mov [esp+0x14], esp
    c.ecx = R32(c.esi);  // 005A87B4 mov ecx, [esi]
    c.eax = c.esp;  // 005A87B6 mov eax, esp
    W32(c.eax, c.ecx);  // 005A87B8 mov [eax], ecx
    CallAt(c, 0x001A3ED0, 0x005A87BF);  // 005A87BA call 0x001A3ED0
    c.edx = R32(0x8C9188u);  // 005A87BF mov edx, [0x008C9188]
    W32(c.eax, c.edx);  // 005A87C5 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A87C7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A87CD mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A87D3 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 005A87D9 add esp, 0x04
    if (c.eax <= c.ebx) {  // 005A87DE jnbe 0x005A87EB
        Push(c, 0x9u);  // 005A87E0 push 0x09
        Push(c, 0x6u);  // 005A87E2 push 0x06
        c.ecx = c.esi;  // 005A87E4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A87EB);  // 005A87E6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A87EB mov eax, [esi]
    Push(c, c.ecx);  // 005A87ED push ecx
    c.eax = c.eax + 0x14u;  // 005A87EE add eax, 0x14
    W32(c.esp + 0x14u, c.esp);  // 005A87F1 mov [esp+0x14], esp
    c.eax = R32(c.eax);  // 005A87F5 mov eax, [eax]
    c.ecx = c.esp;  // 005A87F7 mov ecx, esp
    W32(c.ecx, c.eax);  // 005A87F9 mov [ecx], eax
    CallAt(c, 0x001A3ED0, 0x005A8800);  // 005A87FB call 0x001A3ED0
    c.ecx = R32(0x8C9194u);  // 005A8800 mov ecx, [0x008C9194]
    W32(c.eax, c.ecx);  // 005A8806 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A8808 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A880E mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8814 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 005A881A add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 005A881F jnbe 0x005A882B
        Push(c, c.ebp);  // 005A8821 push ebp
        Push(c, 0x1u);  // 005A8822 push 0x01
        c.ecx = c.esi;  // 005A8824 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A882B);  // 005A8826 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A882B mov esi, [esi]
    c.edx = R32(c.esi);  // 005A882D mov edx, [esi]
    Push(c, 0xCu);  // 005A882F push 0x0C
    W32(c.esp + 0x114u, c.edx);  // 005A8831 mov [esp+0x114], edx
    CallAt(c, R32(0x922928u), 0x005A883E);  // 005A8838 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A883E add esp, 0x04
    if (c.eax != 0) {  // 005A8843 jz 0x005A8864
        W32(c.eax, 0x7F48D4u);  // 005A8845 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A884B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5673C0u);  // 005A8851 mov dword ptr [eax+0x04], 0x5673C0
        c.ecx = R32(c.esp + 0x110u);  // 005A8858 mov ecx, [esp+0x110]
        W32(c.eax + 0x8u, c.ecx);  // 005A885F mov [eax+0x08], ecx
        goto loc_005A8866;  // 005A8862 jmp 0x005A8866
    }
    c.eax = 0u;  // 005A8864 xor eax, eax
loc_005A8866:
    c.edx = R32(c.esp + 0x110u);  // 005A8866 mov edx, [esp+0x110]
    Push(c, 0x0u);  // 005A886D push 0x00
    Push(c, c.eax);  // 005A886F push eax
    Push(c, c.edx);  // 005A8870 push edx
    Push(c, 0x0u);  // 005A8871 push 0x00
    Push(c, 0x0u);  // 005A8873 push 0x00
    Push(c, 0x0u);  // 005A8875 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A887D);  // 005A8877 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A887D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8883 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8889 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A888F add esp, 0x18
    if (c.eax <= 0x1u) {  // 005A8895 jnbe 0x005A88A0
        Push(c, c.ebx);  // 005A8897 push ebx
        Push(c, c.edi);  // 005A8898 push edi
        c.ecx = c.esi;  // 005A8899 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A88A0);  // 005A889B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A88A0 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 005A88A2 add eax, ebp
    c.eax = R32(c.eax);  // 005A88A4 mov eax, [eax]
    Push(c, 0xCu);  // 005A88A6 push 0x0C
    W32(c.esp + 0x11Cu, c.eax);  // 005A88A8 mov [esp+0x11C], eax
    CallAt(c, R32(0x922928u), 0x005A88B5);  // 005A88AF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A88B5 add esp, 0x04
    if (c.eax != 0) {  // 005A88BA jz 0x005A88DB
        W32(c.eax, 0x7F48D4u);  // 005A88BC mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A88C2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56A370u);  // 005A88C8 mov dword ptr [eax+0x04], 0x56A370
        c.ecx = R32(c.esp + 0x118u);  // 005A88CF mov ecx, [esp+0x118]
        W32(c.eax + 0x8u, c.ecx);  // 005A88D6 mov [eax+0x08], ecx
        goto loc_005A88DD;  // 005A88D9 jmp 0x005A88DD
    }
    c.eax = 0u;  // 005A88DB xor eax, eax
loc_005A88DD:
    c.edx = R32(c.esp + 0x118u);  // 005A88DD mov edx, [esp+0x118]
    Push(c, 0x0u);  // 005A88E4 push 0x00
    Push(c, c.eax);  // 005A88E6 push eax
    Push(c, c.edx);  // 005A88E7 push edx
    Push(c, 0x0u);  // 005A88E8 push 0x00
    Push(c, 0x0u);  // 005A88EA push 0x00
    Push(c, 0x0u);  // 005A88EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A88F4);  // 005A88EE call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A88F4 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A88FA mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8900 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A8906 add esp, 0x18
    if (c.eax <= c.edi) {  // 005A890B jnbe 0x005A8918
        Push(c, 0x6u);  // 005A890D push 0x06
        Push(c, 0x3u);  // 005A890F push 0x03
        c.ecx = c.esi;  // 005A8911 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8918);  // 005A8913 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8918 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005A891A add eax, 0x08
    c.eax = R32(c.eax);  // 005A891D mov eax, [eax]
    Push(c, 0xCu);  // 005A891F push 0x0C
    W32(c.esp + 0x124u, c.eax);  // 005A8921 mov [esp+0x124], eax
    CallAt(c, R32(0x922928u), 0x005A892E);  // 005A8928 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A892E add esp, 0x04
    if (c.eax != 0) {  // 005A8933 jz 0x005A8954
        W32(c.eax, 0x7F48D4u);  // 005A8935 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A893B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57E9D0u);  // 005A8941 mov dword ptr [eax+0x04], 0x57E9D0
        c.ecx = R32(c.esp + 0x120u);  // 005A8948 mov ecx, [esp+0x120]
        W32(c.eax + 0x8u, c.ecx);  // 005A894F mov [eax+0x08], ecx
        goto loc_005A8956;  // 005A8952 jmp 0x005A8956
    }
    c.eax = 0u;  // 005A8954 xor eax, eax
loc_005A8956:
    c.edx = R32(c.esp + 0x120u);  // 005A8956 mov edx, [esp+0x120]
    Push(c, 0x0u);  // 005A895D push 0x00
    Push(c, c.eax);  // 005A895F push eax
    Push(c, c.edx);  // 005A8960 push edx
    Push(c, 0x0u);  // 005A8961 push 0x00
    Push(c, 0x0u);  // 005A8963 push 0x00
    Push(c, 0x0u);  // 005A8965 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A896D);  // 005A8967 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A896D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8973 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8979 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A897F add esp, 0x18
    if (c.eax <= 0x3u) {  // 005A8985 jnbe 0x005A8991
        Push(c, 0x7u);  // 005A8987 push 0x07
        Push(c, c.ebp);  // 005A8989 push ebp
        c.ecx = c.esi;  // 005A898A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8991);  // 005A898C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8991 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005A8993 add eax, 0x0C
    c.eax = R32(c.eax);  // 005A8996 mov eax, [eax]
    Push(c, 0xCu);  // 005A8998 push 0x0C
    W32(c.esp + 0x12Cu, c.eax);  // 005A899A mov [esp+0x12C], eax
    CallAt(c, R32(0x922928u), 0x005A89A7);  // 005A89A1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A89A7 add esp, 0x04
    if (c.eax != 0) {  // 005A89AC jz 0x005A89CD
        W32(c.eax, 0x7F48D4u);  // 005A89AE mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A89B4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56A470u);  // 005A89BA mov dword ptr [eax+0x04], 0x56A470
        c.ecx = R32(c.esp + 0x128u);  // 005A89C1 mov ecx, [esp+0x128]
        W32(c.eax + 0x8u, c.ecx);  // 005A89C8 mov [eax+0x08], ecx
        goto loc_005A89CF;  // 005A89CB jmp 0x005A89CF
    }
    c.eax = 0u;  // 005A89CD xor eax, eax
loc_005A89CF:
    c.edx = R32(c.esp + 0x128u);  // 005A89CF mov edx, [esp+0x128]
    Push(c, 0x0u);  // 005A89D6 push 0x00
    Push(c, c.eax);  // 005A89D8 push eax
    Push(c, c.edx);  // 005A89D9 push edx
    Push(c, 0x0u);  // 005A89DA push 0x00
    Push(c, 0x0u);  // 005A89DC push 0x00
    Push(c, 0x0u);  // 005A89DE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A89E6);  // 005A89E0 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A89E6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A89EC mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A89F2 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A89F8 add esp, 0x18
    if (c.eax <= c.ebp) {  // 005A89FD jnbe 0x005A8A09
        Push(c, 0x8u);  // 005A89FF push 0x08
        Push(c, c.ebx);  // 005A8A01 push ebx
        c.ecx = c.esi;  // 005A8A02 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8A09);  // 005A8A04 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8A09 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005A8A0B add eax, 0x10
    c.eax = R32(c.eax);  // 005A8A0E mov eax, [eax]
    Push(c, 0xCu);  // 005A8A10 push 0x0C
    W32(c.esp + 0x134u, c.eax);  // 005A8A12 mov [esp+0x134], eax
    CallAt(c, R32(0x922928u), 0x005A8A1F);  // 005A8A19 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A8A1F add esp, 0x04
    if (c.eax != 0) {  // 005A8A24 jz 0x005A8A45
        W32(c.eax, 0x7F48D4u);  // 005A8A26 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A8A2C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56A5D0u);  // 005A8A32 mov dword ptr [eax+0x04], 0x56A5D0
        c.ecx = R32(c.esp + 0x130u);  // 005A8A39 mov ecx, [esp+0x130]
        W32(c.eax + 0x8u, c.ecx);  // 005A8A40 mov [eax+0x08], ecx
        goto loc_005A8A47;  // 005A8A43 jmp 0x005A8A47
    }
    c.eax = 0u;  // 005A8A45 xor eax, eax
loc_005A8A47:
    c.edx = R32(c.esp + 0x130u);  // 005A8A47 mov edx, [esp+0x130]
    Push(c, 0x0u);  // 005A8A4E push 0x00
    Push(c, c.eax);  // 005A8A50 push eax
    Push(c, c.edx);  // 005A8A51 push edx
    Push(c, 0x0u);  // 005A8A52 push 0x00
    Push(c, 0x0u);  // 005A8A54 push 0x00
    Push(c, 0x0u);  // 005A8A56 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A8A5E);  // 005A8A58 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A8A5E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8A64 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8A6A add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A8A70 add esp, 0x18
    if (c.eax <= c.ebx) {  // 005A8A75 jnbe 0x005A8A82
        Push(c, 0x9u);  // 005A8A77 push 0x09
        Push(c, 0x6u);  // 005A8A79 push 0x06
        c.ecx = c.esi;  // 005A8A7B mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8A82);  // 005A8A7D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8A82 mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 005A8A84 add eax, 0x14
    c.eax = R32(c.eax);  // 005A8A87 mov eax, [eax]
    Push(c, 0xCu);  // 005A8A89 push 0x0C
    W32(c.esp + 0x13Cu, c.eax);  // 005A8A8B mov [esp+0x13C], eax
    CallAt(c, R32(0x922928u), 0x005A8A98);  // 005A8A92 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A8A98 add esp, 0x04
    if (c.eax != 0) {  // 005A8A9D jz 0x005A8ABE
        W32(c.eax, 0x7F48D4u);  // 005A8A9F mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A8AA5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56A510u);  // 005A8AAB mov dword ptr [eax+0x04], 0x56A510
        c.ecx = R32(c.esp + 0x138u);  // 005A8AB2 mov ecx, [esp+0x138]
        W32(c.eax + 0x8u, c.ecx);  // 005A8AB9 mov [eax+0x08], ecx
        goto loc_005A8AC0;  // 005A8ABC jmp 0x005A8AC0
    }
    c.eax = 0u;  // 005A8ABE xor eax, eax
loc_005A8AC0:
    c.edx = R32(c.esp + 0x138u);  // 005A8AC0 mov edx, [esp+0x138]
    Push(c, 0x0u);  // 005A8AC7 push 0x00
    Push(c, c.eax);  // 005A8AC9 push eax
    Push(c, c.edx);  // 005A8ACA push edx
    Push(c, 0x0u);  // 005A8ACB push 0x00
    Push(c, 0x0u);  // 005A8ACD push 0x00
    Push(c, 0x0u);  // 005A8ACF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A8AD7);  // 005A8AD1 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A8AD7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8ADD mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8AE3 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A8AE9 add esp, 0x18
    if (c.eax <= c.ebx) {  // 005A8AEE jnbe 0x005A8AFB
        Push(c, 0x9u);  // 005A8AF0 push 0x09
        Push(c, 0x6u);  // 005A8AF2 push 0x06
        c.ecx = c.esi;  // 005A8AF4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8AFB);  // 005A8AF6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8AFB mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 005A8AFD add eax, 0x14
    c.eax = R32(c.eax);  // 005A8B00 mov eax, [eax]
    Push(c, 0xCu);  // 005A8B02 push 0x0C
    W32(c.esp + 0x144u, c.eax);  // 005A8B04 mov [esp+0x144], eax
    CallAt(c, R32(0x922928u), 0x005A8B11);  // 005A8B0B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A8B11 add esp, 0x04
    if (c.eax != 0) {  // 005A8B16 jz 0x005A8B37
        W32(c.eax, 0x7F48D4u);  // 005A8B18 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A8B1E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x59D4F0u);  // 005A8B24 mov dword ptr [eax+0x04], 0x59D4F0
        c.ecx = R32(c.esp + 0x140u);  // 005A8B2B mov ecx, [esp+0x140]
        W32(c.eax + 0x8u, c.ecx);  // 005A8B32 mov [eax+0x08], ecx
        goto loc_005A8B39;  // 005A8B35 jmp 0x005A8B39
    }
    c.eax = 0u;  // 005A8B37 xor eax, eax
loc_005A8B39:
    c.edx = R32(c.esp + 0x140u);  // 005A8B39 mov edx, [esp+0x140]
    Push(c, 0x0u);  // 005A8B40 push 0x00
    Push(c, c.eax);  // 005A8B42 push eax
    Push(c, c.edx);  // 005A8B43 push edx
    Push(c, 0x0u);  // 005A8B44 push 0x00
    Push(c, 0x0u);  // 005A8B46 push 0x00
    Push(c, 0x0u);  // 005A8B48 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A8B50);  // 005A8B4A call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A8B50 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8B56 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8B5C add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A8B62 add esp, 0x18
    if (int32_t(c.eax) == 0) {  // 005A8B67 jnbe 0x005A8B73
        Push(c, c.ebp);  // 005A8B69 push ebp
        Push(c, 0x1u);  // 005A8B6A push 0x01
        c.ecx = c.esi;  // 005A8B6C mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8B73);  // 005A8B6E call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8B73 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8B79 mov eax, [edi+0xC9C]
    c.esi = R32(c.esi);  // 005A8B7F mov esi, [esi]
    c.edi = c.edi + 0xC94u;  // 005A8B81 add edi, 0xC94
    if (int32_t(c.eax) == 0) {  // 005A8B89 jnbe 0x005A8B95
        Push(c, c.ebp);  // 005A8B8B push ebp
        Push(c, 0x1u);  // 005A8B8C push 0x01
        c.ecx = c.edi;  // 005A8B8E mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8B95);  // 005A8B90 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8B95 mov eax, [esi]
    c.edi = R32(c.edi);  // 005A8B97 mov edi, [edi]
    W32(c.edi, c.eax);  // 005A8B99 mov [edi], eax
    c.esi = R32(0x921E54u);  // 005A8B9B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8BA1 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8BA7 add esi, 0xC94
    if (int32_t(c.eax) == 0) {  // 005A8BAF jnbe 0x005A8BBB
        Push(c, c.ebp);  // 005A8BB1 push ebp
        Push(c, 0x1u);  // 005A8BB2 push 0x01
        c.ecx = c.esi;  // 005A8BB4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8BBB);  // 005A8BB6 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A8BBB mov esi, [esi]
    c.esi = R32(c.esi);  // 005A8BBD mov esi, [esi]
    Push(c, 0x8077A0u);  // 005A8BBF push 0x8077A0
    Push(c, c.esi);  // 005A8BC4 push esi
    W32(c.esp + 0x4E8u, c.esi);  // 005A8BC5 mov [esp+0x4E8], esi
    CallAt(c, 0x0011DB20, 0x005A8BD1);  // 005A8BCC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8BD1 add esp, 0x04
    if (c.eax == 0) {  // 005A8BD6 jnz 0x005A8BDD
        c.eax = 0x922E94u;  // 005A8BD8 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8BDD push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8BE2 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8BE9);  // 005A8BE4 call 0x00458DA0
    c.ecx = c.eax;  // 005A8BE9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8BF0);  // 005A8BEB call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8BF0 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8BF6 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8BFC add esi, 0xCFC
    if (c.eax <= c.ebp) {  // 005A8C04 jnbe 0x005A8C10
        Push(c, 0x8u);  // 005A8C06 push 0x08
        Push(c, c.ebx);  // 005A8C08 push ebx
        c.ecx = c.esi;  // 005A8C09 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8C10);  // 005A8C0B call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8C10 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8C16 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8C18 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8C1E add edi, 0xC94
    c.esi = c.esi + 0x10u;  // 005A8C24 add esi, 0x10
    if (c.eax <= 0x1u) {  // 005A8C2A jnbe 0x005A8C36
        Push(c, c.ebx);  // 005A8C2C push ebx
        Push(c, 0x2u);  // 005A8C2D push 0x02
        c.ecx = c.edi;  // 005A8C2F mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8C36);  // 005A8C31 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8C36 mov eax, [edi]
    c.ecx = R32(c.esi);  // 005A8C38 mov ecx, [esi]
    c.eax = c.eax + c.ebp;  // 005A8C3A add eax, ebp
    W32(c.eax, c.ecx);  // 005A8C3C mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A8C3E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8C44 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8C4A add esi, 0xC94
    if (c.eax <= 0x1u) {  // 005A8C53 jnbe 0x005A8C5F
        Push(c, c.ebx);  // 005A8C55 push ebx
        Push(c, 0x2u);  // 005A8C56 push 0x02
        c.ecx = c.esi;  // 005A8C58 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8C5F);  // 005A8C5A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8C5F mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 005A8C61 add eax, ebp
    c.eax = R32(c.eax);  // 005A8C63 mov eax, [eax]
    Push(c, 0x807798u);  // 005A8C65 push 0x807798
    Push(c, c.eax);  // 005A8C6A push eax
    W32(c.esp + 0x4C0u, c.eax);  // 005A8C6B mov [esp+0x4C0], eax
    CallAt(c, 0x0011DB20, 0x005A8C77);  // 005A8C72 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8C77 add esp, 0x04
    if (c.eax == 0) {  // 005A8C7C jnz 0x005A8C83
        c.eax = 0x922E94u;  // 005A8C7E mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8C83 push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8C88 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8C8F);  // 005A8C8A call 0x00458DA0
    c.ecx = c.eax;  // 005A8C8F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8C96);  // 005A8C91 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8C96 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8C9C mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8CA2 add esi, 0xCFC
    if (c.eax <= 0x1u) {  // 005A8CAB jnbe 0x005A8CB7
        Push(c, c.ebx);  // 005A8CAD push ebx
        Push(c, 0x2u);  // 005A8CAE push 0x02
        c.ecx = c.esi;  // 005A8CB0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8CB7);  // 005A8CB2 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8CB7 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8CBD mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8CBF mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8CC5 add edi, 0xC94
    c.esi = c.esi + c.ebp;  // 005A8CCB add esi, ebp
    if (c.eax <= 0x2u) {  // 005A8CD0 jnbe 0x005A8CDD
        Push(c, 0x6u);  // 005A8CD2 push 0x06
        Push(c, 0x3u);  // 005A8CD4 push 0x03
        c.ecx = c.edi;  // 005A8CD6 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8CDD);  // 005A8CD8 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8CDD mov eax, [edi]
    c.edx = R32(c.esi);  // 005A8CDF mov edx, [esi]
    c.eax = c.eax + 0x8u;  // 005A8CE1 add eax, 0x08
    W32(c.eax, c.edx);  // 005A8CE4 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A8CE6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8CEC mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8CF2 add esi, 0xC94
    if (c.eax <= 0x2u) {  // 005A8CFB jnbe 0x005A8D08
        Push(c, 0x6u);  // 005A8CFD push 0x06
        Push(c, 0x3u);  // 005A8CFF push 0x03
        c.ecx = c.esi;  // 005A8D01 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8D08);  // 005A8D03 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8D08 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005A8D0A add eax, 0x08
    c.eax = R32(c.eax);  // 005A8D0D mov eax, [eax]
    Push(c, 0x807790u);  // 005A8D0F push 0x807790
    Push(c, c.eax);  // 005A8D14 push eax
    W32(c.esp + 0x4DCu, c.eax);  // 005A8D15 mov [esp+0x4DC], eax
    CallAt(c, 0x0011DB20, 0x005A8D21);  // 005A8D1C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8D21 add esp, 0x04
    if (c.eax == 0) {  // 005A8D26 jnz 0x005A8D2D
        c.eax = 0x922E94u;  // 005A8D28 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8D2D push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8D32 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8D39);  // 005A8D34 call 0x00458DA0
    c.ecx = c.eax;  // 005A8D39 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8D40);  // 005A8D3B call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8D40 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8D46 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8D4C add esi, 0xCFC
    if (c.eax <= c.ebx) {  // 005A8D54 jnbe 0x005A8D61
        Push(c, 0x9u);  // 005A8D56 push 0x09
        Push(c, 0x6u);  // 005A8D58 push 0x06
        c.ecx = c.esi;  // 005A8D5A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8D61);  // 005A8D5C call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8D61 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8D67 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8D69 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8D6F add edi, 0xC94
    c.esi = c.esi + 0x14u;  // 005A8D75 add esi, 0x14
    if (c.eax <= 0x3u) {  // 005A8D7B jnbe 0x005A8D87
        Push(c, 0x7u);  // 005A8D7D push 0x07
        Push(c, c.ebp);  // 005A8D7F push ebp
        c.ecx = c.edi;  // 005A8D80 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8D87);  // 005A8D82 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8D87 mov eax, [edi]
    c.ecx = R32(c.esi);  // 005A8D89 mov ecx, [esi]
    c.eax = c.eax + 0xCu;  // 005A8D8B add eax, 0x0C
    W32(c.eax, c.ecx);  // 005A8D8E mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A8D90 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8D96 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8D9C add esi, 0xC94
    if (c.eax <= 0x3u) {  // 005A8DA5 jnbe 0x005A8DB1
        Push(c, 0x7u);  // 005A8DA7 push 0x07
        Push(c, c.ebp);  // 005A8DA9 push ebp
        c.ecx = c.esi;  // 005A8DAA mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8DB1);  // 005A8DAC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8DB1 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005A8DB3 add eax, 0x0C
    c.eax = R32(c.eax);  // 005A8DB6 mov eax, [eax]
    Push(c, 0x807788u);  // 005A8DB8 push 0x807788
    Push(c, c.eax);  // 005A8DBD push eax
    W32(c.esp + 0x4C8u, c.eax);  // 005A8DBE mov [esp+0x4C8], eax
    CallAt(c, 0x0011DB20, 0x005A8DCA);  // 005A8DC5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8DCA add esp, 0x04
    if (c.eax == 0) {  // 005A8DCF jnz 0x005A8DD6
        c.eax = 0x922E94u;  // 005A8DD1 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8DD6 push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8DDB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8DE2);  // 005A8DDD call 0x00458DA0
    c.ecx = c.eax;  // 005A8DE2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8DE9);  // 005A8DE4 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8DE9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8DEF mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8DF5 add esi, 0xCFC
    if (c.eax <= 0x2u) {  // 005A8DFE jnbe 0x005A8E0B
        Push(c, 0x6u);  // 005A8E00 push 0x06
        Push(c, 0x3u);  // 005A8E02 push 0x03
        c.ecx = c.esi;  // 005A8E04 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8E0B);  // 005A8E06 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8E0B mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8E11 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8E13 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8E19 add edi, 0xC94
    c.esi = c.esi + 0x8u;  // 005A8E1F add esi, 0x08
    if (c.eax <= c.ebp) {  // 005A8E24 jnbe 0x005A8E30
        Push(c, 0x8u);  // 005A8E26 push 0x08
        Push(c, c.ebx);  // 005A8E28 push ebx
        c.ecx = c.edi;  // 005A8E29 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8E30);  // 005A8E2B call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8E30 mov eax, [edi]
    c.edx = R32(c.esi);  // 005A8E32 mov edx, [esi]
    c.eax = c.eax + 0x10u;  // 005A8E34 add eax, 0x10
    W32(c.eax, c.edx);  // 005A8E37 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A8E39 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8E3F mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8E45 add esi, 0xC94
    if (c.eax <= c.ebp) {  // 005A8E4D jnbe 0x005A8E59
        Push(c, 0x8u);  // 005A8E4F push 0x08
        Push(c, c.ebx);  // 005A8E51 push ebx
        c.ecx = c.esi;  // 005A8E52 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8E59);  // 005A8E54 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8E59 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005A8E5B add eax, 0x10
    c.eax = R32(c.eax);  // 005A8E5E mov eax, [eax]
    Push(c, 0x807784u);  // 005A8E60 push 0x807784
    Push(c, c.eax);  // 005A8E65 push eax
    W32(c.esp + 0x4E4u, c.eax);  // 005A8E66 mov [esp+0x4E4], eax
    CallAt(c, 0x0011DB20, 0x005A8E72);  // 005A8E6D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8E72 add esp, 0x04
    if (c.eax == 0) {  // 005A8E77 jnz 0x005A8E7E
        c.eax = 0x922E94u;  // 005A8E79 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8E7E push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8E83 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8E8A);  // 005A8E85 call 0x00458DA0
    c.ecx = c.eax;  // 005A8E8A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8E91);  // 005A8E8C call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8E91 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005A8E97 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005A8E9D add esi, 0xAE0
    if (int32_t(c.eax) == 0) {  // 005A8EA5 jnbe 0x005A8EB1
        Push(c, c.ebp);  // 005A8EA7 push ebp
        Push(c, 0x1u);  // 005A8EA8 push 0x01
        c.ecx = c.esi;  // 005A8EAA mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8EB1);  // 005A8EAC call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8EB1 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8EB7 mov eax, [edi+0xC9C]
    c.esi = R32(c.esi);  // 005A8EBD mov esi, [esi]
    c.edi = c.edi + 0xC94u;  // 005A8EBF add edi, 0xC94
    if (c.eax <= c.ebx) {  // 005A8EC7 jnbe 0x005A8ED4
        Push(c, 0x9u);  // 005A8EC9 push 0x09
        Push(c, 0x6u);  // 005A8ECB push 0x06
        c.ecx = c.edi;  // 005A8ECD mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8ED4);  // 005A8ECF call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8ED4 mov eax, [edi]
    c.ecx = R32(c.esi);  // 005A8ED6 mov ecx, [esi]
    c.eax = c.eax + 0x14u;  // 005A8ED8 add eax, 0x14
    W32(c.eax, c.ecx);  // 005A8EDB mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A8EDD mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8EE3 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8EE9 add esi, 0xC94
    if (c.eax <= c.ebx) {  // 005A8EF1 jnbe 0x005A8EFE
        Push(c, 0x9u);  // 005A8EF3 push 0x09
        Push(c, 0x6u);  // 005A8EF5 push 0x06
        c.ecx = c.esi;  // 005A8EF7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8EFE);  // 005A8EF9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8EFE mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 005A8F00 add eax, 0x14
    c.eax = R32(c.eax);  // 005A8F03 mov eax, [eax]
    Push(c, 0x807770u);  // 005A8F05 push 0x807770
    Push(c, c.eax);  // 005A8F0A push eax
    W32(c.esp + 0x4ECu, c.eax);  // 005A8F0B mov [esp+0x4EC], eax
    CallAt(c, 0x0011DB20, 0x005A8F17);  // 005A8F12 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8F17 add esp, 0x04
    if (c.eax == 0) {  // 005A8F1C jnz 0x005A8F23
        c.eax = 0x922E94u;  // 005A8F1E mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8F23 push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8F28 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8F2F);  // 005A8F2A call 0x00458DA0
    c.ecx = c.eax;  // 005A8F2F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8F36);  // 005A8F31 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8F36 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005A8F3C mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005A8F42 add esi, 0xAE0
    if (c.eax <= 0x3u) {  // 005A8F4B jnbe 0x005A8F57
        Push(c, 0x7u);  // 005A8F4D push 0x07
        Push(c, c.ebp);  // 005A8F4F push ebp
        c.ecx = c.esi;  // 005A8F50 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8F57);  // 005A8F52 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8F57 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8F5D mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8F5F mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8F65 add edi, 0xC94
    c.esi = c.esi + 0xCu;  // 005A8F6B add esi, 0x0C
    if (c.eax <= 0x6u) {  // 005A8F71 jnbe 0x005A8F7E
        Push(c, 0xAu);  // 005A8F73 push 0x0A
        Push(c, 0x7u);  // 005A8F75 push 0x07
        c.ecx = c.edi;  // 005A8F77 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8F7E);  // 005A8F79 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8F7E mov eax, [edi]
    c.edx = R32(c.esi);  // 005A8F80 mov edx, [esi]
    c.eax = c.eax + 0x18u;  // 005A8F82 add eax, 0x18
    W32(c.eax, c.edx);  // 005A8F85 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A8F87 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8F8D mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8F93 add esi, 0xC94
    if (c.eax <= 0x6u) {  // 005A8F9C jnbe 0x005A8FA9
        Push(c, 0xAu);  // 005A8F9E push 0x0A
        Push(c, 0x7u);  // 005A8FA0 push 0x07
        c.ecx = c.esi;  // 005A8FA2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8FA9);  // 005A8FA4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8FA9 mov eax, [esi]
    c.eax = c.eax + 0x18u;  // 005A8FAB add eax, 0x18
    c.eax = R32(c.eax);  // 005A8FAE mov eax, [eax]
    Push(c, 0x807758u);  // 005A8FB0 push 0x807758
    Push(c, c.eax);  // 005A8FB5 push eax
    W32(c.esp + 0x4D8u, c.eax);  // 005A8FB6 mov [esp+0x4D8], eax
    CallAt(c, 0x0011DB20, 0x005A8FC2);  // 005A8FBD call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8FC2 add esp, 0x04
    if (c.eax == 0) {  // 005A8FC7 jnz 0x005A8FCE
        c.eax = 0x922E94u;  // 005A8FC9 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8FCE push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8FD3 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8FDA);  // 005A8FD5 call 0x00458DA0
    c.ecx = c.eax;  // 005A8FDA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8FE1);  // 005A8FDC call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8FE1 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005A8FE7 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005A8FED add esi, 0xAE0
    if (c.eax <= c.ebp) {  // 005A8FF5 jnbe 0x005A9001
        Push(c, 0x8u);  // 005A8FF7 push 0x08
        Push(c, c.ebx);  // 005A8FF9 push ebx
        c.ecx = c.esi;  // 005A8FFA mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A9001);  // 005A8FFC call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A9001 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A9007 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A9009 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A900F add edi, 0xC94
    c.ebx = 0x7u;  // 005A9015 mov ebx, 0x07
    c.esi = c.esi + 0x10u;  // 005A901A add esi, 0x10
    if (c.eax <= c.ebx) {  // 005A901F jnbe 0x005A902C
        Push(c, 0xBu);  // 005A9021 push 0x0B
        Push(c, 0x8u);  // 005A9023 push 0x08
        c.ecx = c.edi;  // 005A9025 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A902C);  // 005A9027 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A902C mov eax, [edi]
    c.ecx = R32(c.esi);  // 005A902E mov ecx, [esi]
    c.eax = c.eax + 0x1Cu;  // 005A9030 add eax, 0x1C
    W32(c.eax, c.ecx);  // 005A9033 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A9035 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A903B mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A9041 add esi, 0xC94
    if (c.eax <= c.ebx) {  // 005A9049 jnbe 0x005A9056
        Push(c, 0xBu);  // 005A904B push 0x0B
        Push(c, 0x8u);  // 005A904D push 0x08
        c.ecx = c.esi;  // 005A904F mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A9056);  // 005A9051 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A9056 mov eax, [esi]
    c.eax = c.eax + 0x1Cu;  // 005A9058 add eax, 0x1C
    c.eax = R32(c.eax);  // 005A905B mov eax, [eax]
    Push(c, 0x807740u);  // 005A905D push 0x807740
    Push(c, c.eax);  // 005A9062 push eax
    W32(c.esp + 0x4F4u, c.eax);  // 005A9063 mov [esp+0x4F4], eax
    CallAt(c, 0x0011DB20, 0x005A906F);  // 005A906A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A906F add esp, 0x04
    if (c.eax == 0) {  // 005A9074 jnz 0x005A907B
        c.eax = 0x922E94u;  // 005A9076 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A907B push 0xCD4EFD7
    c.ecx = c.eax;  // 005A9080 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A9087);  // 005A9082 call 0x00458DA0
    c.ecx = c.eax;  // 005A9087 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A908E);  // 005A9089 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A908E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A9094 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A909A add esi, 0xCFC
    if (c.eax <= 0x3u) {  // 005A90A3 jnbe 0x005A90AE
        Push(c, c.ebx);  // 005A90A5 push ebx
        Push(c, c.ebp);  // 005A90A6 push ebp
        c.ecx = c.esi;  // 005A90A7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A90AE);  // 005A90A9 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A90AE mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A90B4 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A90B6 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A90BC add edi, 0xC94
    c.ebx = 0x8u;  // 005A90C2 mov ebx, 0x08
    c.esi = c.esi + 0xCu;  // 005A90C7 add esi, 0x0C
    if (c.eax <= c.ebx) {  // 005A90CC jnbe 0x005A90D9
        Push(c, 0xCu);  // 005A90CE push 0x0C
        Push(c, 0x9u);  // 005A90D0 push 0x09
        c.ecx = c.edi;  // 005A90D2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A90D9);  // 005A90D4 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A90D9 mov eax, [edi]
    c.edx = R32(c.esi);  // 005A90DB mov edx, [esi]
    c.eax = c.eax + 0x20u;  // 005A90DD add eax, 0x20
    W32(c.eax, c.edx);  // 005A90E0 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A90E2 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A90E8 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A90EE add esi, 0xC94
    if (c.eax <= c.ebx) {  // 005A90F6 jnbe 0x005A9103
        Push(c, 0xCu);  // 005A90F8 push 0x0C
        Push(c, 0x9u);  // 005A90FA push 0x09
        c.ecx = c.esi;  // 005A90FC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A9103);  // 005A90FE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A9103 mov eax, [esi]
    c.eax = c.eax + 0x20u;  // 005A9105 add eax, 0x20
    c.eax = R32(c.eax);  // 005A9108 mov eax, [eax]
    Push(c, 0x807734u);  // 005A910A push 0x807734
    Push(c, c.eax);  // 005A910F push eax
    W32(c.esp + 0x4A4u, c.eax);  // 005A9110 mov [esp+0x4A4], eax
    CallAt(c, 0x0011DB20, 0x005A911C);  // 005A9117 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A911C add esp, 0x04
    if (c.eax == 0) {  // 005A9121 jnz 0x005A9128
        c.eax = 0x922E94u;  // 005A9123 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A9128 push 0xCD4EFD7
    c.ecx = c.eax;  // 005A912D mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A9134);  // 005A912F call 0x00458DA0
    c.ecx = c.eax;  // 005A9134 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A913B);  // 005A9136 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 005A913B mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005A9140 mov ecx, [eax+0xA20]
    Push(c, c.ecx);  // 005A9146 push ecx
    c.edx = c.esp + 0x548u;  // 005A9147 lea edx, [esp+0x548]
    Push(c, c.edx);  // 005A914E push edx
    CallAt(c, R32(0x922B20u), 0x005A9155);  // 005A914F call [0x00922B20]
    c.ecx = R32(0x921E54u);  // 005A9155 mov ecx, [0x00921E54]
    c.esi = R32(c.eax);  // 005A915B mov esi, [eax]
    c.edi = R32(c.eax + 0x4u);  // 005A915D mov edi, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 005A9160 mov ebx, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 005A9163 add esp, 0x04
    W32(c.esp + 0x14u, c.esp);  // 005A9166 mov [esp+0x14], esp
    c.edx = R32(c.ecx + 0xA20u);  // 005A916A mov edx, [ecx+0xA20]
    c.eax = c.esp;  // 005A9170 mov eax, esp
    W32(c.eax, c.edx);  // 005A9172 mov [eax], edx
    CallAt(c, 0x0056B5D0, 0x005A9179);  // 005A9174 call 0x0056B5D0
    W32(c.eax, c.esi);  // 005A9179 mov [eax], esi
    W32(c.eax + 0x4u, c.edi);  // 005A917B mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.ebx);  // 005A917E mov [eax+0x08], ebx
    c.eax = R32(0x921E54u);  // 005A9181 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A9186 add esp, 0x04
    if (c.eax != 0) {  // 005A918B jz 0x005A9192
        c.eax = c.eax + 0x4u;  // 005A918D add eax, 0x04
        goto loc_005A9194;  // 005A9190 jmp 0x005A9194
    }
    c.eax = 0u;  // 005A9192 xor eax, eax
loc_005A9194:
    c.eax = R32(c.eax);  // 005A9194 mov eax, [eax]
    Push(c, 0x27469FBCu);  // 005A9196 push 0x27469FBC
    Push(c, c.eax);  // 005A919B push eax
    CallAt(c, R32(0x9221A4u), 0x005A91A2);  // 005A919C call [0x009221A4]
    Push(c, 0x1u);  // 005A91A2 push 0x01
    Push(c, 0x3F000000u);  // 005A91A4 push 0x3F000000
    CallAt(c, R32(0x92235Cu), 0x005A91AF);  // 005A91A9 call [0x0092235C]
    Push(c, 0x2u);  // 005A91AF push 0x02
    CallAt(c, R32(0x922360u), 0x005A91B7);  // 005A91B1 call [0x00922360]
    Push(c, 0x49127C00u);  // 005A91B7 push 0x49127C00
    Push(c, 0x49100B00u);  // 005A91BC push 0x49100B00
    CallAt(c, R32(0x922A08u), 0x005A91C7);  // 005A91C1 call [0x00922A08]
    Push(c, 0x3F800000u);  // 005A91C7 push 0x3F800000
    Push(c, 0x0u);  // 005A91CC push 0x00
    Push(c, 0x0u);  // 005A91CE push 0x00
    CallAt(c, R32(0x922A10u), 0x005A91D6);  // 005A91D0 call [0x00922A10]
    Push(c, 0x80772Cu);  // 005A91D6 push 0x80772C
    Push(c, 0x83C34Cu);  // 005A91DB push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x005A91E6);  // 005A91E0 call [0x009222E4]
    Push(c, 0x807728u);  // 005A91E6 push 0x807728
    Push(c, 0x83B60Cu);  // 005A91EB push 0x83B60C
    CallAt(c, R32(0x9222E4u), 0x005A91F6);  // 005A91F0 call [0x009222E4]
    Push(c, 0x40u);  // 005A91F6 push 0x40
    Push(c, 0x8392B8u);  // 005A91F8 push 0x8392B8
    CallAt(c, R32(0x9222E8u), 0x005A9203);  // 005A91FD call [0x009222E8]
    c.esp = c.esp + 0x40u;  // 005A9203 add esp, 0x40
    Push(c, 0x807718u);  // 005A9206 push 0x807718
    c.ecx = c.esp + 0x14Cu;  // 005A920B lea ecx, [esp+0x14C]
    CallAt(c, 0x0011EB50, 0x005A9217);  // 005A9212 call 0x0011EB50
    Push(c, 0x0u);  // 005A9217 push 0x00
    Push(c, 0x0u);  // 005A9219 push 0x00
    Push(c, 0x0u);  // 005A921B push 0x00
    c.eax = c.esp + 0x154u;  // 005A921D lea eax, [esp+0x154]
    Push(c, 0xD786B4Cu);  // 005A9224 push 0xD786B4C
    Push(c, c.eax);  // 005A9229 push eax
    W32(c.esp + 0x56Cu, 0x7Fu);  // 005A922A mov dword ptr [esp+0x56C], 0x7F
    CallAt(c, R32(0x9221C4u), 0x005A923B);  // 005A9235 call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A923B mov ecx, [0x00921E54]
    W32(c.ecx + 0xA18u, c.eax);  // 005A9241 mov [ecx+0xA18], eax
    c.esp = c.esp + 0x14u;  // 005A9247 add esp, 0x14
    c.ecx = c.esp + 0x148u;  // 005A924A lea ecx, [esp+0x148]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A9251 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A9261);  // 005A925C call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A9261 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005A9266 mov ecx, [eax+0xA20]
    c.edx = R32(c.eax + 0xA18u);  // 005A926C mov edx, [eax+0xA18]
    Push(c, c.ecx);  // 005A9272 push ecx
    Push(c, c.edx);  // 005A9273 push edx
    CallAt(c, R32(0x9224FCu), 0x005A927A);  // 005A9274 call [0x009224FC]
    c.ecx = R32(c.esp + 0x558u);  // 005A927A mov ecx, [esp+0x558]
    c.esp = c.esp + 0x8u;  // 005A9281 add esp, 0x08
    c.edi = Pop(c);  // 005A9284 pop edi
    c.esi = Pop(c);  // 005A9285 pop esi
    c.ebp = Pop(c);  // 005A9286 pop ebp
    W32(c.fs_base, c.ecx);  // 005A9287 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005A928E pop ebx
    c.esp = c.esp + 0x54Cu;  // 005A928F add esp, 0x54C
    return Ret(c);  // 005A9295 ret
}

// BroLvl_liberator_SetupBomberModels (005AD710): the texts v_b24_front.xmp, v_b24_lwing.xmp, v_b24_rwing.xmp, v_b24_rear.xmp, v_b24_turret_chin.xmp, v_b24_turret_dorsal.xmp, v_b24_turret_belly.xmp, v_b24_turret_tail.xmp, v_b24_decals-01.xmp, v_b24_decals-02.xmp, v_b24_decals-03.xmp, v_b24_decals-04.xmp, v_b24_front(d).xmp, v_b24_lwing(d).xmp, v_b24_rwing(d).xmp, v_b24_rear(d).xmp, v_b24_front_frm.xmp, v_b24_lwing_frm.xmp, v_b24_rwing_frm.xmp, v_b24_rear_frm.xmp, script_origin, liberator_, script_model, target_f_center, target_f_nose, target_f_lwing, target_f_rwing, target_f_tail, tag_chin, tag_dorsal, tag_belly, tag_tail, b24_ai_chin_turret, b24_ai_dorsal_turret, b24_ai_belly_turret, b24_ai_tail_turret, misc_turret, HINT_NONE, _turret_, ally, cg_tracerchance, cg_tracerWidth, 10000, cg_tracerSpeed, 500, cg_tracerlength; calls DynArray_ReserveString_PROLOGUE, ScriptString_SetText, BroLvl_liberator_AssignVec3Array, ScriptString_FromText, DynArray_Reserve12_PROLOGUE, DynArray_Resize, ScriptString_Release, ScrString_AppendInt, ScriptString_Copy, DynArray_Resize4_PROLOGUE, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptKeyTable_SetArray, ScrHandle_GetString2B50, ScriptString_ConcatText, ScrString_CopyAppendInt, ScriptString_FromRep, ScriptString_Assign, ScriptKeyTable_GetArray, CRT_VectorDestructor, BroLvl_liberator_SetEntityKeyTable, Scr_Free; the script interface's 0x9222F0, 0x922B54, 0x922548, 0x9224FC, 0x922B94, 0x9221C4, 0x922B20, 0x92261C, 0x922300, 0x922584, 0x9225B4, 0x9225A4, 0x9225A0, 0x92255C, 0x922C1C, 0x9224F4, 0x922928, 0x92216C, 0x9222E4; a loop; an SEH frame
void BroLvl_liberator_SetupBomberModels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005AD710 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005AD716 push 0xFFFFFFFF
    Push(c, 0x34DE19u);  // 005AD718 push 0x34DE19
    Push(c, c.eax);  // 005AD71D push eax
    c.eax = R32(0x921E54u);  // 005AD71E mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 005AD723 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x338u;  // 005AD72A sub esp, 0x338
    Push(c, c.ebx);  // 005AD730 push ebx
    Push(c, c.ebp);  // 005AD731 push ebp
    Push(c, c.esi);  // 005AD732 push esi
    Push(c, c.edi);  // 005AD733 push edi
    c.edi = 0u;  // 005AD734 xor edi, edi
    W32(c.eax + 0x9D0u, c.edi);  // 005AD736 mov [eax+0x9D0], edi
    c.esi = R32(0x921E54u);  // 005AD73C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AD742 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AD748 add esi, 0xDA4
    if (c.eax <= c.edi) {  // 005AD750 jnbe 0x005AD75D
        Push(c, 0x4u);  // 005AD752 push 0x04
        Push(c, 0x1u);  // 005AD754 push 0x01
        c.ecx = c.esi;  // 005AD756 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AD75D);  // 005AD758 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005AD75D mov ecx, [esi]
    Push(c, 0x808644u);  // 005AD75F push 0x808644
    CallAt(c, 0x0011DD20, 0x005AD769);  // 005AD764 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005AD769 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AD76F mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AD775 add esi, 0xDA4
    if (c.eax <= 0x1u) {  // 005AD77E jnbe 0x005AD78B
        Push(c, 0x5u);  // 005AD780 push 0x05
        Push(c, 0x2u);  // 005AD782 push 0x02
        c.ecx = c.esi;  // 005AD784 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AD78B);  // 005AD786 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005AD78B mov ecx, [esi]
    c.ecx = c.ecx + 0x4u;  // 005AD78D add ecx, 0x04
    Push(c, 0x808634u);  // 005AD790 push 0x808634
    CallAt(c, 0x0011DD20, 0x005AD79A);  // 005AD795 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005AD79A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AD7A0 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AD7A6 add esi, 0xDA4
    if (c.eax <= 0x2u) {  // 005AD7AF jnbe 0x005AD7BC
        Push(c, 0x6u);  // 005AD7B1 push 0x06
        Push(c, 0x3u);  // 005AD7B3 push 0x03
        c.ecx = c.esi;  // 005AD7B5 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AD7BC);  // 005AD7B7 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005AD7BC mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 005AD7BE add ecx, 0x08
    Push(c, 0x808624u);  // 005AD7C1 push 0x808624
    CallAt(c, 0x0011DD20, 0x005AD7CB);  // 005AD7C6 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005AD7CB mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AD7D1 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AD7D7 add esi, 0xDA4
    if (c.eax <= 0x3u) {  // 005AD7E0 jnbe 0x005AD7ED
        Push(c, 0x7u);  // 005AD7E2 push 0x07
        Push(c, 0x4u);  // 005AD7E4 push 0x04
        c.ecx = c.esi;  // 005AD7E6 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AD7ED);  // 005AD7E8 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005AD7ED mov ecx, [esi]
    c.ecx = c.ecx + 0xCu;  // 005AD7EF add ecx, 0x0C
    Push(c, 0x808614u);  // 005AD7F2 push 0x808614
    CallAt(c, 0x0011DD20, 0x005AD7FC);  // 005AD7F7 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005AD7FC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AD802 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AD808 add esi, 0xDA4
    if (c.eax <= 0x4u) {  // 005AD811 jnbe 0x005AD81E
        Push(c, 0x8u);  // 005AD813 push 0x08
        Push(c, 0x5u);  // 005AD815 push 0x05
        c.ecx = c.esi;  // 005AD817 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AD81E);  // 005AD819 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005AD81E mov ecx, [esi]
    c.ecx = c.ecx + 0x10u;  // 005AD820 add ecx, 0x10
    Push(c, 0x8085FCu);  // 005AD823 push 0x8085FC
    CallAt(c, 0x0011DD20, 0x005AD82D);  // 005AD828 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005AD82D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AD833 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AD839 add esi, 0xDA4
    if (c.eax <= 0x5u) {  // 005AD842 jnbe 0x005AD84F
        Push(c, 0x9u);  // 005AD844 push 0x09
        Push(c, 0x6u);  // 005AD846 push 0x06
        c.ecx = c.esi;  // 005AD848 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AD84F);  // 005AD84A call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005AD84F mov ecx, [esi]
    c.ecx = c.ecx + 0x14u;  // 005AD851 add ecx, 0x14
    Push(c, 0x8085E4u);  // 005AD854 push 0x8085E4
    CallAt(c, 0x0011DD20, 0x005AD85E);  // 005AD859 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005AD85E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AD864 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AD86A add esi, 0xDA4
    if (c.eax <= 0x6u) {  // 005AD873 jnbe 0x005AD880
        Push(c, 0xAu);  // 005AD875 push 0x0A
        Push(c, 0x7u);  // 005AD877 push 0x07
        c.ecx = c.esi;  // 005AD879 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AD880);  // 005AD87B call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005AD880 mov ecx, [esi]
    c.ecx = c.ecx + 0x18u;  // 005AD882 add ecx, 0x18
    Push(c, 0x8085CCu);  // 005AD885 push 0x8085CC
    CallAt(c, 0x0011DD20, 0x005AD88F);  // 005AD88A call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005AD88F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AD895 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AD89B add esi, 0xDA4
    if (c.eax <= 0x7u) {  // 005AD8A4 jnbe 0x005AD8B1
        Push(c, 0xBu);  // 005AD8A6 push 0x0B
        Push(c, 0x8u);  // 005AD8A8 push 0x08
        c.ecx = c.esi;  // 005AD8AA mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AD8B1);  // 005AD8AC call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005AD8B1 mov ecx, [esi]
    c.ecx = c.ecx + 0x1Cu;  // 005AD8B3 add ecx, 0x1C
    Push(c, 0x8085B4u);  // 005AD8B6 push 0x8085B4
    CallAt(c, 0x0011DD20, 0x005AD8C0);  // 005AD8BB call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005AD8C0 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AD8C6 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AD8CC add esi, 0xDA4
    if (c.eax <= 0x8u) {  // 005AD8D5 jnbe 0x005AD8E2
        Push(c, 0xCu);  // 005AD8D7 push 0x0C
        Push(c, 0x9u);  // 005AD8D9 push 0x09
        c.ecx = c.esi;  // 005AD8DB mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AD8E2);  // 005AD8DD call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005AD8E2 mov ecx, [esi]
    c.ecx = c.ecx + 0x20u;  // 005AD8E4 add ecx, 0x20
    Push(c, 0x8085A0u);  // 005AD8E7 push 0x8085A0
    CallAt(c, 0x0011DD20, 0x005AD8F1);  // 005AD8EC call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005AD8F1 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AD8F7 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AD8FD add esi, 0xDA4
    if (c.eax <= 0x9u) {  // 005AD906 jnbe 0x005AD913
        Push(c, 0xDu);  // 005AD908 push 0x0D
        Push(c, 0xAu);  // 005AD90A push 0x0A
        c.ecx = c.esi;  // 005AD90C mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AD913);  // 005AD90E call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005AD913 mov ecx, [esi]
    c.ecx = c.ecx + 0x24u;  // 005AD915 add ecx, 0x24
    Push(c, 0x80858Cu);  // 005AD918 push 0x80858C
    CallAt(c, 0x0011DD20, 0x005AD922);  // 005AD91D call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005AD922 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AD928 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AD92E add esi, 0xDA4
    if (c.eax <= 0xAu) {  // 005AD937 jnbe 0x005AD944
        Push(c, 0xEu);  // 005AD939 push 0x0E
        Push(c, 0xBu);  // 005AD93B push 0x0B
        c.ecx = c.esi;  // 005AD93D mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AD944);  // 005AD93F call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005AD944 mov ecx, [esi]
    c.ecx = c.ecx + 0x28u;  // 005AD946 add ecx, 0x28
    Push(c, 0x808578u);  // 005AD949 push 0x808578
    CallAt(c, 0x0011DD20, 0x005AD953);  // 005AD94E call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005AD953 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AD959 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AD95F add esi, 0xDA4
    if (c.eax <= 0xBu) {  // 005AD968 jnbe 0x005AD975
        Push(c, 0xFu);  // 005AD96A push 0x0F
        Push(c, 0xCu);  // 005AD96C push 0x0C
        c.ecx = c.esi;  // 005AD96E mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AD975);  // 005AD970 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005AD975 mov ecx, [esi]
    c.ecx = c.ecx + 0x2Cu;  // 005AD977 add ecx, 0x2C
    Push(c, 0x808564u);  // 005AD97A push 0x808564
    CallAt(c, 0x0011DD20, 0x005AD984);  // 005AD97F call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005AD984 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AD98A mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AD990 add esi, 0xDA4
    if (c.eax <= 0xCu) {  // 005AD999 jnbe 0x005AD9A6
        Push(c, 0x10u);  // 005AD99B push 0x10
        Push(c, 0xDu);  // 005AD99D push 0x0D
        c.ecx = c.esi;  // 005AD99F mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AD9A6);  // 005AD9A1 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005AD9A6 mov ecx, [esi]
    c.ecx = c.ecx + 0x30u;  // 005AD9A8 add ecx, 0x30
    Push(c, 0x808564u);  // 005AD9AB push 0x808564
    CallAt(c, 0x0011DD20, 0x005AD9B5);  // 005AD9B0 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005AD9B5 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AD9BB mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AD9C1 add esi, 0xDA4
    if (c.eax <= 0xDu) {  // 005AD9CA jnbe 0x005AD9D7
        Push(c, 0x11u);  // 005AD9CC push 0x11
        Push(c, 0xEu);  // 005AD9CE push 0x0E
        c.ecx = c.esi;  // 005AD9D0 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AD9D7);  // 005AD9D2 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005AD9D7 mov ecx, [esi]
    c.ecx = c.ecx + 0x34u;  // 005AD9D9 add ecx, 0x34
    Push(c, 0x808550u);  // 005AD9DC push 0x808550
    CallAt(c, 0x0011DD20, 0x005AD9E6);  // 005AD9E1 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005AD9E6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AD9EC mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AD9F2 add esi, 0xDA4
    if (c.eax <= 0xEu) {  // 005AD9FB jnbe 0x005ADA08
        Push(c, 0x12u);  // 005AD9FD push 0x12
        Push(c, 0xFu);  // 005AD9FF push 0x0F
        c.ecx = c.esi;  // 005ADA01 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005ADA08);  // 005ADA03 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005ADA08 mov ecx, [esi]
    c.ecx = c.ecx + 0x38u;  // 005ADA0A add ecx, 0x38
    Push(c, 0x80853Cu);  // 005ADA0D push 0x80853C
    CallAt(c, 0x0011DD20, 0x005ADA17);  // 005ADA12 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005ADA17 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005ADA1D mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005ADA23 add esi, 0xDA4
    if (c.eax <= 0xFu) {  // 005ADA2C jnbe 0x005ADA39
        Push(c, 0x13u);  // 005ADA2E push 0x13
        Push(c, 0x10u);  // 005ADA30 push 0x10
        c.ecx = c.esi;  // 005ADA32 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005ADA39);  // 005ADA34 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005ADA39 mov ecx, [esi]
    c.ecx = c.ecx + 0x3Cu;  // 005ADA3B add ecx, 0x3C
    Push(c, 0x808528u);  // 005ADA3E push 0x808528
    CallAt(c, 0x0011DD20, 0x005ADA48);  // 005ADA43 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005ADA48 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005ADA4E mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005ADA54 add esi, 0xDA4
    if (c.eax <= 0x10u) {  // 005ADA5D jnbe 0x005ADA6A
        Push(c, 0x14u);  // 005ADA5F push 0x14
        Push(c, 0x11u);  // 005ADA61 push 0x11
        c.ecx = c.esi;  // 005ADA63 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005ADA6A);  // 005ADA65 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005ADA6A mov ecx, [esi]
    c.ecx = c.ecx + 0x40u;  // 005ADA6C add ecx, 0x40
    Push(c, 0x808514u);  // 005ADA6F push 0x808514
    CallAt(c, 0x0011DD20, 0x005ADA79);  // 005ADA74 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005ADA79 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005ADA7F mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005ADA85 add esi, 0xDA4
    if (c.eax <= 0x11u) {  // 005ADA8E jnbe 0x005ADA9B
        Push(c, 0x15u);  // 005ADA90 push 0x15
        Push(c, 0x12u);  // 005ADA92 push 0x12
        c.ecx = c.esi;  // 005ADA94 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005ADA9B);  // 005ADA96 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005ADA9B mov ecx, [esi]
    c.ecx = c.ecx + 0x44u;  // 005ADA9D add ecx, 0x44
    Push(c, 0x808500u);  // 005ADAA0 push 0x808500
    CallAt(c, 0x0011DD20, 0x005ADAAA);  // 005ADAA5 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005ADAAA mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005ADAB0 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005ADAB6 add esi, 0xDA4
    if (c.eax <= 0x12u) {  // 005ADABF jnbe 0x005ADACC
        Push(c, 0x16u);  // 005ADAC1 push 0x16
        Push(c, 0x13u);  // 005ADAC3 push 0x13
        c.ecx = c.esi;  // 005ADAC5 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005ADACC);  // 005ADAC7 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005ADACC mov ecx, [esi]
    c.ecx = c.ecx + 0x48u;  // 005ADACE add ecx, 0x48
    Push(c, 0x8084ECu);  // 005ADAD1 push 0x8084EC
    CallAt(c, 0x0011DD20, 0x005ADADB);  // 005ADAD6 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005ADADB mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005ADAE1 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005ADAE7 add esi, 0xDA4
    if (c.eax <= 0x13u) {  // 005ADAF0 jnbe 0x005ADAFD
        Push(c, 0x17u);  // 005ADAF2 push 0x17
        Push(c, 0x14u);  // 005ADAF4 push 0x14
        c.ecx = c.esi;  // 005ADAF6 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005ADAFD);  // 005ADAF8 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005ADAFD mov ecx, [esi]
    c.ecx = c.ecx + 0x4Cu;  // 005ADAFF add ecx, 0x4C
    Push(c, 0x8084D8u);  // 005ADB02 push 0x8084D8
    CallAt(c, 0x0011DD20, 0x005ADB0C);  // 005ADB07 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005ADB0C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005ADB12 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005ADB18 add esi, 0xDA4
    if (c.eax <= 0x14u) {  // 005ADB21 jnbe 0x005ADB2E
        Push(c, 0x18u);  // 005ADB23 push 0x18
        Push(c, 0x15u);  // 005ADB25 push 0x15
        c.ecx = c.esi;  // 005ADB27 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005ADB2E);  // 005ADB29 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 005ADB2E mov ecx, [esi]
    c.ecx = c.ecx + 0x50u;  // 005ADB30 add ecx, 0x50
    Push(c, 0x8084C4u);  // 005ADB33 push 0x8084C4
    CallAt(c, 0x0011DD20, 0x005ADB3D);  // 005ADB38 call 0x0011DD20
    W32(c.esp + 0x24u, c.edi);  // 005ADB3D mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 005ADB41 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 005ADB45 mov [esp+0x2C], edi
    LoadSS(c, 0, R32(0x8084C0u));  // 005ADB49 movss xmm0, dword ptr [0x008084C0]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005ADB51 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x8084BCu));  // 005ADB57 movss xmm0, dword ptr [0x008084BC]
    c.ecx = c.esp + 0x18u;  // 005ADB5F lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005ADB63 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x8084B8u));  // 005ADB69 movss xmm0, dword ptr [0x008084B8]
    Push(c, c.ecx);  // 005ADB71 push ecx
    c.ecx = c.esp + 0x28u;  // 005ADB72 lea ecx, [esp+0x28]
    W32(c.esp + 0x354u, c.edi);  // 005ADB76 mov [esp+0x354], edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005ADB7D movss [esp+0x24], xmm0
    CallAt(c, 0x005B4CD0, 0x005ADB88);  // 005ADB83 call 0x005B4CD0
    LoadSS(c, 0, R32(0x8084B4u));  // 005ADB88 movss xmm0, dword ptr [0x008084B4]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005ADB90 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x8084B0u));  // 005ADB96 movss xmm0, dword ptr [0x008084B0]
    c.edx = c.esp + 0x18u;  // 005ADB9E lea edx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005ADBA2 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x8084B8u));  // 005ADBA8 movss xmm0, dword ptr [0x008084B8]
    Push(c, c.edx);  // 005ADBB0 push edx
    c.ecx = c.esp + 0x28u;  // 005ADBB1 lea ecx, [esp+0x28]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005ADBB5 movss [esp+0x24], xmm0
    CallAt(c, 0x005B4CD0, 0x005ADBC0);  // 005ADBBB call 0x005B4CD0
    LoadSS(c, 0, R32(0x8084ACu));  // 005ADBC0 movss xmm0, dword ptr [0x008084AC]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005ADBC8 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x7F6ABCu));  // 005ADBCE movss xmm0, dword ptr [0x007F6ABC]
    c.eax = c.esp + 0x18u;  // 005ADBD6 lea eax, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005ADBDA movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x8084B8u));  // 005ADBE0 movss xmm0, dword ptr [0x008084B8]
    Push(c, c.eax);  // 005ADBE8 push eax
    c.ecx = c.esp + 0x28u;  // 005ADBE9 lea ecx, [esp+0x28]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005ADBED movss [esp+0x24], xmm0
    CallAt(c, 0x005B4CD0, 0x005ADBF8);  // 005ADBF3 call 0x005B4CD0
    LoadSS(c, 0, R32(0x8084A8u));  // 005ADBF8 movss xmm0, dword ptr [0x008084A8]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005ADC00 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x8084BCu));  // 005ADC06 movss xmm0, dword ptr [0x008084BC]
    c.ecx = c.esp + 0x18u;  // 005ADC0E lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005ADC12 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 005ADC18 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ecx);  // 005ADC20 push ecx
    c.ecx = c.esp + 0x28u;  // 005ADC21 lea ecx, [esp+0x28]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005ADC25 movss [esp+0x24], xmm0
    CallAt(c, 0x005B4CD0, 0x005ADC30);  // 005ADC2B call 0x005B4CD0
    LoadSS(c, 0, R32(0x8053ACu));  // 005ADC30 movss xmm0, dword ptr [0x008053AC]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005ADC38 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x8084A4u));  // 005ADC3E movss xmm0, dword ptr [0x008084A4]
    c.edx = c.esp + 0x18u;  // 005ADC46 lea edx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005ADC4A movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 005ADC50 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.edx);  // 005ADC58 push edx
    c.ecx = c.esp + 0x28u;  // 005ADC59 lea ecx, [esp+0x28]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005ADC5D movss [esp+0x24], xmm0
    CallAt(c, 0x005B4CD0, 0x005ADC68);  // 005ADC63 call 0x005B4CD0
    W32(c.esp + 0x44u, c.edi);  // 005ADC68 mov [esp+0x44], edi
    c.esp = c.esp;  // 005ADC6C lea esp, [esp]
loc_005ADC70:
    Push(c, 0x83AB88u);  // 005ADC70 push 0x83AB88
    c.ecx = c.esp + 0x1ACu;  // 005ADC75 lea ecx, [esp+0x1AC]
    CallAt(c, 0x0011EB50, 0x005ADC81);  // 005ADC7C call 0x0011EB50
    c.esi = c.eax;  // 005ADC81 mov esi, eax
    c.ebp = R32(c.esp + 0x44u);  // 005ADC83 mov ebp, [esp+0x44]
    ua = c.ebp; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x350u, uint8_t(0x1u));  // 005ADC8B mov byte ptr [esp+0x350], 0x01
    if (ua >= ub) {  // 005ADC93 jb 0x005ADCA6
        c.edx = c.ebp + 0x4u;  // 005ADC95 lea edx, [ebp+0x04]
        Push(c, c.edx);  // 005ADC98 push edx
        c.eax = c.ebp + 0x1u;  // 005ADC99 lea eax, [ebp+0x01]
        Push(c, c.eax);  // 005ADC9C push eax
        c.ecx = c.esp + 0x2Cu;  // 005ADC9D lea ecx, [esp+0x2C]
        CallAt(c, 0x0045CDE0, 0x005ADCA6);  // 005ADCA1 call 0x0045CDE0
    }
    c.ecx = R32(c.esp + 0x24u);  // 005ADCA6 mov ecx, [esp+0x24]
    c.eax = c.ebp + c.ebp * 2;  // 005ADCAA lea eax, [ebp+ebp*2]
    c.eax = c.eax << 2u;  // 005ADCAE shl eax, 0x02
    W32(c.esp + 0x30u, c.eax);  // 005ADCB1 mov [esp+0x30], eax
    c.eax = c.eax + c.ecx;  // 005ADCB5 add eax, ecx
    Push(c, 0x0u);  // 005ADCB7 push 0x00
    Push(c, c.eax);  // 005ADCB9 push eax
    Push(c, c.esi);  // 005ADCBA push esi
    W32(c.esp + 0x20u, c.eax);  // 005ADCBB mov [esp+0x20], eax
    CallAt(c, R32(0x9222F0u), 0x005ADCC5);  // 005ADCBF call [0x009222F0]
    c.esi = R32(0x921E54u);  // 005ADCC5 mov esi, [0x00921E54]
    c.esi = c.esi + 0xAE0u;  // 005ADCCB add esi, 0xAE0
    c.ebx = c.eax;  // 005ADCD1 mov ebx, eax
    c.eax = R32(c.esi + 0x8u);  // 005ADCD3 mov eax, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 005ADCD6 add esp, 0x0C
    if (c.ebp >= c.eax) {  // 005ADCDB jb 0x005ADCEC
        c.edx = c.ebp + 0x4u;  // 005ADCDD lea edx, [ebp+0x04]
        Push(c, c.edx);  // 005ADCE0 push edx
        c.eax = c.ebp + 0x1u;  // 005ADCE1 lea eax, [ebp+0x01]
        Push(c, c.eax);  // 005ADCE4 push eax
        c.ecx = c.esi;  // 005ADCE5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005ADCEC);  // 005ADCE7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005ADCEC mov eax, [esi]
    c.edi = c.ebp * 4;  // 005ADCEE lea edi, [ebp*4]
    c.eax = c.eax + c.edi;  // 005ADCF5 add eax, edi
    c.ecx = c.esp + 0x1A8u;  // 005ADCF7 lea ecx, [esp+0x1A8]
    W32(c.eax, c.ebx);  // 005ADCFE mov [eax], ebx
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005ADD00 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005ADD0D);  // 005ADD08 call 0x0011D640
    c.esi = R32(0x921E54u);  // 005ADD0D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005ADD13 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005ADD19 add esi, 0xAE0
    if (c.ebp >= c.eax) {  // 005ADD21 jb 0x005ADD32
        c.ecx = c.ebp + 0x4u;  // 005ADD23 lea ecx, [ebp+0x04]
        Push(c, c.ecx);  // 005ADD26 push ecx
        c.edx = c.ebp + 0x1u;  // 005ADD27 lea edx, [ebp+0x01]
        Push(c, c.edx);  // 005ADD2A push edx
        c.ecx = c.esi;  // 005ADD2B mov ecx, esi
        CallAt(c, 0x00015A90, 0x005ADD32);  // 005ADD2D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005ADD32 mov eax, [esi]
    c.esi = R32(c.eax + c.edi * 1);  // 005ADD34 mov esi, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 005ADD37 add eax, edi
    Push(c, c.ebp);  // 005ADD39 push ebp
    c.eax = c.esp + 0x144u;  // 005ADD3A lea eax, [esp+0x144]
    Push(c, 0x808498u);  // 005ADD41 push 0x808498
    Push(c, c.eax);  // 005ADD46 push eax
    W32(c.esp + 0x1Cu, c.esi);  // 005ADD47 mov [esp+0x1C], esi
    CallAt(c, 0x0011A7D0, 0x005ADD50);  // 005ADD4B call 0x0011A7D0
    c.esp = c.esp + 0x8u;  // 005ADD50 add esp, 0x08
    c.ecx = c.esp;  // 005ADD53 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 005ADD55 mov [esp+0x38], esp
    Push(c, c.eax);  // 005ADD59 push eax
    W8(c.esp + 0x358u, uint8_t(0x2u));  // 005ADD5A mov byte ptr [esp+0x358], 0x02
    CallAt(c, 0x0011D5E0, 0x005ADD67);  // 005ADD62 call 0x0011D5E0
    Push(c, c.esi);  // 005ADD67 push esi
    CallAt(c, R32(0x922B54u), 0x005ADD6E);  // 005ADD68 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005ADD6E add esp, 0x08
    c.ecx = c.esp + 0x140u;  // 005ADD71 lea ecx, [esp+0x140]
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005ADD78 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005ADD85);  // 005ADD80 call 0x0011D640
    Push(c, 0x83AB98u);  // 005ADD85 push 0x83AB98
    c.ecx = c.esp + 0x194u;  // 005ADD8A lea ecx, [esp+0x194]
    CallAt(c, 0x0011EB50, 0x005ADD96);  // 005ADD91 call 0x0011EB50
    c.esi = c.eax;  // 005ADD96 mov esi, eax
    ua = c.ebp; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x350u, uint8_t(0x3u));  // 005ADD9C mov byte ptr [esp+0x350], 0x03
    if (ua < ub) {  // 005ADDA4 jnb 0x005ADDAC
        c.eax = R32(c.esp + 0x14u);  // 005ADDA6 mov eax, [esp+0x14]
        goto loc_005ADDCB;  // 005ADDAA jmp 0x005ADDCB
    }
    c.ecx = c.ebp + 0x4u;  // 005ADDAC lea ecx, [ebp+0x04]
    Push(c, c.ecx);  // 005ADDAF push ecx
    c.edx = c.ebp + 0x1u;  // 005ADDB0 lea edx, [ebp+0x01]
    Push(c, c.edx);  // 005ADDB3 push edx
    c.ecx = c.esp + 0x2Cu;  // 005ADDB4 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045CDE0, 0x005ADDBD);  // 005ADDB8 call 0x0045CDE0
    c.eax = R32(c.esp + 0x24u);  // 005ADDBD mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x30u);  // 005ADDC1 mov ecx, [esp+0x30]
    c.eax = c.eax + c.ecx;  // 005ADDC5 add eax, ecx
    W32(c.esp + 0x14u, c.eax);  // 005ADDC7 mov [esp+0x14], eax
loc_005ADDCB:
    Push(c, 0x0u);  // 005ADDCB push 0x00
    Push(c, c.eax);  // 005ADDCD push eax
    Push(c, c.esi);  // 005ADDCE push esi
    CallAt(c, R32(0x9222F0u), 0x005ADDD5);  // 005ADDCF call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005ADDD5 add esp, 0x0C
    c.ecx = c.esp + 0x190u;  // 005ADDD8 lea ecx, [esp+0x190]
    c.ebx = c.eax;  // 005ADDDF mov ebx, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005ADDE1 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005ADDEE);  // 005ADDE9 call 0x0011D640
    c.esi = R32(0x921E54u);  // 005ADDEE mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005ADDF4 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005ADDFA add esi, 0xDA4
    if (c.ebp == 0) {  // 005ADE02 jnz 0x005ADE1E
        if (c.eax <= 0x11u) {  // 005ADE07 jnbe 0x005ADE14
            Push(c, 0x15u);  // 005ADE09 push 0x15
            Push(c, 0x12u);  // 005ADE0B push 0x12
            c.ecx = c.esi;  // 005ADE0D mov ecx, esi
            CallAt(c, 0x0045C2E0, 0x005ADE14);  // 005ADE0F call 0x0045C2E0
        }
        c.eax = R32(c.esi);  // 005ADE14 mov eax, [esi]
        c.eax = c.eax + 0x44u;  // 005ADE16 add eax, 0x44
        Push(c, 0x0u);  // 005ADE19 push 0x00
        Push(c, c.eax);  // 005ADE1B push eax
        goto loc_005ADE32;  // 005ADE1C jmp 0x005ADE32
    }
    if (int32_t(c.eax) == 0) {  // 005ADE20 jnbe 0x005ADE2D
        Push(c, 0x4u);  // 005ADE22 push 0x04
        Push(c, 0x1u);  // 005ADE24 push 0x01
        c.ecx = c.esi;  // 005ADE26 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005ADE2D);  // 005ADE28 call 0x0045C2E0
    }
    c.esi = R32(c.esi);  // 005ADE2D mov esi, [esi]
    Push(c, 0x0u);  // 005ADE2F push 0x00
    Push(c, c.esi);  // 005ADE31 push esi
loc_005ADE32:
    Push(c, c.ebx);  // 005ADE32 push ebx
    CallAt(c, R32(0x922548u), 0x005ADE39);  // 005ADE33 call [0x00922548]
    c.edx = R32(c.esp + 0x1Cu);  // 005ADE39 mov edx, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 005ADE3D add esp, 0x0C
    Push(c, c.edx);  // 005ADE40 push edx
    Push(c, c.ebx);  // 005ADE41 push ebx
    CallAt(c, R32(0x9224FCu), 0x005ADE48);  // 005ADE42 call [0x009224FC]
    c.esi = R32(0x921E54u);  // 005ADE48 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB40u);  // 005ADE4E mov eax, [esi+0xB40]
    c.esi = c.esi + 0xB38u;  // 005ADE54 add esi, 0xB38
    c.esp = c.esp + 0x8u;  // 005ADE5A add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 005ADE5F jnbe 0x005ADE6C
        Push(c, 0x4u);  // 005ADE61 push 0x04
        Push(c, 0x1u);  // 005ADE63 push 0x01
        c.ecx = c.esi;  // 005ADE65 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005ADE6C);  // 005ADE67 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 005ADE6C mov esi, [esi]
    Push(c, c.ebx);  // 005ADE6E push ebx
    CallAt(c, 0x0011DB20, 0x005ADE74);  // 005ADE6F call 0x0011DB20
    c.edi = c.eax;  // 005ADE74 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005ADE76 add esp, 0x04
    if (c.edi == 0) {  // 005ADE7B jnz 0x005ADE82
        c.edi = 0x922E94u;  // 005ADE7D mov edi, 0x922E94
    }
    Push(c, 0x96613D9Eu);  // 005ADE82 push 0x96613D9E
    c.ecx = c.edi;  // 005ADE87 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005ADE8E);  // 005ADE89 call 0x0011DB70
    if (c.eax == 0) {  // 005ADE90 jnz 0x005ADEB7
        LoadSS(c, 0, R32(0x922EACu));  // 005ADE92 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x150u, c.xmm[0].u[0]);  // 005ADE9A movss [esp+0x150], xmm0
        c.eax = R32(c.esp + 0x150u);  // 005ADEA3 mov eax, [esp+0x150]
        Push(c, c.eax);  // 005ADEAA push eax
        Push(c, 0x96613D9Eu);  // 005ADEAB push 0x96613D9E
        c.ecx = c.edi;  // 005ADEB0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005ADEB7);  // 005ADEB2 call 0x0011EA10
    }
    c.ecx = R32(c.esi);  // 005ADEB7 mov ecx, [esi]
    Push(c, c.ebx);  // 005ADEB9 push ebx
    W32(c.eax, c.ecx);  // 005ADEBA mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x005ADEC1);  // 005ADEBC call 0x0011DB20
    c.esi = c.eax;  // 005ADEC1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005ADEC3 add esp, 0x04
    if (c.esi == 0) {  // 005ADEC8 jnz 0x005ADECF
        c.esi = 0x922E94u;  // 005ADECA mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 005ADECF push 0xC51BB6D1
    c.ecx = c.esi;  // 005ADED4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005ADEDB);  // 005ADED6 call 0x0011DB70
    if (c.eax == 0) {  // 005ADEDD jnz 0x005ADEF1
        c.eax = R32(0x922EC0u);  // 005ADEDF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005ADEE4 push eax
        Push(c, 0xC51BB6D1u);  // 005ADEE5 push 0xC51BB6D1
        c.ecx = c.esi;  // 005ADEEA mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005ADEF1);  // 005ADEEC call 0x0011EA10
    }
    Push(c, c.ebx);  // 005ADEF1 push ebx
    W32(c.eax, 0x0u);  // 005ADEF2 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x005ADEFD);  // 005ADEF8 call 0x0011DB20
    c.esi = c.eax;  // 005ADEFD mov esi, eax
    c.esp = c.esp + 0x4u;  // 005ADEFF add esp, 0x04
    if (c.esi == 0) {  // 005ADF04 jnz 0x005ADF0B
        c.esi = 0x922E94u;  // 005ADF06 mov esi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 005ADF0B push 0xA6289AC2
    c.ecx = c.esi;  // 005ADF10 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005ADF17);  // 005ADF12 call 0x0011DB70
    if (c.eax == 0) {  // 005ADF19 jnz 0x005ADF28
        Push(c, c.eax);  // 005ADF1B push eax
        Push(c, 0xA6289AC2u);  // 005ADF1C push 0xA6289AC2
        c.ecx = c.esi;  // 005ADF21 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005ADF28);  // 005ADF23 call 0x0011EA10
    }
    c.edi = R32(c.esp + 0x10u);  // 005ADF28 mov edi, [esp+0x10]
    Push(c, c.ebx);  // 005ADF2C push ebx
    W32(c.eax, c.edi);  // 005ADF2D mov [eax], edi
    CallAt(c, 0x0011DB20, 0x005ADF34);  // 005ADF2F call 0x0011DB20
    c.esi = c.eax;  // 005ADF34 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005ADF36 add esp, 0x04
    if (c.esi == 0) {  // 005ADF3B jnz 0x005ADF42
        c.esi = 0x922E94u;  // 005ADF3D mov esi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 005ADF42 push 0x890B89DE
    c.ecx = c.esi;  // 005ADF47 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005ADF4E);  // 005ADF49 call 0x0011DB70
    if (c.eax == 0) {  // 005ADF50 jnz 0x005ADF64
        c.eax = R32(0x922EC0u);  // 005ADF52 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005ADF57 push eax
        Push(c, 0x890B89DEu);  // 005ADF58 push 0x890B89DE
        c.ecx = c.esi;  // 005ADF5D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005ADF64);  // 005ADF5F call 0x0011EA10
    }
    Push(c, c.edi);  // 005ADF64 push edi
    W32(c.eax, 0x0u);  // 005ADF65 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x005ADF70);  // 005ADF6B call 0x0011DB20
    c.esi = c.eax;  // 005ADF70 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005ADF72 add esp, 0x04
    if (c.esi == 0) {  // 005ADF77 jnz 0x005ADF7E
        c.esi = 0x922E94u;  // 005ADF79 mov esi, 0x922E94
    }
    Push(c, 0x36B205u);  // 005ADF7E push 0x36B205
    c.ecx = c.esi;  // 005ADF83 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005ADF8A);  // 005ADF85 call 0x0011DB70
    if (c.eax == 0) {  // 005ADF8C jnz 0x005ADF9B
        Push(c, c.eax);  // 005ADF8E push eax
        Push(c, 0x36B205u);  // 005ADF8F push 0x36B205
        c.ecx = c.esi;  // 005ADF94 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005ADF9B);  // 005ADF96 call 0x0011EA10
    }
    Push(c, 0x83AB98u);  // 005ADF9B push 0x83AB98
    c.ecx = c.esp + 0x1BCu;  // 005ADFA0 lea ecx, [esp+0x1BC]
    W32(c.eax, c.ebx);  // 005ADFA7 mov [eax], ebx
    CallAt(c, 0x0011EB50, 0x005ADFAE);  // 005ADFA9 call 0x0011EB50
    c.esi = c.eax;  // 005ADFAE mov esi, eax
    ua = c.ebp; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x350u, uint8_t(0x4u));  // 005ADFB4 mov byte ptr [esp+0x350], 0x04
    if (ua < ub) {  // 005ADFBC jnb 0x005ADFC4
        c.eax = R32(c.esp + 0x14u);  // 005ADFBE mov eax, [esp+0x14]
        goto loc_005ADFE4;  // 005ADFC2 jmp 0x005ADFE4
    }
    c.edx = c.ebp + 0x4u;  // 005ADFC4 lea edx, [ebp+0x04]
    Push(c, c.edx);  // 005ADFC7 push edx
    c.eax = c.ebp + 0x1u;  // 005ADFC8 lea eax, [ebp+0x01]
    Push(c, c.eax);  // 005ADFCB push eax
    c.ecx = c.esp + 0x2Cu;  // 005ADFCC lea ecx, [esp+0x2C]
    CallAt(c, 0x0045CDE0, 0x005ADFD5);  // 005ADFD0 call 0x0045CDE0
    c.ecx = R32(c.esp + 0x24u);  // 005ADFD5 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x30u);  // 005ADFD9 mov edx, [esp+0x30]
    c.eax = c.edx + c.ecx * 1;  // 005ADFDD lea eax, [edx+ecx*1]
    W32(c.esp + 0x14u, c.eax);  // 005ADFE0 mov [esp+0x14], eax
loc_005ADFE4:
    Push(c, 0x0u);  // 005ADFE4 push 0x00
    Push(c, c.eax);  // 005ADFE6 push eax
    Push(c, c.esi);  // 005ADFE7 push esi
    CallAt(c, R32(0x9222F0u), 0x005ADFEE);  // 005ADFE8 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005ADFEE add esp, 0x0C
    c.ecx = c.esp + 0x1B8u;  // 005ADFF1 lea ecx, [esp+0x1B8]
    c.ebx = c.eax;  // 005ADFF8 mov ebx, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005ADFFA mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AE007);  // 005AE002 call 0x0011D640
    c.esi = R32(0x921E54u);  // 005AE007 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AE00D mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AE013 add esi, 0xDA4
    if (c.ebp == 0) {  // 005AE01B jnz 0x005AE034
        if (c.eax <= 0x12u) {  // 005AE020 jnbe 0x005AE02D
            Push(c, 0x16u);  // 005AE022 push 0x16
            Push(c, 0x13u);  // 005AE024 push 0x13
            c.ecx = c.esi;  // 005AE026 mov ecx, esi
            CallAt(c, 0x0045C2E0, 0x005AE02D);  // 005AE028 call 0x0045C2E0
        }
        c.eax = R32(c.esi);  // 005AE02D mov eax, [esi]
        c.eax = c.eax + 0x48u;  // 005AE02F add eax, 0x48
        goto loc_005AE049;  // 005AE032 jmp 0x005AE049
    }
    if (c.eax <= 0x1u) {  // 005AE037 jnbe 0x005AE044
        Push(c, 0x5u);  // 005AE039 push 0x05
        Push(c, 0x2u);  // 005AE03B push 0x02
        c.ecx = c.esi;  // 005AE03D mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AE044);  // 005AE03F call 0x0045C2E0
    }
    c.eax = R32(c.esi);  // 005AE044 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 005AE046 add eax, 0x04
loc_005AE049:
    Push(c, 0x0u);  // 005AE049 push 0x00
    Push(c, c.eax);  // 005AE04B push eax
    Push(c, c.ebx);  // 005AE04C push ebx
    CallAt(c, R32(0x922548u), 0x005AE053);  // 005AE04D call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005AE053 add esp, 0x0C
    Push(c, c.edi);  // 005AE056 push edi
    Push(c, c.ebx);  // 005AE057 push ebx
    CallAt(c, R32(0x9224FCu), 0x005AE05E);  // 005AE058 call [0x009224FC]
    Push(c, 0xF423Fu);  // 005AE05E push 0xF423F
    Push(c, c.ebx);  // 005AE063 push ebx
    CallAt(c, R32(0x922B94u), 0x005AE06A);  // 005AE064 call [0x00922B94]
    c.esi = R32(0x921E54u);  // 005AE06A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB40u);  // 005AE070 mov eax, [esi+0xB40]
    c.esi = c.esi + 0xB38u;  // 005AE076 add esi, 0xB38
    c.esp = c.esp + 0x10u;  // 005AE07C add esp, 0x10
    if (c.eax <= 0x1u) {  // 005AE082 jnbe 0x005AE08F
        Push(c, 0x5u);  // 005AE084 push 0x05
        Push(c, 0x2u);  // 005AE086 push 0x02
        c.ecx = c.esi;  // 005AE088 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005AE08F);  // 005AE08A call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 005AE08F mov esi, [esi]
    Push(c, c.ebx);  // 005AE091 push ebx
    c.esi = c.esi + 0x4u;  // 005AE092 add esi, 0x04
    CallAt(c, 0x0011DB20, 0x005AE09A);  // 005AE095 call 0x0011DB20
    c.edi = c.eax;  // 005AE09A mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AE09C add esp, 0x04
    if (c.edi == 0) {  // 005AE0A1 jnz 0x005AE0A8
        c.edi = 0x922E94u;  // 005AE0A3 mov edi, 0x922E94
    }
    Push(c, 0x96613D9Eu);  // 005AE0A8 push 0x96613D9E
    c.ecx = c.edi;  // 005AE0AD mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AE0B4);  // 005AE0AF call 0x0011DB70
    if (c.eax == 0) {  // 005AE0B6 jnz 0x005AE0DD
        LoadSS(c, 0, R32(0x922EACu));  // 005AE0B8 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 005AE0C0 movss [esp+0xE4], xmm0
        c.eax = R32(c.esp + 0xE4u);  // 005AE0C9 mov eax, [esp+0xE4]
        Push(c, c.eax);  // 005AE0D0 push eax
        Push(c, 0x96613D9Eu);  // 005AE0D1 push 0x96613D9E
        c.ecx = c.edi;  // 005AE0D6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AE0DD);  // 005AE0D8 call 0x0011EA10
    }
    c.ecx = R32(c.esi);  // 005AE0DD mov ecx, [esi]
    Push(c, c.ebx);  // 005AE0DF push ebx
    W32(c.eax, c.ecx);  // 005AE0E0 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x005AE0E7);  // 005AE0E2 call 0x0011DB20
    c.esi = c.eax;  // 005AE0E7 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AE0E9 add esp, 0x04
    if (c.esi == 0) {  // 005AE0EE jnz 0x005AE0F5
        c.esi = 0x922E94u;  // 005AE0F0 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 005AE0F5 push 0xC51BB6D1
    c.ecx = c.esi;  // 005AE0FA mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AE101);  // 005AE0FC call 0x0011DB70
    if (c.eax == 0) {  // 005AE103 jnz 0x005AE117
        c.eax = R32(0x922EC0u);  // 005AE105 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AE10A push eax
        Push(c, 0xC51BB6D1u);  // 005AE10B push 0xC51BB6D1
        c.ecx = c.esi;  // 005AE110 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AE117);  // 005AE112 call 0x0011EA10
    }
    Push(c, c.ebx);  // 005AE117 push ebx
    W32(c.eax, 0x1u);  // 005AE118 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x005AE123);  // 005AE11E call 0x0011DB20
    c.esi = c.eax;  // 005AE123 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AE125 add esp, 0x04
    if (c.esi == 0) {  // 005AE12A jnz 0x005AE131
        c.esi = 0x922E94u;  // 005AE12C mov esi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 005AE131 push 0xA6289AC2
    c.ecx = c.esi;  // 005AE136 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AE13D);  // 005AE138 call 0x0011DB70
    if (c.eax == 0) {  // 005AE13F jnz 0x005AE14E
        Push(c, c.eax);  // 005AE141 push eax
        Push(c, 0xA6289AC2u);  // 005AE142 push 0xA6289AC2
        c.ecx = c.esi;  // 005AE147 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AE14E);  // 005AE149 call 0x0011EA10
    }
    c.edi = R32(c.esp + 0x10u);  // 005AE14E mov edi, [esp+0x10]
    Push(c, c.ebx);  // 005AE152 push ebx
    W32(c.eax, c.edi);  // 005AE153 mov [eax], edi
    CallAt(c, 0x0011DB20, 0x005AE15A);  // 005AE155 call 0x0011DB20
    c.esi = c.eax;  // 005AE15A mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AE15C add esp, 0x04
    if (c.esi == 0) {  // 005AE161 jnz 0x005AE168
        c.esi = 0x922E94u;  // 005AE163 mov esi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 005AE168 push 0x890B89DE
    c.ecx = c.esi;  // 005AE16D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AE174);  // 005AE16F call 0x0011DB70
    if (c.eax == 0) {  // 005AE176 jnz 0x005AE18A
        c.eax = R32(0x922EC0u);  // 005AE178 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AE17D push eax
        Push(c, 0x890B89DEu);  // 005AE17E push 0x890B89DE
        c.ecx = c.esi;  // 005AE183 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AE18A);  // 005AE185 call 0x0011EA10
    }
    Push(c, c.edi);  // 005AE18A push edi
    W32(c.eax, 0x0u);  // 005AE18B mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x005AE196);  // 005AE191 call 0x0011DB20
    c.esi = c.eax;  // 005AE196 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AE198 add esp, 0x04
    if (c.esi == 0) {  // 005AE19D jnz 0x005AE1A4
        c.esi = 0x922E94u;  // 005AE19F mov esi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 005AE1A4 push 0x6FA29A7
    c.ecx = c.esi;  // 005AE1A9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AE1B0);  // 005AE1AB call 0x0011DB70
    if (c.eax == 0) {  // 005AE1B2 jnz 0x005AE1C1
        Push(c, c.eax);  // 005AE1B4 push eax
        Push(c, 0x6FA29A7u);  // 005AE1B5 push 0x6FA29A7
        c.ecx = c.esi;  // 005AE1BA mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AE1C1);  // 005AE1BC call 0x0011EA10
    }
    Push(c, 0x83AB98u);  // 005AE1C1 push 0x83AB98
    c.ecx = c.esp + 0x198u;  // 005AE1C6 lea ecx, [esp+0x198]
    W32(c.eax, c.ebx);  // 005AE1CD mov [eax], ebx
    CallAt(c, 0x0011EB50, 0x005AE1D4);  // 005AE1CF call 0x0011EB50
    c.esi = c.eax;  // 005AE1D4 mov esi, eax
    ua = c.ebp; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x350u, uint8_t(0x5u));  // 005AE1DA mov byte ptr [esp+0x350], 0x05
    if (ua < ub) {  // 005AE1E2 jnb 0x005AE1EA
        c.eax = R32(c.esp + 0x14u);  // 005AE1E4 mov eax, [esp+0x14]
        goto loc_005AE20A;  // 005AE1E8 jmp 0x005AE20A
    }
    c.edx = c.ebp + 0x4u;  // 005AE1EA lea edx, [ebp+0x04]
    Push(c, c.edx);  // 005AE1ED push edx
    c.eax = c.ebp + 0x1u;  // 005AE1EE lea eax, [ebp+0x01]
    Push(c, c.eax);  // 005AE1F1 push eax
    c.ecx = c.esp + 0x2Cu;  // 005AE1F2 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045CDE0, 0x005AE1FB);  // 005AE1F6 call 0x0045CDE0
    c.ecx = R32(c.esp + 0x24u);  // 005AE1FB mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x30u);  // 005AE1FF mov edx, [esp+0x30]
    c.eax = c.edx + c.ecx * 1;  // 005AE203 lea eax, [edx+ecx*1]
    W32(c.esp + 0x14u, c.eax);  // 005AE206 mov [esp+0x14], eax
loc_005AE20A:
    Push(c, 0x0u);  // 005AE20A push 0x00
    Push(c, c.eax);  // 005AE20C push eax
    Push(c, c.esi);  // 005AE20D push esi
    CallAt(c, R32(0x9222F0u), 0x005AE214);  // 005AE20E call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005AE214 add esp, 0x0C
    c.ecx = c.esp + 0x194u;  // 005AE217 lea ecx, [esp+0x194]
    c.ebx = c.eax;  // 005AE21E mov ebx, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AE220 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AE22D);  // 005AE228 call 0x0011D640
    c.esi = R32(0x921E54u);  // 005AE22D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AE233 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AE239 add esi, 0xDA4
    if (c.ebp == 0) {  // 005AE241 jnz 0x005AE25A
        if (c.eax <= 0x13u) {  // 005AE246 jnbe 0x005AE253
            Push(c, 0x17u);  // 005AE248 push 0x17
            Push(c, 0x14u);  // 005AE24A push 0x14
            c.ecx = c.esi;  // 005AE24C mov ecx, esi
            CallAt(c, 0x0045C2E0, 0x005AE253);  // 005AE24E call 0x0045C2E0
        }
        c.eax = R32(c.esi);  // 005AE253 mov eax, [esi]
        c.eax = c.eax + 0x4Cu;  // 005AE255 add eax, 0x4C
        goto loc_005AE26F;  // 005AE258 jmp 0x005AE26F
    }
    if (c.eax <= 0x2u) {  // 005AE25D jnbe 0x005AE26A
        Push(c, 0x6u);  // 005AE25F push 0x06
        Push(c, 0x3u);  // 005AE261 push 0x03
        c.ecx = c.esi;  // 005AE263 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AE26A);  // 005AE265 call 0x0045C2E0
    }
    c.eax = R32(c.esi);  // 005AE26A mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005AE26C add eax, 0x08
loc_005AE26F:
    Push(c, 0x0u);  // 005AE26F push 0x00
    Push(c, c.eax);  // 005AE271 push eax
    Push(c, c.ebx);  // 005AE272 push ebx
    CallAt(c, R32(0x922548u), 0x005AE279);  // 005AE273 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005AE279 add esp, 0x0C
    Push(c, c.edi);  // 005AE27C push edi
    Push(c, c.ebx);  // 005AE27D push ebx
    CallAt(c, R32(0x9224FCu), 0x005AE284);  // 005AE27E call [0x009224FC]
    Push(c, 0xF423Fu);  // 005AE284 push 0xF423F
    Push(c, c.ebx);  // 005AE289 push ebx
    CallAt(c, R32(0x922B94u), 0x005AE290);  // 005AE28A call [0x00922B94]
    c.esi = R32(0x921E54u);  // 005AE290 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB40u);  // 005AE296 mov eax, [esi+0xB40]
    c.esi = c.esi + 0xB38u;  // 005AE29C add esi, 0xB38
    c.esp = c.esp + 0x10u;  // 005AE2A2 add esp, 0x10
    if (c.eax <= 0x2u) {  // 005AE2A8 jnbe 0x005AE2B5
        Push(c, 0x6u);  // 005AE2AA push 0x06
        Push(c, 0x3u);  // 005AE2AC push 0x03
        c.ecx = c.esi;  // 005AE2AE mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005AE2B5);  // 005AE2B0 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 005AE2B5 mov esi, [esi]
    Push(c, c.ebx);  // 005AE2B7 push ebx
    c.esi = c.esi + 0x8u;  // 005AE2B8 add esi, 0x08
    CallAt(c, 0x0011DB20, 0x005AE2C0);  // 005AE2BB call 0x0011DB20
    c.edi = c.eax;  // 005AE2C0 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AE2C2 add esp, 0x04
    if (c.edi == 0) {  // 005AE2C7 jnz 0x005AE2CE
        c.edi = 0x922E94u;  // 005AE2C9 mov edi, 0x922E94
    }
    Push(c, 0x96613D9Eu);  // 005AE2CE push 0x96613D9E
    c.ecx = c.edi;  // 005AE2D3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AE2DA);  // 005AE2D5 call 0x0011DB70
    if (c.eax == 0) {  // 005AE2DC jnz 0x005AE303
        LoadSS(c, 0, R32(0x922EACu));  // 005AE2DE movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x160u, c.xmm[0].u[0]);  // 005AE2E6 movss [esp+0x160], xmm0
        c.eax = R32(c.esp + 0x160u);  // 005AE2EF mov eax, [esp+0x160]
        Push(c, c.eax);  // 005AE2F6 push eax
        Push(c, 0x96613D9Eu);  // 005AE2F7 push 0x96613D9E
        c.ecx = c.edi;  // 005AE2FC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AE303);  // 005AE2FE call 0x0011EA10
    }
    c.ecx = R32(c.esi);  // 005AE303 mov ecx, [esi]
    Push(c, c.ebx);  // 005AE305 push ebx
    W32(c.eax, c.ecx);  // 005AE306 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x005AE30D);  // 005AE308 call 0x0011DB20
    c.esi = c.eax;  // 005AE30D mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AE30F add esp, 0x04
    if (c.esi == 0) {  // 005AE314 jnz 0x005AE31B
        c.esi = 0x922E94u;  // 005AE316 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 005AE31B push 0xC51BB6D1
    c.ecx = c.esi;  // 005AE320 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AE327);  // 005AE322 call 0x0011DB70
    if (c.eax == 0) {  // 005AE329 jnz 0x005AE33D
        c.eax = R32(0x922EC0u);  // 005AE32B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AE330 push eax
        Push(c, 0xC51BB6D1u);  // 005AE331 push 0xC51BB6D1
        c.ecx = c.esi;  // 005AE336 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AE33D);  // 005AE338 call 0x0011EA10
    }
    Push(c, c.ebx);  // 005AE33D push ebx
    W32(c.eax, 0x2u);  // 005AE33E mov dword ptr [eax], 0x02
    CallAt(c, 0x0011DB20, 0x005AE349);  // 005AE344 call 0x0011DB20
    c.esi = c.eax;  // 005AE349 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AE34B add esp, 0x04
    if (c.esi == 0) {  // 005AE350 jnz 0x005AE357
        c.esi = 0x922E94u;  // 005AE352 mov esi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 005AE357 push 0xA6289AC2
    c.ecx = c.esi;  // 005AE35C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AE363);  // 005AE35E call 0x0011DB70
    if (c.eax == 0) {  // 005AE365 jnz 0x005AE374
        Push(c, c.eax);  // 005AE367 push eax
        Push(c, 0xA6289AC2u);  // 005AE368 push 0xA6289AC2
        c.ecx = c.esi;  // 005AE36D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AE374);  // 005AE36F call 0x0011EA10
    }
    c.edi = R32(c.esp + 0x10u);  // 005AE374 mov edi, [esp+0x10]
    Push(c, c.ebx);  // 005AE378 push ebx
    W32(c.eax, c.edi);  // 005AE379 mov [eax], edi
    CallAt(c, 0x0011DB20, 0x005AE380);  // 005AE37B call 0x0011DB20
    c.esi = c.eax;  // 005AE380 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AE382 add esp, 0x04
    if (c.esi == 0) {  // 005AE387 jnz 0x005AE38E
        c.esi = 0x922E94u;  // 005AE389 mov esi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 005AE38E push 0x890B89DE
    c.ecx = c.esi;  // 005AE393 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AE39A);  // 005AE395 call 0x0011DB70
    if (c.eax == 0) {  // 005AE39C jnz 0x005AE3B0
        c.eax = R32(0x922EC0u);  // 005AE39E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AE3A3 push eax
        Push(c, 0x890B89DEu);  // 005AE3A4 push 0x890B89DE
        c.ecx = c.esi;  // 005AE3A9 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AE3B0);  // 005AE3AB call 0x0011EA10
    }
    Push(c, c.edi);  // 005AE3B0 push edi
    W32(c.eax, 0x0u);  // 005AE3B1 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x005AE3BC);  // 005AE3B7 call 0x0011DB20
    c.esi = c.eax;  // 005AE3BC mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AE3BE add esp, 0x04
    if (c.esi == 0) {  // 005AE3C3 jnz 0x005AE3CA
        c.esi = 0x922E94u;  // 005AE3C5 mov esi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 005AE3CA push 0x71A29A7
    c.ecx = c.esi;  // 005AE3CF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AE3D6);  // 005AE3D1 call 0x0011DB70
    if (c.eax == 0) {  // 005AE3D8 jnz 0x005AE3E7
        Push(c, c.eax);  // 005AE3DA push eax
        Push(c, 0x71A29A7u);  // 005AE3DB push 0x71A29A7
        c.ecx = c.esi;  // 005AE3E0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AE3E7);  // 005AE3E2 call 0x0011EA10
    }
    Push(c, 0x83AB98u);  // 005AE3E7 push 0x83AB98
    c.ecx = c.esp + 0xC4u;  // 005AE3EC lea ecx, [esp+0xC4]
    W32(c.eax, c.ebx);  // 005AE3F3 mov [eax], ebx
    CallAt(c, 0x0011EB50, 0x005AE3FA);  // 005AE3F5 call 0x0011EB50
    c.esi = c.eax;  // 005AE3FA mov esi, eax
    ua = c.ebp; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x350u, uint8_t(0x6u));  // 005AE400 mov byte ptr [esp+0x350], 0x06
    if (ua < ub) {  // 005AE408 jnb 0x005AE410
        c.eax = R32(c.esp + 0x14u);  // 005AE40A mov eax, [esp+0x14]
        goto loc_005AE42C;  // 005AE40E jmp 0x005AE42C
    }
    c.edx = c.ebp + 0x4u;  // 005AE410 lea edx, [ebp+0x04]
    Push(c, c.edx);  // 005AE413 push edx
    c.eax = c.ebp + 0x1u;  // 005AE414 lea eax, [ebp+0x01]
    Push(c, c.eax);  // 005AE417 push eax
    c.ecx = c.esp + 0x2Cu;  // 005AE418 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045CDE0, 0x005AE421);  // 005AE41C call 0x0045CDE0
    c.ecx = R32(c.esp + 0x24u);  // 005AE421 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x30u);  // 005AE425 mov edx, [esp+0x30]
    c.eax = c.edx + c.ecx * 1;  // 005AE429 lea eax, [edx+ecx*1]
loc_005AE42C:
    Push(c, 0x0u);  // 005AE42C push 0x00
    Push(c, c.eax);  // 005AE42E push eax
    Push(c, c.esi);  // 005AE42F push esi
    CallAt(c, R32(0x9222F0u), 0x005AE436);  // 005AE430 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005AE436 add esp, 0x0C
    c.ecx = c.esp + 0xC0u;  // 005AE439 lea ecx, [esp+0xC0]
    c.esi = c.eax;  // 005AE440 mov esi, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AE442 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AE44F);  // 005AE44A call 0x0011D640
    c.edi = R32(0x921E54u);  // 005AE44F mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDACu);  // 005AE455 mov eax, [edi+0xDAC]
    c.edi = c.edi + 0xDA4u;  // 005AE45B add edi, 0xDA4
    if (c.ebp == 0) {  // 005AE463 jnz 0x005AE47C
        if (c.eax <= 0x14u) {  // 005AE468 jnbe 0x005AE475
            Push(c, 0x18u);  // 005AE46A push 0x18
            Push(c, 0x15u);  // 005AE46C push 0x15
            c.ecx = c.edi;  // 005AE46E mov ecx, edi
            CallAt(c, 0x0045C2E0, 0x005AE475);  // 005AE470 call 0x0045C2E0
        }
        c.eax = R32(c.edi);  // 005AE475 mov eax, [edi]
        c.eax = c.eax + 0x50u;  // 005AE477 add eax, 0x50
        goto loc_005AE491;  // 005AE47A jmp 0x005AE491
    }
    if (c.eax <= 0x3u) {  // 005AE47F jnbe 0x005AE48C
        Push(c, 0x7u);  // 005AE481 push 0x07
        Push(c, 0x4u);  // 005AE483 push 0x04
        c.ecx = c.edi;  // 005AE485 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x005AE48C);  // 005AE487 call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 005AE48C mov eax, [edi]
    c.eax = c.eax + 0xCu;  // 005AE48E add eax, 0x0C
loc_005AE491:
    Push(c, 0x0u);  // 005AE491 push 0x00
    Push(c, c.eax);  // 005AE493 push eax
    Push(c, c.esi);  // 005AE494 push esi
    CallAt(c, R32(0x922548u), 0x005AE49B);  // 005AE495 call [0x00922548]
    c.ebp = R32(c.esp + 0x1Cu);  // 005AE49B mov ebp, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 005AE49F add esp, 0x0C
    Push(c, c.ebp);  // 005AE4A2 push ebp
    Push(c, c.esi);  // 005AE4A3 push esi
    CallAt(c, R32(0x9224FCu), 0x005AE4AA);  // 005AE4A4 call [0x009224FC]
    c.edi = R32(0x921E54u);  // 005AE4AA mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xB40u);  // 005AE4B0 mov eax, [edi+0xB40]
    c.edi = c.edi + 0xB38u;  // 005AE4B6 add edi, 0xB38
    c.esp = c.esp + 0x8u;  // 005AE4BC add esp, 0x08
    if (c.eax <= 0x3u) {  // 005AE4C2 jnbe 0x005AE4CF
        Push(c, 0x7u);  // 005AE4C4 push 0x07
        Push(c, 0x4u);  // 005AE4C6 push 0x04
        c.ecx = c.edi;  // 005AE4C8 mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x005AE4CF);  // 005AE4CA call 0x0045CAD0
    }
    c.edi = R32(c.edi);  // 005AE4CF mov edi, [edi]
    Push(c, c.esi);  // 005AE4D1 push esi
    c.edi = c.edi + 0xCu;  // 005AE4D2 add edi, 0x0C
    CallAt(c, 0x0011DB20, 0x005AE4DA);  // 005AE4D5 call 0x0011DB20
    c.ebx = c.eax;  // 005AE4DA mov ebx, eax
    c.esp = c.esp + 0x4u;  // 005AE4DC add esp, 0x04
    if (c.ebx == 0) {  // 005AE4E1 jnz 0x005AE4E8
        c.ebx = 0x922E94u;  // 005AE4E3 mov ebx, 0x922E94
    }
    Push(c, 0x96613D9Eu);  // 005AE4E8 push 0x96613D9E
    c.ecx = c.ebx;  // 005AE4ED mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x005AE4F4);  // 005AE4EF call 0x0011DB70
    if (c.eax == 0) {  // 005AE4F6 jnz 0x005AE51D
        LoadSS(c, 0, R32(0x922EACu));  // 005AE4F8 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1A4u, c.xmm[0].u[0]);  // 005AE500 movss [esp+0x1A4], xmm0
        c.eax = R32(c.esp + 0x1A4u);  // 005AE509 mov eax, [esp+0x1A4]
        Push(c, c.eax);  // 005AE510 push eax
        Push(c, 0x96613D9Eu);  // 005AE511 push 0x96613D9E
        c.ecx = c.ebx;  // 005AE516 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x005AE51D);  // 005AE518 call 0x0011EA10
    }
    c.ecx = R32(c.edi);  // 005AE51D mov ecx, [edi]
    Push(c, c.esi);  // 005AE51F push esi
    W32(c.eax, c.ecx);  // 005AE520 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x005AE527);  // 005AE522 call 0x0011DB20
    c.edi = c.eax;  // 005AE527 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AE529 add esp, 0x04
    if (c.edi == 0) {  // 005AE52E jnz 0x005AE535
        c.edi = 0x922E94u;  // 005AE530 mov edi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 005AE535 push 0xC51BB6D1
    c.ecx = c.edi;  // 005AE53A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AE541);  // 005AE53C call 0x0011DB70
    if (c.eax == 0) {  // 005AE543 jnz 0x005AE557
        c.eax = R32(0x922EC0u);  // 005AE545 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AE54A push eax
        Push(c, 0xC51BB6D1u);  // 005AE54B push 0xC51BB6D1
        c.ecx = c.edi;  // 005AE550 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AE557);  // 005AE552 call 0x0011EA10
    }
    Push(c, c.esi);  // 005AE557 push esi
    W32(c.eax, 0x3u);  // 005AE558 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011DB20, 0x005AE563);  // 005AE55E call 0x0011DB20
    c.edi = c.eax;  // 005AE563 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AE565 add esp, 0x04
    if (c.edi == 0) {  // 005AE56A jnz 0x005AE571
        c.edi = 0x922E94u;  // 005AE56C mov edi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 005AE571 push 0xA6289AC2
    c.ecx = c.edi;  // 005AE576 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AE57D);  // 005AE578 call 0x0011DB70
    if (c.eax == 0) {  // 005AE57F jnz 0x005AE58E
        Push(c, c.eax);  // 005AE581 push eax
        Push(c, 0xA6289AC2u);  // 005AE582 push 0xA6289AC2
        c.ecx = c.edi;  // 005AE587 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AE58E);  // 005AE589 call 0x0011EA10
    }
    Push(c, c.esi);  // 005AE58E push esi
    W32(c.eax, c.ebp);  // 005AE58F mov [eax], ebp
    CallAt(c, 0x0011DB20, 0x005AE596);  // 005AE591 call 0x0011DB20
    c.edi = c.eax;  // 005AE596 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AE598 add esp, 0x04
    if (c.edi == 0) {  // 005AE59D jnz 0x005AE5A4
        c.edi = 0x922E94u;  // 005AE59F mov edi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 005AE5A4 push 0x890B89DE
    c.ecx = c.edi;  // 005AE5A9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AE5B0);  // 005AE5AB call 0x0011DB70
    if (c.eax == 0) {  // 005AE5B2 jnz 0x005AE5C6
        c.eax = R32(0x922EC0u);  // 005AE5B4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AE5B9 push eax
        Push(c, 0x890B89DEu);  // 005AE5BA push 0x890B89DE
        c.ecx = c.edi;  // 005AE5BF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AE5C6);  // 005AE5C1 call 0x0011EA10
    }
    Push(c, c.ebp);  // 005AE5C6 push ebp
    W32(c.eax, 0x0u);  // 005AE5C7 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x005AE5D2);  // 005AE5CD call 0x0011DB20
    c.edi = c.eax;  // 005AE5D2 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AE5D4 add esp, 0x04
    if (c.edi == 0) {  // 005AE5D9 jnz 0x005AE5E0
        c.edi = 0x922E94u;  // 005AE5DB mov edi, 0x922E94
    }
    Push(c, 0x3B894Cu);  // 005AE5E0 push 0x3B894C
    c.ecx = c.edi;  // 005AE5E5 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AE5EC);  // 005AE5E7 call 0x0011DB70
    if (c.eax == 0) {  // 005AE5EE jnz 0x005AE5FD
        Push(c, c.eax);  // 005AE5F0 push eax
        Push(c, 0x3B894Cu);  // 005AE5F1 push 0x3B894C
        c.ecx = c.edi;  // 005AE5F6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AE5FD);  // 005AE5F8 call 0x0011EA10
    }
    Push(c, 0x808488u);  // 005AE5FD push 0x808488
    c.ecx = c.esp + 0x64u;  // 005AE602 lea ecx, [esp+0x64]
    W32(c.eax, c.esi);  // 005AE606 mov [eax], esi
    CallAt(c, 0x0011EB50, 0x005AE60D);  // 005AE608 call 0x0011EB50
    Push(c, 0x0u);  // 005AE60D push 0x00
    Push(c, 0x0u);  // 005AE60F push 0x00
    Push(c, 0x0u);  // 005AE611 push 0x00
    c.edx = c.esp + 0x6Cu;  // 005AE613 lea edx, [esp+0x6C]
    Push(c, 0xD786B4Cu);  // 005AE617 push 0xD786B4C
    Push(c, c.edx);  // 005AE61C push edx
    W8(c.esp + 0x364u, uint8_t(0x7u));  // 005AE61D mov byte ptr [esp+0x364], 0x07
    CallAt(c, R32(0x9221C4u), 0x005AE62B);  // 005AE625 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005AE62B add esp, 0x14
    c.ecx = c.esp + 0x60u;  // 005AE62E lea ecx, [esp+0x60]
    c.esi = c.eax;  // 005AE632 mov esi, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AE634 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AE641);  // 005AE63C call 0x0011D640
    Push(c, 0x808478u);  // 005AE641 push 0x808478
    c.ecx = c.esp + 0x70u;  // 005AE646 lea ecx, [esp+0x70]
    CallAt(c, 0x0011EB50, 0x005AE64F);  // 005AE64A call 0x0011EB50
    Push(c, 0x0u);  // 005AE64F push 0x00
    Push(c, 0x0u);  // 005AE651 push 0x00
    Push(c, 0x0u);  // 005AE653 push 0x00
    c.eax = c.esp + 0x78u;  // 005AE655 lea eax, [esp+0x78]
    Push(c, 0xD786B4Cu);  // 005AE659 push 0xD786B4C
    Push(c, c.eax);  // 005AE65E push eax
    W8(c.esp + 0x364u, uint8_t(0x8u));  // 005AE65F mov byte ptr [esp+0x364], 0x08
    CallAt(c, R32(0x9221C4u), 0x005AE66D);  // 005AE667 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005AE66D add esp, 0x14
    c.ecx = c.esp + 0x6Cu;  // 005AE670 lea ecx, [esp+0x6C]
    c.edi = c.eax;  // 005AE674 mov edi, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AE676 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AE683);  // 005AE67E call 0x0011D640
    Push(c, 0x808468u);  // 005AE683 push 0x808468
    c.ecx = c.esp + 0x78u;  // 005AE688 lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x005AE691);  // 005AE68C call 0x0011EB50
    Push(c, 0x0u);  // 005AE691 push 0x00
    Push(c, 0x0u);  // 005AE693 push 0x00
    Push(c, 0x0u);  // 005AE695 push 0x00
    c.ecx = c.esp + 0x80u;  // 005AE697 lea ecx, [esp+0x80]
    Push(c, 0xD786B4Cu);  // 005AE69E push 0xD786B4C
    Push(c, c.ecx);  // 005AE6A3 push ecx
    W8(c.esp + 0x364u, uint8_t(0x9u));  // 005AE6A4 mov byte ptr [esp+0x364], 0x09
    CallAt(c, R32(0x9221C4u), 0x005AE6B2);  // 005AE6AC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005AE6B2 add esp, 0x14
    c.ecx = c.esp + 0x74u;  // 005AE6B5 lea ecx, [esp+0x74]
    c.ebp = c.eax;  // 005AE6B9 mov ebp, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AE6BB mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AE6C8);  // 005AE6C3 call 0x0011D640
    Push(c, 0x808458u);  // 005AE6C8 push 0x808458
    c.ecx = c.esp + 0x80u;  // 005AE6CD lea ecx, [esp+0x80]
    CallAt(c, 0x0011EB50, 0x005AE6D9);  // 005AE6D4 call 0x0011EB50
    Push(c, 0x0u);  // 005AE6D9 push 0x00
    Push(c, 0x0u);  // 005AE6DB push 0x00
    Push(c, 0x0u);  // 005AE6DD push 0x00
    c.edx = c.esp + 0x88u;  // 005AE6DF lea edx, [esp+0x88]
    Push(c, 0xD786B4Cu);  // 005AE6E6 push 0xD786B4C
    Push(c, c.edx);  // 005AE6EB push edx
    W8(c.esp + 0x364u, uint8_t(0xAu));  // 005AE6EC mov byte ptr [esp+0x364], 0x0A
    CallAt(c, R32(0x9221C4u), 0x005AE6FA);  // 005AE6F4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005AE6FA add esp, 0x14
    c.ecx = c.esp + 0x7Cu;  // 005AE6FD lea ecx, [esp+0x7C]
    c.ebx = c.eax;  // 005AE701 mov ebx, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AE703 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AE710);  // 005AE70B call 0x0011D640
    Push(c, 0x808448u);  // 005AE710 push 0x808448
    c.ecx = c.esp + 0x88u;  // 005AE715 lea ecx, [esp+0x88]
    CallAt(c, 0x0011EB50, 0x005AE721);  // 005AE71C call 0x0011EB50
    Push(c, 0x0u);  // 005AE721 push 0x00
    Push(c, 0x0u);  // 005AE723 push 0x00
    Push(c, 0x0u);  // 005AE725 push 0x00
    c.eax = c.esp + 0x90u;  // 005AE727 lea eax, [esp+0x90]
    Push(c, 0xD786B4Cu);  // 005AE72E push 0xD786B4C
    Push(c, c.eax);  // 005AE733 push eax
    W8(c.esp + 0x364u, uint8_t(0xBu));  // 005AE734 mov byte ptr [esp+0x364], 0x0B
    CallAt(c, R32(0x9221C4u), 0x005AE742);  // 005AE73C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005AE742 add esp, 0x14
    c.ecx = c.esp + 0x84u;  // 005AE745 lea ecx, [esp+0x84]
    W32(c.esp + 0x30u, c.eax);  // 005AE74C mov [esp+0x30], eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AE750 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AE75D);  // 005AE758 call 0x0011D640
    c.ecx = c.esp + 0x33Cu;  // 005AE75D lea ecx, [esp+0x33C]
    Push(c, c.esi);  // 005AE764 push esi
    Push(c, c.ecx);  // 005AE765 push ecx
    CallAt(c, R32(0x922B20u), 0x005AE76C);  // 005AE766 call [0x00922B20]
    c.edx = R32(c.eax);  // 005AE76C mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AE76E mov ecx, [eax+0x04]
    W32(c.esp + 0xF4u, c.edx);  // 005AE771 mov [esp+0xF4], edx
    c.edx = R32(c.eax + 0x8u);  // 005AE778 mov edx, [eax+0x08]
    c.eax = c.esp + 0x32Cu;  // 005AE77B lea eax, [esp+0x32C]
    Push(c, c.edi);  // 005AE782 push edi
    Push(c, c.eax);  // 005AE783 push eax
    W32(c.esp + 0x100u, c.ecx);  // 005AE784 mov [esp+0x100], ecx
    W32(c.esp + 0x104u, c.edx);  // 005AE78B mov [esp+0x104], edx
    CallAt(c, R32(0x922B20u), 0x005AE798);  // 005AE792 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AE798 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005AE79A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005AE79D mov eax, [eax+0x08]
    W32(c.esp + 0x1B0u, c.eax);  // 005AE7A0 mov [esp+0x1B0], eax
    LoadSS(c, 0, R32(c.esp + 0x1B0u));  // 005AE7A7 movss xmm0, dword ptr [esp+0x1B0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x104u);  // 005AE7B0 subss xmm0, [esp+0x104]
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 005AE7B9 movss [esp+0xE0], xmm0
    W32(c.esp + 0x1ACu, c.edx);  // 005AE7C2 mov [esp+0x1AC], edx
    LoadSS(c, 0, R32(c.esp + 0x1ACu));  // 005AE7C9 movss xmm0, dword ptr [esp+0x1AC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x100u);  // 005AE7D2 subss xmm0, [esp+0x100]
    W32(c.esp + 0x1A8u, c.ecx);  // 005AE7DB mov [esp+0x1A8], ecx
    W32(c.esp + 0x1BCu, c.xmm[0].u[0]);  // 005AE7E2 movss [esp+0x1BC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1A8u));  // 005AE7EB movss xmm0, dword ptr [esp+0x1A8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xFCu);  // 005AE7F4 subss xmm0, [esp+0xFC]
    c.ecx = c.esp + 0x2A4u;  // 005AE7FD lea ecx, [esp+0x2A4]
    Push(c, c.esi);  // 005AE804 push esi
    Push(c, c.ecx);  // 005AE805 push ecx
    W32(c.esp + 0x27Cu, c.xmm[0].u[0]);  // 005AE806 movss [esp+0x27C], xmm0
    CallAt(c, R32(0x922B20u), 0x005AE815);  // 005AE80F call [0x00922B20]
    c.edx = R32(c.eax);  // 005AE815 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AE817 mov ecx, [eax+0x04]
    W32(c.esp + 0x12Cu, c.edx);  // 005AE81A mov [esp+0x12C], edx
    c.edx = R32(c.eax + 0x8u);  // 005AE821 mov edx, [eax+0x08]
    c.eax = c.esp + 0x330u;  // 005AE824 lea eax, [esp+0x330]
    Push(c, c.ebp);  // 005AE82B push ebp
    Push(c, c.eax);  // 005AE82C push eax
    W32(c.esp + 0x138u, c.ecx);  // 005AE82D mov [esp+0x138], ecx
    W32(c.esp + 0x13Cu, c.edx);  // 005AE834 mov [esp+0x13C], edx
    CallAt(c, R32(0x922B20u), 0x005AE841);  // 005AE83B call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AE841 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005AE843 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005AE846 mov eax, [eax+0x08]
    W32(c.esp + 0x12Cu, c.eax);  // 005AE849 mov [esp+0x12C], eax
    LoadSS(c, 0, R32(c.esp + 0x12Cu));  // 005AE850 movss xmm0, dword ptr [esp+0x12C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x13Cu);  // 005AE859 subss xmm0, [esp+0x13C]
    W32(c.esp + 0x100u, c.xmm[0].u[0]);  // 005AE862 movss [esp+0x100], xmm0
    W32(c.esp + 0x128u, c.edx);  // 005AE86B mov [esp+0x128], edx
    LoadSS(c, 0, R32(c.esp + 0x128u));  // 005AE872 movss xmm0, dword ptr [esp+0x128]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x138u);  // 005AE87B subss xmm0, [esp+0x138]
    W32(c.esp + 0x124u, c.ecx);  // 005AE884 mov [esp+0x124], ecx
    W32(c.esp + 0x1D4u, c.xmm[0].u[0]);  // 005AE88B movss [esp+0x1D4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x124u));  // 005AE894 movss xmm0, dword ptr [esp+0x124]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x134u);  // 005AE89D subss xmm0, [esp+0x134]
    c.ecx = c.esp + 0x2D8u;  // 005AE8A6 lea ecx, [esp+0x2D8]
    Push(c, c.esi);  // 005AE8AD push esi
    Push(c, c.ecx);  // 005AE8AE push ecx
    W32(c.esp + 0x298u, c.xmm[0].u[0]);  // 005AE8AF movss [esp+0x298], xmm0
    CallAt(c, R32(0x922B20u), 0x005AE8BE);  // 005AE8B8 call [0x00922B20]
    c.edx = R32(c.eax);  // 005AE8BE mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AE8C0 mov ecx, [eax+0x04]
    W32(c.esp + 0x15Cu, c.edx);  // 005AE8C3 mov [esp+0x15C], edx
    c.edx = R32(c.eax + 0x8u);  // 005AE8CA mov edx, [eax+0x08]
    c.eax = c.esp + 0x328u;  // 005AE8CD lea eax, [esp+0x328]
    Push(c, c.ebx);  // 005AE8D4 push ebx
    Push(c, c.eax);  // 005AE8D5 push eax
    W32(c.esp + 0x168u, c.ecx);  // 005AE8D6 mov [esp+0x168], ecx
    W32(c.esp + 0x16Cu, c.edx);  // 005AE8DD mov [esp+0x16C], edx
    CallAt(c, R32(0x922B20u), 0x005AE8EA);  // 005AE8E4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AE8EA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005AE8EC mov edx, [eax+0x04]
    W32(c.esp + 0x154u, c.ecx);  // 005AE8EF mov [esp+0x154], ecx
    W32(c.esp + 0x158u, c.edx);  // 005AE8F6 mov [esp+0x158], edx
    c.eax = R32(c.eax + 0x8u);  // 005AE8FD mov eax, [eax+0x08]
    W32(c.esp + 0x15Cu, c.eax);  // 005AE900 mov [esp+0x15C], eax
    LoadSS(c, 0, R32(c.esp + 0x15Cu));  // 005AE907 movss xmm0, dword ptr [esp+0x15C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x16Cu);  // 005AE910 subss xmm0, [esp+0x16C]
    W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 005AE919 movss [esp+0x118], xmm0
    LoadSS(c, 0, R32(c.esp + 0x158u));  // 005AE922 movss xmm0, dword ptr [esp+0x158]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x168u);  // 005AE92B subss xmm0, [esp+0x168]
    W32(c.esp + 0x1ECu, c.xmm[0].u[0]);  // 005AE934 movss [esp+0x1EC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x154u));  // 005AE93D movss xmm0, dword ptr [esp+0x154]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x164u);  // 005AE946 subss xmm0, [esp+0x164]
    c.ecx = c.esp + 0x300u;  // 005AE94F lea ecx, [esp+0x300]
    Push(c, c.esi);  // 005AE956 push esi
    Push(c, c.ecx);  // 005AE957 push ecx
    W32(c.esp + 0x2C0u, c.xmm[0].u[0]);  // 005AE958 movss [esp+0x2C0], xmm0
    CallAt(c, R32(0x922B20u), 0x005AE967);  // 005AE961 call [0x00922B20]
    c.edx = R32(c.eax);  // 005AE967 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AE969 mov ecx, [eax+0x04]
    W32(c.esp + 0x18Cu, c.edx);  // 005AE96C mov [esp+0x18C], edx
    c.edx = R32(c.eax + 0x8u);  // 005AE973 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x68u);  // 005AE976 mov eax, [esp+0x68]
    W32(c.esp + 0x190u, c.ecx);  // 005AE97A mov [esp+0x190], ecx
    Push(c, c.eax);  // 005AE981 push eax
    c.ecx = c.esp + 0x36Cu;  // 005AE982 lea ecx, [esp+0x36C]
    Push(c, c.ecx);  // 005AE989 push ecx
    W32(c.esp + 0x19Cu, c.edx);  // 005AE98A mov [esp+0x19C], edx
    CallAt(c, R32(0x922B20u), 0x005AE997);  // 005AE991 call [0x00922B20]
    c.edx = R32(c.eax);  // 005AE997 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AE999 mov ecx, [eax+0x04]
    W32(c.esp + 0x184u, c.edx);  // 005AE99C mov [esp+0x184], edx
    c.edx = R32(c.eax + 0x8u);  // 005AE9A3 mov edx, [eax+0x08]
    W32(c.esp + 0x18Cu, c.edx);  // 005AE9A6 mov [esp+0x18C], edx
    LoadSS(c, 0, R32(c.esp + 0x18Cu));  // 005AE9AD movss xmm0, dword ptr [esp+0x18C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x19Cu);  // 005AE9B6 subss xmm0, [esp+0x19C]
    W32(c.esp + 0x140u, c.xmm[0].u[0]);  // 005AE9BF movss [esp+0x140], xmm0
    W32(c.esp + 0x188u, c.ecx);  // 005AE9C8 mov [esp+0x188], ecx
    LoadSS(c, 0, R32(c.esp + 0x188u));  // 005AE9CF movss xmm0, dword ptr [esp+0x188]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x198u);  // 005AE9D8 subss xmm0, [esp+0x198]
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 005AE9E1 movss [esp+0x138], xmm0
    LoadSS(c, 0, R32(c.esp + 0x184u));  // 005AE9EA movss xmm0, dword ptr [esp+0x184]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x194u);  // 005AE9F3 subss xmm0, [esp+0x194]
    c.esp = c.esp + 0x40u;  // 005AE9FC add esp, 0x40
    Push(c, 0x83AB88u);  // 005AE9FF push 0x83AB88
    c.ecx = c.esp + 0x90u;  // 005AEA04 lea ecx, [esp+0x90]
    W32(c.esp + 0x280u, c.xmm[0].u[0]);  // 005AEA0B movss [esp+0x280], xmm0
    CallAt(c, 0x0011EB50, 0x005AEA19);  // 005AEA14 call 0x0011EB50
    c.esi = R32(c.esp + 0x10u);  // 005AEA19 mov esi, [esp+0x10]
    c.eax = c.esp + 0x2E8u;  // 005AEA1D lea eax, [esp+0x2E8]
    Push(c, c.esi);  // 005AEA24 push esi
    Push(c, c.eax);  // 005AEA25 push eax
    W8(c.esp + 0x358u, uint8_t(0xCu));  // 005AEA26 mov byte ptr [esp+0x358], 0x0C
    CallAt(c, R32(0x922B20u), 0x005AEA34);  // 005AEA2E call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AEA34 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005AEA36 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005AEA39 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0xD8u));  // 005AEA3C movss xmm0, dword ptr [esp+0xD8]
    LoadSS(c, 1, R32(c.esp + 0x1B4u));  // 005AEA45 movss xmm1, dword ptr [esp+0x1B4]
    W32(c.esp + 0x16Cu, c.ecx);  // 005AEA4E mov [esp+0x16C], ecx
    LoadSS(c, 2, R32(c.esp + 0x16Cu));  // 005AEA55 movss xmm2, dword ptr [esp+0x16C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x26Cu));  // 005AEA5E addss xmm2, [esp+0x26C]
    W32(c.esp + 0x170u, c.edx);  // 005AEA67 mov [esp+0x170], edx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x170u));  // 005AEA6E addss xmm1, [esp+0x170]
    Push(c, 0x0u);  // 005AEA77 push 0x00
    c.ecx = c.esp + 0x1ECu;  // 005AEA79 lea ecx, [esp+0x1EC]
    Push(c, c.ecx);  // 005AEA80 push ecx
    c.edx = c.esp + 0x9Cu;  // 005AEA81 lea edx, [esp+0x9C]
    W32(c.esp + 0x17Cu, c.eax);  // 005AEA88 mov [esp+0x17C], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x17Cu));  // 005AEA8F addss xmm0, [esp+0x17C]
    Push(c, c.edx);  // 005AEA98 push edx
    W32(c.esp + 0x1F4u, c.xmm[2].u[0]);  // 005AEA99 movss [esp+0x1F4], xmm2
    W32(c.esp + 0x1F8u, c.xmm[1].u[0]);  // 005AEAA2 movss [esp+0x1F8], xmm1
    W32(c.esp + 0x1FCu, c.xmm[0].u[0]);  // 005AEAAB movss [esp+0x1FC], xmm0
    CallAt(c, R32(0x9222F0u), 0x005AEABA);  // 005AEAB4 call [0x009222F0]
    Push(c, c.esi);  // 005AEABA push esi
    c.edi = c.eax;  // 005AEABB mov edi, eax
    CallAt(c, 0x0011DB20, 0x005AEAC2);  // 005AEABD call 0x0011DB20
    c.esi = c.eax;  // 005AEAC2 mov esi, eax
    c.esp = c.esp + 0x18u;  // 005AEAC4 add esp, 0x18
    if (c.esi == 0) {  // 005AEAC9 jnz 0x005AEAD0
        c.esi = 0x922E94u;  // 005AEACB mov esi, 0x922E94
    }
    Push(c, 0xF9364BE7u);  // 005AEAD0 push 0xF9364BE7
    c.ecx = c.esi;  // 005AEAD5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AEADC);  // 005AEAD7 call 0x0011DB70
    c.ebx = 0u;  // 005AEADC xor ebx, ebx
    if (c.eax != c.ebx) goto loc_005AEB20;  // 005AEAE0 jnz 0x005AEB20
    W32(c.esp + 0x21Cu, c.ebx);  // 005AEAE2 mov [esp+0x21C], ebx
    W32(c.esp + 0x220u, c.ebx);  // 005AEAE9 mov [esp+0x220], ebx
    W32(c.esp + 0x224u, c.ebx);  // 005AEAF0 mov [esp+0x224], ebx
    c.eax = c.esp + 0x21Cu;  // 005AEAF7 lea eax, [esp+0x21C]
    Push(c, c.eax);  // 005AEAFE push eax
    Push(c, 0xF9364BE7u);  // 005AEAFF push 0xF9364BE7
    c.ecx = c.esi;  // 005AEB04 mov ecx, esi
    W8(c.esp + 0x358u, uint8_t(0xDu));  // 005AEB06 mov byte ptr [esp+0x358], 0x0D
    CallAt(c, 0x0045CC80, 0x005AEB13);  // 005AEB0E call 0x0045CC80
    W8(c.esp + 0x350u, uint8_t(0xCu));  // 005AEB13 mov byte ptr [esp+0x350], 0x0C
    goto loc_005AEB20;  // 005AEB1B jmp 0x005AEB20
loc_005AEB20:
    c.esi = R32(c.eax);  // 005AEB20 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 005AEB25 jnbe 0x005AEB32
        Push(c, 0x4u);  // 005AEB27 push 0x04
        Push(c, 0x1u);  // 005AEB29 push 0x01
        c.ecx = c.esi;  // 005AEB2B mov ecx, esi
        CallAt(c, 0x00015A90, 0x005AEB32);  // 005AEB2D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005AEB32 mov esi, [esi]
    c.ecx = c.esp + 0x8Cu;  // 005AEB34 lea ecx, [esp+0x8C]
    W32(c.esi, c.edi);  // 005AEB3B mov [esi], edi
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AEB3D mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AEB4A);  // 005AEB45 call 0x0011D640
    Push(c, 0x83AB88u);  // 005AEB4A push 0x83AB88
    c.ecx = c.esp + 0x84u;  // 005AEB4F lea ecx, [esp+0x84]
    CallAt(c, 0x0011EB50, 0x005AEB5B);  // 005AEB56 call 0x0011EB50
    c.ebp = R32(c.esp + 0x10u);  // 005AEB5B mov ebp, [esp+0x10]
    c.ecx = c.esp + 0x2A0u;  // 005AEB5F lea ecx, [esp+0x2A0]
    Push(c, c.ebp);  // 005AEB66 push ebp
    Push(c, c.ecx);  // 005AEB67 push ecx
    W8(c.esp + 0x358u, uint8_t(0xEu));  // 005AEB68 mov byte ptr [esp+0x358], 0x0E
    CallAt(c, R32(0x922B20u), 0x005AEB76);  // 005AEB70 call [0x00922B20]
    c.edx = R32(c.eax);  // 005AEB76 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AEB78 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(c.esp + 0xE8u));  // 005AEB7B movss xmm0, dword ptr [esp+0xE8]
    LoadSS(c, 1, R32(c.esp + 0x1BCu));  // 005AEB84 movss xmm1, dword ptr [esp+0x1BC]
    W32(c.esp + 0x17Cu, c.edx);  // 005AEB8D mov [esp+0x17C], edx
    c.edx = R32(c.eax + 0x8u);  // 005AEB94 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x17Cu));  // 005AEB97 movss xmm2, dword ptr [esp+0x17C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x278u));  // 005AEBA0 addss xmm2, [esp+0x278]
    W32(c.esp + 0x180u, c.ecx);  // 005AEBA9 mov [esp+0x180], ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x180u));  // 005AEBB0 addss xmm1, [esp+0x180]
    Push(c, c.ebx);  // 005AEBB9 push ebx
    c.eax = c.esp + 0x21Cu;  // 005AEBBA lea eax, [esp+0x21C]
    Push(c, c.eax);  // 005AEBC1 push eax
    c.ecx = c.esp + 0x90u;  // 005AEBC2 lea ecx, [esp+0x90]
    W32(c.esp + 0x18Cu, c.edx);  // 005AEBC9 mov [esp+0x18C], edx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18Cu));  // 005AEBD0 addss xmm0, [esp+0x18C]
    Push(c, c.ecx);  // 005AEBD9 push ecx
    W32(c.esp + 0x224u, c.xmm[2].u[0]);  // 005AEBDA movss [esp+0x224], xmm2
    W32(c.esp + 0x228u, c.xmm[1].u[0]);  // 005AEBE3 movss [esp+0x228], xmm1
    W32(c.esp + 0x22Cu, c.xmm[0].u[0]);  // 005AEBEC movss [esp+0x22C], xmm0
    CallAt(c, R32(0x9222F0u), 0x005AEBFB);  // 005AEBF5 call [0x009222F0]
    Push(c, c.ebp);  // 005AEBFB push ebp
    c.edi = c.eax;  // 005AEBFC mov edi, eax
    CallAt(c, 0x0011DB20, 0x005AEC03);  // 005AEBFE call 0x0011DB20
    c.esi = c.eax;  // 005AEC03 mov esi, eax
    c.esp = c.esp + 0x18u;  // 005AEC05 add esp, 0x18
    if (c.esi == c.ebx) {  // 005AEC0A jnz 0x005AEC11
        c.esi = 0x922E94u;  // 005AEC0C mov esi, 0x922E94
    }
    Push(c, 0xF9364BE7u);  // 005AEC11 push 0xF9364BE7
    c.ecx = c.esi;  // 005AEC16 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AEC1D);  // 005AEC18 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AEC1F jnz 0x005AEC60
        W32(c.esp + 0x258u, c.ebx);  // 005AEC21 mov [esp+0x258], ebx
        W32(c.esp + 0x25Cu, c.ebx);  // 005AEC28 mov [esp+0x25C], ebx
        W32(c.esp + 0x260u, c.ebx);  // 005AEC2F mov [esp+0x260], ebx
        c.edx = c.esp + 0x258u;  // 005AEC36 lea edx, [esp+0x258]
        Push(c, c.edx);  // 005AEC3D push edx
        Push(c, 0xF9364BE7u);  // 005AEC3E push 0xF9364BE7
        c.ecx = c.esi;  // 005AEC43 mov ecx, esi
        W8(c.esp + 0x358u, uint8_t(0xFu));  // 005AEC45 mov byte ptr [esp+0x358], 0x0F
        CallAt(c, 0x0045CC80, 0x005AEC52);  // 005AEC4D call 0x0045CC80
        W8(c.esp + 0x350u, uint8_t(0xEu));  // 005AEC52 mov byte ptr [esp+0x350], 0x0E
        c.ebx = c.ebx;  // 005AEC5A lea ebx, [ebx]
    }
    c.esi = R32(c.eax);  // 005AEC60 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 005AEC66 jnbe 0x005AEC73
        Push(c, 0x5u);  // 005AEC68 push 0x05
        Push(c, 0x2u);  // 005AEC6A push 0x02
        c.ecx = c.esi;  // 005AEC6C mov ecx, esi
        CallAt(c, 0x00015A90, 0x005AEC73);  // 005AEC6E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005AEC73 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 005AEC75 add eax, 0x04
    c.ecx = c.esp + 0x80u;  // 005AEC78 lea ecx, [esp+0x80]
    W32(c.eax, c.edi);  // 005AEC7F mov [eax], edi
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AEC81 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AEC8E);  // 005AEC89 call 0x0011D640
    Push(c, 0x83AB88u);  // 005AEC8E push 0x83AB88
    c.ecx = c.esp + 0x58u;  // 005AEC93 lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x005AEC9C);  // 005AEC97 call 0x0011EB50
    c.eax = c.esp + 0x2ACu;  // 005AEC9C lea eax, [esp+0x2AC]
    Push(c, c.ebp);  // 005AECA3 push ebp
    Push(c, c.eax);  // 005AECA4 push eax
    W8(c.esp + 0x358u, uint8_t(0x10u));  // 005AECA5 mov byte ptr [esp+0x358], 0x10
    CallAt(c, R32(0x922B20u), 0x005AECB3);  // 005AECAD call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AECB3 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005AECB5 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005AECB8 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0xF0u));  // 005AECBB movss xmm0, dword ptr [esp+0xF0]
    LoadSS(c, 1, R32(c.esp + 0x1C4u));  // 005AECC4 movss xmm1, dword ptr [esp+0x1C4]
    W32(c.esp + 0x18Cu, c.ecx);  // 005AECCD mov [esp+0x18C], ecx
    LoadSS(c, 2, R32(c.esp + 0x18Cu));  // 005AECD4 movss xmm2, dword ptr [esp+0x18C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x290u));  // 005AECDD addss xmm2, [esp+0x290]
    W32(c.esp + 0x190u, c.edx);  // 005AECE6 mov [esp+0x190], edx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x190u));  // 005AECED addss xmm1, [esp+0x190]
    Push(c, c.ebx);  // 005AECF6 push ebx
    c.ecx = c.esp + 0x210u;  // 005AECF7 lea ecx, [esp+0x210]
    Push(c, c.ecx);  // 005AECFE push ecx
    c.edx = c.esp + 0x64u;  // 005AECFF lea edx, [esp+0x64]
    W32(c.esp + 0x19Cu, c.eax);  // 005AED03 mov [esp+0x19C], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x19Cu));  // 005AED0A addss xmm0, [esp+0x19C]
    Push(c, c.edx);  // 005AED13 push edx
    W32(c.esp + 0x218u, c.xmm[2].u[0]);  // 005AED14 movss [esp+0x218], xmm2
    W32(c.esp + 0x21Cu, c.xmm[1].u[0]);  // 005AED1D movss [esp+0x21C], xmm1
    W32(c.esp + 0x220u, c.xmm[0].u[0]);  // 005AED26 movss [esp+0x220], xmm0
    CallAt(c, R32(0x9222F0u), 0x005AED35);  // 005AED2F call [0x009222F0]
    Push(c, c.ebp);  // 005AED35 push ebp
    c.edi = c.eax;  // 005AED36 mov edi, eax
    CallAt(c, 0x0011DB20, 0x005AED3D);  // 005AED38 call 0x0011DB20
    c.esi = c.eax;  // 005AED3D mov esi, eax
    c.esp = c.esp + 0x18u;  // 005AED3F add esp, 0x18
    if (c.esi == c.ebx) {  // 005AED44 jnz 0x005AED4B
        c.esi = 0x922E94u;  // 005AED46 mov esi, 0x922E94
    }
    Push(c, 0xF9364BE7u);  // 005AED4B push 0xF9364BE7
    c.ecx = c.esi;  // 005AED50 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AED57);  // 005AED52 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AED59 jnz 0x005AED94
        W32(c.esp + 0x228u, c.ebx);  // 005AED5B mov [esp+0x228], ebx
        W32(c.esp + 0x22Cu, c.ebx);  // 005AED62 mov [esp+0x22C], ebx
        W32(c.esp + 0x230u, c.ebx);  // 005AED69 mov [esp+0x230], ebx
        c.eax = c.esp + 0x228u;  // 005AED70 lea eax, [esp+0x228]
        Push(c, c.eax);  // 005AED77 push eax
        Push(c, 0xF9364BE7u);  // 005AED78 push 0xF9364BE7
        c.ecx = c.esi;  // 005AED7D mov ecx, esi
        W8(c.esp + 0x358u, uint8_t(0x11u));  // 005AED7F mov byte ptr [esp+0x358], 0x11
        CallAt(c, 0x0045CC80, 0x005AED8C);  // 005AED87 call 0x0045CC80
        W8(c.esp + 0x350u, uint8_t(0x10u));  // 005AED8C mov byte ptr [esp+0x350], 0x10
    }
    c.esi = R32(c.eax);  // 005AED94 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 005AED9A jnbe 0x005AEDA7
        Push(c, 0x6u);  // 005AED9C push 0x06
        Push(c, 0x3u);  // 005AED9E push 0x03
        c.ecx = c.esi;  // 005AEDA0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005AEDA7);  // 005AEDA2 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005AEDA7 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005AEDA9 add eax, 0x08
    c.ecx = c.esp + 0x54u;  // 005AEDAC lea ecx, [esp+0x54]
    W32(c.eax, c.edi);  // 005AEDB0 mov [eax], edi
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AEDB2 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AEDBF);  // 005AEDBA call 0x0011D640
    Push(c, 0x83AB88u);  // 005AEDBF push 0x83AB88
    c.ecx = c.esp + 0x7Cu;  // 005AEDC4 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011EB50, 0x005AEDCD);  // 005AEDC8 call 0x0011EB50
    c.ecx = c.esp + 0x2C4u;  // 005AEDCD lea ecx, [esp+0x2C4]
    Push(c, c.ebp);  // 005AEDD4 push ebp
    Push(c, c.ecx);  // 005AEDD5 push ecx
    W8(c.esp + 0x358u, uint8_t(0x12u));  // 005AEDD6 mov byte ptr [esp+0x358], 0x12
    CallAt(c, R32(0x922B20u), 0x005AEDE4);  // 005AEDDE call [0x00922B20]
    c.edx = R32(c.eax);  // 005AEDE4 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AEDE6 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(c.esp + 0x108u));  // 005AEDE9 movss xmm0, dword ptr [esp+0x108]
    LoadSS(c, 1, R32(c.esp + 0x100u));  // 005AEDF2 movss xmm1, dword ptr [esp+0x100]
    W32(c.esp + 0xB0u, c.edx);  // 005AEDFB mov [esp+0xB0], edx
    c.edx = R32(c.eax + 0x8u);  // 005AEE02 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0xB0u));  // 005AEE05 movss xmm2, dword ptr [esp+0xB0]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x284u));  // 005AEE0E addss xmm2, [esp+0x284]
    W32(c.esp + 0xB4u, c.ecx);  // 005AEE17 mov [esp+0xB4], ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0xB4u));  // 005AEE1E addss xmm1, [esp+0xB4]
    Push(c, c.ebx);  // 005AEE27 push ebx
    c.eax = c.esp + 0x24Cu;  // 005AEE28 lea eax, [esp+0x24C]
    Push(c, c.eax);  // 005AEE2F push eax
    c.ecx = c.esp + 0x88u;  // 005AEE30 lea ecx, [esp+0x88]
    W32(c.esp + 0xC0u, c.edx);  // 005AEE37 mov [esp+0xC0], edx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xC0u));  // 005AEE3E addss xmm0, [esp+0xC0]
    Push(c, c.ecx);  // 005AEE47 push ecx
    W32(c.esp + 0x254u, c.xmm[2].u[0]);  // 005AEE48 movss [esp+0x254], xmm2
    W32(c.esp + 0x258u, c.xmm[1].u[0]);  // 005AEE51 movss [esp+0x258], xmm1
    W32(c.esp + 0x25Cu, c.xmm[0].u[0]);  // 005AEE5A movss [esp+0x25C], xmm0
    CallAt(c, R32(0x9222F0u), 0x005AEE69);  // 005AEE63 call [0x009222F0]
    Push(c, c.ebp);  // 005AEE69 push ebp
    c.edi = c.eax;  // 005AEE6A mov edi, eax
    CallAt(c, 0x0011DB20, 0x005AEE71);  // 005AEE6C call 0x0011DB20
    c.esi = c.eax;  // 005AEE71 mov esi, eax
    c.esp = c.esp + 0x18u;  // 005AEE73 add esp, 0x18
    if (c.esi == c.ebx) {  // 005AEE78 jnz 0x005AEE7F
        c.esi = 0x922E94u;  // 005AEE7A mov esi, 0x922E94
    }
    Push(c, 0xF9364BE7u);  // 005AEE7F push 0xF9364BE7
    c.ecx = c.esi;  // 005AEE84 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AEE8B);  // 005AEE86 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AEE8D jnz 0x005AEEC8
        W32(c.esp + 0x24Cu, c.ebx);  // 005AEE8F mov [esp+0x24C], ebx
        W32(c.esp + 0x250u, c.ebx);  // 005AEE96 mov [esp+0x250], ebx
        W32(c.esp + 0x254u, c.ebx);  // 005AEE9D mov [esp+0x254], ebx
        c.edx = c.esp + 0x24Cu;  // 005AEEA4 lea edx, [esp+0x24C]
        Push(c, c.edx);  // 005AEEAB push edx
        Push(c, 0xF9364BE7u);  // 005AEEAC push 0xF9364BE7
        c.ecx = c.esi;  // 005AEEB1 mov ecx, esi
        W8(c.esp + 0x358u, uint8_t(0x13u));  // 005AEEB3 mov byte ptr [esp+0x358], 0x13
        CallAt(c, 0x0045CC80, 0x005AEEC0);  // 005AEEBB call 0x0045CC80
        W8(c.esp + 0x350u, uint8_t(0x12u));  // 005AEEC0 mov byte ptr [esp+0x350], 0x12
    }
    c.esi = R32(c.eax);  // 005AEEC8 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= 0x3u) {  // 005AEECE jnbe 0x005AEEDB
        Push(c, 0x7u);  // 005AEED0 push 0x07
        Push(c, 0x4u);  // 005AEED2 push 0x04
        c.ecx = c.esi;  // 005AEED4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005AEEDB);  // 005AEED6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005AEEDB mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005AEEDD add eax, 0x0C
    c.ecx = c.esp + 0x78u;  // 005AEEE0 lea ecx, [esp+0x78]
    W32(c.eax, c.edi);  // 005AEEE4 mov [eax], edi
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AEEE6 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AEEF3);  // 005AEEEE call 0x0011D640
    c.esi = 0u;  // 005AEEF3 xor esi, esi
loc_005AEEF5:
    Push(c, c.ebp);  // 005AEEF5 push ebp
    CallAt(c, 0x0011DB20, 0x005AEEFB);  // 005AEEF6 call 0x0011DB20
    c.edi = c.eax;  // 005AEEFB mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AEEFD add esp, 0x04
    if (c.edi == c.ebx) {  // 005AEF02 jnz 0x005AEF09
        c.edi = 0x922E94u;  // 005AEF04 mov edi, 0x922E94
    }
    Push(c, 0xF9364BE7u);  // 005AEF09 push 0xF9364BE7
    c.ecx = c.edi;  // 005AEF0E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AEF15);  // 005AEF10 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AEF17 jnz 0x005AEF52
        W32(c.esp + 0x234u, c.ebx);  // 005AEF19 mov [esp+0x234], ebx
        W32(c.esp + 0x238u, c.ebx);  // 005AEF20 mov [esp+0x238], ebx
        W32(c.esp + 0x23Cu, c.ebx);  // 005AEF27 mov [esp+0x23C], ebx
        c.eax = c.esp + 0x234u;  // 005AEF2E lea eax, [esp+0x234]
        Push(c, c.eax);  // 005AEF35 push eax
        Push(c, 0xF9364BE7u);  // 005AEF36 push 0xF9364BE7
        c.ecx = c.edi;  // 005AEF3B mov ecx, edi
        W8(c.esp + 0x358u, uint8_t(0x14u));  // 005AEF3D mov byte ptr [esp+0x358], 0x14
        CallAt(c, 0x0045CC80, 0x005AEF4A);  // 005AEF45 call 0x0045CC80
        W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AEF4A mov byte ptr [esp+0x350], 0x00
    }
    c.edi = R32(c.eax);  // 005AEF52 mov edi, [eax]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005AEF57 jnb 0x005AEF60
        c.ecx = R32(c.edi);  // 005AEF59 mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 005AEF5B lea eax, [ecx+esi*4]
        goto loc_005AEF74;  // 005AEF5E jmp 0x005AEF74
    }
    c.eax = c.esi + 0x1u;  // 005AEF60 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005AEF63 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005AEF66 push edx
    Push(c, c.eax);  // 005AEF67 push eax
    c.ecx = c.edi;  // 005AEF68 mov ecx, edi
    CallAt(c, 0x00015A90, 0x005AEF6F);  // 005AEF6A call 0x00015A90
    c.eax = R32(c.edi);  // 005AEF6F mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 005AEF71 lea eax, [eax+esi*4]
loc_005AEF74:
    c.eax = R32(c.eax);  // 005AEF74 mov eax, [eax]
    Push(c, c.ebp);  // 005AEF76 push ebp
    Push(c, c.eax);  // 005AEF77 push eax
    CallAt(c, R32(0x9224FCu), 0x005AEF7E);  // 005AEF78 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 005AEF7E add esp, 0x08
    c.esi = c.esi + 1u;  // 005AEF81 inc esi
    c.eax = 0u;  // 005AEF82 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x4u)) ? 1u : 0u);  // 005AEF87 setl al
    if (c.eax != c.ebx) goto loc_005AEEF5;  // 005AEF8C jnz 0x005AEEF5
loc_005AEF92:
    Push(c, 0x80843Cu);  // 005AEF92 push 0x80843C
    c.ecx = c.esp + 0x1C4u;  // 005AEF97 lea ecx, [esp+0x1C4]
    CallAt(c, 0x0011EB50, 0x005AEFA3);  // 005AEF9E call 0x0011EB50
    Push(c, 0x808430u);  // 005AEFA3 push 0x808430
    c.ecx = c.esp + 0x1C8u;  // 005AEFA8 lea ecx, [esp+0x1C8]
    W8(c.esp + 0x354u, uint8_t(0x15u));  // 005AEFAF mov byte ptr [esp+0x354], 0x15
    CallAt(c, 0x0011EB50, 0x005AEFBC);  // 005AEFB7 call 0x0011EB50
    Push(c, 0x808424u);  // 005AEFBC push 0x808424
    c.ecx = c.esp + 0x1CCu;  // 005AEFC1 lea ecx, [esp+0x1CC]
    W8(c.esp + 0x354u, uint8_t(0x16u));  // 005AEFC8 mov byte ptr [esp+0x354], 0x16
    CallAt(c, 0x0011EB50, 0x005AEFD5);  // 005AEFD0 call 0x0011EB50
    Push(c, 0x808418u);  // 005AEFD5 push 0x808418
    c.ecx = c.esp + 0x1D0u;  // 005AEFDA lea ecx, [esp+0x1D0]
    W8(c.esp + 0x354u, uint8_t(0x17u));  // 005AEFE1 mov byte ptr [esp+0x354], 0x17
    CallAt(c, 0x0011EB50, 0x005AEFEE);  // 005AEFE9 call 0x0011EB50
    Push(c, 0x808404u);  // 005AEFEE push 0x808404
    c.ecx = c.esp + 0x1D4u;  // 005AEFF3 lea ecx, [esp+0x1D4]
    W8(c.esp + 0x354u, uint8_t(0x18u));  // 005AEFFA mov byte ptr [esp+0x354], 0x18
    CallAt(c, 0x0011EB50, 0x005AF007);  // 005AF002 call 0x0011EB50
    Push(c, 0x8083ECu);  // 005AF007 push 0x8083EC
    c.ecx = c.esp + 0x1D8u;  // 005AF00C lea ecx, [esp+0x1D8]
    W8(c.esp + 0x354u, uint8_t(0x19u));  // 005AF013 mov byte ptr [esp+0x354], 0x19
    CallAt(c, 0x0011EB50, 0x005AF020);  // 005AF01B call 0x0011EB50
    Push(c, 0x8083D8u);  // 005AF020 push 0x8083D8
    c.ecx = c.esp + 0x1DCu;  // 005AF025 lea ecx, [esp+0x1DC]
    W8(c.esp + 0x354u, uint8_t(0x1Au));  // 005AF02C mov byte ptr [esp+0x354], 0x1A
    CallAt(c, 0x0011EB50, 0x005AF039);  // 005AF034 call 0x0011EB50
    Push(c, 0x8083C4u);  // 005AF039 push 0x8083C4
    c.ecx = c.esp + 0x1E0u;  // 005AF03E lea ecx, [esp+0x1E0]
    W8(c.esp + 0x354u, uint8_t(0x1Bu));  // 005AF045 mov byte ptr [esp+0x354], 0x1B
    CallAt(c, 0x0011EB50, 0x005AF052);  // 005AF04D call 0x0011EB50
    ua = c.ebx; ub = 0x3u;
    LoadSS(c, 0, R32(0x922EB8u));  // 005AF055 movss xmm0, dword ptr [0x00922EB8]
    W8(c.esp + 0x350u, uint8_t(0x1Cu));  // 005AF05D mov byte ptr [esp+0x350], 0x1C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005AF065 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005AF06B movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005AF071 movss [esp+0x40], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005AF077 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005AF07D movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005AF083 movss [esp+0x50], xmm0
    if (ua > ub) goto loc_005AF248;  // 005AF089 jnbe 0x005AF248
    switch (R32(c.ebx * 4 + 0x5AFA88u)) {  // 005AF08F jmp [ebx*4+0x5AFA88]
    case 0x5AF096u: goto loc_005AF096;
    case 0x5AF16Cu: goto loc_005AF16C;
    default: return Jump(c, R32(c.ebx * 4 + 0x5AFA88u));
    }
loc_005AF096:
    c.ecx = R32(c.esp + 0x10u);  // 005AF096 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 005AF09A push ecx
    CallAt(c, 0x0011DB20, 0x005AF0A0);  // 005AF09B call 0x0011DB20
    c.esi = c.eax;  // 005AF0A0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AF0A2 add esp, 0x04
    if (c.esi == 0) {  // 005AF0A7 jnz 0x005AF0AE
        c.esi = 0x922E94u;  // 005AF0A9 mov esi, 0x922E94
    }
    Push(c, 0x36B205u);  // 005AF0AE push 0x36B205
    c.ecx = c.esi;  // 005AF0B3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AF0BA);  // 005AF0B5 call 0x0011DB70
    if (c.eax == 0) {  // 005AF0BC jnz 0x005AF0CB
        Push(c, c.eax);  // 005AF0BE push eax
        Push(c, 0x36B205u);  // 005AF0BF push 0x36B205
        c.ecx = c.esi;  // 005AF0C4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AF0CB);  // 005AF0C6 call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 005AF0CB movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax);  // 005AF0D3 mov eax, [eax]
    c.edx = c.esp + c.ebx * 4 + 0x1C0u;  // 005AF0D5 lea edx, [esp+ebx*4+0x1C0]
    Push(c, c.edx);  // 005AF0DC push edx
    c.ecx = c.esp + 0x94u;  // 005AF0DD lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 005AF0E4 push ecx
    Push(c, c.eax);  // 005AF0E5 push eax
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 005AF0E6 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 005AF0EF movss [esp+0xA0], xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 005AF0F8 movss [esp+0xA4], xmm0
    CallAt(c, R32(0x92261Cu), 0x005AF107);  // 005AF101 call [0x0092261C]
    c.edx = R32(c.esp + 0x9Cu);  // 005AF107 mov edx, [esp+0x9C]
    c.eax = R32(c.esp + 0xA0u);  // 005AF10E mov eax, [esp+0xA0]
    c.ecx = R32(c.esp + 0xA4u);  // 005AF115 mov ecx, [esp+0xA4]
    c.xmm[0] = X86Xmm{};  // 005AF11C xorps xmm0, xmm0
    W32(c.esp + 0x44u, c.edx);  // 005AF11F mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 005AF123 mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.ecx);  // 005AF127 mov [esp+0x4C], ecx
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 005AF12B movss [esp+0xC0], xmm0
    c.edx = R32(c.esp + 0xC0u);  // 005AF134 mov edx, [esp+0xC0]
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 005AF13B movss [esp+0xC4], xmm0
    c.eax = R32(c.esp + 0xC4u);  // 005AF144 mov eax, [esp+0xC4]
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 005AF14B movss [esp+0xC8], xmm0
    c.ecx = R32(c.esp + 0xC8u);  // 005AF154 mov ecx, [esp+0xC8]
    W32(c.esp + 0x54u, c.edx);  // 005AF15B mov [esp+0x54], edx
    W32(c.esp + 0x58u, c.eax);  // 005AF15F mov [esp+0x58], eax
    W32(c.esp + 0x5Cu, c.ecx);  // 005AF163 mov [esp+0x5C], ecx
    goto loc_005AF245;  // 005AF167 jmp 0x005AF245
loc_005AF16C:
    c.edx = R32(c.esp + 0x10u);  // 005AF16C mov edx, [esp+0x10]
    Push(c, c.edx);  // 005AF170 push edx
    CallAt(c, 0x0011DB20, 0x005AF176);  // 005AF171 call 0x0011DB20
    c.esi = c.eax;  // 005AF176 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AF178 add esp, 0x04
    if (c.esi == 0) {  // 005AF17D jnz 0x005AF184
        c.esi = 0x922E94u;  // 005AF17F mov esi, 0x922E94
    }
    Push(c, 0x3B894Cu);  // 005AF184 push 0x3B894C
    c.ecx = c.esi;  // 005AF189 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AF190);  // 005AF18B call 0x0011DB70
    if (c.eax == 0) {  // 005AF192 jnz 0x005AF1A1
        Push(c, c.eax);  // 005AF194 push eax
        Push(c, 0x3B894Cu);  // 005AF195 push 0x3B894C
        c.ecx = c.esi;  // 005AF19A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AF1A1);  // 005AF19C call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 005AF1A1 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax);  // 005AF1A9 mov eax, [eax]
    c.ecx = c.esp + c.ebx * 4 + 0x1C0u;  // 005AF1AB lea ecx, [esp+ebx*4+0x1C0]
    Push(c, c.ecx);  // 005AF1B2 push ecx
    c.edx = c.esp + 0xA0u;  // 005AF1B3 lea edx, [esp+0xA0]
    Push(c, c.edx);  // 005AF1BA push edx
    Push(c, c.eax);  // 005AF1BB push eax
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 005AF1BC movss [esp+0xA8], xmm0
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 005AF1C5 movss [esp+0xAC], xmm0
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 005AF1CE movss [esp+0xB0], xmm0
    CallAt(c, R32(0x92261Cu), 0x005AF1DD);  // 005AF1D7 call [0x0092261C]
    c.eax = R32(c.esp + 0xA8u);  // 005AF1DD mov eax, [esp+0xA8]
    c.ecx = R32(c.esp + 0xACu);  // 005AF1E4 mov ecx, [esp+0xAC]
    c.edx = R32(c.esp + 0xB0u);  // 005AF1EB mov edx, [esp+0xB0]
    c.xmm[0] = X86Xmm{};  // 005AF1F2 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 005AF1F5 movss xmm1, dword ptr [0x0083EB60]
    W32(c.esp + 0x44u, c.eax);  // 005AF1FD mov [esp+0x44], eax
    W32(c.esp + 0x48u, c.ecx);  // 005AF201 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 005AF205 mov [esp+0x4C], edx
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 005AF209 movss [esp+0xD0], xmm0
    c.eax = R32(c.esp + 0xD0u);  // 005AF212 mov eax, [esp+0xD0]
    W32(c.esp + 0xD4u, c.xmm[1].u[0]);  // 005AF219 movss [esp+0xD4], xmm1
    c.ecx = R32(c.esp + 0xD4u);  // 005AF222 mov ecx, [esp+0xD4]
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 005AF229 movss [esp+0xD8], xmm0
    c.edx = R32(c.esp + 0xD8u);  // 005AF232 mov edx, [esp+0xD8]
    W32(c.esp + 0x54u, c.eax);  // 005AF239 mov [esp+0x54], eax
    W32(c.esp + 0x58u, c.ecx);  // 005AF23D mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 005AF241 mov [esp+0x5C], edx
loc_005AF245:
    c.esp = c.esp + 0xCu;  // 005AF245 add esp, 0x0C
loc_005AF248:
    Push(c, 0x839E8Cu);  // 005AF248 push 0x839E8C
    c.ecx = c.esp + 0x6Cu;  // 005AF24D lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x005AF256);  // 005AF251 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005AF256 xorps xmm0, xmm0
    Push(c, 0x0u);  // 005AF259 push 0x00
    c.eax = c.esp + c.ebx * 4 + 0x1D4u;  // 005AF25B lea eax, [esp+ebx*4+0x1D4]
    Push(c, c.eax);  // 005AF262 push eax
    c.ecx = c.esp + 0x1F4u;  // 005AF263 lea ecx, [esp+0x1F4]
    Push(c, c.ecx);  // 005AF26A push ecx
    c.edx = c.esp + 0x74u;  // 005AF26B lea edx, [esp+0x74]
    Push(c, c.edx);  // 005AF26F push edx
    W8(c.esp + 0x360u, uint8_t(0x1Du));  // 005AF270 mov byte ptr [esp+0x360], 0x1D
    W32(c.esp + 0x1FCu, c.xmm[0].u[0]);  // 005AF278 movss [esp+0x1FC], xmm0
    W32(c.esp + 0x200u, c.xmm[0].u[0]);  // 005AF281 movss [esp+0x200], xmm0
    W32(c.esp + 0x204u, c.xmm[0].u[0]);  // 005AF28A movss [esp+0x204], xmm0
    CallAt(c, R32(0x922300u), 0x005AF299);  // 005AF293 call [0x00922300]
    c.esp = c.esp + 0x10u;  // 005AF299 add esp, 0x10
    c.ecx = c.esp + 0x68u;  // 005AF29C lea ecx, [esp+0x68]
    c.esi = c.eax;  // 005AF2A0 mov esi, eax
    W8(c.esp + 0x350u, uint8_t(0x1Cu));  // 005AF2A2 mov byte ptr [esp+0x350], 0x1C
    CallAt(c, 0x0011D640, 0x005AF2AF);  // 005AF2AA call 0x0011D640
    Push(c, 0x78DA62F2u);  // 005AF2AF push 0x78DA62F2
    Push(c, c.esi);  // 005AF2B4 push esi
    CallAt(c, R32(0x922584u), 0x005AF2BB);  // 005AF2B5 call [0x00922584]
    c.esp = c.esp + 0x8u;  // 005AF2BB add esp, 0x08
    Push(c, 0x83B134u);  // 005AF2BE push 0x83B134
    c.ecx = c.esp + 0x8Cu;  // 005AF2C3 lea ecx, [esp+0x8C]
    CallAt(c, 0x0011EB50, 0x005AF2CF);  // 005AF2CA call 0x0011EB50
    c.eax = c.esp + 0x88u;  // 005AF2CF lea eax, [esp+0x88]
    Push(c, c.eax);  // 005AF2D6 push eax
    Push(c, c.esi);  // 005AF2D7 push esi
    W8(c.esp + 0x358u, uint8_t(0x1Eu));  // 005AF2D8 mov byte ptr [esp+0x358], 0x1E
    CallAt(c, R32(0x9225B4u), 0x005AF2E6);  // 005AF2E0 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005AF2E6 add esp, 0x08
    c.ecx = c.esp + 0x88u;  // 005AF2E9 lea ecx, [esp+0x88]
    W8(c.esp + 0x350u, uint8_t(0x1Cu));  // 005AF2F0 mov byte ptr [esp+0x350], 0x1C
    CallAt(c, 0x0011D640, 0x005AF2FD);  // 005AF2F8 call 0x0011D640
    Push(c, 0x0u);  // 005AF2FD push 0x00
    Push(c, c.esi);  // 005AF2FF push esi
    CallAt(c, R32(0x9225A4u), 0x005AF306);  // 005AF300 call [0x009225A4]
    Push(c, c.esi);  // 005AF306 push esi
    CallAt(c, R32(0x9225A0u), 0x005AF30D);  // 005AF307 call [0x009225A0]
    Push(c, 0x0u);  // 005AF30D push 0x00
    Push(c, c.esi);  // 005AF30F push esi
    CallAt(c, R32(0x92255Cu), 0x005AF316);  // 005AF310 call [0x0092255C]
    Push(c, 0xF1206u);  // 005AF316 push 0xF1206
    Push(c, c.esi);  // 005AF31B push esi
    CallAt(c, R32(0x922B94u), 0x005AF322);  // 005AF31C call [0x00922B94]
    c.eax = R32(0x921E54u);  // 005AF322 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x9D0u);  // 005AF327 mov ecx, [eax+0x9D0]
    c.esp = c.esp + 0x1Cu;  // 005AF32D add esp, 0x1C
    c.ecx = c.ecx + 1u;  // 005AF330 inc ecx
    W32(c.eax + 0x9D0u, c.ecx);  // 005AF331 mov [eax+0x9D0], ecx
    c.ecx = c.esp + 0xFCu;  // 005AF337 lea ecx, [esp+0xFC]
    Push(c, c.ecx);  // 005AF33E push ecx
    c.ecx = c.esp + 0x14u;  // 005AF33F lea ecx, [esp+0x14]
    CallAt(c, 0x00119EF0, 0x005AF348);  // 005AF343 call 0x00119EF0
    Push(c, 0x8083B8u);  // 005AF348 push 0x8083B8
    Push(c, c.eax);  // 005AF34D push eax
    c.edx = c.esp + 0x6Cu;  // 005AF34E lea edx, [esp+0x6C]
    Push(c, c.edx);  // 005AF352 push edx
    W8(c.esp + 0x35Cu, uint8_t(0x1Fu));  // 005AF353 mov byte ptr [esp+0x35C], 0x1F
    CallAt(c, 0x0011EEC0, 0x005AF360);  // 005AF35B call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 005AF360 add esp, 0x0C
    c.ecx = c.esp + 0xFCu;  // 005AF363 lea ecx, [esp+0xFC]
    W8(c.esp + 0x350u, uint8_t(0x21u));  // 005AF36A mov byte ptr [esp+0x350], 0x21
    CallAt(c, 0x0011D640, 0x005AF377);  // 005AF372 call 0x0011D640
    Push(c, c.ebx);  // 005AF377 push ebx
    c.eax = c.esp + 0x68u;  // 005AF378 lea eax, [esp+0x68]
    Push(c, c.eax);  // 005AF37C push eax
    c.ecx = c.esp + 0x178u;  // 005AF37D lea ecx, [esp+0x178]
    Push(c, c.ecx);  // 005AF384 push ecx
    CallAt(c, 0x0011B1C0, 0x005AF38A);  // 005AF385 call 0x0011B1C0
    W8(c.esp + 0x35Cu, uint8_t(0x22u));  // 005AF38A mov byte ptr [esp+0x35C], 0x22
    c.esp = c.esp + 0x8u;  // 005AF392 add esp, 0x08
    c.ecx = c.esp;  // 005AF395 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 005AF397 mov [esp+0x38], esp
    Push(c, c.eax);  // 005AF39B push eax
    CallAt(c, 0x0011D5E0, 0x005AF3A1);  // 005AF39C call 0x0011D5E0
    Push(c, c.esi);  // 005AF3A1 push esi
    CallAt(c, R32(0x922B54u), 0x005AF3A8);  // 005AF3A2 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005AF3A8 add esp, 0x08
    c.ecx = c.esp + 0x170u;  // 005AF3AB lea ecx, [esp+0x170]
    W8(c.esp + 0x350u, uint8_t(0x21u));  // 005AF3B2 mov byte ptr [esp+0x350], 0x21
    CallAt(c, 0x0011D640, 0x005AF3BF);  // 005AF3BA call 0x0011D640
    Push(c, 0x80821Cu);  // 005AF3BF push 0x80821C
    c.ecx = c.esp + 0x74u;  // 005AF3C4 lea ecx, [esp+0x74]
    CallAt(c, 0x0011EB50, 0x005AF3CD);  // 005AF3C8 call 0x0011EB50
    Push(c, c.ecx);  // 005AF3CD push ecx
    c.edx = c.esp + 0x74u;  // 005AF3CE lea edx, [esp+0x74]
    c.ecx = c.esp;  // 005AF3D2 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 005AF3D4 mov [esp+0x38], esp
    Push(c, c.edx);  // 005AF3D8 push edx
    W8(c.esp + 0x358u, uint8_t(0x23u));  // 005AF3D9 mov byte ptr [esp+0x358], 0x23
    CallAt(c, 0x0011D5E0, 0x005AF3E6);  // 005AF3E1 call 0x0011D5E0
    Push(c, c.esi);  // 005AF3E6 push esi
    CallAt(c, R32(0x922C1Cu), 0x005AF3ED);  // 005AF3E7 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 005AF3ED add esp, 0x08
    c.ecx = c.esp + 0x70u;  // 005AF3F0 lea ecx, [esp+0x70]
    W8(c.esp + 0x350u, uint8_t(0x21u));  // 005AF3F4 mov byte ptr [esp+0x350], 0x21
    CallAt(c, 0x0011D640, 0x005AF401);  // 005AF3FC call 0x0011D640
    c.eax = R32(0x921E54u);  // 005AF401 mov eax, [0x00921E54]
    c.edi = R32(c.eax + 0x9C4u);  // 005AF406 mov edi, [eax+0x9C4]
    c.ebp = c.eax + 0x9BCu;  // 005AF40C lea ebp, [eax+0x9BC]
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 005AF415 jb 0x005AF426
        c.ecx = c.edi + 0x4u;  // 005AF417 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 005AF41A push ecx
        c.edx = c.edi + 0x1u;  // 005AF41B lea edx, [edi+0x01]
        Push(c, c.edx);  // 005AF41E push edx
        c.ecx = c.ebp;  // 005AF41F mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005AF426);  // 005AF421 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 005AF426 mov eax, [ebp]
    c.eax = c.eax + c.edi * 4;  // 005AF429 lea eax, [eax+edi*4]
    Push(c, c.esi);  // 005AF42C push esi
    W32(c.eax, c.esi);  // 005AF42D mov [eax], esi
    CallAt(c, 0x0011DB20, 0x005AF434);  // 005AF42F call 0x0011DB20
    c.edi = c.eax;  // 005AF434 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AF436 add esp, 0x04
    if (c.edi == 0) {  // 005AF43B jnz 0x005AF442
        c.edi = 0x922E94u;  // 005AF43D mov edi, 0x922E94
    }
    Push(c, 0x4D751CE9u);  // 005AF442 push 0x4D751CE9
    c.ecx = c.edi;  // 005AF447 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AF44E);  // 005AF449 call 0x0011DB70
    if (c.eax == 0) {  // 005AF450 jnz 0x005AF464
        c.eax = R32(0x922EC0u);  // 005AF452 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AF457 push eax
        Push(c, 0x4D751CE9u);  // 005AF458 push 0x4D751CE9
        c.ecx = c.edi;  // 005AF45D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AF464);  // 005AF45F call 0x0011EA10
    }
    W32(c.eax, c.ebx);  // 005AF464 mov [eax], ebx
    c.edi = R32(0x921E54u);  // 005AF466 mov edi, [0x00921E54]
    c.ecx = R32(c.edi + 0xDACu);  // 005AF46C mov ecx, [edi+0xDAC]
    c.edi = c.edi + 0xDA4u;  // 005AF472 add edi, 0xDA4
    c.eax = c.ebx + 0x4u;  // 005AF478 lea eax, [ebx+0x04]
    if (c.eax < c.ecx) {  // 005AF47D jnb 0x005AF487
        c.ecx = R32(c.edi);  // 005AF47F mov ecx, [edi]
        c.eax = c.ecx + c.ebx * 4 + 0x10u;  // 005AF481 lea eax, [ecx+ebx*4+0x10]
        goto loc_005AF49A;  // 005AF485 jmp 0x005AF49A
    }
    c.eax = c.eax + 1u;  // 005AF487 inc eax
    c.edx = c.eax + 0x3u;  // 005AF488 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005AF48B push edx
    Push(c, c.eax);  // 005AF48C push eax
    c.ecx = c.edi;  // 005AF48D mov ecx, edi
    CallAt(c, 0x0045C2E0, 0x005AF494);  // 005AF48F call 0x0045C2E0
    c.eax = R32(c.edi);  // 005AF494 mov eax, [edi]
    c.eax = c.eax + c.ebx * 4 + 0x10u;  // 005AF496 lea eax, [eax+ebx*4+0x10]
loc_005AF49A:
    Push(c, c.eax);  // 005AF49A push eax
    Push(c, c.esi);  // 005AF49B push esi
    CallAt(c, 0x0011DB20, 0x005AF4A1);  // 005AF49C call 0x0011DB20
    c.edi = c.eax;  // 005AF4A1 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AF4A3 add esp, 0x04
    if (c.edi == 0) {  // 005AF4A8 jnz 0x005AF4AF
        c.edi = 0x922E94u;  // 005AF4AA mov edi, 0x922E94
    }
    Push(c, 0xCE67DD8u);  // 005AF4AF push 0xCE67DD8
    c.ecx = c.edi;  // 005AF4B4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AF4BB);  // 005AF4B6 call 0x0011DB70
    c.ebp = c.eax;  // 005AF4BB mov ebp, eax
    if (c.ebp == 0) {  // 005AF4BF jnz 0x005AF513
        Push(c, c.eax);  // 005AF4C1 push eax
        c.ecx = c.esp + 0x118u;  // 005AF4C2 lea ecx, [esp+0x118]
        CallAt(c, 0x0011D5D0, 0x005AF4CE);  // 005AF4C9 call 0x0011D5D0
        c.ecx = c.esp + 0x5Cu;  // 005AF4CE lea ecx, [esp+0x5C]
        W32(c.esp + 0x38u, c.ecx);  // 005AF4D2 mov [esp+0x38], ecx
        Push(c, c.eax);  // 005AF4D6 push eax
        W8(c.esp + 0x358u, uint8_t(0x25u));  // 005AF4D7 mov byte ptr [esp+0x358], 0x25
        CallAt(c, 0x0011D5E0, 0x005AF4E4);  // 005AF4DF call 0x0011D5E0
        c.edx = R32(c.esp + 0x5Cu);  // 005AF4E4 mov edx, [esp+0x5C]
        Push(c, c.edx);  // 005AF4E8 push edx
        Push(c, 0xCE67DD8u);  // 005AF4E9 push 0xCE67DD8
        c.ecx = c.edi;  // 005AF4EE mov ecx, edi
        W8(c.esp + 0x35Cu, uint8_t(0x24u));  // 005AF4F0 mov byte ptr [esp+0x35C], 0x24
        CallAt(c, 0x0011EA10, 0x005AF4FD);  // 005AF4F8 call 0x0011EA10
        c.ecx = c.esp + 0x114u;  // 005AF4FD lea ecx, [esp+0x114]
        c.ebp = c.eax;  // 005AF504 mov ebp, eax
        W8(c.esp + 0x354u, uint8_t(0x21u));  // 005AF506 mov byte ptr [esp+0x354], 0x21
        CallAt(c, 0x0011D640, 0x005AF513);  // 005AF50E call 0x0011D640
    }
    c.ecx = c.ebp;  // 005AF513 mov ecx, ebp
    CallAt(c, 0x0011D600, 0x005AF51A);  // 005AF515 call 0x0011D600
    Push(c, c.esi);  // 005AF51A push esi
    CallAt(c, 0x0011DB20, 0x005AF520);  // 005AF51B call 0x0011DB20
    c.edi = c.eax;  // 005AF520 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AF522 add esp, 0x04
    if (c.edi == 0) {  // 005AF527 jnz 0x005AF52E
        c.edi = 0x922E94u;  // 005AF529 mov edi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 005AF52E push 0xA6289AC2
    c.ecx = c.edi;  // 005AF533 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AF53A);  // 005AF535 call 0x0011DB70
    if (c.eax == 0) {  // 005AF53C jnz 0x005AF54B
        Push(c, c.eax);  // 005AF53E push eax
        Push(c, 0xA6289AC2u);  // 005AF53F push 0xA6289AC2
        c.ecx = c.edi;  // 005AF544 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AF54B);  // 005AF546 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 005AF54B mov ecx, [esp+0x10]
    W32(c.eax, c.ecx);  // 005AF54F mov [eax], ecx
    Push(c, c.ecx);  // 005AF551 push ecx
    c.eax = c.esp + 0x2E0u;  // 005AF552 lea eax, [esp+0x2E0]
    Push(c, c.eax);  // 005AF559 push eax
    CallAt(c, R32(0x922B20u), 0x005AF560);  // 005AF55A call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AF560 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005AF562 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005AF565 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 005AF568 movss xmm0, dword ptr [esp+0x48]
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 005AF56E movss xmm1, dword ptr [esp+0x44]
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 005AF574 movss xmm2, dword ptr [esp+0x40]
    W32(c.esp + 0xDCu, c.ecx);  // 005AF57A mov [esp+0xDC], ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0xDCu);  // 005AF581 subss xmm2, [esp+0xDC]
    W32(c.esp + 0xE0u, c.edx);  // 005AF58A mov [esp+0xE0], edx
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xE0u);  // 005AF591 subss xmm1, [esp+0xE0]
    W32(c.esp + 0xE4u, c.eax);  // 005AF59A mov [esp+0xE4], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xE4u);  // 005AF5A1 subss xmm0, [esp+0xE4]
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 005AF5AA movss [esp+0x20], xmm2
    c.ecx = R32(c.esp + 0x20u);  // 005AF5B0 mov ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 005AF5B4 movss [esp+0x24], xmm1
    c.edx = R32(c.esp + 0x24u);  // 005AF5BA mov edx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005AF5BE movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 005AF5C4 mov eax, [esp+0x28]
    Push(c, c.esi);  // 005AF5C8 push esi
    W32(c.esp + 0x44u, c.ecx);  // 005AF5C9 mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 005AF5CD mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 005AF5D1 mov [esp+0x4C], eax
    CallAt(c, 0x0011DB20, 0x005AF5DA);  // 005AF5D5 call 0x0011DB20
    c.ebp = c.eax;  // 005AF5DA mov ebp, eax
    c.esp = c.esp + 0xCu;  // 005AF5DC add esp, 0x0C
    if (c.ebp == 0) {  // 005AF5E1 jnz 0x005AF5E8
        c.ebp = 0x922E94u;  // 005AF5E3 mov ebp, 0x922E94
    }
    Push(c, 0xCE67DD8u);  // 005AF5E8 push 0xCE67DD8
    c.ecx = c.ebp;  // 005AF5ED mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x005AF5F4);  // 005AF5EF call 0x0011DB70
    c.edi = c.eax;  // 005AF5F4 mov edi, eax
    if (c.edi == 0) {  // 005AF5F8 jnz 0x005AF64C
        Push(c, c.eax);  // 005AF5FA push eax
        c.ecx = c.esp + 0x1B4u;  // 005AF5FB lea ecx, [esp+0x1B4]
        CallAt(c, 0x0011D5D0, 0x005AF607);  // 005AF602 call 0x0011D5D0
        c.ecx = c.esp + 0x5Cu;  // 005AF607 lea ecx, [esp+0x5C]
        W32(c.esp + 0x34u, c.ecx);  // 005AF60B mov [esp+0x34], ecx
        Push(c, c.eax);  // 005AF60F push eax
        W8(c.esp + 0x354u, uint8_t(0x28u));  // 005AF610 mov byte ptr [esp+0x354], 0x28
        CallAt(c, 0x0011D5E0, 0x005AF61D);  // 005AF618 call 0x0011D5E0
        c.edx = R32(c.esp + 0x5Cu);  // 005AF61D mov edx, [esp+0x5C]
        Push(c, c.edx);  // 005AF621 push edx
        Push(c, 0xCE67DD8u);  // 005AF622 push 0xCE67DD8
        c.ecx = c.ebp;  // 005AF627 mov ecx, ebp
        W8(c.esp + 0x358u, uint8_t(0x27u));  // 005AF629 mov byte ptr [esp+0x358], 0x27
        CallAt(c, 0x0011EA10, 0x005AF636);  // 005AF631 call 0x0011EA10
        c.ecx = c.esp + 0x1B0u;  // 005AF636 lea ecx, [esp+0x1B0]
        c.edi = c.eax;  // 005AF63D mov edi, eax
        W8(c.esp + 0x350u, uint8_t(0x21u));  // 005AF63F mov byte ptr [esp+0x350], 0x21
        CallAt(c, 0x0011D640, 0x005AF64C);  // 005AF647 call 0x0011D640
    }
    Push(c, 0x0u);  // 005AF64C push 0x00
    Push(c, c.edi);  // 005AF64E push edi
    Push(c, c.esi);  // 005AF64F push esi
    CallAt(c, R32(0x922548u), 0x005AF656);  // 005AF650 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005AF656 add esp, 0x0C
    Push(c, 0x82DFEBu);  // 005AF659 push 0x82DFEB
    c.ecx = c.esp + 0x124u;  // 005AF65E lea ecx, [esp+0x124]
    CallAt(c, 0x0011EB50, 0x005AF66A);  // 005AF665 call 0x0011EB50
    c.edi = R32(c.esp + 0x10u);  // 005AF66A mov edi, [esp+0x10]
    Push(c, 0x0u);  // 005AF66E push 0x00
    c.ecx = c.esp + 0x4Cu;  // 005AF670 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005AF674 push ecx
    c.edx = c.esp + 0x40u;  // 005AF675 lea edx, [esp+0x40]
    Push(c, c.edx);  // 005AF679 push edx
    Push(c, c.eax);  // 005AF67A push eax
    Push(c, c.edi);  // 005AF67B push edi
    Push(c, c.esi);  // 005AF67C push esi
    W8(c.esp + 0x368u, uint8_t(0x2Au));  // 005AF67D mov byte ptr [esp+0x368], 0x2A
    CallAt(c, R32(0x9224F4u), 0x005AF68B);  // 005AF685 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005AF68B add esp, 0x18
    c.ecx = c.esp + 0x120u;  // 005AF68E lea ecx, [esp+0x120]
    W8(c.esp + 0x350u, uint8_t(0x21u));  // 005AF695 mov byte ptr [esp+0x350], 0x21
    CallAt(c, 0x0011D640, 0x005AF6A2);  // 005AF69D call 0x0011D640
    Push(c, 0xCu);  // 005AF6A2 push 0x0C
    CallAt(c, R32(0x922928u), 0x005AF6AA);  // 005AF6A4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AF6AA add esp, 0x04
    if (c.eax != 0) {  // 005AF6AF jz 0x005AF6C3
        W32(c.eax, 0x7F5BA0u);  // 005AF6B1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x58EBE0u);  // 005AF6B7 mov dword ptr [eax+0x04], 0x58EBE0
        W32(c.eax + 0x8u, c.esi);  // 005AF6BE mov [eax+0x08], esi
        goto loc_005AF6C5;  // 005AF6C1 jmp 0x005AF6C5
    }
    c.eax = 0u;  // 005AF6C3 xor eax, eax
loc_005AF6C5:
    Push(c, 0x0u);  // 005AF6C5 push 0x00
    Push(c, c.eax);  // 005AF6C7 push eax
    Push(c, c.esi);  // 005AF6C8 push esi
    Push(c, 0x0u);  // 005AF6C9 push 0x00
    Push(c, 0x0u);  // 005AF6CB push 0x00
    Push(c, 0x0u);  // 005AF6CD push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AF6D5);  // 005AF6CF call [0x0092216C]
    Push(c, c.edi);  // 005AF6D5 push edi
    CallAt(c, 0x0011DB20, 0x005AF6DB);  // 005AF6D6 call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 005AF6DB add esp, 0x1C
    if (c.eax == 0) {  // 005AF6E0 jnz 0x005AF6E7
        c.eax = 0x922E94u;  // 005AF6E2 mov eax, 0x922E94
    }
    Push(c, 0x626BBA27u);  // 005AF6E7 push 0x626BBA27
    c.ecx = c.eax;  // 005AF6EC mov ecx, eax
    CallAt(c, 0x0045CD50, 0x005AF6F3);  // 005AF6EE call 0x0045CD50
    c.edi = c.eax;  // 005AF6F3 mov edi, eax
    if (c.ebx >= R32(c.edi + 0x8u)) {  // 005AF6F8 jb 0x005AF709
        c.eax = c.ebx + 0x4u;  // 005AF6FA lea eax, [ebx+0x04]
        Push(c, c.eax);  // 005AF6FD push eax
        c.eax = c.eax + 0xFFFFFFFDu;  // 005AF6FE add eax, 0xFFFFFFFD
        Push(c, c.eax);  // 005AF701 push eax
        c.ecx = c.edi;  // 005AF702 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005AF709);  // 005AF704 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005AF709 mov eax, [edi]
    c.ecx = c.ebx * 4;  // 005AF70B lea ecx, [ebx*4]
    c.eax = c.eax + c.ecx;  // 005AF712 add eax, ecx
    c.ecx = c.esp + 0x64u;  // 005AF714 lea ecx, [esp+0x64]
    W32(c.eax, c.esi);  // 005AF718 mov [eax], esi
    W8(c.esp + 0x350u, uint8_t(0x1Cu));  // 005AF71A mov byte ptr [esp+0x350], 0x1C
    CallAt(c, 0x0011D640, 0x005AF727);  // 005AF722 call 0x0011D640
    Push(c, 0x11D640u);  // 005AF727 push 0x11D640
    Push(c, 0x4u);  // 005AF72C push 0x04
    Push(c, 0x4u);  // 005AF72E push 0x04
    c.eax = c.esp + 0x1DCu;  // 005AF730 lea eax, [esp+0x1DC]
    Push(c, c.eax);  // 005AF737 push eax
    W8(c.esp + 0x360u, uint8_t(0x18u));  // 005AF738 mov byte ptr [esp+0x360], 0x18
    CallAt(c, 0x001F2399, 0x005AF745);  // 005AF740 call 0x001F2399
    Push(c, 0x11D640u);  // 005AF745 push 0x11D640
    Push(c, 0x4u);  // 005AF74A push 0x04
    Push(c, 0x4u);  // 005AF74C push 0x04
    c.ecx = c.esp + 0x1CCu;  // 005AF74E lea ecx, [esp+0x1CC]
    Push(c, c.ecx);  // 005AF755 push ecx
    W8(c.esp + 0x360u, uint8_t(0x0u));  // 005AF756 mov byte ptr [esp+0x360], 0x00
    CallAt(c, 0x001F2399, 0x005AF763);  // 005AF75E call 0x001F2399
    c.ebx = c.ebx + 1u;  // 005AF763 inc ebx
    c.eax = 0u;  // 005AF764 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x4u)) ? 1u : 0u);  // 005AF769 setl al
    if (c.eax != 0) goto loc_005AEF92;  // 005AF76E jnz 0x005AEF92
    c.ebx = R32(c.esp + 0x44u);  // 005AF774 mov ebx, [esp+0x44]
    ua = c.ebx;
    c.esi = R32(c.esp + 0x10u);  // 005AF77A mov esi, [esp+0x10]
    if (ua == 0) {  // 005AF77E jnz 0x005AF7AE
        c.edx = c.esp + 0x2F4u;  // 005AF780 lea edx, [esp+0x2F4]
        Push(c, c.esi);  // 005AF787 push esi
        Push(c, c.edx);  // 005AF788 push edx
        CallAt(c, R32(0x922B20u), 0x005AF78F);  // 005AF789 call [0x00922B20]
        c.edi = R32(0x921E54u);  // 005AF78F mov edi, [0x00921E54]
        c.ecx = R32(c.eax);  // 005AF795 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 005AF797 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 005AF79A mov eax, [eax+0x08]
        c.esp = c.esp + 0x8u;  // 005AF79D add esp, 0x08
        c.edi = c.edi + 0xB44u;  // 005AF7A0 add edi, 0xB44
        W32(c.edi, c.ecx);  // 005AF7A6 mov [edi], ecx
        W32(c.edi + 0x4u, c.edx);  // 005AF7A8 mov [edi+0x04], edx
        W32(c.edi + 0x8u, c.eax);  // 005AF7AB mov [edi+0x08], eax
    }
    c.eax = R32(0x921E54u);  // 005AF7AE mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005AF7B5 jz 0x005AF7BC
        c.eax = c.eax + 0x4u;  // 005AF7B7 add eax, 0x04
        goto loc_005AF7BE;  // 005AF7BA jmp 0x005AF7BE
    }
    c.eax = 0u;  // 005AF7BC xor eax, eax
loc_005AF7BE:
    c.edi = R32(c.eax);  // 005AF7BE mov edi, [eax]
    Push(c, 0x10u);  // 005AF7C0 push 0x10
    CallAt(c, R32(0x922928u), 0x005AF7C8);  // 005AF7C2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AF7C8 add esp, 0x04
    if (c.eax != 0) {  // 005AF7CD jz 0x005AF7E4
        W32(c.eax, 0x7F4A28u);  // 005AF7CF mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5A9930u);  // 005AF7D5 mov dword ptr [eax+0x04], 0x5A9930
        W32(c.eax + 0x8u, c.edi);  // 005AF7DC mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005AF7DF mov [eax+0x0C], esi
        goto loc_005AF7E6;  // 005AF7E2 jmp 0x005AF7E6
    }
    c.eax = 0u;  // 005AF7E4 xor eax, eax
loc_005AF7E6:
    Push(c, 0x0u);  // 005AF7E6 push 0x00
    Push(c, c.eax);  // 005AF7E8 push eax
    Push(c, c.edi);  // 005AF7E9 push edi
    Push(c, 0x0u);  // 005AF7EA push 0x00
    Push(c, 0x0u);  // 005AF7EC push 0x00
    Push(c, 0x0u);  // 005AF7EE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AF7F6);  // 005AF7F0 call [0x0092216C]
    Push(c, 0xF3DDDu);  // 005AF7F6 push 0xF3DDD
    Push(c, c.esi);  // 005AF7FB push esi
    CallAt(c, R32(0x922B94u), 0x005AF802);  // 005AF7FC call [0x00922B94]
    c.esp = c.esp + 0x20u;  // 005AF802 add esp, 0x20
    Push(c, 0x83AB98u);  // 005AF805 push 0x83AB98
    c.ecx = c.esp + 0x184u;  // 005AF80A lea ecx, [esp+0x184]
    CallAt(c, 0x0011EB50, 0x005AF816);  // 005AF811 call 0x0011EB50
    c.edi = c.eax;  // 005AF816 mov edi, eax
    c.eax = c.esp + 0x30Cu;  // 005AF818 lea eax, [esp+0x30C]
    Push(c, c.esi);  // 005AF81F push esi
    Push(c, c.eax);  // 005AF820 push eax
    W8(c.esp + 0x358u, uint8_t(0x2Bu));  // 005AF821 mov byte ptr [esp+0x358], 0x2B
    CallAt(c, R32(0x922B20u), 0x005AF82F);  // 005AF829 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AF82F mov ecx, [eax]
    W32(c.esp + 0x200u, c.ecx);  // 005AF831 mov [esp+0x200], ecx
    c.edx = R32(c.eax + 0x4u);  // 005AF838 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 005AF83B push 0x00
    c.ecx = c.esp + 0x204u;  // 005AF83D lea ecx, [esp+0x204]
    W32(c.esp + 0x208u, c.edx);  // 005AF844 mov [esp+0x208], edx
    c.eax = R32(c.eax + 0x8u);  // 005AF84B mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005AF84E push ecx
    Push(c, c.edi);  // 005AF84F push edi
    W32(c.esp + 0x214u, c.eax);  // 005AF850 mov [esp+0x214], eax
    CallAt(c, R32(0x9222F0u), 0x005AF85D);  // 005AF857 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005AF85D add esp, 0x14
    c.ecx = c.esp + 0x180u;  // 005AF860 lea ecx, [esp+0x180]
    c.ebp = c.eax;  // 005AF867 mov ebp, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AF869 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AF876);  // 005AF871 call 0x0011D640
    c.edi = c.ebx + 0x8u;  // 005AF876 lea edi, [ebx+0x08]
    c.ebx = R32(0x921E54u);  // 005AF879 mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xDACu);  // 005AF87F mov eax, [ebx+0xDAC]
    c.ebx = c.ebx + 0xDA4u;  // 005AF885 add ebx, 0xDA4
    if (c.edi >= c.eax) {  // 005AF88D jb 0x005AF89E
        c.eax = c.edi + 0x4u;  // 005AF88F lea eax, [edi+0x04]
        Push(c, c.eax);  // 005AF892 push eax
        c.ecx = c.edi + 0x1u;  // 005AF893 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 005AF896 push ecx
        c.ecx = c.ebx;  // 005AF897 mov ecx, ebx
        CallAt(c, 0x0045C2E0, 0x005AF89E);  // 005AF899 call 0x0045C2E0
    }
    c.edx = R32(c.ebx);  // 005AF89E mov edx, [ebx]
    c.eax = c.edx + c.edi * 4;  // 005AF8A0 lea eax, [edx+edi*4]
    Push(c, 0x0u);  // 005AF8A3 push 0x00
    Push(c, c.eax);  // 005AF8A5 push eax
    Push(c, c.ebp);  // 005AF8A6 push ebp
    CallAt(c, R32(0x922548u), 0x005AF8AD);  // 005AF8A7 call [0x00922548]
    Push(c, c.esi);  // 005AF8AD push esi
    Push(c, c.ebp);  // 005AF8AE push ebp
    CallAt(c, R32(0x9224FCu), 0x005AF8B5);  // 005AF8AF call [0x009224FC]
    Push(c, c.esi);  // 005AF8B5 push esi
    CallAt(c, 0x0011DB20, 0x005AF8BB);  // 005AF8B6 call 0x0011DB20
    c.edi = c.eax;  // 005AF8BB mov edi, eax
    c.esp = c.esp + 0x18u;  // 005AF8BD add esp, 0x18
    if (c.edi == 0) {  // 005AF8C2 jnz 0x005AF8C9
        c.edi = 0x922E94u;  // 005AF8C4 mov edi, 0x922E94
    }
    Push(c, 0xB4730057u);  // 005AF8C9 push 0xB4730057
    c.ecx = c.edi;  // 005AF8CE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AF8D5);  // 005AF8D0 call 0x0011DB70
    if (c.eax == 0) {  // 005AF8D7 jnz 0x005AF8E6
        Push(c, c.eax);  // 005AF8D9 push eax
        Push(c, 0xB4730057u);  // 005AF8DA push 0xB4730057
        c.ecx = c.edi;  // 005AF8DF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AF8E6);  // 005AF8E1 call 0x0011EA10
    }
    c.ebx = R32(c.esp + 0x44u);  // 005AF8E6 mov ebx, [esp+0x44]
    ua = c.ebx;
    W32(c.eax, c.ebp);  // 005AF8EC mov [eax], ebp
    if (ua != 0) {  // 005AF8EE jz 0x005AF8F5
        if (c.ebx != 0x3u) goto loc_005AF93C;  // 005AF8F3 jnz 0x005AF93C
    }
    Push(c, c.esi);  // 005AF8F5 push esi
    CallAt(c, 0x0011DB20, 0x005AF8FB);  // 005AF8F6 call 0x0011DB20
    c.edi = c.eax;  // 005AF8FB mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AF8FD add esp, 0x04
    if (c.edi == 0) {  // 005AF902 jnz 0x005AF909
        c.edi = 0x922E94u;  // 005AF904 mov edi, 0x922E94
    }
    Push(c, 0x7827B39Eu);  // 005AF909 push 0x7827B39E
    c.ecx = c.edi;  // 005AF90E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AF915);  // 005AF910 call 0x0011DB70
    if (c.eax == 0) {  // 005AF917 jnz 0x005AF939
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005AF919 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x130u, uint8_t((c.eax & 0xFF)));  // 005AF91E mov byte ptr [esp+0x130], al
        c.ecx = R32(c.esp + 0x130u);  // 005AF925 mov ecx, [esp+0x130]
        Push(c, c.ecx);  // 005AF92C push ecx
        Push(c, 0x7827B39Eu);  // 005AF92D push 0x7827B39E
        c.ecx = c.edi;  // 005AF932 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AF939);  // 005AF934 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 005AF939 mov byte ptr [eax], 0x01
loc_005AF93C:
    Push(c, c.ecx);  // 005AF93C push ecx
    c.eax = c.esp;  // 005AF93D mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005AF93F mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 005AF943 mov [eax], esi
    CallAt(c, 0x005AB7C0, 0x005AF94A);  // 005AF945 call 0x005AB7C0
    Push(c, 0xCu);  // 005AF94A push 0x0C
    CallAt(c, R32(0x922928u), 0x005AF952);  // 005AF94C call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005AF952 add esp, 0x08
    if (c.eax != 0) {  // 005AF957 jz 0x005AF96B
        W32(c.eax, 0x7F5BA0u);  // 005AF959 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56BDA0u);  // 005AF95F mov dword ptr [eax+0x04], 0x56BDA0
        W32(c.eax + 0x8u, c.esi);  // 005AF966 mov [eax+0x08], esi
        goto loc_005AF96D;  // 005AF969 jmp 0x005AF96D
    }
    c.eax = 0u;  // 005AF96B xor eax, eax
loc_005AF96D:
    Push(c, 0x0u);  // 005AF96D push 0x00
    Push(c, c.eax);  // 005AF96F push eax
    Push(c, c.esi);  // 005AF970 push esi
    Push(c, 0x0u);  // 005AF971 push 0x00
    Push(c, 0x0u);  // 005AF973 push 0x00
    Push(c, 0x0u);  // 005AF975 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AF97D);  // 005AF977 call [0x0092216C]
    Push(c, 0xCu);  // 005AF97D push 0x0C
    CallAt(c, R32(0x922928u), 0x005AF985);  // 005AF97F call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005AF985 add esp, 0x1C
    if (c.eax != 0) {  // 005AF98A jz 0x005AF99E
        W32(c.eax, 0x7F5BA0u);  // 005AF98C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56BFE0u);  // 005AF992 mov dword ptr [eax+0x04], 0x56BFE0
        W32(c.eax + 0x8u, c.esi);  // 005AF999 mov [eax+0x08], esi
        goto loc_005AF9A0;  // 005AF99C jmp 0x005AF9A0
    }
    c.eax = 0u;  // 005AF99E xor eax, eax
loc_005AF9A0:
    Push(c, 0x0u);  // 005AF9A0 push 0x00
    Push(c, c.eax);  // 005AF9A2 push eax
    Push(c, c.esi);  // 005AF9A3 push esi
    Push(c, 0x0u);  // 005AF9A4 push 0x00
    Push(c, 0x0u);  // 005AF9A6 push 0x00
    Push(c, 0x0u);  // 005AF9A8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AF9B0);  // 005AF9AA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005AF9B0 add esp, 0x18
    c.ebx = c.ebx + 1u;  // 005AF9B3 inc ebx
    c.eax = 0u;  // 005AF9B4 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x5u)) ? 1u : 0u);  // 005AF9B9 setl al
    W32(c.esp + 0x44u, c.ebx);  // 005AF9BC mov [esp+0x44], ebx
    if (c.eax != 0) goto loc_005ADC70;  // 005AF9C2 jnz 0x005ADC70
    c.eax = R32(0x921E54u);  // 005AF9C8 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005AF9CF jz 0x005AF9D6
        c.eax = c.eax + 0x4u;  // 005AF9D1 add eax, 0x04
        goto loc_005AF9D8;  // 005AF9D4 jmp 0x005AF9D8
    }
    c.eax = 0u;  // 005AF9D6 xor eax, eax
loc_005AF9D8:
    c.esi = R32(c.eax);  // 005AF9D8 mov esi, [eax]
    Push(c, 0xCu);  // 005AF9DA push 0x0C
    CallAt(c, R32(0x922928u), 0x005AF9E2);  // 005AF9DC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AF9E2 add esp, 0x04
    if (c.eax != 0) {  // 005AF9E7 jz 0x005AF9FB
        W32(c.eax, 0x7F5BA0u);  // 005AF9E9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x567510u);  // 005AF9EF mov dword ptr [eax+0x04], 0x567510
        W32(c.eax + 0x8u, c.esi);  // 005AF9F6 mov [eax+0x08], esi
        goto loc_005AF9FD;  // 005AF9F9 jmp 0x005AF9FD
    }
    c.eax = 0u;  // 005AF9FB xor eax, eax
loc_005AF9FD:
    Push(c, 0x0u);  // 005AF9FD push 0x00
    Push(c, c.eax);  // 005AF9FF push eax
    Push(c, c.esi);  // 005AFA00 push esi
    Push(c, 0x0u);  // 005AFA01 push 0x00
    Push(c, 0x0u);  // 005AFA03 push 0x00
    Push(c, 0x0u);  // 005AFA05 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AFA0D);  // 005AFA07 call [0x0092216C]
    Push(c, 0x8342CCu);  // 005AFA0D push 0x8342CC
    Push(c, 0x839384u);  // 005AFA12 push 0x839384
    CallAt(c, R32(0x9222E4u), 0x005AFA1D);  // 005AFA17 call [0x009222E4]
    Push(c, 0x83B5E0u);  // 005AFA1D push 0x83B5E0
    Push(c, 0x8083A8u);  // 005AFA22 push 0x8083A8
    CallAt(c, R32(0x9222E4u), 0x005AFA2D);  // 005AFA27 call [0x009222E4]
    Push(c, 0x839704u);  // 005AFA2D push 0x839704
    Push(c, 0x83935Cu);  // 005AFA32 push 0x83935C
    CallAt(c, R32(0x9222E4u), 0x005AFA3D);  // 005AFA37 call [0x009222E4]
    Push(c, 0x832FE0u);  // 005AFA3D push 0x832FE0
    Push(c, 0x839344u);  // 005AFA42 push 0x839344
    CallAt(c, R32(0x9222E4u), 0x005AFA4D);  // 005AFA47 call [0x009222E4]
    c.eax = R32(c.esp + 0x5Cu);  // 005AFA4D mov eax, [esp+0x5C]
    c.esp = c.esp + 0x38u;  // 005AFA51 add esp, 0x38
    ua = c.eax;
    W32(c.esp + 0x350u, 0xFFFFFFFFu);  // 005AFA56 mov dword ptr [esp+0x350], 0xFFFFFFFF
    if (ua != 0) {  // 005AFA61 jz 0x005AFA6C
        Push(c, c.eax);  // 005AFA63 push eax
        CallAt(c, 0x002F5E10, 0x005AFA69);  // 005AFA64 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005AFA69 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x348u);  // 005AFA6C mov ecx, [esp+0x348]
    c.edi = Pop(c);  // 005AFA73 pop edi
    c.esi = Pop(c);  // 005AFA74 pop esi
    c.ebp = Pop(c);  // 005AFA75 pop ebp
    W32(c.fs_base, c.ecx);  // 005AFA76 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005AFA7D pop ebx
    c.esp = c.esp + 0x344u;  // 005AFA7E add esp, 0x344
    return Ret(c);  // 005AFA84 ret
}

// BroLvl_liberator_SetupBomberModelsTail (005AEB1D): a piece of BroLvl_liberator_SetupBomberModels (+0x140D); the texts script_origin, liberator_, script_model, target_f_center, target_f_nose, target_f_lwing, target_f_rwing, target_f_tail, tag_chin, tag_dorsal, tag_belly, tag_tail, b24_ai_chin_turret, b24_ai_dorsal_turret, b24_ai_belly_turret, b24_ai_tail_turret, misc_turret, HINT_NONE, _turret_, ally, cg_tracerchance, cg_tracerWidth, 10000, cg_tracerSpeed, 500, cg_tracerlength; calls ScriptString_FromText, DynArray_Reserve12_PROLOGUE, DynArray_Resize, ScriptString_Release, ScrString_AppendInt, ScriptString_Copy, DynArray_ReserveString_PROLOGUE, DynArray_Resize4_PROLOGUE, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptKeyTable_SetArray, ScrHandle_GetString2B50, ScriptString_ConcatText, ScrString_CopyAppendInt, ScriptString_FromRep, ScriptString_Assign, ScriptKeyTable_GetArray, CRT_VectorDestructor, BroLvl_liberator_SetEntityKeyTable, Scr_Free; the script interface's 0x9222F0, 0x922B54, 0x922548, 0x9224FC, 0x922B94, 0x9221C4, 0x922B20, 0x92261C, 0x922300, 0x922584, 0x9225B4, 0x9225A4, 0x9225A0, 0x92255C, 0x922C1C, 0x9224F4, 0x922928, 0x92216C, 0x9222E4; a loop
void BroLvl_liberator_SetupBomberModelsTail(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_005AEB1D;
loc_005ADC70:
    Push(c, 0x83AB88u);  // 005ADC70 push 0x83AB88
    c.ecx = c.esp + 0x1ACu;  // 005ADC75 lea ecx, [esp+0x1AC]
    CallAt(c, 0x0011EB50, 0x005ADC81);  // 005ADC7C call 0x0011EB50
    c.esi = c.eax;  // 005ADC81 mov esi, eax
    c.ebp = R32(c.esp + 0x44u);  // 005ADC83 mov ebp, [esp+0x44]
    ua = c.ebp; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x350u, uint8_t(0x1u));  // 005ADC8B mov byte ptr [esp+0x350], 0x01
    if (ua >= ub) {  // 005ADC93 jb 0x005ADCA6
        c.edx = c.ebp + 0x4u;  // 005ADC95 lea edx, [ebp+0x04]
        Push(c, c.edx);  // 005ADC98 push edx
        c.eax = c.ebp + 0x1u;  // 005ADC99 lea eax, [ebp+0x01]
        Push(c, c.eax);  // 005ADC9C push eax
        c.ecx = c.esp + 0x2Cu;  // 005ADC9D lea ecx, [esp+0x2C]
        CallAt(c, 0x0045CDE0, 0x005ADCA6);  // 005ADCA1 call 0x0045CDE0
    }
    c.ecx = R32(c.esp + 0x24u);  // 005ADCA6 mov ecx, [esp+0x24]
    c.eax = c.ebp + c.ebp * 2;  // 005ADCAA lea eax, [ebp+ebp*2]
    c.eax = c.eax << 2u;  // 005ADCAE shl eax, 0x02
    W32(c.esp + 0x30u, c.eax);  // 005ADCB1 mov [esp+0x30], eax
    c.eax = c.eax + c.ecx;  // 005ADCB5 add eax, ecx
    Push(c, 0x0u);  // 005ADCB7 push 0x00
    Push(c, c.eax);  // 005ADCB9 push eax
    Push(c, c.esi);  // 005ADCBA push esi
    W32(c.esp + 0x20u, c.eax);  // 005ADCBB mov [esp+0x20], eax
    CallAt(c, R32(0x9222F0u), 0x005ADCC5);  // 005ADCBF call [0x009222F0]
    c.esi = R32(0x921E54u);  // 005ADCC5 mov esi, [0x00921E54]
    c.esi = c.esi + 0xAE0u;  // 005ADCCB add esi, 0xAE0
    c.ebx = c.eax;  // 005ADCD1 mov ebx, eax
    c.eax = R32(c.esi + 0x8u);  // 005ADCD3 mov eax, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 005ADCD6 add esp, 0x0C
    if (c.ebp >= c.eax) {  // 005ADCDB jb 0x005ADCEC
        c.edx = c.ebp + 0x4u;  // 005ADCDD lea edx, [ebp+0x04]
        Push(c, c.edx);  // 005ADCE0 push edx
        c.eax = c.ebp + 0x1u;  // 005ADCE1 lea eax, [ebp+0x01]
        Push(c, c.eax);  // 005ADCE4 push eax
        c.ecx = c.esi;  // 005ADCE5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005ADCEC);  // 005ADCE7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005ADCEC mov eax, [esi]
    c.edi = c.ebp * 4;  // 005ADCEE lea edi, [ebp*4]
    c.eax = c.eax + c.edi;  // 005ADCF5 add eax, edi
    c.ecx = c.esp + 0x1A8u;  // 005ADCF7 lea ecx, [esp+0x1A8]
    W32(c.eax, c.ebx);  // 005ADCFE mov [eax], ebx
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005ADD00 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005ADD0D);  // 005ADD08 call 0x0011D640
    c.esi = R32(0x921E54u);  // 005ADD0D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005ADD13 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005ADD19 add esi, 0xAE0
    if (c.ebp >= c.eax) {  // 005ADD21 jb 0x005ADD32
        c.ecx = c.ebp + 0x4u;  // 005ADD23 lea ecx, [ebp+0x04]
        Push(c, c.ecx);  // 005ADD26 push ecx
        c.edx = c.ebp + 0x1u;  // 005ADD27 lea edx, [ebp+0x01]
        Push(c, c.edx);  // 005ADD2A push edx
        c.ecx = c.esi;  // 005ADD2B mov ecx, esi
        CallAt(c, 0x00015A90, 0x005ADD32);  // 005ADD2D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005ADD32 mov eax, [esi]
    c.esi = R32(c.eax + c.edi * 1);  // 005ADD34 mov esi, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 005ADD37 add eax, edi
    Push(c, c.ebp);  // 005ADD39 push ebp
    c.eax = c.esp + 0x144u;  // 005ADD3A lea eax, [esp+0x144]
    Push(c, 0x808498u);  // 005ADD41 push 0x808498
    Push(c, c.eax);  // 005ADD46 push eax
    W32(c.esp + 0x1Cu, c.esi);  // 005ADD47 mov [esp+0x1C], esi
    CallAt(c, 0x0011A7D0, 0x005ADD50);  // 005ADD4B call 0x0011A7D0
    c.esp = c.esp + 0x8u;  // 005ADD50 add esp, 0x08
    c.ecx = c.esp;  // 005ADD53 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 005ADD55 mov [esp+0x38], esp
    Push(c, c.eax);  // 005ADD59 push eax
    W8(c.esp + 0x358u, uint8_t(0x2u));  // 005ADD5A mov byte ptr [esp+0x358], 0x02
    CallAt(c, 0x0011D5E0, 0x005ADD67);  // 005ADD62 call 0x0011D5E0
    Push(c, c.esi);  // 005ADD67 push esi
    CallAt(c, R32(0x922B54u), 0x005ADD6E);  // 005ADD68 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005ADD6E add esp, 0x08
    c.ecx = c.esp + 0x140u;  // 005ADD71 lea ecx, [esp+0x140]
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005ADD78 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005ADD85);  // 005ADD80 call 0x0011D640
    Push(c, 0x83AB98u);  // 005ADD85 push 0x83AB98
    c.ecx = c.esp + 0x194u;  // 005ADD8A lea ecx, [esp+0x194]
    CallAt(c, 0x0011EB50, 0x005ADD96);  // 005ADD91 call 0x0011EB50
    c.esi = c.eax;  // 005ADD96 mov esi, eax
    ua = c.ebp; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x350u, uint8_t(0x3u));  // 005ADD9C mov byte ptr [esp+0x350], 0x03
    if (ua < ub) {  // 005ADDA4 jnb 0x005ADDAC
        c.eax = R32(c.esp + 0x14u);  // 005ADDA6 mov eax, [esp+0x14]
        goto loc_005ADDCB;  // 005ADDAA jmp 0x005ADDCB
    }
    c.ecx = c.ebp + 0x4u;  // 005ADDAC lea ecx, [ebp+0x04]
    Push(c, c.ecx);  // 005ADDAF push ecx
    c.edx = c.ebp + 0x1u;  // 005ADDB0 lea edx, [ebp+0x01]
    Push(c, c.edx);  // 005ADDB3 push edx
    c.ecx = c.esp + 0x2Cu;  // 005ADDB4 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045CDE0, 0x005ADDBD);  // 005ADDB8 call 0x0045CDE0
    c.eax = R32(c.esp + 0x24u);  // 005ADDBD mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x30u);  // 005ADDC1 mov ecx, [esp+0x30]
    c.eax = c.eax + c.ecx;  // 005ADDC5 add eax, ecx
    W32(c.esp + 0x14u, c.eax);  // 005ADDC7 mov [esp+0x14], eax
loc_005ADDCB:
    Push(c, 0x0u);  // 005ADDCB push 0x00
    Push(c, c.eax);  // 005ADDCD push eax
    Push(c, c.esi);  // 005ADDCE push esi
    CallAt(c, R32(0x9222F0u), 0x005ADDD5);  // 005ADDCF call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005ADDD5 add esp, 0x0C
    c.ecx = c.esp + 0x190u;  // 005ADDD8 lea ecx, [esp+0x190]
    c.ebx = c.eax;  // 005ADDDF mov ebx, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005ADDE1 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005ADDEE);  // 005ADDE9 call 0x0011D640
    c.esi = R32(0x921E54u);  // 005ADDEE mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005ADDF4 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005ADDFA add esi, 0xDA4
    if (c.ebp == 0) {  // 005ADE02 jnz 0x005ADE1E
        if (c.eax <= 0x11u) {  // 005ADE07 jnbe 0x005ADE14
            Push(c, 0x15u);  // 005ADE09 push 0x15
            Push(c, 0x12u);  // 005ADE0B push 0x12
            c.ecx = c.esi;  // 005ADE0D mov ecx, esi
            CallAt(c, 0x0045C2E0, 0x005ADE14);  // 005ADE0F call 0x0045C2E0
        }
        c.eax = R32(c.esi);  // 005ADE14 mov eax, [esi]
        c.eax = c.eax + 0x44u;  // 005ADE16 add eax, 0x44
        Push(c, 0x0u);  // 005ADE19 push 0x00
        Push(c, c.eax);  // 005ADE1B push eax
        goto loc_005ADE32;  // 005ADE1C jmp 0x005ADE32
    }
    if (int32_t(c.eax) == 0) {  // 005ADE20 jnbe 0x005ADE2D
        Push(c, 0x4u);  // 005ADE22 push 0x04
        Push(c, 0x1u);  // 005ADE24 push 0x01
        c.ecx = c.esi;  // 005ADE26 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005ADE2D);  // 005ADE28 call 0x0045C2E0
    }
    c.esi = R32(c.esi);  // 005ADE2D mov esi, [esi]
    Push(c, 0x0u);  // 005ADE2F push 0x00
    Push(c, c.esi);  // 005ADE31 push esi
loc_005ADE32:
    Push(c, c.ebx);  // 005ADE32 push ebx
    CallAt(c, R32(0x922548u), 0x005ADE39);  // 005ADE33 call [0x00922548]
    c.edx = R32(c.esp + 0x1Cu);  // 005ADE39 mov edx, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 005ADE3D add esp, 0x0C
    Push(c, c.edx);  // 005ADE40 push edx
    Push(c, c.ebx);  // 005ADE41 push ebx
    CallAt(c, R32(0x9224FCu), 0x005ADE48);  // 005ADE42 call [0x009224FC]
    c.esi = R32(0x921E54u);  // 005ADE48 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB40u);  // 005ADE4E mov eax, [esi+0xB40]
    c.esi = c.esi + 0xB38u;  // 005ADE54 add esi, 0xB38
    c.esp = c.esp + 0x8u;  // 005ADE5A add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 005ADE5F jnbe 0x005ADE6C
        Push(c, 0x4u);  // 005ADE61 push 0x04
        Push(c, 0x1u);  // 005ADE63 push 0x01
        c.ecx = c.esi;  // 005ADE65 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005ADE6C);  // 005ADE67 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 005ADE6C mov esi, [esi]
    Push(c, c.ebx);  // 005ADE6E push ebx
    CallAt(c, 0x0011DB20, 0x005ADE74);  // 005ADE6F call 0x0011DB20
    c.edi = c.eax;  // 005ADE74 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005ADE76 add esp, 0x04
    if (c.edi == 0) {  // 005ADE7B jnz 0x005ADE82
        c.edi = 0x922E94u;  // 005ADE7D mov edi, 0x922E94
    }
    Push(c, 0x96613D9Eu);  // 005ADE82 push 0x96613D9E
    c.ecx = c.edi;  // 005ADE87 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005ADE8E);  // 005ADE89 call 0x0011DB70
    if (c.eax == 0) {  // 005ADE90 jnz 0x005ADEB7
        LoadSS(c, 0, R32(0x922EACu));  // 005ADE92 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x150u, c.xmm[0].u[0]);  // 005ADE9A movss [esp+0x150], xmm0
        c.eax = R32(c.esp + 0x150u);  // 005ADEA3 mov eax, [esp+0x150]
        Push(c, c.eax);  // 005ADEAA push eax
        Push(c, 0x96613D9Eu);  // 005ADEAB push 0x96613D9E
        c.ecx = c.edi;  // 005ADEB0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005ADEB7);  // 005ADEB2 call 0x0011EA10
    }
    c.ecx = R32(c.esi);  // 005ADEB7 mov ecx, [esi]
    Push(c, c.ebx);  // 005ADEB9 push ebx
    W32(c.eax, c.ecx);  // 005ADEBA mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x005ADEC1);  // 005ADEBC call 0x0011DB20
    c.esi = c.eax;  // 005ADEC1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005ADEC3 add esp, 0x04
    if (c.esi == 0) {  // 005ADEC8 jnz 0x005ADECF
        c.esi = 0x922E94u;  // 005ADECA mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 005ADECF push 0xC51BB6D1
    c.ecx = c.esi;  // 005ADED4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005ADEDB);  // 005ADED6 call 0x0011DB70
    if (c.eax == 0) {  // 005ADEDD jnz 0x005ADEF1
        c.eax = R32(0x922EC0u);  // 005ADEDF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005ADEE4 push eax
        Push(c, 0xC51BB6D1u);  // 005ADEE5 push 0xC51BB6D1
        c.ecx = c.esi;  // 005ADEEA mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005ADEF1);  // 005ADEEC call 0x0011EA10
    }
    Push(c, c.ebx);  // 005ADEF1 push ebx
    W32(c.eax, 0x0u);  // 005ADEF2 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x005ADEFD);  // 005ADEF8 call 0x0011DB20
    c.esi = c.eax;  // 005ADEFD mov esi, eax
    c.esp = c.esp + 0x4u;  // 005ADEFF add esp, 0x04
    if (c.esi == 0) {  // 005ADF04 jnz 0x005ADF0B
        c.esi = 0x922E94u;  // 005ADF06 mov esi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 005ADF0B push 0xA6289AC2
    c.ecx = c.esi;  // 005ADF10 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005ADF17);  // 005ADF12 call 0x0011DB70
    if (c.eax == 0) {  // 005ADF19 jnz 0x005ADF28
        Push(c, c.eax);  // 005ADF1B push eax
        Push(c, 0xA6289AC2u);  // 005ADF1C push 0xA6289AC2
        c.ecx = c.esi;  // 005ADF21 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005ADF28);  // 005ADF23 call 0x0011EA10
    }
    c.edi = R32(c.esp + 0x10u);  // 005ADF28 mov edi, [esp+0x10]
    Push(c, c.ebx);  // 005ADF2C push ebx
    W32(c.eax, c.edi);  // 005ADF2D mov [eax], edi
    CallAt(c, 0x0011DB20, 0x005ADF34);  // 005ADF2F call 0x0011DB20
    c.esi = c.eax;  // 005ADF34 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005ADF36 add esp, 0x04
    if (c.esi == 0) {  // 005ADF3B jnz 0x005ADF42
        c.esi = 0x922E94u;  // 005ADF3D mov esi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 005ADF42 push 0x890B89DE
    c.ecx = c.esi;  // 005ADF47 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005ADF4E);  // 005ADF49 call 0x0011DB70
    if (c.eax == 0) {  // 005ADF50 jnz 0x005ADF64
        c.eax = R32(0x922EC0u);  // 005ADF52 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005ADF57 push eax
        Push(c, 0x890B89DEu);  // 005ADF58 push 0x890B89DE
        c.ecx = c.esi;  // 005ADF5D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005ADF64);  // 005ADF5F call 0x0011EA10
    }
    Push(c, c.edi);  // 005ADF64 push edi
    W32(c.eax, 0x0u);  // 005ADF65 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x005ADF70);  // 005ADF6B call 0x0011DB20
    c.esi = c.eax;  // 005ADF70 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005ADF72 add esp, 0x04
    if (c.esi == 0) {  // 005ADF77 jnz 0x005ADF7E
        c.esi = 0x922E94u;  // 005ADF79 mov esi, 0x922E94
    }
    Push(c, 0x36B205u);  // 005ADF7E push 0x36B205
    c.ecx = c.esi;  // 005ADF83 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005ADF8A);  // 005ADF85 call 0x0011DB70
    if (c.eax == 0) {  // 005ADF8C jnz 0x005ADF9B
        Push(c, c.eax);  // 005ADF8E push eax
        Push(c, 0x36B205u);  // 005ADF8F push 0x36B205
        c.ecx = c.esi;  // 005ADF94 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005ADF9B);  // 005ADF96 call 0x0011EA10
    }
    Push(c, 0x83AB98u);  // 005ADF9B push 0x83AB98
    c.ecx = c.esp + 0x1BCu;  // 005ADFA0 lea ecx, [esp+0x1BC]
    W32(c.eax, c.ebx);  // 005ADFA7 mov [eax], ebx
    CallAt(c, 0x0011EB50, 0x005ADFAE);  // 005ADFA9 call 0x0011EB50
    c.esi = c.eax;  // 005ADFAE mov esi, eax
    ua = c.ebp; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x350u, uint8_t(0x4u));  // 005ADFB4 mov byte ptr [esp+0x350], 0x04
    if (ua < ub) {  // 005ADFBC jnb 0x005ADFC4
        c.eax = R32(c.esp + 0x14u);  // 005ADFBE mov eax, [esp+0x14]
        goto loc_005ADFE4;  // 005ADFC2 jmp 0x005ADFE4
    }
    c.edx = c.ebp + 0x4u;  // 005ADFC4 lea edx, [ebp+0x04]
    Push(c, c.edx);  // 005ADFC7 push edx
    c.eax = c.ebp + 0x1u;  // 005ADFC8 lea eax, [ebp+0x01]
    Push(c, c.eax);  // 005ADFCB push eax
    c.ecx = c.esp + 0x2Cu;  // 005ADFCC lea ecx, [esp+0x2C]
    CallAt(c, 0x0045CDE0, 0x005ADFD5);  // 005ADFD0 call 0x0045CDE0
    c.ecx = R32(c.esp + 0x24u);  // 005ADFD5 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x30u);  // 005ADFD9 mov edx, [esp+0x30]
    c.eax = c.edx + c.ecx * 1;  // 005ADFDD lea eax, [edx+ecx*1]
    W32(c.esp + 0x14u, c.eax);  // 005ADFE0 mov [esp+0x14], eax
loc_005ADFE4:
    Push(c, 0x0u);  // 005ADFE4 push 0x00
    Push(c, c.eax);  // 005ADFE6 push eax
    Push(c, c.esi);  // 005ADFE7 push esi
    CallAt(c, R32(0x9222F0u), 0x005ADFEE);  // 005ADFE8 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005ADFEE add esp, 0x0C
    c.ecx = c.esp + 0x1B8u;  // 005ADFF1 lea ecx, [esp+0x1B8]
    c.ebx = c.eax;  // 005ADFF8 mov ebx, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005ADFFA mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AE007);  // 005AE002 call 0x0011D640
    c.esi = R32(0x921E54u);  // 005AE007 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AE00D mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AE013 add esi, 0xDA4
    if (c.ebp == 0) {  // 005AE01B jnz 0x005AE034
        if (c.eax <= 0x12u) {  // 005AE020 jnbe 0x005AE02D
            Push(c, 0x16u);  // 005AE022 push 0x16
            Push(c, 0x13u);  // 005AE024 push 0x13
            c.ecx = c.esi;  // 005AE026 mov ecx, esi
            CallAt(c, 0x0045C2E0, 0x005AE02D);  // 005AE028 call 0x0045C2E0
        }
        c.eax = R32(c.esi);  // 005AE02D mov eax, [esi]
        c.eax = c.eax + 0x48u;  // 005AE02F add eax, 0x48
        goto loc_005AE049;  // 005AE032 jmp 0x005AE049
    }
    if (c.eax <= 0x1u) {  // 005AE037 jnbe 0x005AE044
        Push(c, 0x5u);  // 005AE039 push 0x05
        Push(c, 0x2u);  // 005AE03B push 0x02
        c.ecx = c.esi;  // 005AE03D mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AE044);  // 005AE03F call 0x0045C2E0
    }
    c.eax = R32(c.esi);  // 005AE044 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 005AE046 add eax, 0x04
loc_005AE049:
    Push(c, 0x0u);  // 005AE049 push 0x00
    Push(c, c.eax);  // 005AE04B push eax
    Push(c, c.ebx);  // 005AE04C push ebx
    CallAt(c, R32(0x922548u), 0x005AE053);  // 005AE04D call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005AE053 add esp, 0x0C
    Push(c, c.edi);  // 005AE056 push edi
    Push(c, c.ebx);  // 005AE057 push ebx
    CallAt(c, R32(0x9224FCu), 0x005AE05E);  // 005AE058 call [0x009224FC]
    Push(c, 0xF423Fu);  // 005AE05E push 0xF423F
    Push(c, c.ebx);  // 005AE063 push ebx
    CallAt(c, R32(0x922B94u), 0x005AE06A);  // 005AE064 call [0x00922B94]
    c.esi = R32(0x921E54u);  // 005AE06A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB40u);  // 005AE070 mov eax, [esi+0xB40]
    c.esi = c.esi + 0xB38u;  // 005AE076 add esi, 0xB38
    c.esp = c.esp + 0x10u;  // 005AE07C add esp, 0x10
    if (c.eax <= 0x1u) {  // 005AE082 jnbe 0x005AE08F
        Push(c, 0x5u);  // 005AE084 push 0x05
        Push(c, 0x2u);  // 005AE086 push 0x02
        c.ecx = c.esi;  // 005AE088 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005AE08F);  // 005AE08A call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 005AE08F mov esi, [esi]
    Push(c, c.ebx);  // 005AE091 push ebx
    c.esi = c.esi + 0x4u;  // 005AE092 add esi, 0x04
    CallAt(c, 0x0011DB20, 0x005AE09A);  // 005AE095 call 0x0011DB20
    c.edi = c.eax;  // 005AE09A mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AE09C add esp, 0x04
    if (c.edi == 0) {  // 005AE0A1 jnz 0x005AE0A8
        c.edi = 0x922E94u;  // 005AE0A3 mov edi, 0x922E94
    }
    Push(c, 0x96613D9Eu);  // 005AE0A8 push 0x96613D9E
    c.ecx = c.edi;  // 005AE0AD mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AE0B4);  // 005AE0AF call 0x0011DB70
    if (c.eax == 0) {  // 005AE0B6 jnz 0x005AE0DD
        LoadSS(c, 0, R32(0x922EACu));  // 005AE0B8 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 005AE0C0 movss [esp+0xE4], xmm0
        c.eax = R32(c.esp + 0xE4u);  // 005AE0C9 mov eax, [esp+0xE4]
        Push(c, c.eax);  // 005AE0D0 push eax
        Push(c, 0x96613D9Eu);  // 005AE0D1 push 0x96613D9E
        c.ecx = c.edi;  // 005AE0D6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AE0DD);  // 005AE0D8 call 0x0011EA10
    }
    c.ecx = R32(c.esi);  // 005AE0DD mov ecx, [esi]
    Push(c, c.ebx);  // 005AE0DF push ebx
    W32(c.eax, c.ecx);  // 005AE0E0 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x005AE0E7);  // 005AE0E2 call 0x0011DB20
    c.esi = c.eax;  // 005AE0E7 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AE0E9 add esp, 0x04
    if (c.esi == 0) {  // 005AE0EE jnz 0x005AE0F5
        c.esi = 0x922E94u;  // 005AE0F0 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 005AE0F5 push 0xC51BB6D1
    c.ecx = c.esi;  // 005AE0FA mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AE101);  // 005AE0FC call 0x0011DB70
    if (c.eax == 0) {  // 005AE103 jnz 0x005AE117
        c.eax = R32(0x922EC0u);  // 005AE105 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AE10A push eax
        Push(c, 0xC51BB6D1u);  // 005AE10B push 0xC51BB6D1
        c.ecx = c.esi;  // 005AE110 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AE117);  // 005AE112 call 0x0011EA10
    }
    Push(c, c.ebx);  // 005AE117 push ebx
    W32(c.eax, 0x1u);  // 005AE118 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x005AE123);  // 005AE11E call 0x0011DB20
    c.esi = c.eax;  // 005AE123 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AE125 add esp, 0x04
    if (c.esi == 0) {  // 005AE12A jnz 0x005AE131
        c.esi = 0x922E94u;  // 005AE12C mov esi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 005AE131 push 0xA6289AC2
    c.ecx = c.esi;  // 005AE136 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AE13D);  // 005AE138 call 0x0011DB70
    if (c.eax == 0) {  // 005AE13F jnz 0x005AE14E
        Push(c, c.eax);  // 005AE141 push eax
        Push(c, 0xA6289AC2u);  // 005AE142 push 0xA6289AC2
        c.ecx = c.esi;  // 005AE147 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AE14E);  // 005AE149 call 0x0011EA10
    }
    c.edi = R32(c.esp + 0x10u);  // 005AE14E mov edi, [esp+0x10]
    Push(c, c.ebx);  // 005AE152 push ebx
    W32(c.eax, c.edi);  // 005AE153 mov [eax], edi
    CallAt(c, 0x0011DB20, 0x005AE15A);  // 005AE155 call 0x0011DB20
    c.esi = c.eax;  // 005AE15A mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AE15C add esp, 0x04
    if (c.esi == 0) {  // 005AE161 jnz 0x005AE168
        c.esi = 0x922E94u;  // 005AE163 mov esi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 005AE168 push 0x890B89DE
    c.ecx = c.esi;  // 005AE16D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AE174);  // 005AE16F call 0x0011DB70
    if (c.eax == 0) {  // 005AE176 jnz 0x005AE18A
        c.eax = R32(0x922EC0u);  // 005AE178 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AE17D push eax
        Push(c, 0x890B89DEu);  // 005AE17E push 0x890B89DE
        c.ecx = c.esi;  // 005AE183 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AE18A);  // 005AE185 call 0x0011EA10
    }
    Push(c, c.edi);  // 005AE18A push edi
    W32(c.eax, 0x0u);  // 005AE18B mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x005AE196);  // 005AE191 call 0x0011DB20
    c.esi = c.eax;  // 005AE196 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AE198 add esp, 0x04
    if (c.esi == 0) {  // 005AE19D jnz 0x005AE1A4
        c.esi = 0x922E94u;  // 005AE19F mov esi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 005AE1A4 push 0x6FA29A7
    c.ecx = c.esi;  // 005AE1A9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AE1B0);  // 005AE1AB call 0x0011DB70
    if (c.eax == 0) {  // 005AE1B2 jnz 0x005AE1C1
        Push(c, c.eax);  // 005AE1B4 push eax
        Push(c, 0x6FA29A7u);  // 005AE1B5 push 0x6FA29A7
        c.ecx = c.esi;  // 005AE1BA mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AE1C1);  // 005AE1BC call 0x0011EA10
    }
    Push(c, 0x83AB98u);  // 005AE1C1 push 0x83AB98
    c.ecx = c.esp + 0x198u;  // 005AE1C6 lea ecx, [esp+0x198]
    W32(c.eax, c.ebx);  // 005AE1CD mov [eax], ebx
    CallAt(c, 0x0011EB50, 0x005AE1D4);  // 005AE1CF call 0x0011EB50
    c.esi = c.eax;  // 005AE1D4 mov esi, eax
    ua = c.ebp; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x350u, uint8_t(0x5u));  // 005AE1DA mov byte ptr [esp+0x350], 0x05
    if (ua < ub) {  // 005AE1E2 jnb 0x005AE1EA
        c.eax = R32(c.esp + 0x14u);  // 005AE1E4 mov eax, [esp+0x14]
        goto loc_005AE20A;  // 005AE1E8 jmp 0x005AE20A
    }
    c.edx = c.ebp + 0x4u;  // 005AE1EA lea edx, [ebp+0x04]
    Push(c, c.edx);  // 005AE1ED push edx
    c.eax = c.ebp + 0x1u;  // 005AE1EE lea eax, [ebp+0x01]
    Push(c, c.eax);  // 005AE1F1 push eax
    c.ecx = c.esp + 0x2Cu;  // 005AE1F2 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045CDE0, 0x005AE1FB);  // 005AE1F6 call 0x0045CDE0
    c.ecx = R32(c.esp + 0x24u);  // 005AE1FB mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x30u);  // 005AE1FF mov edx, [esp+0x30]
    c.eax = c.edx + c.ecx * 1;  // 005AE203 lea eax, [edx+ecx*1]
    W32(c.esp + 0x14u, c.eax);  // 005AE206 mov [esp+0x14], eax
loc_005AE20A:
    Push(c, 0x0u);  // 005AE20A push 0x00
    Push(c, c.eax);  // 005AE20C push eax
    Push(c, c.esi);  // 005AE20D push esi
    CallAt(c, R32(0x9222F0u), 0x005AE214);  // 005AE20E call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005AE214 add esp, 0x0C
    c.ecx = c.esp + 0x194u;  // 005AE217 lea ecx, [esp+0x194]
    c.ebx = c.eax;  // 005AE21E mov ebx, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AE220 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AE22D);  // 005AE228 call 0x0011D640
    c.esi = R32(0x921E54u);  // 005AE22D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDACu);  // 005AE233 mov eax, [esi+0xDAC]
    c.esi = c.esi + 0xDA4u;  // 005AE239 add esi, 0xDA4
    if (c.ebp == 0) {  // 005AE241 jnz 0x005AE25A
        if (c.eax <= 0x13u) {  // 005AE246 jnbe 0x005AE253
            Push(c, 0x17u);  // 005AE248 push 0x17
            Push(c, 0x14u);  // 005AE24A push 0x14
            c.ecx = c.esi;  // 005AE24C mov ecx, esi
            CallAt(c, 0x0045C2E0, 0x005AE253);  // 005AE24E call 0x0045C2E0
        }
        c.eax = R32(c.esi);  // 005AE253 mov eax, [esi]
        c.eax = c.eax + 0x4Cu;  // 005AE255 add eax, 0x4C
        goto loc_005AE26F;  // 005AE258 jmp 0x005AE26F
    }
    if (c.eax <= 0x2u) {  // 005AE25D jnbe 0x005AE26A
        Push(c, 0x6u);  // 005AE25F push 0x06
        Push(c, 0x3u);  // 005AE261 push 0x03
        c.ecx = c.esi;  // 005AE263 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005AE26A);  // 005AE265 call 0x0045C2E0
    }
    c.eax = R32(c.esi);  // 005AE26A mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005AE26C add eax, 0x08
loc_005AE26F:
    Push(c, 0x0u);  // 005AE26F push 0x00
    Push(c, c.eax);  // 005AE271 push eax
    Push(c, c.ebx);  // 005AE272 push ebx
    CallAt(c, R32(0x922548u), 0x005AE279);  // 005AE273 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005AE279 add esp, 0x0C
    Push(c, c.edi);  // 005AE27C push edi
    Push(c, c.ebx);  // 005AE27D push ebx
    CallAt(c, R32(0x9224FCu), 0x005AE284);  // 005AE27E call [0x009224FC]
    Push(c, 0xF423Fu);  // 005AE284 push 0xF423F
    Push(c, c.ebx);  // 005AE289 push ebx
    CallAt(c, R32(0x922B94u), 0x005AE290);  // 005AE28A call [0x00922B94]
    c.esi = R32(0x921E54u);  // 005AE290 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xB40u);  // 005AE296 mov eax, [esi+0xB40]
    c.esi = c.esi + 0xB38u;  // 005AE29C add esi, 0xB38
    c.esp = c.esp + 0x10u;  // 005AE2A2 add esp, 0x10
    if (c.eax <= 0x2u) {  // 005AE2A8 jnbe 0x005AE2B5
        Push(c, 0x6u);  // 005AE2AA push 0x06
        Push(c, 0x3u);  // 005AE2AC push 0x03
        c.ecx = c.esi;  // 005AE2AE mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005AE2B5);  // 005AE2B0 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 005AE2B5 mov esi, [esi]
    Push(c, c.ebx);  // 005AE2B7 push ebx
    c.esi = c.esi + 0x8u;  // 005AE2B8 add esi, 0x08
    CallAt(c, 0x0011DB20, 0x005AE2C0);  // 005AE2BB call 0x0011DB20
    c.edi = c.eax;  // 005AE2C0 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AE2C2 add esp, 0x04
    if (c.edi == 0) {  // 005AE2C7 jnz 0x005AE2CE
        c.edi = 0x922E94u;  // 005AE2C9 mov edi, 0x922E94
    }
    Push(c, 0x96613D9Eu);  // 005AE2CE push 0x96613D9E
    c.ecx = c.edi;  // 005AE2D3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AE2DA);  // 005AE2D5 call 0x0011DB70
    if (c.eax == 0) {  // 005AE2DC jnz 0x005AE303
        LoadSS(c, 0, R32(0x922EACu));  // 005AE2DE movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x160u, c.xmm[0].u[0]);  // 005AE2E6 movss [esp+0x160], xmm0
        c.eax = R32(c.esp + 0x160u);  // 005AE2EF mov eax, [esp+0x160]
        Push(c, c.eax);  // 005AE2F6 push eax
        Push(c, 0x96613D9Eu);  // 005AE2F7 push 0x96613D9E
        c.ecx = c.edi;  // 005AE2FC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AE303);  // 005AE2FE call 0x0011EA10
    }
    c.ecx = R32(c.esi);  // 005AE303 mov ecx, [esi]
    Push(c, c.ebx);  // 005AE305 push ebx
    W32(c.eax, c.ecx);  // 005AE306 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x005AE30D);  // 005AE308 call 0x0011DB20
    c.esi = c.eax;  // 005AE30D mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AE30F add esp, 0x04
    if (c.esi == 0) {  // 005AE314 jnz 0x005AE31B
        c.esi = 0x922E94u;  // 005AE316 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 005AE31B push 0xC51BB6D1
    c.ecx = c.esi;  // 005AE320 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AE327);  // 005AE322 call 0x0011DB70
    if (c.eax == 0) {  // 005AE329 jnz 0x005AE33D
        c.eax = R32(0x922EC0u);  // 005AE32B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AE330 push eax
        Push(c, 0xC51BB6D1u);  // 005AE331 push 0xC51BB6D1
        c.ecx = c.esi;  // 005AE336 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AE33D);  // 005AE338 call 0x0011EA10
    }
    Push(c, c.ebx);  // 005AE33D push ebx
    W32(c.eax, 0x2u);  // 005AE33E mov dword ptr [eax], 0x02
    CallAt(c, 0x0011DB20, 0x005AE349);  // 005AE344 call 0x0011DB20
    c.esi = c.eax;  // 005AE349 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AE34B add esp, 0x04
    if (c.esi == 0) {  // 005AE350 jnz 0x005AE357
        c.esi = 0x922E94u;  // 005AE352 mov esi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 005AE357 push 0xA6289AC2
    c.ecx = c.esi;  // 005AE35C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AE363);  // 005AE35E call 0x0011DB70
    if (c.eax == 0) {  // 005AE365 jnz 0x005AE374
        Push(c, c.eax);  // 005AE367 push eax
        Push(c, 0xA6289AC2u);  // 005AE368 push 0xA6289AC2
        c.ecx = c.esi;  // 005AE36D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AE374);  // 005AE36F call 0x0011EA10
    }
    c.edi = R32(c.esp + 0x10u);  // 005AE374 mov edi, [esp+0x10]
    Push(c, c.ebx);  // 005AE378 push ebx
    W32(c.eax, c.edi);  // 005AE379 mov [eax], edi
    CallAt(c, 0x0011DB20, 0x005AE380);  // 005AE37B call 0x0011DB20
    c.esi = c.eax;  // 005AE380 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AE382 add esp, 0x04
    if (c.esi == 0) {  // 005AE387 jnz 0x005AE38E
        c.esi = 0x922E94u;  // 005AE389 mov esi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 005AE38E push 0x890B89DE
    c.ecx = c.esi;  // 005AE393 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AE39A);  // 005AE395 call 0x0011DB70
    if (c.eax == 0) {  // 005AE39C jnz 0x005AE3B0
        c.eax = R32(0x922EC0u);  // 005AE39E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AE3A3 push eax
        Push(c, 0x890B89DEu);  // 005AE3A4 push 0x890B89DE
        c.ecx = c.esi;  // 005AE3A9 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AE3B0);  // 005AE3AB call 0x0011EA10
    }
    Push(c, c.edi);  // 005AE3B0 push edi
    W32(c.eax, 0x0u);  // 005AE3B1 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x005AE3BC);  // 005AE3B7 call 0x0011DB20
    c.esi = c.eax;  // 005AE3BC mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AE3BE add esp, 0x04
    if (c.esi == 0) {  // 005AE3C3 jnz 0x005AE3CA
        c.esi = 0x922E94u;  // 005AE3C5 mov esi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 005AE3CA push 0x71A29A7
    c.ecx = c.esi;  // 005AE3CF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AE3D6);  // 005AE3D1 call 0x0011DB70
    if (c.eax == 0) {  // 005AE3D8 jnz 0x005AE3E7
        Push(c, c.eax);  // 005AE3DA push eax
        Push(c, 0x71A29A7u);  // 005AE3DB push 0x71A29A7
        c.ecx = c.esi;  // 005AE3E0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AE3E7);  // 005AE3E2 call 0x0011EA10
    }
    Push(c, 0x83AB98u);  // 005AE3E7 push 0x83AB98
    c.ecx = c.esp + 0xC4u;  // 005AE3EC lea ecx, [esp+0xC4]
    W32(c.eax, c.ebx);  // 005AE3F3 mov [eax], ebx
    CallAt(c, 0x0011EB50, 0x005AE3FA);  // 005AE3F5 call 0x0011EB50
    c.esi = c.eax;  // 005AE3FA mov esi, eax
    ua = c.ebp; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x350u, uint8_t(0x6u));  // 005AE400 mov byte ptr [esp+0x350], 0x06
    if (ua < ub) {  // 005AE408 jnb 0x005AE410
        c.eax = R32(c.esp + 0x14u);  // 005AE40A mov eax, [esp+0x14]
        goto loc_005AE42C;  // 005AE40E jmp 0x005AE42C
    }
    c.edx = c.ebp + 0x4u;  // 005AE410 lea edx, [ebp+0x04]
    Push(c, c.edx);  // 005AE413 push edx
    c.eax = c.ebp + 0x1u;  // 005AE414 lea eax, [ebp+0x01]
    Push(c, c.eax);  // 005AE417 push eax
    c.ecx = c.esp + 0x2Cu;  // 005AE418 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045CDE0, 0x005AE421);  // 005AE41C call 0x0045CDE0
    c.ecx = R32(c.esp + 0x24u);  // 005AE421 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x30u);  // 005AE425 mov edx, [esp+0x30]
    c.eax = c.edx + c.ecx * 1;  // 005AE429 lea eax, [edx+ecx*1]
loc_005AE42C:
    Push(c, 0x0u);  // 005AE42C push 0x00
    Push(c, c.eax);  // 005AE42E push eax
    Push(c, c.esi);  // 005AE42F push esi
    CallAt(c, R32(0x9222F0u), 0x005AE436);  // 005AE430 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005AE436 add esp, 0x0C
    c.ecx = c.esp + 0xC0u;  // 005AE439 lea ecx, [esp+0xC0]
    c.esi = c.eax;  // 005AE440 mov esi, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AE442 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AE44F);  // 005AE44A call 0x0011D640
    c.edi = R32(0x921E54u);  // 005AE44F mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDACu);  // 005AE455 mov eax, [edi+0xDAC]
    c.edi = c.edi + 0xDA4u;  // 005AE45B add edi, 0xDA4
    if (c.ebp == 0) {  // 005AE463 jnz 0x005AE47C
        if (c.eax <= 0x14u) {  // 005AE468 jnbe 0x005AE475
            Push(c, 0x18u);  // 005AE46A push 0x18
            Push(c, 0x15u);  // 005AE46C push 0x15
            c.ecx = c.edi;  // 005AE46E mov ecx, edi
            CallAt(c, 0x0045C2E0, 0x005AE475);  // 005AE470 call 0x0045C2E0
        }
        c.eax = R32(c.edi);  // 005AE475 mov eax, [edi]
        c.eax = c.eax + 0x50u;  // 005AE477 add eax, 0x50
        goto loc_005AE491;  // 005AE47A jmp 0x005AE491
    }
    if (c.eax <= 0x3u) {  // 005AE47F jnbe 0x005AE48C
        Push(c, 0x7u);  // 005AE481 push 0x07
        Push(c, 0x4u);  // 005AE483 push 0x04
        c.ecx = c.edi;  // 005AE485 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x005AE48C);  // 005AE487 call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 005AE48C mov eax, [edi]
    c.eax = c.eax + 0xCu;  // 005AE48E add eax, 0x0C
loc_005AE491:
    Push(c, 0x0u);  // 005AE491 push 0x00
    Push(c, c.eax);  // 005AE493 push eax
    Push(c, c.esi);  // 005AE494 push esi
    CallAt(c, R32(0x922548u), 0x005AE49B);  // 005AE495 call [0x00922548]
    c.ebp = R32(c.esp + 0x1Cu);  // 005AE49B mov ebp, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 005AE49F add esp, 0x0C
    Push(c, c.ebp);  // 005AE4A2 push ebp
    Push(c, c.esi);  // 005AE4A3 push esi
    CallAt(c, R32(0x9224FCu), 0x005AE4AA);  // 005AE4A4 call [0x009224FC]
    c.edi = R32(0x921E54u);  // 005AE4AA mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xB40u);  // 005AE4B0 mov eax, [edi+0xB40]
    c.edi = c.edi + 0xB38u;  // 005AE4B6 add edi, 0xB38
    c.esp = c.esp + 0x8u;  // 005AE4BC add esp, 0x08
    if (c.eax <= 0x3u) {  // 005AE4C2 jnbe 0x005AE4CF
        Push(c, 0x7u);  // 005AE4C4 push 0x07
        Push(c, 0x4u);  // 005AE4C6 push 0x04
        c.ecx = c.edi;  // 005AE4C8 mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x005AE4CF);  // 005AE4CA call 0x0045CAD0
    }
    c.edi = R32(c.edi);  // 005AE4CF mov edi, [edi]
    Push(c, c.esi);  // 005AE4D1 push esi
    c.edi = c.edi + 0xCu;  // 005AE4D2 add edi, 0x0C
    CallAt(c, 0x0011DB20, 0x005AE4DA);  // 005AE4D5 call 0x0011DB20
    c.ebx = c.eax;  // 005AE4DA mov ebx, eax
    c.esp = c.esp + 0x4u;  // 005AE4DC add esp, 0x04
    if (c.ebx == 0) {  // 005AE4E1 jnz 0x005AE4E8
        c.ebx = 0x922E94u;  // 005AE4E3 mov ebx, 0x922E94
    }
    Push(c, 0x96613D9Eu);  // 005AE4E8 push 0x96613D9E
    c.ecx = c.ebx;  // 005AE4ED mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x005AE4F4);  // 005AE4EF call 0x0011DB70
    if (c.eax == 0) {  // 005AE4F6 jnz 0x005AE51D
        LoadSS(c, 0, R32(0x922EACu));  // 005AE4F8 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1A4u, c.xmm[0].u[0]);  // 005AE500 movss [esp+0x1A4], xmm0
        c.eax = R32(c.esp + 0x1A4u);  // 005AE509 mov eax, [esp+0x1A4]
        Push(c, c.eax);  // 005AE510 push eax
        Push(c, 0x96613D9Eu);  // 005AE511 push 0x96613D9E
        c.ecx = c.ebx;  // 005AE516 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x005AE51D);  // 005AE518 call 0x0011EA10
    }
    c.ecx = R32(c.edi);  // 005AE51D mov ecx, [edi]
    Push(c, c.esi);  // 005AE51F push esi
    W32(c.eax, c.ecx);  // 005AE520 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x005AE527);  // 005AE522 call 0x0011DB20
    c.edi = c.eax;  // 005AE527 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AE529 add esp, 0x04
    if (c.edi == 0) {  // 005AE52E jnz 0x005AE535
        c.edi = 0x922E94u;  // 005AE530 mov edi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 005AE535 push 0xC51BB6D1
    c.ecx = c.edi;  // 005AE53A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AE541);  // 005AE53C call 0x0011DB70
    if (c.eax == 0) {  // 005AE543 jnz 0x005AE557
        c.eax = R32(0x922EC0u);  // 005AE545 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AE54A push eax
        Push(c, 0xC51BB6D1u);  // 005AE54B push 0xC51BB6D1
        c.ecx = c.edi;  // 005AE550 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AE557);  // 005AE552 call 0x0011EA10
    }
    Push(c, c.esi);  // 005AE557 push esi
    W32(c.eax, 0x3u);  // 005AE558 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011DB20, 0x005AE563);  // 005AE55E call 0x0011DB20
    c.edi = c.eax;  // 005AE563 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AE565 add esp, 0x04
    if (c.edi == 0) {  // 005AE56A jnz 0x005AE571
        c.edi = 0x922E94u;  // 005AE56C mov edi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 005AE571 push 0xA6289AC2
    c.ecx = c.edi;  // 005AE576 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AE57D);  // 005AE578 call 0x0011DB70
    if (c.eax == 0) {  // 005AE57F jnz 0x005AE58E
        Push(c, c.eax);  // 005AE581 push eax
        Push(c, 0xA6289AC2u);  // 005AE582 push 0xA6289AC2
        c.ecx = c.edi;  // 005AE587 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AE58E);  // 005AE589 call 0x0011EA10
    }
    Push(c, c.esi);  // 005AE58E push esi
    W32(c.eax, c.ebp);  // 005AE58F mov [eax], ebp
    CallAt(c, 0x0011DB20, 0x005AE596);  // 005AE591 call 0x0011DB20
    c.edi = c.eax;  // 005AE596 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AE598 add esp, 0x04
    if (c.edi == 0) {  // 005AE59D jnz 0x005AE5A4
        c.edi = 0x922E94u;  // 005AE59F mov edi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 005AE5A4 push 0x890B89DE
    c.ecx = c.edi;  // 005AE5A9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AE5B0);  // 005AE5AB call 0x0011DB70
    if (c.eax == 0) {  // 005AE5B2 jnz 0x005AE5C6
        c.eax = R32(0x922EC0u);  // 005AE5B4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AE5B9 push eax
        Push(c, 0x890B89DEu);  // 005AE5BA push 0x890B89DE
        c.ecx = c.edi;  // 005AE5BF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AE5C6);  // 005AE5C1 call 0x0011EA10
    }
    Push(c, c.ebp);  // 005AE5C6 push ebp
    W32(c.eax, 0x0u);  // 005AE5C7 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x005AE5D2);  // 005AE5CD call 0x0011DB20
    c.edi = c.eax;  // 005AE5D2 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AE5D4 add esp, 0x04
    if (c.edi == 0) {  // 005AE5D9 jnz 0x005AE5E0
        c.edi = 0x922E94u;  // 005AE5DB mov edi, 0x922E94
    }
    Push(c, 0x3B894Cu);  // 005AE5E0 push 0x3B894C
    c.ecx = c.edi;  // 005AE5E5 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AE5EC);  // 005AE5E7 call 0x0011DB70
    if (c.eax == 0) {  // 005AE5EE jnz 0x005AE5FD
        Push(c, c.eax);  // 005AE5F0 push eax
        Push(c, 0x3B894Cu);  // 005AE5F1 push 0x3B894C
        c.ecx = c.edi;  // 005AE5F6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AE5FD);  // 005AE5F8 call 0x0011EA10
    }
    Push(c, 0x808488u);  // 005AE5FD push 0x808488
    c.ecx = c.esp + 0x64u;  // 005AE602 lea ecx, [esp+0x64]
    W32(c.eax, c.esi);  // 005AE606 mov [eax], esi
    CallAt(c, 0x0011EB50, 0x005AE60D);  // 005AE608 call 0x0011EB50
    Push(c, 0x0u);  // 005AE60D push 0x00
    Push(c, 0x0u);  // 005AE60F push 0x00
    Push(c, 0x0u);  // 005AE611 push 0x00
    c.edx = c.esp + 0x6Cu;  // 005AE613 lea edx, [esp+0x6C]
    Push(c, 0xD786B4Cu);  // 005AE617 push 0xD786B4C
    Push(c, c.edx);  // 005AE61C push edx
    W8(c.esp + 0x364u, uint8_t(0x7u));  // 005AE61D mov byte ptr [esp+0x364], 0x07
    CallAt(c, R32(0x9221C4u), 0x005AE62B);  // 005AE625 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005AE62B add esp, 0x14
    c.ecx = c.esp + 0x60u;  // 005AE62E lea ecx, [esp+0x60]
    c.esi = c.eax;  // 005AE632 mov esi, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AE634 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AE641);  // 005AE63C call 0x0011D640
    Push(c, 0x808478u);  // 005AE641 push 0x808478
    c.ecx = c.esp + 0x70u;  // 005AE646 lea ecx, [esp+0x70]
    CallAt(c, 0x0011EB50, 0x005AE64F);  // 005AE64A call 0x0011EB50
    Push(c, 0x0u);  // 005AE64F push 0x00
    Push(c, 0x0u);  // 005AE651 push 0x00
    Push(c, 0x0u);  // 005AE653 push 0x00
    c.eax = c.esp + 0x78u;  // 005AE655 lea eax, [esp+0x78]
    Push(c, 0xD786B4Cu);  // 005AE659 push 0xD786B4C
    Push(c, c.eax);  // 005AE65E push eax
    W8(c.esp + 0x364u, uint8_t(0x8u));  // 005AE65F mov byte ptr [esp+0x364], 0x08
    CallAt(c, R32(0x9221C4u), 0x005AE66D);  // 005AE667 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005AE66D add esp, 0x14
    c.ecx = c.esp + 0x6Cu;  // 005AE670 lea ecx, [esp+0x6C]
    c.edi = c.eax;  // 005AE674 mov edi, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AE676 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AE683);  // 005AE67E call 0x0011D640
    Push(c, 0x808468u);  // 005AE683 push 0x808468
    c.ecx = c.esp + 0x78u;  // 005AE688 lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x005AE691);  // 005AE68C call 0x0011EB50
    Push(c, 0x0u);  // 005AE691 push 0x00
    Push(c, 0x0u);  // 005AE693 push 0x00
    Push(c, 0x0u);  // 005AE695 push 0x00
    c.ecx = c.esp + 0x80u;  // 005AE697 lea ecx, [esp+0x80]
    Push(c, 0xD786B4Cu);  // 005AE69E push 0xD786B4C
    Push(c, c.ecx);  // 005AE6A3 push ecx
    W8(c.esp + 0x364u, uint8_t(0x9u));  // 005AE6A4 mov byte ptr [esp+0x364], 0x09
    CallAt(c, R32(0x9221C4u), 0x005AE6B2);  // 005AE6AC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005AE6B2 add esp, 0x14
    c.ecx = c.esp + 0x74u;  // 005AE6B5 lea ecx, [esp+0x74]
    c.ebp = c.eax;  // 005AE6B9 mov ebp, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AE6BB mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AE6C8);  // 005AE6C3 call 0x0011D640
    Push(c, 0x808458u);  // 005AE6C8 push 0x808458
    c.ecx = c.esp + 0x80u;  // 005AE6CD lea ecx, [esp+0x80]
    CallAt(c, 0x0011EB50, 0x005AE6D9);  // 005AE6D4 call 0x0011EB50
    Push(c, 0x0u);  // 005AE6D9 push 0x00
    Push(c, 0x0u);  // 005AE6DB push 0x00
    Push(c, 0x0u);  // 005AE6DD push 0x00
    c.edx = c.esp + 0x88u;  // 005AE6DF lea edx, [esp+0x88]
    Push(c, 0xD786B4Cu);  // 005AE6E6 push 0xD786B4C
    Push(c, c.edx);  // 005AE6EB push edx
    W8(c.esp + 0x364u, uint8_t(0xAu));  // 005AE6EC mov byte ptr [esp+0x364], 0x0A
    CallAt(c, R32(0x9221C4u), 0x005AE6FA);  // 005AE6F4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005AE6FA add esp, 0x14
    c.ecx = c.esp + 0x7Cu;  // 005AE6FD lea ecx, [esp+0x7C]
    c.ebx = c.eax;  // 005AE701 mov ebx, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AE703 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AE710);  // 005AE70B call 0x0011D640
    Push(c, 0x808448u);  // 005AE710 push 0x808448
    c.ecx = c.esp + 0x88u;  // 005AE715 lea ecx, [esp+0x88]
    CallAt(c, 0x0011EB50, 0x005AE721);  // 005AE71C call 0x0011EB50
    Push(c, 0x0u);  // 005AE721 push 0x00
    Push(c, 0x0u);  // 005AE723 push 0x00
    Push(c, 0x0u);  // 005AE725 push 0x00
    c.eax = c.esp + 0x90u;  // 005AE727 lea eax, [esp+0x90]
    Push(c, 0xD786B4Cu);  // 005AE72E push 0xD786B4C
    Push(c, c.eax);  // 005AE733 push eax
    W8(c.esp + 0x364u, uint8_t(0xBu));  // 005AE734 mov byte ptr [esp+0x364], 0x0B
    CallAt(c, R32(0x9221C4u), 0x005AE742);  // 005AE73C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005AE742 add esp, 0x14
    c.ecx = c.esp + 0x84u;  // 005AE745 lea ecx, [esp+0x84]
    W32(c.esp + 0x30u, c.eax);  // 005AE74C mov [esp+0x30], eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AE750 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AE75D);  // 005AE758 call 0x0011D640
    c.ecx = c.esp + 0x33Cu;  // 005AE75D lea ecx, [esp+0x33C]
    Push(c, c.esi);  // 005AE764 push esi
    Push(c, c.ecx);  // 005AE765 push ecx
    CallAt(c, R32(0x922B20u), 0x005AE76C);  // 005AE766 call [0x00922B20]
    c.edx = R32(c.eax);  // 005AE76C mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AE76E mov ecx, [eax+0x04]
    W32(c.esp + 0xF4u, c.edx);  // 005AE771 mov [esp+0xF4], edx
    c.edx = R32(c.eax + 0x8u);  // 005AE778 mov edx, [eax+0x08]
    c.eax = c.esp + 0x32Cu;  // 005AE77B lea eax, [esp+0x32C]
    Push(c, c.edi);  // 005AE782 push edi
    Push(c, c.eax);  // 005AE783 push eax
    W32(c.esp + 0x100u, c.ecx);  // 005AE784 mov [esp+0x100], ecx
    W32(c.esp + 0x104u, c.edx);  // 005AE78B mov [esp+0x104], edx
    CallAt(c, R32(0x922B20u), 0x005AE798);  // 005AE792 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AE798 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005AE79A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005AE79D mov eax, [eax+0x08]
    W32(c.esp + 0x1B0u, c.eax);  // 005AE7A0 mov [esp+0x1B0], eax
    LoadSS(c, 0, R32(c.esp + 0x1B0u));  // 005AE7A7 movss xmm0, dword ptr [esp+0x1B0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x104u);  // 005AE7B0 subss xmm0, [esp+0x104]
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 005AE7B9 movss [esp+0xE0], xmm0
    W32(c.esp + 0x1ACu, c.edx);  // 005AE7C2 mov [esp+0x1AC], edx
    LoadSS(c, 0, R32(c.esp + 0x1ACu));  // 005AE7C9 movss xmm0, dword ptr [esp+0x1AC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x100u);  // 005AE7D2 subss xmm0, [esp+0x100]
    W32(c.esp + 0x1A8u, c.ecx);  // 005AE7DB mov [esp+0x1A8], ecx
    W32(c.esp + 0x1BCu, c.xmm[0].u[0]);  // 005AE7E2 movss [esp+0x1BC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1A8u));  // 005AE7EB movss xmm0, dword ptr [esp+0x1A8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xFCu);  // 005AE7F4 subss xmm0, [esp+0xFC]
    c.ecx = c.esp + 0x2A4u;  // 005AE7FD lea ecx, [esp+0x2A4]
    Push(c, c.esi);  // 005AE804 push esi
    Push(c, c.ecx);  // 005AE805 push ecx
    W32(c.esp + 0x27Cu, c.xmm[0].u[0]);  // 005AE806 movss [esp+0x27C], xmm0
    CallAt(c, R32(0x922B20u), 0x005AE815);  // 005AE80F call [0x00922B20]
    c.edx = R32(c.eax);  // 005AE815 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AE817 mov ecx, [eax+0x04]
    W32(c.esp + 0x12Cu, c.edx);  // 005AE81A mov [esp+0x12C], edx
    c.edx = R32(c.eax + 0x8u);  // 005AE821 mov edx, [eax+0x08]
    c.eax = c.esp + 0x330u;  // 005AE824 lea eax, [esp+0x330]
    Push(c, c.ebp);  // 005AE82B push ebp
    Push(c, c.eax);  // 005AE82C push eax
    W32(c.esp + 0x138u, c.ecx);  // 005AE82D mov [esp+0x138], ecx
    W32(c.esp + 0x13Cu, c.edx);  // 005AE834 mov [esp+0x13C], edx
    CallAt(c, R32(0x922B20u), 0x005AE841);  // 005AE83B call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AE841 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005AE843 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005AE846 mov eax, [eax+0x08]
    W32(c.esp + 0x12Cu, c.eax);  // 005AE849 mov [esp+0x12C], eax
    LoadSS(c, 0, R32(c.esp + 0x12Cu));  // 005AE850 movss xmm0, dword ptr [esp+0x12C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x13Cu);  // 005AE859 subss xmm0, [esp+0x13C]
    W32(c.esp + 0x100u, c.xmm[0].u[0]);  // 005AE862 movss [esp+0x100], xmm0
    W32(c.esp + 0x128u, c.edx);  // 005AE86B mov [esp+0x128], edx
    LoadSS(c, 0, R32(c.esp + 0x128u));  // 005AE872 movss xmm0, dword ptr [esp+0x128]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x138u);  // 005AE87B subss xmm0, [esp+0x138]
    W32(c.esp + 0x124u, c.ecx);  // 005AE884 mov [esp+0x124], ecx
    W32(c.esp + 0x1D4u, c.xmm[0].u[0]);  // 005AE88B movss [esp+0x1D4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x124u));  // 005AE894 movss xmm0, dword ptr [esp+0x124]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x134u);  // 005AE89D subss xmm0, [esp+0x134]
    c.ecx = c.esp + 0x2D8u;  // 005AE8A6 lea ecx, [esp+0x2D8]
    Push(c, c.esi);  // 005AE8AD push esi
    Push(c, c.ecx);  // 005AE8AE push ecx
    W32(c.esp + 0x298u, c.xmm[0].u[0]);  // 005AE8AF movss [esp+0x298], xmm0
    CallAt(c, R32(0x922B20u), 0x005AE8BE);  // 005AE8B8 call [0x00922B20]
    c.edx = R32(c.eax);  // 005AE8BE mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AE8C0 mov ecx, [eax+0x04]
    W32(c.esp + 0x15Cu, c.edx);  // 005AE8C3 mov [esp+0x15C], edx
    c.edx = R32(c.eax + 0x8u);  // 005AE8CA mov edx, [eax+0x08]
    c.eax = c.esp + 0x328u;  // 005AE8CD lea eax, [esp+0x328]
    Push(c, c.ebx);  // 005AE8D4 push ebx
    Push(c, c.eax);  // 005AE8D5 push eax
    W32(c.esp + 0x168u, c.ecx);  // 005AE8D6 mov [esp+0x168], ecx
    W32(c.esp + 0x16Cu, c.edx);  // 005AE8DD mov [esp+0x16C], edx
    CallAt(c, R32(0x922B20u), 0x005AE8EA);  // 005AE8E4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AE8EA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005AE8EC mov edx, [eax+0x04]
    W32(c.esp + 0x154u, c.ecx);  // 005AE8EF mov [esp+0x154], ecx
    W32(c.esp + 0x158u, c.edx);  // 005AE8F6 mov [esp+0x158], edx
    c.eax = R32(c.eax + 0x8u);  // 005AE8FD mov eax, [eax+0x08]
    W32(c.esp + 0x15Cu, c.eax);  // 005AE900 mov [esp+0x15C], eax
    LoadSS(c, 0, R32(c.esp + 0x15Cu));  // 005AE907 movss xmm0, dword ptr [esp+0x15C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x16Cu);  // 005AE910 subss xmm0, [esp+0x16C]
    W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 005AE919 movss [esp+0x118], xmm0
    LoadSS(c, 0, R32(c.esp + 0x158u));  // 005AE922 movss xmm0, dword ptr [esp+0x158]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x168u);  // 005AE92B subss xmm0, [esp+0x168]
    W32(c.esp + 0x1ECu, c.xmm[0].u[0]);  // 005AE934 movss [esp+0x1EC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x154u));  // 005AE93D movss xmm0, dword ptr [esp+0x154]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x164u);  // 005AE946 subss xmm0, [esp+0x164]
    c.ecx = c.esp + 0x300u;  // 005AE94F lea ecx, [esp+0x300]
    Push(c, c.esi);  // 005AE956 push esi
    Push(c, c.ecx);  // 005AE957 push ecx
    W32(c.esp + 0x2C0u, c.xmm[0].u[0]);  // 005AE958 movss [esp+0x2C0], xmm0
    CallAt(c, R32(0x922B20u), 0x005AE967);  // 005AE961 call [0x00922B20]
    c.edx = R32(c.eax);  // 005AE967 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AE969 mov ecx, [eax+0x04]
    W32(c.esp + 0x18Cu, c.edx);  // 005AE96C mov [esp+0x18C], edx
    c.edx = R32(c.eax + 0x8u);  // 005AE973 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x68u);  // 005AE976 mov eax, [esp+0x68]
    W32(c.esp + 0x190u, c.ecx);  // 005AE97A mov [esp+0x190], ecx
    Push(c, c.eax);  // 005AE981 push eax
    c.ecx = c.esp + 0x36Cu;  // 005AE982 lea ecx, [esp+0x36C]
    Push(c, c.ecx);  // 005AE989 push ecx
    W32(c.esp + 0x19Cu, c.edx);  // 005AE98A mov [esp+0x19C], edx
    CallAt(c, R32(0x922B20u), 0x005AE997);  // 005AE991 call [0x00922B20]
    c.edx = R32(c.eax);  // 005AE997 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AE999 mov ecx, [eax+0x04]
    W32(c.esp + 0x184u, c.edx);  // 005AE99C mov [esp+0x184], edx
    c.edx = R32(c.eax + 0x8u);  // 005AE9A3 mov edx, [eax+0x08]
    W32(c.esp + 0x18Cu, c.edx);  // 005AE9A6 mov [esp+0x18C], edx
    LoadSS(c, 0, R32(c.esp + 0x18Cu));  // 005AE9AD movss xmm0, dword ptr [esp+0x18C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x19Cu);  // 005AE9B6 subss xmm0, [esp+0x19C]
    W32(c.esp + 0x140u, c.xmm[0].u[0]);  // 005AE9BF movss [esp+0x140], xmm0
    W32(c.esp + 0x188u, c.ecx);  // 005AE9C8 mov [esp+0x188], ecx
    LoadSS(c, 0, R32(c.esp + 0x188u));  // 005AE9CF movss xmm0, dword ptr [esp+0x188]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x198u);  // 005AE9D8 subss xmm0, [esp+0x198]
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 005AE9E1 movss [esp+0x138], xmm0
    LoadSS(c, 0, R32(c.esp + 0x184u));  // 005AE9EA movss xmm0, dword ptr [esp+0x184]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x194u);  // 005AE9F3 subss xmm0, [esp+0x194]
    c.esp = c.esp + 0x40u;  // 005AE9FC add esp, 0x40
    Push(c, 0x83AB88u);  // 005AE9FF push 0x83AB88
    c.ecx = c.esp + 0x90u;  // 005AEA04 lea ecx, [esp+0x90]
    W32(c.esp + 0x280u, c.xmm[0].u[0]);  // 005AEA0B movss [esp+0x280], xmm0
    CallAt(c, 0x0011EB50, 0x005AEA19);  // 005AEA14 call 0x0011EB50
    c.esi = R32(c.esp + 0x10u);  // 005AEA19 mov esi, [esp+0x10]
    c.eax = c.esp + 0x2E8u;  // 005AEA1D lea eax, [esp+0x2E8]
    Push(c, c.esi);  // 005AEA24 push esi
    Push(c, c.eax);  // 005AEA25 push eax
    W8(c.esp + 0x358u, uint8_t(0xCu));  // 005AEA26 mov byte ptr [esp+0x358], 0x0C
    CallAt(c, R32(0x922B20u), 0x005AEA34);  // 005AEA2E call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AEA34 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005AEA36 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005AEA39 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0xD8u));  // 005AEA3C movss xmm0, dword ptr [esp+0xD8]
    LoadSS(c, 1, R32(c.esp + 0x1B4u));  // 005AEA45 movss xmm1, dword ptr [esp+0x1B4]
    W32(c.esp + 0x16Cu, c.ecx);  // 005AEA4E mov [esp+0x16C], ecx
    LoadSS(c, 2, R32(c.esp + 0x16Cu));  // 005AEA55 movss xmm2, dword ptr [esp+0x16C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x26Cu));  // 005AEA5E addss xmm2, [esp+0x26C]
    W32(c.esp + 0x170u, c.edx);  // 005AEA67 mov [esp+0x170], edx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x170u));  // 005AEA6E addss xmm1, [esp+0x170]
    Push(c, 0x0u);  // 005AEA77 push 0x00
    c.ecx = c.esp + 0x1ECu;  // 005AEA79 lea ecx, [esp+0x1EC]
    Push(c, c.ecx);  // 005AEA80 push ecx
    c.edx = c.esp + 0x9Cu;  // 005AEA81 lea edx, [esp+0x9C]
    W32(c.esp + 0x17Cu, c.eax);  // 005AEA88 mov [esp+0x17C], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x17Cu));  // 005AEA8F addss xmm0, [esp+0x17C]
    Push(c, c.edx);  // 005AEA98 push edx
    W32(c.esp + 0x1F4u, c.xmm[2].u[0]);  // 005AEA99 movss [esp+0x1F4], xmm2
    W32(c.esp + 0x1F8u, c.xmm[1].u[0]);  // 005AEAA2 movss [esp+0x1F8], xmm1
    W32(c.esp + 0x1FCu, c.xmm[0].u[0]);  // 005AEAAB movss [esp+0x1FC], xmm0
    CallAt(c, R32(0x9222F0u), 0x005AEABA);  // 005AEAB4 call [0x009222F0]
    Push(c, c.esi);  // 005AEABA push esi
    c.edi = c.eax;  // 005AEABB mov edi, eax
    CallAt(c, 0x0011DB20, 0x005AEAC2);  // 005AEABD call 0x0011DB20
    c.esi = c.eax;  // 005AEAC2 mov esi, eax
    c.esp = c.esp + 0x18u;  // 005AEAC4 add esp, 0x18
    if (c.esi == 0) {  // 005AEAC9 jnz 0x005AEAD0
        c.esi = 0x922E94u;  // 005AEACB mov esi, 0x922E94
    }
    Push(c, 0xF9364BE7u);  // 005AEAD0 push 0xF9364BE7
    c.ecx = c.esi;  // 005AEAD5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AEADC);  // 005AEAD7 call 0x0011DB70
    c.ebx = 0u;  // 005AEADC xor ebx, ebx
    if (c.eax != c.ebx) goto loc_005AEB20;  // 005AEAE0 jnz 0x005AEB20
    W32(c.esp + 0x21Cu, c.ebx);  // 005AEAE2 mov [esp+0x21C], ebx
    W32(c.esp + 0x220u, c.ebx);  // 005AEAE9 mov [esp+0x220], ebx
    W32(c.esp + 0x224u, c.ebx);  // 005AEAF0 mov [esp+0x224], ebx
    c.eax = c.esp + 0x21Cu;  // 005AEAF7 lea eax, [esp+0x21C]
    Push(c, c.eax);  // 005AEAFE push eax
    Push(c, 0xF9364BE7u);  // 005AEAFF push 0xF9364BE7
    c.ecx = c.esi;  // 005AEB04 mov ecx, esi
    W8(c.esp + 0x358u, uint8_t(0xDu));  // 005AEB06 mov byte ptr [esp+0x358], 0x0D
    CallAt(c, 0x0045CC80, 0x005AEB13);  // 005AEB0E call 0x0045CC80
    W8(c.esp + 0x350u, uint8_t(0xCu));  // 005AEB13 mov byte ptr [esp+0x350], 0x0C
    goto loc_005AEB20;  // 005AEB1B jmp 0x005AEB20
loc_005AEB1D:
    c.ecx = c.ecx;  // 005AEB1D lea ecx, [ecx]
loc_005AEB20:
    c.esi = R32(c.eax);  // 005AEB20 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 005AEB25 jnbe 0x005AEB32
        Push(c, 0x4u);  // 005AEB27 push 0x04
        Push(c, 0x1u);  // 005AEB29 push 0x01
        c.ecx = c.esi;  // 005AEB2B mov ecx, esi
        CallAt(c, 0x00015A90, 0x005AEB32);  // 005AEB2D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005AEB32 mov esi, [esi]
    c.ecx = c.esp + 0x8Cu;  // 005AEB34 lea ecx, [esp+0x8C]
    W32(c.esi, c.edi);  // 005AEB3B mov [esi], edi
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AEB3D mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AEB4A);  // 005AEB45 call 0x0011D640
    Push(c, 0x83AB88u);  // 005AEB4A push 0x83AB88
    c.ecx = c.esp + 0x84u;  // 005AEB4F lea ecx, [esp+0x84]
    CallAt(c, 0x0011EB50, 0x005AEB5B);  // 005AEB56 call 0x0011EB50
    c.ebp = R32(c.esp + 0x10u);  // 005AEB5B mov ebp, [esp+0x10]
    c.ecx = c.esp + 0x2A0u;  // 005AEB5F lea ecx, [esp+0x2A0]
    Push(c, c.ebp);  // 005AEB66 push ebp
    Push(c, c.ecx);  // 005AEB67 push ecx
    W8(c.esp + 0x358u, uint8_t(0xEu));  // 005AEB68 mov byte ptr [esp+0x358], 0x0E
    CallAt(c, R32(0x922B20u), 0x005AEB76);  // 005AEB70 call [0x00922B20]
    c.edx = R32(c.eax);  // 005AEB76 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AEB78 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(c.esp + 0xE8u));  // 005AEB7B movss xmm0, dword ptr [esp+0xE8]
    LoadSS(c, 1, R32(c.esp + 0x1BCu));  // 005AEB84 movss xmm1, dword ptr [esp+0x1BC]
    W32(c.esp + 0x17Cu, c.edx);  // 005AEB8D mov [esp+0x17C], edx
    c.edx = R32(c.eax + 0x8u);  // 005AEB94 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x17Cu));  // 005AEB97 movss xmm2, dword ptr [esp+0x17C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x278u));  // 005AEBA0 addss xmm2, [esp+0x278]
    W32(c.esp + 0x180u, c.ecx);  // 005AEBA9 mov [esp+0x180], ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x180u));  // 005AEBB0 addss xmm1, [esp+0x180]
    Push(c, c.ebx);  // 005AEBB9 push ebx
    c.eax = c.esp + 0x21Cu;  // 005AEBBA lea eax, [esp+0x21C]
    Push(c, c.eax);  // 005AEBC1 push eax
    c.ecx = c.esp + 0x90u;  // 005AEBC2 lea ecx, [esp+0x90]
    W32(c.esp + 0x18Cu, c.edx);  // 005AEBC9 mov [esp+0x18C], edx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18Cu));  // 005AEBD0 addss xmm0, [esp+0x18C]
    Push(c, c.ecx);  // 005AEBD9 push ecx
    W32(c.esp + 0x224u, c.xmm[2].u[0]);  // 005AEBDA movss [esp+0x224], xmm2
    W32(c.esp + 0x228u, c.xmm[1].u[0]);  // 005AEBE3 movss [esp+0x228], xmm1
    W32(c.esp + 0x22Cu, c.xmm[0].u[0]);  // 005AEBEC movss [esp+0x22C], xmm0
    CallAt(c, R32(0x9222F0u), 0x005AEBFB);  // 005AEBF5 call [0x009222F0]
    Push(c, c.ebp);  // 005AEBFB push ebp
    c.edi = c.eax;  // 005AEBFC mov edi, eax
    CallAt(c, 0x0011DB20, 0x005AEC03);  // 005AEBFE call 0x0011DB20
    c.esi = c.eax;  // 005AEC03 mov esi, eax
    c.esp = c.esp + 0x18u;  // 005AEC05 add esp, 0x18
    if (c.esi == c.ebx) {  // 005AEC0A jnz 0x005AEC11
        c.esi = 0x922E94u;  // 005AEC0C mov esi, 0x922E94
    }
    Push(c, 0xF9364BE7u);  // 005AEC11 push 0xF9364BE7
    c.ecx = c.esi;  // 005AEC16 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AEC1D);  // 005AEC18 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AEC1F jnz 0x005AEC60
        W32(c.esp + 0x258u, c.ebx);  // 005AEC21 mov [esp+0x258], ebx
        W32(c.esp + 0x25Cu, c.ebx);  // 005AEC28 mov [esp+0x25C], ebx
        W32(c.esp + 0x260u, c.ebx);  // 005AEC2F mov [esp+0x260], ebx
        c.edx = c.esp + 0x258u;  // 005AEC36 lea edx, [esp+0x258]
        Push(c, c.edx);  // 005AEC3D push edx
        Push(c, 0xF9364BE7u);  // 005AEC3E push 0xF9364BE7
        c.ecx = c.esi;  // 005AEC43 mov ecx, esi
        W8(c.esp + 0x358u, uint8_t(0xFu));  // 005AEC45 mov byte ptr [esp+0x358], 0x0F
        CallAt(c, 0x0045CC80, 0x005AEC52);  // 005AEC4D call 0x0045CC80
        W8(c.esp + 0x350u, uint8_t(0xEu));  // 005AEC52 mov byte ptr [esp+0x350], 0x0E
        c.ebx = c.ebx;  // 005AEC5A lea ebx, [ebx]
    }
    c.esi = R32(c.eax);  // 005AEC60 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 005AEC66 jnbe 0x005AEC73
        Push(c, 0x5u);  // 005AEC68 push 0x05
        Push(c, 0x2u);  // 005AEC6A push 0x02
        c.ecx = c.esi;  // 005AEC6C mov ecx, esi
        CallAt(c, 0x00015A90, 0x005AEC73);  // 005AEC6E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005AEC73 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 005AEC75 add eax, 0x04
    c.ecx = c.esp + 0x80u;  // 005AEC78 lea ecx, [esp+0x80]
    W32(c.eax, c.edi);  // 005AEC7F mov [eax], edi
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AEC81 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AEC8E);  // 005AEC89 call 0x0011D640
    Push(c, 0x83AB88u);  // 005AEC8E push 0x83AB88
    c.ecx = c.esp + 0x58u;  // 005AEC93 lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x005AEC9C);  // 005AEC97 call 0x0011EB50
    c.eax = c.esp + 0x2ACu;  // 005AEC9C lea eax, [esp+0x2AC]
    Push(c, c.ebp);  // 005AECA3 push ebp
    Push(c, c.eax);  // 005AECA4 push eax
    W8(c.esp + 0x358u, uint8_t(0x10u));  // 005AECA5 mov byte ptr [esp+0x358], 0x10
    CallAt(c, R32(0x922B20u), 0x005AECB3);  // 005AECAD call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AECB3 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005AECB5 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005AECB8 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0xF0u));  // 005AECBB movss xmm0, dword ptr [esp+0xF0]
    LoadSS(c, 1, R32(c.esp + 0x1C4u));  // 005AECC4 movss xmm1, dword ptr [esp+0x1C4]
    W32(c.esp + 0x18Cu, c.ecx);  // 005AECCD mov [esp+0x18C], ecx
    LoadSS(c, 2, R32(c.esp + 0x18Cu));  // 005AECD4 movss xmm2, dword ptr [esp+0x18C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x290u));  // 005AECDD addss xmm2, [esp+0x290]
    W32(c.esp + 0x190u, c.edx);  // 005AECE6 mov [esp+0x190], edx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x190u));  // 005AECED addss xmm1, [esp+0x190]
    Push(c, c.ebx);  // 005AECF6 push ebx
    c.ecx = c.esp + 0x210u;  // 005AECF7 lea ecx, [esp+0x210]
    Push(c, c.ecx);  // 005AECFE push ecx
    c.edx = c.esp + 0x64u;  // 005AECFF lea edx, [esp+0x64]
    W32(c.esp + 0x19Cu, c.eax);  // 005AED03 mov [esp+0x19C], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x19Cu));  // 005AED0A addss xmm0, [esp+0x19C]
    Push(c, c.edx);  // 005AED13 push edx
    W32(c.esp + 0x218u, c.xmm[2].u[0]);  // 005AED14 movss [esp+0x218], xmm2
    W32(c.esp + 0x21Cu, c.xmm[1].u[0]);  // 005AED1D movss [esp+0x21C], xmm1
    W32(c.esp + 0x220u, c.xmm[0].u[0]);  // 005AED26 movss [esp+0x220], xmm0
    CallAt(c, R32(0x9222F0u), 0x005AED35);  // 005AED2F call [0x009222F0]
    Push(c, c.ebp);  // 005AED35 push ebp
    c.edi = c.eax;  // 005AED36 mov edi, eax
    CallAt(c, 0x0011DB20, 0x005AED3D);  // 005AED38 call 0x0011DB20
    c.esi = c.eax;  // 005AED3D mov esi, eax
    c.esp = c.esp + 0x18u;  // 005AED3F add esp, 0x18
    if (c.esi == c.ebx) {  // 005AED44 jnz 0x005AED4B
        c.esi = 0x922E94u;  // 005AED46 mov esi, 0x922E94
    }
    Push(c, 0xF9364BE7u);  // 005AED4B push 0xF9364BE7
    c.ecx = c.esi;  // 005AED50 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AED57);  // 005AED52 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AED59 jnz 0x005AED94
        W32(c.esp + 0x228u, c.ebx);  // 005AED5B mov [esp+0x228], ebx
        W32(c.esp + 0x22Cu, c.ebx);  // 005AED62 mov [esp+0x22C], ebx
        W32(c.esp + 0x230u, c.ebx);  // 005AED69 mov [esp+0x230], ebx
        c.eax = c.esp + 0x228u;  // 005AED70 lea eax, [esp+0x228]
        Push(c, c.eax);  // 005AED77 push eax
        Push(c, 0xF9364BE7u);  // 005AED78 push 0xF9364BE7
        c.ecx = c.esi;  // 005AED7D mov ecx, esi
        W8(c.esp + 0x358u, uint8_t(0x11u));  // 005AED7F mov byte ptr [esp+0x358], 0x11
        CallAt(c, 0x0045CC80, 0x005AED8C);  // 005AED87 call 0x0045CC80
        W8(c.esp + 0x350u, uint8_t(0x10u));  // 005AED8C mov byte ptr [esp+0x350], 0x10
    }
    c.esi = R32(c.eax);  // 005AED94 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 005AED9A jnbe 0x005AEDA7
        Push(c, 0x6u);  // 005AED9C push 0x06
        Push(c, 0x3u);  // 005AED9E push 0x03
        c.ecx = c.esi;  // 005AEDA0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005AEDA7);  // 005AEDA2 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005AEDA7 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005AEDA9 add eax, 0x08
    c.ecx = c.esp + 0x54u;  // 005AEDAC lea ecx, [esp+0x54]
    W32(c.eax, c.edi);  // 005AEDB0 mov [eax], edi
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AEDB2 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AEDBF);  // 005AEDBA call 0x0011D640
    Push(c, 0x83AB88u);  // 005AEDBF push 0x83AB88
    c.ecx = c.esp + 0x7Cu;  // 005AEDC4 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011EB50, 0x005AEDCD);  // 005AEDC8 call 0x0011EB50
    c.ecx = c.esp + 0x2C4u;  // 005AEDCD lea ecx, [esp+0x2C4]
    Push(c, c.ebp);  // 005AEDD4 push ebp
    Push(c, c.ecx);  // 005AEDD5 push ecx
    W8(c.esp + 0x358u, uint8_t(0x12u));  // 005AEDD6 mov byte ptr [esp+0x358], 0x12
    CallAt(c, R32(0x922B20u), 0x005AEDE4);  // 005AEDDE call [0x00922B20]
    c.edx = R32(c.eax);  // 005AEDE4 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005AEDE6 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(c.esp + 0x108u));  // 005AEDE9 movss xmm0, dword ptr [esp+0x108]
    LoadSS(c, 1, R32(c.esp + 0x100u));  // 005AEDF2 movss xmm1, dword ptr [esp+0x100]
    W32(c.esp + 0xB0u, c.edx);  // 005AEDFB mov [esp+0xB0], edx
    c.edx = R32(c.eax + 0x8u);  // 005AEE02 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0xB0u));  // 005AEE05 movss xmm2, dword ptr [esp+0xB0]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x284u));  // 005AEE0E addss xmm2, [esp+0x284]
    W32(c.esp + 0xB4u, c.ecx);  // 005AEE17 mov [esp+0xB4], ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0xB4u));  // 005AEE1E addss xmm1, [esp+0xB4]
    Push(c, c.ebx);  // 005AEE27 push ebx
    c.eax = c.esp + 0x24Cu;  // 005AEE28 lea eax, [esp+0x24C]
    Push(c, c.eax);  // 005AEE2F push eax
    c.ecx = c.esp + 0x88u;  // 005AEE30 lea ecx, [esp+0x88]
    W32(c.esp + 0xC0u, c.edx);  // 005AEE37 mov [esp+0xC0], edx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xC0u));  // 005AEE3E addss xmm0, [esp+0xC0]
    Push(c, c.ecx);  // 005AEE47 push ecx
    W32(c.esp + 0x254u, c.xmm[2].u[0]);  // 005AEE48 movss [esp+0x254], xmm2
    W32(c.esp + 0x258u, c.xmm[1].u[0]);  // 005AEE51 movss [esp+0x258], xmm1
    W32(c.esp + 0x25Cu, c.xmm[0].u[0]);  // 005AEE5A movss [esp+0x25C], xmm0
    CallAt(c, R32(0x9222F0u), 0x005AEE69);  // 005AEE63 call [0x009222F0]
    Push(c, c.ebp);  // 005AEE69 push ebp
    c.edi = c.eax;  // 005AEE6A mov edi, eax
    CallAt(c, 0x0011DB20, 0x005AEE71);  // 005AEE6C call 0x0011DB20
    c.esi = c.eax;  // 005AEE71 mov esi, eax
    c.esp = c.esp + 0x18u;  // 005AEE73 add esp, 0x18
    if (c.esi == c.ebx) {  // 005AEE78 jnz 0x005AEE7F
        c.esi = 0x922E94u;  // 005AEE7A mov esi, 0x922E94
    }
    Push(c, 0xF9364BE7u);  // 005AEE7F push 0xF9364BE7
    c.ecx = c.esi;  // 005AEE84 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AEE8B);  // 005AEE86 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AEE8D jnz 0x005AEEC8
        W32(c.esp + 0x24Cu, c.ebx);  // 005AEE8F mov [esp+0x24C], ebx
        W32(c.esp + 0x250u, c.ebx);  // 005AEE96 mov [esp+0x250], ebx
        W32(c.esp + 0x254u, c.ebx);  // 005AEE9D mov [esp+0x254], ebx
        c.edx = c.esp + 0x24Cu;  // 005AEEA4 lea edx, [esp+0x24C]
        Push(c, c.edx);  // 005AEEAB push edx
        Push(c, 0xF9364BE7u);  // 005AEEAC push 0xF9364BE7
        c.ecx = c.esi;  // 005AEEB1 mov ecx, esi
        W8(c.esp + 0x358u, uint8_t(0x13u));  // 005AEEB3 mov byte ptr [esp+0x358], 0x13
        CallAt(c, 0x0045CC80, 0x005AEEC0);  // 005AEEBB call 0x0045CC80
        W8(c.esp + 0x350u, uint8_t(0x12u));  // 005AEEC0 mov byte ptr [esp+0x350], 0x12
    }
    c.esi = R32(c.eax);  // 005AEEC8 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= 0x3u) {  // 005AEECE jnbe 0x005AEEDB
        Push(c, 0x7u);  // 005AEED0 push 0x07
        Push(c, 0x4u);  // 005AEED2 push 0x04
        c.ecx = c.esi;  // 005AEED4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005AEEDB);  // 005AEED6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005AEEDB mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005AEEDD add eax, 0x0C
    c.ecx = c.esp + 0x78u;  // 005AEEE0 lea ecx, [esp+0x78]
    W32(c.eax, c.edi);  // 005AEEE4 mov [eax], edi
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AEEE6 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AEEF3);  // 005AEEEE call 0x0011D640
    c.esi = 0u;  // 005AEEF3 xor esi, esi
loc_005AEEF5:
    Push(c, c.ebp);  // 005AEEF5 push ebp
    CallAt(c, 0x0011DB20, 0x005AEEFB);  // 005AEEF6 call 0x0011DB20
    c.edi = c.eax;  // 005AEEFB mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AEEFD add esp, 0x04
    if (c.edi == c.ebx) {  // 005AEF02 jnz 0x005AEF09
        c.edi = 0x922E94u;  // 005AEF04 mov edi, 0x922E94
    }
    Push(c, 0xF9364BE7u);  // 005AEF09 push 0xF9364BE7
    c.ecx = c.edi;  // 005AEF0E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AEF15);  // 005AEF10 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AEF17 jnz 0x005AEF52
        W32(c.esp + 0x234u, c.ebx);  // 005AEF19 mov [esp+0x234], ebx
        W32(c.esp + 0x238u, c.ebx);  // 005AEF20 mov [esp+0x238], ebx
        W32(c.esp + 0x23Cu, c.ebx);  // 005AEF27 mov [esp+0x23C], ebx
        c.eax = c.esp + 0x234u;  // 005AEF2E lea eax, [esp+0x234]
        Push(c, c.eax);  // 005AEF35 push eax
        Push(c, 0xF9364BE7u);  // 005AEF36 push 0xF9364BE7
        c.ecx = c.edi;  // 005AEF3B mov ecx, edi
        W8(c.esp + 0x358u, uint8_t(0x14u));  // 005AEF3D mov byte ptr [esp+0x358], 0x14
        CallAt(c, 0x0045CC80, 0x005AEF4A);  // 005AEF45 call 0x0045CC80
        W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AEF4A mov byte ptr [esp+0x350], 0x00
    }
    c.edi = R32(c.eax);  // 005AEF52 mov edi, [eax]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005AEF57 jnb 0x005AEF60
        c.ecx = R32(c.edi);  // 005AEF59 mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 005AEF5B lea eax, [ecx+esi*4]
        goto loc_005AEF74;  // 005AEF5E jmp 0x005AEF74
    }
    c.eax = c.esi + 0x1u;  // 005AEF60 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005AEF63 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005AEF66 push edx
    Push(c, c.eax);  // 005AEF67 push eax
    c.ecx = c.edi;  // 005AEF68 mov ecx, edi
    CallAt(c, 0x00015A90, 0x005AEF6F);  // 005AEF6A call 0x00015A90
    c.eax = R32(c.edi);  // 005AEF6F mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 005AEF71 lea eax, [eax+esi*4]
loc_005AEF74:
    c.eax = R32(c.eax);  // 005AEF74 mov eax, [eax]
    Push(c, c.ebp);  // 005AEF76 push ebp
    Push(c, c.eax);  // 005AEF77 push eax
    CallAt(c, R32(0x9224FCu), 0x005AEF7E);  // 005AEF78 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 005AEF7E add esp, 0x08
    c.esi = c.esi + 1u;  // 005AEF81 inc esi
    c.eax = 0u;  // 005AEF82 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x4u)) ? 1u : 0u);  // 005AEF87 setl al
    if (c.eax != c.ebx) goto loc_005AEEF5;  // 005AEF8C jnz 0x005AEEF5
loc_005AEF92:
    Push(c, 0x80843Cu);  // 005AEF92 push 0x80843C
    c.ecx = c.esp + 0x1C4u;  // 005AEF97 lea ecx, [esp+0x1C4]
    CallAt(c, 0x0011EB50, 0x005AEFA3);  // 005AEF9E call 0x0011EB50
    Push(c, 0x808430u);  // 005AEFA3 push 0x808430
    c.ecx = c.esp + 0x1C8u;  // 005AEFA8 lea ecx, [esp+0x1C8]
    W8(c.esp + 0x354u, uint8_t(0x15u));  // 005AEFAF mov byte ptr [esp+0x354], 0x15
    CallAt(c, 0x0011EB50, 0x005AEFBC);  // 005AEFB7 call 0x0011EB50
    Push(c, 0x808424u);  // 005AEFBC push 0x808424
    c.ecx = c.esp + 0x1CCu;  // 005AEFC1 lea ecx, [esp+0x1CC]
    W8(c.esp + 0x354u, uint8_t(0x16u));  // 005AEFC8 mov byte ptr [esp+0x354], 0x16
    CallAt(c, 0x0011EB50, 0x005AEFD5);  // 005AEFD0 call 0x0011EB50
    Push(c, 0x808418u);  // 005AEFD5 push 0x808418
    c.ecx = c.esp + 0x1D0u;  // 005AEFDA lea ecx, [esp+0x1D0]
    W8(c.esp + 0x354u, uint8_t(0x17u));  // 005AEFE1 mov byte ptr [esp+0x354], 0x17
    CallAt(c, 0x0011EB50, 0x005AEFEE);  // 005AEFE9 call 0x0011EB50
    Push(c, 0x808404u);  // 005AEFEE push 0x808404
    c.ecx = c.esp + 0x1D4u;  // 005AEFF3 lea ecx, [esp+0x1D4]
    W8(c.esp + 0x354u, uint8_t(0x18u));  // 005AEFFA mov byte ptr [esp+0x354], 0x18
    CallAt(c, 0x0011EB50, 0x005AF007);  // 005AF002 call 0x0011EB50
    Push(c, 0x8083ECu);  // 005AF007 push 0x8083EC
    c.ecx = c.esp + 0x1D8u;  // 005AF00C lea ecx, [esp+0x1D8]
    W8(c.esp + 0x354u, uint8_t(0x19u));  // 005AF013 mov byte ptr [esp+0x354], 0x19
    CallAt(c, 0x0011EB50, 0x005AF020);  // 005AF01B call 0x0011EB50
    Push(c, 0x8083D8u);  // 005AF020 push 0x8083D8
    c.ecx = c.esp + 0x1DCu;  // 005AF025 lea ecx, [esp+0x1DC]
    W8(c.esp + 0x354u, uint8_t(0x1Au));  // 005AF02C mov byte ptr [esp+0x354], 0x1A
    CallAt(c, 0x0011EB50, 0x005AF039);  // 005AF034 call 0x0011EB50
    Push(c, 0x8083C4u);  // 005AF039 push 0x8083C4
    c.ecx = c.esp + 0x1E0u;  // 005AF03E lea ecx, [esp+0x1E0]
    W8(c.esp + 0x354u, uint8_t(0x1Bu));  // 005AF045 mov byte ptr [esp+0x354], 0x1B
    CallAt(c, 0x0011EB50, 0x005AF052);  // 005AF04D call 0x0011EB50
    ua = c.ebx; ub = 0x3u;
    LoadSS(c, 0, R32(0x922EB8u));  // 005AF055 movss xmm0, dword ptr [0x00922EB8]
    W8(c.esp + 0x350u, uint8_t(0x1Cu));  // 005AF05D mov byte ptr [esp+0x350], 0x1C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005AF065 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005AF06B movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005AF071 movss [esp+0x40], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005AF077 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005AF07D movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005AF083 movss [esp+0x50], xmm0
    if (ua > ub) goto loc_005AF248;  // 005AF089 jnbe 0x005AF248
    switch (R32(c.ebx * 4 + 0x5AFA88u)) {  // 005AF08F jmp [ebx*4+0x5AFA88]
    case 0x5AF096u: goto loc_005AF096;
    case 0x5AF16Cu: goto loc_005AF16C;
    default: return Jump(c, R32(c.ebx * 4 + 0x5AFA88u));
    }
loc_005AF096:
    c.ecx = R32(c.esp + 0x10u);  // 005AF096 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 005AF09A push ecx
    CallAt(c, 0x0011DB20, 0x005AF0A0);  // 005AF09B call 0x0011DB20
    c.esi = c.eax;  // 005AF0A0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AF0A2 add esp, 0x04
    if (c.esi == 0) {  // 005AF0A7 jnz 0x005AF0AE
        c.esi = 0x922E94u;  // 005AF0A9 mov esi, 0x922E94
    }
    Push(c, 0x36B205u);  // 005AF0AE push 0x36B205
    c.ecx = c.esi;  // 005AF0B3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AF0BA);  // 005AF0B5 call 0x0011DB70
    if (c.eax == 0) {  // 005AF0BC jnz 0x005AF0CB
        Push(c, c.eax);  // 005AF0BE push eax
        Push(c, 0x36B205u);  // 005AF0BF push 0x36B205
        c.ecx = c.esi;  // 005AF0C4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AF0CB);  // 005AF0C6 call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 005AF0CB movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax);  // 005AF0D3 mov eax, [eax]
    c.edx = c.esp + c.ebx * 4 + 0x1C0u;  // 005AF0D5 lea edx, [esp+ebx*4+0x1C0]
    Push(c, c.edx);  // 005AF0DC push edx
    c.ecx = c.esp + 0x94u;  // 005AF0DD lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 005AF0E4 push ecx
    Push(c, c.eax);  // 005AF0E5 push eax
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 005AF0E6 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 005AF0EF movss [esp+0xA0], xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 005AF0F8 movss [esp+0xA4], xmm0
    CallAt(c, R32(0x92261Cu), 0x005AF107);  // 005AF101 call [0x0092261C]
    c.edx = R32(c.esp + 0x9Cu);  // 005AF107 mov edx, [esp+0x9C]
    c.eax = R32(c.esp + 0xA0u);  // 005AF10E mov eax, [esp+0xA0]
    c.ecx = R32(c.esp + 0xA4u);  // 005AF115 mov ecx, [esp+0xA4]
    c.xmm[0] = X86Xmm{};  // 005AF11C xorps xmm0, xmm0
    W32(c.esp + 0x44u, c.edx);  // 005AF11F mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 005AF123 mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.ecx);  // 005AF127 mov [esp+0x4C], ecx
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 005AF12B movss [esp+0xC0], xmm0
    c.edx = R32(c.esp + 0xC0u);  // 005AF134 mov edx, [esp+0xC0]
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 005AF13B movss [esp+0xC4], xmm0
    c.eax = R32(c.esp + 0xC4u);  // 005AF144 mov eax, [esp+0xC4]
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 005AF14B movss [esp+0xC8], xmm0
    c.ecx = R32(c.esp + 0xC8u);  // 005AF154 mov ecx, [esp+0xC8]
    W32(c.esp + 0x54u, c.edx);  // 005AF15B mov [esp+0x54], edx
    W32(c.esp + 0x58u, c.eax);  // 005AF15F mov [esp+0x58], eax
    W32(c.esp + 0x5Cu, c.ecx);  // 005AF163 mov [esp+0x5C], ecx
    goto loc_005AF245;  // 005AF167 jmp 0x005AF245
loc_005AF16C:
    c.edx = R32(c.esp + 0x10u);  // 005AF16C mov edx, [esp+0x10]
    Push(c, c.edx);  // 005AF170 push edx
    CallAt(c, 0x0011DB20, 0x005AF176);  // 005AF171 call 0x0011DB20
    c.esi = c.eax;  // 005AF176 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AF178 add esp, 0x04
    if (c.esi == 0) {  // 005AF17D jnz 0x005AF184
        c.esi = 0x922E94u;  // 005AF17F mov esi, 0x922E94
    }
    Push(c, 0x3B894Cu);  // 005AF184 push 0x3B894C
    c.ecx = c.esi;  // 005AF189 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AF190);  // 005AF18B call 0x0011DB70
    if (c.eax == 0) {  // 005AF192 jnz 0x005AF1A1
        Push(c, c.eax);  // 005AF194 push eax
        Push(c, 0x3B894Cu);  // 005AF195 push 0x3B894C
        c.ecx = c.esi;  // 005AF19A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AF1A1);  // 005AF19C call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 005AF1A1 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax);  // 005AF1A9 mov eax, [eax]
    c.ecx = c.esp + c.ebx * 4 + 0x1C0u;  // 005AF1AB lea ecx, [esp+ebx*4+0x1C0]
    Push(c, c.ecx);  // 005AF1B2 push ecx
    c.edx = c.esp + 0xA0u;  // 005AF1B3 lea edx, [esp+0xA0]
    Push(c, c.edx);  // 005AF1BA push edx
    Push(c, c.eax);  // 005AF1BB push eax
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 005AF1BC movss [esp+0xA8], xmm0
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 005AF1C5 movss [esp+0xAC], xmm0
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 005AF1CE movss [esp+0xB0], xmm0
    CallAt(c, R32(0x92261Cu), 0x005AF1DD);  // 005AF1D7 call [0x0092261C]
    c.eax = R32(c.esp + 0xA8u);  // 005AF1DD mov eax, [esp+0xA8]
    c.ecx = R32(c.esp + 0xACu);  // 005AF1E4 mov ecx, [esp+0xAC]
    c.edx = R32(c.esp + 0xB0u);  // 005AF1EB mov edx, [esp+0xB0]
    c.xmm[0] = X86Xmm{};  // 005AF1F2 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 005AF1F5 movss xmm1, dword ptr [0x0083EB60]
    W32(c.esp + 0x44u, c.eax);  // 005AF1FD mov [esp+0x44], eax
    W32(c.esp + 0x48u, c.ecx);  // 005AF201 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 005AF205 mov [esp+0x4C], edx
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 005AF209 movss [esp+0xD0], xmm0
    c.eax = R32(c.esp + 0xD0u);  // 005AF212 mov eax, [esp+0xD0]
    W32(c.esp + 0xD4u, c.xmm[1].u[0]);  // 005AF219 movss [esp+0xD4], xmm1
    c.ecx = R32(c.esp + 0xD4u);  // 005AF222 mov ecx, [esp+0xD4]
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 005AF229 movss [esp+0xD8], xmm0
    c.edx = R32(c.esp + 0xD8u);  // 005AF232 mov edx, [esp+0xD8]
    W32(c.esp + 0x54u, c.eax);  // 005AF239 mov [esp+0x54], eax
    W32(c.esp + 0x58u, c.ecx);  // 005AF23D mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 005AF241 mov [esp+0x5C], edx
loc_005AF245:
    c.esp = c.esp + 0xCu;  // 005AF245 add esp, 0x0C
loc_005AF248:
    Push(c, 0x839E8Cu);  // 005AF248 push 0x839E8C
    c.ecx = c.esp + 0x6Cu;  // 005AF24D lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x005AF256);  // 005AF251 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005AF256 xorps xmm0, xmm0
    Push(c, 0x0u);  // 005AF259 push 0x00
    c.eax = c.esp + c.ebx * 4 + 0x1D4u;  // 005AF25B lea eax, [esp+ebx*4+0x1D4]
    Push(c, c.eax);  // 005AF262 push eax
    c.ecx = c.esp + 0x1F4u;  // 005AF263 lea ecx, [esp+0x1F4]
    Push(c, c.ecx);  // 005AF26A push ecx
    c.edx = c.esp + 0x74u;  // 005AF26B lea edx, [esp+0x74]
    Push(c, c.edx);  // 005AF26F push edx
    W8(c.esp + 0x360u, uint8_t(0x1Du));  // 005AF270 mov byte ptr [esp+0x360], 0x1D
    W32(c.esp + 0x1FCu, c.xmm[0].u[0]);  // 005AF278 movss [esp+0x1FC], xmm0
    W32(c.esp + 0x200u, c.xmm[0].u[0]);  // 005AF281 movss [esp+0x200], xmm0
    W32(c.esp + 0x204u, c.xmm[0].u[0]);  // 005AF28A movss [esp+0x204], xmm0
    CallAt(c, R32(0x922300u), 0x005AF299);  // 005AF293 call [0x00922300]
    c.esp = c.esp + 0x10u;  // 005AF299 add esp, 0x10
    c.ecx = c.esp + 0x68u;  // 005AF29C lea ecx, [esp+0x68]
    c.esi = c.eax;  // 005AF2A0 mov esi, eax
    W8(c.esp + 0x350u, uint8_t(0x1Cu));  // 005AF2A2 mov byte ptr [esp+0x350], 0x1C
    CallAt(c, 0x0011D640, 0x005AF2AF);  // 005AF2AA call 0x0011D640
    Push(c, 0x78DA62F2u);  // 005AF2AF push 0x78DA62F2
    Push(c, c.esi);  // 005AF2B4 push esi
    CallAt(c, R32(0x922584u), 0x005AF2BB);  // 005AF2B5 call [0x00922584]
    c.esp = c.esp + 0x8u;  // 005AF2BB add esp, 0x08
    Push(c, 0x83B134u);  // 005AF2BE push 0x83B134
    c.ecx = c.esp + 0x8Cu;  // 005AF2C3 lea ecx, [esp+0x8C]
    CallAt(c, 0x0011EB50, 0x005AF2CF);  // 005AF2CA call 0x0011EB50
    c.eax = c.esp + 0x88u;  // 005AF2CF lea eax, [esp+0x88]
    Push(c, c.eax);  // 005AF2D6 push eax
    Push(c, c.esi);  // 005AF2D7 push esi
    W8(c.esp + 0x358u, uint8_t(0x1Eu));  // 005AF2D8 mov byte ptr [esp+0x358], 0x1E
    CallAt(c, R32(0x9225B4u), 0x005AF2E6);  // 005AF2E0 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005AF2E6 add esp, 0x08
    c.ecx = c.esp + 0x88u;  // 005AF2E9 lea ecx, [esp+0x88]
    W8(c.esp + 0x350u, uint8_t(0x1Cu));  // 005AF2F0 mov byte ptr [esp+0x350], 0x1C
    CallAt(c, 0x0011D640, 0x005AF2FD);  // 005AF2F8 call 0x0011D640
    Push(c, 0x0u);  // 005AF2FD push 0x00
    Push(c, c.esi);  // 005AF2FF push esi
    CallAt(c, R32(0x9225A4u), 0x005AF306);  // 005AF300 call [0x009225A4]
    Push(c, c.esi);  // 005AF306 push esi
    CallAt(c, R32(0x9225A0u), 0x005AF30D);  // 005AF307 call [0x009225A0]
    Push(c, 0x0u);  // 005AF30D push 0x00
    Push(c, c.esi);  // 005AF30F push esi
    CallAt(c, R32(0x92255Cu), 0x005AF316);  // 005AF310 call [0x0092255C]
    Push(c, 0xF1206u);  // 005AF316 push 0xF1206
    Push(c, c.esi);  // 005AF31B push esi
    CallAt(c, R32(0x922B94u), 0x005AF322);  // 005AF31C call [0x00922B94]
    c.eax = R32(0x921E54u);  // 005AF322 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x9D0u);  // 005AF327 mov ecx, [eax+0x9D0]
    c.esp = c.esp + 0x1Cu;  // 005AF32D add esp, 0x1C
    c.ecx = c.ecx + 1u;  // 005AF330 inc ecx
    W32(c.eax + 0x9D0u, c.ecx);  // 005AF331 mov [eax+0x9D0], ecx
    c.ecx = c.esp + 0xFCu;  // 005AF337 lea ecx, [esp+0xFC]
    Push(c, c.ecx);  // 005AF33E push ecx
    c.ecx = c.esp + 0x14u;  // 005AF33F lea ecx, [esp+0x14]
    CallAt(c, 0x00119EF0, 0x005AF348);  // 005AF343 call 0x00119EF0
    Push(c, 0x8083B8u);  // 005AF348 push 0x8083B8
    Push(c, c.eax);  // 005AF34D push eax
    c.edx = c.esp + 0x6Cu;  // 005AF34E lea edx, [esp+0x6C]
    Push(c, c.edx);  // 005AF352 push edx
    W8(c.esp + 0x35Cu, uint8_t(0x1Fu));  // 005AF353 mov byte ptr [esp+0x35C], 0x1F
    CallAt(c, 0x0011EEC0, 0x005AF360);  // 005AF35B call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 005AF360 add esp, 0x0C
    c.ecx = c.esp + 0xFCu;  // 005AF363 lea ecx, [esp+0xFC]
    W8(c.esp + 0x350u, uint8_t(0x21u));  // 005AF36A mov byte ptr [esp+0x350], 0x21
    CallAt(c, 0x0011D640, 0x005AF377);  // 005AF372 call 0x0011D640
    Push(c, c.ebx);  // 005AF377 push ebx
    c.eax = c.esp + 0x68u;  // 005AF378 lea eax, [esp+0x68]
    Push(c, c.eax);  // 005AF37C push eax
    c.ecx = c.esp + 0x178u;  // 005AF37D lea ecx, [esp+0x178]
    Push(c, c.ecx);  // 005AF384 push ecx
    CallAt(c, 0x0011B1C0, 0x005AF38A);  // 005AF385 call 0x0011B1C0
    W8(c.esp + 0x35Cu, uint8_t(0x22u));  // 005AF38A mov byte ptr [esp+0x35C], 0x22
    c.esp = c.esp + 0x8u;  // 005AF392 add esp, 0x08
    c.ecx = c.esp;  // 005AF395 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 005AF397 mov [esp+0x38], esp
    Push(c, c.eax);  // 005AF39B push eax
    CallAt(c, 0x0011D5E0, 0x005AF3A1);  // 005AF39C call 0x0011D5E0
    Push(c, c.esi);  // 005AF3A1 push esi
    CallAt(c, R32(0x922B54u), 0x005AF3A8);  // 005AF3A2 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005AF3A8 add esp, 0x08
    c.ecx = c.esp + 0x170u;  // 005AF3AB lea ecx, [esp+0x170]
    W8(c.esp + 0x350u, uint8_t(0x21u));  // 005AF3B2 mov byte ptr [esp+0x350], 0x21
    CallAt(c, 0x0011D640, 0x005AF3BF);  // 005AF3BA call 0x0011D640
    Push(c, 0x80821Cu);  // 005AF3BF push 0x80821C
    c.ecx = c.esp + 0x74u;  // 005AF3C4 lea ecx, [esp+0x74]
    CallAt(c, 0x0011EB50, 0x005AF3CD);  // 005AF3C8 call 0x0011EB50
    Push(c, c.ecx);  // 005AF3CD push ecx
    c.edx = c.esp + 0x74u;  // 005AF3CE lea edx, [esp+0x74]
    c.ecx = c.esp;  // 005AF3D2 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 005AF3D4 mov [esp+0x38], esp
    Push(c, c.edx);  // 005AF3D8 push edx
    W8(c.esp + 0x358u, uint8_t(0x23u));  // 005AF3D9 mov byte ptr [esp+0x358], 0x23
    CallAt(c, 0x0011D5E0, 0x005AF3E6);  // 005AF3E1 call 0x0011D5E0
    Push(c, c.esi);  // 005AF3E6 push esi
    CallAt(c, R32(0x922C1Cu), 0x005AF3ED);  // 005AF3E7 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 005AF3ED add esp, 0x08
    c.ecx = c.esp + 0x70u;  // 005AF3F0 lea ecx, [esp+0x70]
    W8(c.esp + 0x350u, uint8_t(0x21u));  // 005AF3F4 mov byte ptr [esp+0x350], 0x21
    CallAt(c, 0x0011D640, 0x005AF401);  // 005AF3FC call 0x0011D640
    c.eax = R32(0x921E54u);  // 005AF401 mov eax, [0x00921E54]
    c.edi = R32(c.eax + 0x9C4u);  // 005AF406 mov edi, [eax+0x9C4]
    c.ebp = c.eax + 0x9BCu;  // 005AF40C lea ebp, [eax+0x9BC]
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 005AF415 jb 0x005AF426
        c.ecx = c.edi + 0x4u;  // 005AF417 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 005AF41A push ecx
        c.edx = c.edi + 0x1u;  // 005AF41B lea edx, [edi+0x01]
        Push(c, c.edx);  // 005AF41E push edx
        c.ecx = c.ebp;  // 005AF41F mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005AF426);  // 005AF421 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 005AF426 mov eax, [ebp]
    c.eax = c.eax + c.edi * 4;  // 005AF429 lea eax, [eax+edi*4]
    Push(c, c.esi);  // 005AF42C push esi
    W32(c.eax, c.esi);  // 005AF42D mov [eax], esi
    CallAt(c, 0x0011DB20, 0x005AF434);  // 005AF42F call 0x0011DB20
    c.edi = c.eax;  // 005AF434 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AF436 add esp, 0x04
    if (c.edi == 0) {  // 005AF43B jnz 0x005AF442
        c.edi = 0x922E94u;  // 005AF43D mov edi, 0x922E94
    }
    Push(c, 0x4D751CE9u);  // 005AF442 push 0x4D751CE9
    c.ecx = c.edi;  // 005AF447 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AF44E);  // 005AF449 call 0x0011DB70
    if (c.eax == 0) {  // 005AF450 jnz 0x005AF464
        c.eax = R32(0x922EC0u);  // 005AF452 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AF457 push eax
        Push(c, 0x4D751CE9u);  // 005AF458 push 0x4D751CE9
        c.ecx = c.edi;  // 005AF45D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AF464);  // 005AF45F call 0x0011EA10
    }
    W32(c.eax, c.ebx);  // 005AF464 mov [eax], ebx
    c.edi = R32(0x921E54u);  // 005AF466 mov edi, [0x00921E54]
    c.ecx = R32(c.edi + 0xDACu);  // 005AF46C mov ecx, [edi+0xDAC]
    c.edi = c.edi + 0xDA4u;  // 005AF472 add edi, 0xDA4
    c.eax = c.ebx + 0x4u;  // 005AF478 lea eax, [ebx+0x04]
    if (c.eax < c.ecx) {  // 005AF47D jnb 0x005AF487
        c.ecx = R32(c.edi);  // 005AF47F mov ecx, [edi]
        c.eax = c.ecx + c.ebx * 4 + 0x10u;  // 005AF481 lea eax, [ecx+ebx*4+0x10]
        goto loc_005AF49A;  // 005AF485 jmp 0x005AF49A
    }
    c.eax = c.eax + 1u;  // 005AF487 inc eax
    c.edx = c.eax + 0x3u;  // 005AF488 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005AF48B push edx
    Push(c, c.eax);  // 005AF48C push eax
    c.ecx = c.edi;  // 005AF48D mov ecx, edi
    CallAt(c, 0x0045C2E0, 0x005AF494);  // 005AF48F call 0x0045C2E0
    c.eax = R32(c.edi);  // 005AF494 mov eax, [edi]
    c.eax = c.eax + c.ebx * 4 + 0x10u;  // 005AF496 lea eax, [eax+ebx*4+0x10]
loc_005AF49A:
    Push(c, c.eax);  // 005AF49A push eax
    Push(c, c.esi);  // 005AF49B push esi
    CallAt(c, 0x0011DB20, 0x005AF4A1);  // 005AF49C call 0x0011DB20
    c.edi = c.eax;  // 005AF4A1 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AF4A3 add esp, 0x04
    if (c.edi == 0) {  // 005AF4A8 jnz 0x005AF4AF
        c.edi = 0x922E94u;  // 005AF4AA mov edi, 0x922E94
    }
    Push(c, 0xCE67DD8u);  // 005AF4AF push 0xCE67DD8
    c.ecx = c.edi;  // 005AF4B4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AF4BB);  // 005AF4B6 call 0x0011DB70
    c.ebp = c.eax;  // 005AF4BB mov ebp, eax
    if (c.ebp == 0) {  // 005AF4BF jnz 0x005AF513
        Push(c, c.eax);  // 005AF4C1 push eax
        c.ecx = c.esp + 0x118u;  // 005AF4C2 lea ecx, [esp+0x118]
        CallAt(c, 0x0011D5D0, 0x005AF4CE);  // 005AF4C9 call 0x0011D5D0
        c.ecx = c.esp + 0x5Cu;  // 005AF4CE lea ecx, [esp+0x5C]
        W32(c.esp + 0x38u, c.ecx);  // 005AF4D2 mov [esp+0x38], ecx
        Push(c, c.eax);  // 005AF4D6 push eax
        W8(c.esp + 0x358u, uint8_t(0x25u));  // 005AF4D7 mov byte ptr [esp+0x358], 0x25
        CallAt(c, 0x0011D5E0, 0x005AF4E4);  // 005AF4DF call 0x0011D5E0
        c.edx = R32(c.esp + 0x5Cu);  // 005AF4E4 mov edx, [esp+0x5C]
        Push(c, c.edx);  // 005AF4E8 push edx
        Push(c, 0xCE67DD8u);  // 005AF4E9 push 0xCE67DD8
        c.ecx = c.edi;  // 005AF4EE mov ecx, edi
        W8(c.esp + 0x35Cu, uint8_t(0x24u));  // 005AF4F0 mov byte ptr [esp+0x35C], 0x24
        CallAt(c, 0x0011EA10, 0x005AF4FD);  // 005AF4F8 call 0x0011EA10
        c.ecx = c.esp + 0x114u;  // 005AF4FD lea ecx, [esp+0x114]
        c.ebp = c.eax;  // 005AF504 mov ebp, eax
        W8(c.esp + 0x354u, uint8_t(0x21u));  // 005AF506 mov byte ptr [esp+0x354], 0x21
        CallAt(c, 0x0011D640, 0x005AF513);  // 005AF50E call 0x0011D640
    }
    c.ecx = c.ebp;  // 005AF513 mov ecx, ebp
    CallAt(c, 0x0011D600, 0x005AF51A);  // 005AF515 call 0x0011D600
    Push(c, c.esi);  // 005AF51A push esi
    CallAt(c, 0x0011DB20, 0x005AF520);  // 005AF51B call 0x0011DB20
    c.edi = c.eax;  // 005AF520 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AF522 add esp, 0x04
    if (c.edi == 0) {  // 005AF527 jnz 0x005AF52E
        c.edi = 0x922E94u;  // 005AF529 mov edi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 005AF52E push 0xA6289AC2
    c.ecx = c.edi;  // 005AF533 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AF53A);  // 005AF535 call 0x0011DB70
    if (c.eax == 0) {  // 005AF53C jnz 0x005AF54B
        Push(c, c.eax);  // 005AF53E push eax
        Push(c, 0xA6289AC2u);  // 005AF53F push 0xA6289AC2
        c.ecx = c.edi;  // 005AF544 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AF54B);  // 005AF546 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 005AF54B mov ecx, [esp+0x10]
    W32(c.eax, c.ecx);  // 005AF54F mov [eax], ecx
    Push(c, c.ecx);  // 005AF551 push ecx
    c.eax = c.esp + 0x2E0u;  // 005AF552 lea eax, [esp+0x2E0]
    Push(c, c.eax);  // 005AF559 push eax
    CallAt(c, R32(0x922B20u), 0x005AF560);  // 005AF55A call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AF560 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005AF562 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005AF565 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 005AF568 movss xmm0, dword ptr [esp+0x48]
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 005AF56E movss xmm1, dword ptr [esp+0x44]
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 005AF574 movss xmm2, dword ptr [esp+0x40]
    W32(c.esp + 0xDCu, c.ecx);  // 005AF57A mov [esp+0xDC], ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0xDCu);  // 005AF581 subss xmm2, [esp+0xDC]
    W32(c.esp + 0xE0u, c.edx);  // 005AF58A mov [esp+0xE0], edx
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xE0u);  // 005AF591 subss xmm1, [esp+0xE0]
    W32(c.esp + 0xE4u, c.eax);  // 005AF59A mov [esp+0xE4], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xE4u);  // 005AF5A1 subss xmm0, [esp+0xE4]
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 005AF5AA movss [esp+0x20], xmm2
    c.ecx = R32(c.esp + 0x20u);  // 005AF5B0 mov ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 005AF5B4 movss [esp+0x24], xmm1
    c.edx = R32(c.esp + 0x24u);  // 005AF5BA mov edx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005AF5BE movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 005AF5C4 mov eax, [esp+0x28]
    Push(c, c.esi);  // 005AF5C8 push esi
    W32(c.esp + 0x44u, c.ecx);  // 005AF5C9 mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 005AF5CD mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 005AF5D1 mov [esp+0x4C], eax
    CallAt(c, 0x0011DB20, 0x005AF5DA);  // 005AF5D5 call 0x0011DB20
    c.ebp = c.eax;  // 005AF5DA mov ebp, eax
    c.esp = c.esp + 0xCu;  // 005AF5DC add esp, 0x0C
    if (c.ebp == 0) {  // 005AF5E1 jnz 0x005AF5E8
        c.ebp = 0x922E94u;  // 005AF5E3 mov ebp, 0x922E94
    }
    Push(c, 0xCE67DD8u);  // 005AF5E8 push 0xCE67DD8
    c.ecx = c.ebp;  // 005AF5ED mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x005AF5F4);  // 005AF5EF call 0x0011DB70
    c.edi = c.eax;  // 005AF5F4 mov edi, eax
    if (c.edi == 0) {  // 005AF5F8 jnz 0x005AF64C
        Push(c, c.eax);  // 005AF5FA push eax
        c.ecx = c.esp + 0x1B4u;  // 005AF5FB lea ecx, [esp+0x1B4]
        CallAt(c, 0x0011D5D0, 0x005AF607);  // 005AF602 call 0x0011D5D0
        c.ecx = c.esp + 0x5Cu;  // 005AF607 lea ecx, [esp+0x5C]
        W32(c.esp + 0x34u, c.ecx);  // 005AF60B mov [esp+0x34], ecx
        Push(c, c.eax);  // 005AF60F push eax
        W8(c.esp + 0x354u, uint8_t(0x28u));  // 005AF610 mov byte ptr [esp+0x354], 0x28
        CallAt(c, 0x0011D5E0, 0x005AF61D);  // 005AF618 call 0x0011D5E0
        c.edx = R32(c.esp + 0x5Cu);  // 005AF61D mov edx, [esp+0x5C]
        Push(c, c.edx);  // 005AF621 push edx
        Push(c, 0xCE67DD8u);  // 005AF622 push 0xCE67DD8
        c.ecx = c.ebp;  // 005AF627 mov ecx, ebp
        W8(c.esp + 0x358u, uint8_t(0x27u));  // 005AF629 mov byte ptr [esp+0x358], 0x27
        CallAt(c, 0x0011EA10, 0x005AF636);  // 005AF631 call 0x0011EA10
        c.ecx = c.esp + 0x1B0u;  // 005AF636 lea ecx, [esp+0x1B0]
        c.edi = c.eax;  // 005AF63D mov edi, eax
        W8(c.esp + 0x350u, uint8_t(0x21u));  // 005AF63F mov byte ptr [esp+0x350], 0x21
        CallAt(c, 0x0011D640, 0x005AF64C);  // 005AF647 call 0x0011D640
    }
    Push(c, 0x0u);  // 005AF64C push 0x00
    Push(c, c.edi);  // 005AF64E push edi
    Push(c, c.esi);  // 005AF64F push esi
    CallAt(c, R32(0x922548u), 0x005AF656);  // 005AF650 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005AF656 add esp, 0x0C
    Push(c, 0x82DFEBu);  // 005AF659 push 0x82DFEB
    c.ecx = c.esp + 0x124u;  // 005AF65E lea ecx, [esp+0x124]
    CallAt(c, 0x0011EB50, 0x005AF66A);  // 005AF665 call 0x0011EB50
    c.edi = R32(c.esp + 0x10u);  // 005AF66A mov edi, [esp+0x10]
    Push(c, 0x0u);  // 005AF66E push 0x00
    c.ecx = c.esp + 0x4Cu;  // 005AF670 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005AF674 push ecx
    c.edx = c.esp + 0x40u;  // 005AF675 lea edx, [esp+0x40]
    Push(c, c.edx);  // 005AF679 push edx
    Push(c, c.eax);  // 005AF67A push eax
    Push(c, c.edi);  // 005AF67B push edi
    Push(c, c.esi);  // 005AF67C push esi
    W8(c.esp + 0x368u, uint8_t(0x2Au));  // 005AF67D mov byte ptr [esp+0x368], 0x2A
    CallAt(c, R32(0x9224F4u), 0x005AF68B);  // 005AF685 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005AF68B add esp, 0x18
    c.ecx = c.esp + 0x120u;  // 005AF68E lea ecx, [esp+0x120]
    W8(c.esp + 0x350u, uint8_t(0x21u));  // 005AF695 mov byte ptr [esp+0x350], 0x21
    CallAt(c, 0x0011D640, 0x005AF6A2);  // 005AF69D call 0x0011D640
    Push(c, 0xCu);  // 005AF6A2 push 0x0C
    CallAt(c, R32(0x922928u), 0x005AF6AA);  // 005AF6A4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AF6AA add esp, 0x04
    if (c.eax != 0) {  // 005AF6AF jz 0x005AF6C3
        W32(c.eax, 0x7F5BA0u);  // 005AF6B1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x58EBE0u);  // 005AF6B7 mov dword ptr [eax+0x04], 0x58EBE0
        W32(c.eax + 0x8u, c.esi);  // 005AF6BE mov [eax+0x08], esi
        goto loc_005AF6C5;  // 005AF6C1 jmp 0x005AF6C5
    }
    c.eax = 0u;  // 005AF6C3 xor eax, eax
loc_005AF6C5:
    Push(c, 0x0u);  // 005AF6C5 push 0x00
    Push(c, c.eax);  // 005AF6C7 push eax
    Push(c, c.esi);  // 005AF6C8 push esi
    Push(c, 0x0u);  // 005AF6C9 push 0x00
    Push(c, 0x0u);  // 005AF6CB push 0x00
    Push(c, 0x0u);  // 005AF6CD push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AF6D5);  // 005AF6CF call [0x0092216C]
    Push(c, c.edi);  // 005AF6D5 push edi
    CallAt(c, 0x0011DB20, 0x005AF6DB);  // 005AF6D6 call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 005AF6DB add esp, 0x1C
    if (c.eax == 0) {  // 005AF6E0 jnz 0x005AF6E7
        c.eax = 0x922E94u;  // 005AF6E2 mov eax, 0x922E94
    }
    Push(c, 0x626BBA27u);  // 005AF6E7 push 0x626BBA27
    c.ecx = c.eax;  // 005AF6EC mov ecx, eax
    CallAt(c, 0x0045CD50, 0x005AF6F3);  // 005AF6EE call 0x0045CD50
    c.edi = c.eax;  // 005AF6F3 mov edi, eax
    if (c.ebx >= R32(c.edi + 0x8u)) {  // 005AF6F8 jb 0x005AF709
        c.eax = c.ebx + 0x4u;  // 005AF6FA lea eax, [ebx+0x04]
        Push(c, c.eax);  // 005AF6FD push eax
        c.eax = c.eax + 0xFFFFFFFDu;  // 005AF6FE add eax, 0xFFFFFFFD
        Push(c, c.eax);  // 005AF701 push eax
        c.ecx = c.edi;  // 005AF702 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005AF709);  // 005AF704 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005AF709 mov eax, [edi]
    c.ecx = c.ebx * 4;  // 005AF70B lea ecx, [ebx*4]
    c.eax = c.eax + c.ecx;  // 005AF712 add eax, ecx
    c.ecx = c.esp + 0x64u;  // 005AF714 lea ecx, [esp+0x64]
    W32(c.eax, c.esi);  // 005AF718 mov [eax], esi
    W8(c.esp + 0x350u, uint8_t(0x1Cu));  // 005AF71A mov byte ptr [esp+0x350], 0x1C
    CallAt(c, 0x0011D640, 0x005AF727);  // 005AF722 call 0x0011D640
    Push(c, 0x11D640u);  // 005AF727 push 0x11D640
    Push(c, 0x4u);  // 005AF72C push 0x04
    Push(c, 0x4u);  // 005AF72E push 0x04
    c.eax = c.esp + 0x1DCu;  // 005AF730 lea eax, [esp+0x1DC]
    Push(c, c.eax);  // 005AF737 push eax
    W8(c.esp + 0x360u, uint8_t(0x18u));  // 005AF738 mov byte ptr [esp+0x360], 0x18
    CallAt(c, 0x001F2399, 0x005AF745);  // 005AF740 call 0x001F2399
    Push(c, 0x11D640u);  // 005AF745 push 0x11D640
    Push(c, 0x4u);  // 005AF74A push 0x04
    Push(c, 0x4u);  // 005AF74C push 0x04
    c.ecx = c.esp + 0x1CCu;  // 005AF74E lea ecx, [esp+0x1CC]
    Push(c, c.ecx);  // 005AF755 push ecx
    W8(c.esp + 0x360u, uint8_t(0x0u));  // 005AF756 mov byte ptr [esp+0x360], 0x00
    CallAt(c, 0x001F2399, 0x005AF763);  // 005AF75E call 0x001F2399
    c.ebx = c.ebx + 1u;  // 005AF763 inc ebx
    c.eax = 0u;  // 005AF764 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x4u)) ? 1u : 0u);  // 005AF769 setl al
    if (c.eax != 0) goto loc_005AEF92;  // 005AF76E jnz 0x005AEF92
    c.ebx = R32(c.esp + 0x44u);  // 005AF774 mov ebx, [esp+0x44]
    ua = c.ebx;
    c.esi = R32(c.esp + 0x10u);  // 005AF77A mov esi, [esp+0x10]
    if (ua == 0) {  // 005AF77E jnz 0x005AF7AE
        c.edx = c.esp + 0x2F4u;  // 005AF780 lea edx, [esp+0x2F4]
        Push(c, c.esi);  // 005AF787 push esi
        Push(c, c.edx);  // 005AF788 push edx
        CallAt(c, R32(0x922B20u), 0x005AF78F);  // 005AF789 call [0x00922B20]
        c.edi = R32(0x921E54u);  // 005AF78F mov edi, [0x00921E54]
        c.ecx = R32(c.eax);  // 005AF795 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 005AF797 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 005AF79A mov eax, [eax+0x08]
        c.esp = c.esp + 0x8u;  // 005AF79D add esp, 0x08
        c.edi = c.edi + 0xB44u;  // 005AF7A0 add edi, 0xB44
        W32(c.edi, c.ecx);  // 005AF7A6 mov [edi], ecx
        W32(c.edi + 0x4u, c.edx);  // 005AF7A8 mov [edi+0x04], edx
        W32(c.edi + 0x8u, c.eax);  // 005AF7AB mov [edi+0x08], eax
    }
    c.eax = R32(0x921E54u);  // 005AF7AE mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005AF7B5 jz 0x005AF7BC
        c.eax = c.eax + 0x4u;  // 005AF7B7 add eax, 0x04
        goto loc_005AF7BE;  // 005AF7BA jmp 0x005AF7BE
    }
    c.eax = 0u;  // 005AF7BC xor eax, eax
loc_005AF7BE:
    c.edi = R32(c.eax);  // 005AF7BE mov edi, [eax]
    Push(c, 0x10u);  // 005AF7C0 push 0x10
    CallAt(c, R32(0x922928u), 0x005AF7C8);  // 005AF7C2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AF7C8 add esp, 0x04
    if (c.eax != 0) {  // 005AF7CD jz 0x005AF7E4
        W32(c.eax, 0x7F4A28u);  // 005AF7CF mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5A9930u);  // 005AF7D5 mov dword ptr [eax+0x04], 0x5A9930
        W32(c.eax + 0x8u, c.edi);  // 005AF7DC mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005AF7DF mov [eax+0x0C], esi
        goto loc_005AF7E6;  // 005AF7E2 jmp 0x005AF7E6
    }
    c.eax = 0u;  // 005AF7E4 xor eax, eax
loc_005AF7E6:
    Push(c, 0x0u);  // 005AF7E6 push 0x00
    Push(c, c.eax);  // 005AF7E8 push eax
    Push(c, c.edi);  // 005AF7E9 push edi
    Push(c, 0x0u);  // 005AF7EA push 0x00
    Push(c, 0x0u);  // 005AF7EC push 0x00
    Push(c, 0x0u);  // 005AF7EE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AF7F6);  // 005AF7F0 call [0x0092216C]
    Push(c, 0xF3DDDu);  // 005AF7F6 push 0xF3DDD
    Push(c, c.esi);  // 005AF7FB push esi
    CallAt(c, R32(0x922B94u), 0x005AF802);  // 005AF7FC call [0x00922B94]
    c.esp = c.esp + 0x20u;  // 005AF802 add esp, 0x20
    Push(c, 0x83AB98u);  // 005AF805 push 0x83AB98
    c.ecx = c.esp + 0x184u;  // 005AF80A lea ecx, [esp+0x184]
    CallAt(c, 0x0011EB50, 0x005AF816);  // 005AF811 call 0x0011EB50
    c.edi = c.eax;  // 005AF816 mov edi, eax
    c.eax = c.esp + 0x30Cu;  // 005AF818 lea eax, [esp+0x30C]
    Push(c, c.esi);  // 005AF81F push esi
    Push(c, c.eax);  // 005AF820 push eax
    W8(c.esp + 0x358u, uint8_t(0x2Bu));  // 005AF821 mov byte ptr [esp+0x358], 0x2B
    CallAt(c, R32(0x922B20u), 0x005AF82F);  // 005AF829 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AF82F mov ecx, [eax]
    W32(c.esp + 0x200u, c.ecx);  // 005AF831 mov [esp+0x200], ecx
    c.edx = R32(c.eax + 0x4u);  // 005AF838 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 005AF83B push 0x00
    c.ecx = c.esp + 0x204u;  // 005AF83D lea ecx, [esp+0x204]
    W32(c.esp + 0x208u, c.edx);  // 005AF844 mov [esp+0x208], edx
    c.eax = R32(c.eax + 0x8u);  // 005AF84B mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005AF84E push ecx
    Push(c, c.edi);  // 005AF84F push edi
    W32(c.esp + 0x214u, c.eax);  // 005AF850 mov [esp+0x214], eax
    CallAt(c, R32(0x9222F0u), 0x005AF85D);  // 005AF857 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005AF85D add esp, 0x14
    c.ecx = c.esp + 0x180u;  // 005AF860 lea ecx, [esp+0x180]
    c.ebp = c.eax;  // 005AF867 mov ebp, eax
    W8(c.esp + 0x350u, uint8_t(0x0u));  // 005AF869 mov byte ptr [esp+0x350], 0x00
    CallAt(c, 0x0011D640, 0x005AF876);  // 005AF871 call 0x0011D640
    c.edi = c.ebx + 0x8u;  // 005AF876 lea edi, [ebx+0x08]
    c.ebx = R32(0x921E54u);  // 005AF879 mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xDACu);  // 005AF87F mov eax, [ebx+0xDAC]
    c.ebx = c.ebx + 0xDA4u;  // 005AF885 add ebx, 0xDA4
    if (c.edi >= c.eax) {  // 005AF88D jb 0x005AF89E
        c.eax = c.edi + 0x4u;  // 005AF88F lea eax, [edi+0x04]
        Push(c, c.eax);  // 005AF892 push eax
        c.ecx = c.edi + 0x1u;  // 005AF893 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 005AF896 push ecx
        c.ecx = c.ebx;  // 005AF897 mov ecx, ebx
        CallAt(c, 0x0045C2E0, 0x005AF89E);  // 005AF899 call 0x0045C2E0
    }
    c.edx = R32(c.ebx);  // 005AF89E mov edx, [ebx]
    c.eax = c.edx + c.edi * 4;  // 005AF8A0 lea eax, [edx+edi*4]
    Push(c, 0x0u);  // 005AF8A3 push 0x00
    Push(c, c.eax);  // 005AF8A5 push eax
    Push(c, c.ebp);  // 005AF8A6 push ebp
    CallAt(c, R32(0x922548u), 0x005AF8AD);  // 005AF8A7 call [0x00922548]
    Push(c, c.esi);  // 005AF8AD push esi
    Push(c, c.ebp);  // 005AF8AE push ebp
    CallAt(c, R32(0x9224FCu), 0x005AF8B5);  // 005AF8AF call [0x009224FC]
    Push(c, c.esi);  // 005AF8B5 push esi
    CallAt(c, 0x0011DB20, 0x005AF8BB);  // 005AF8B6 call 0x0011DB20
    c.edi = c.eax;  // 005AF8BB mov edi, eax
    c.esp = c.esp + 0x18u;  // 005AF8BD add esp, 0x18
    if (c.edi == 0) {  // 005AF8C2 jnz 0x005AF8C9
        c.edi = 0x922E94u;  // 005AF8C4 mov edi, 0x922E94
    }
    Push(c, 0xB4730057u);  // 005AF8C9 push 0xB4730057
    c.ecx = c.edi;  // 005AF8CE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AF8D5);  // 005AF8D0 call 0x0011DB70
    if (c.eax == 0) {  // 005AF8D7 jnz 0x005AF8E6
        Push(c, c.eax);  // 005AF8D9 push eax
        Push(c, 0xB4730057u);  // 005AF8DA push 0xB4730057
        c.ecx = c.edi;  // 005AF8DF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AF8E6);  // 005AF8E1 call 0x0011EA10
    }
    c.ebx = R32(c.esp + 0x44u);  // 005AF8E6 mov ebx, [esp+0x44]
    ua = c.ebx;
    W32(c.eax, c.ebp);  // 005AF8EC mov [eax], ebp
    if (ua != 0) {  // 005AF8EE jz 0x005AF8F5
        if (c.ebx != 0x3u) goto loc_005AF93C;  // 005AF8F3 jnz 0x005AF93C
    }
    Push(c, c.esi);  // 005AF8F5 push esi
    CallAt(c, 0x0011DB20, 0x005AF8FB);  // 005AF8F6 call 0x0011DB20
    c.edi = c.eax;  // 005AF8FB mov edi, eax
    c.esp = c.esp + 0x4u;  // 005AF8FD add esp, 0x04
    if (c.edi == 0) {  // 005AF902 jnz 0x005AF909
        c.edi = 0x922E94u;  // 005AF904 mov edi, 0x922E94
    }
    Push(c, 0x7827B39Eu);  // 005AF909 push 0x7827B39E
    c.ecx = c.edi;  // 005AF90E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AF915);  // 005AF910 call 0x0011DB70
    if (c.eax == 0) {  // 005AF917 jnz 0x005AF939
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005AF919 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x130u, uint8_t((c.eax & 0xFF)));  // 005AF91E mov byte ptr [esp+0x130], al
        c.ecx = R32(c.esp + 0x130u);  // 005AF925 mov ecx, [esp+0x130]
        Push(c, c.ecx);  // 005AF92C push ecx
        Push(c, 0x7827B39Eu);  // 005AF92D push 0x7827B39E
        c.ecx = c.edi;  // 005AF932 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AF939);  // 005AF934 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 005AF939 mov byte ptr [eax], 0x01
loc_005AF93C:
    Push(c, c.ecx);  // 005AF93C push ecx
    c.eax = c.esp;  // 005AF93D mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005AF93F mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 005AF943 mov [eax], esi
    CallAt(c, 0x005AB7C0, 0x005AF94A);  // 005AF945 call 0x005AB7C0
    Push(c, 0xCu);  // 005AF94A push 0x0C
    CallAt(c, R32(0x922928u), 0x005AF952);  // 005AF94C call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005AF952 add esp, 0x08
    if (c.eax != 0) {  // 005AF957 jz 0x005AF96B
        W32(c.eax, 0x7F5BA0u);  // 005AF959 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56BDA0u);  // 005AF95F mov dword ptr [eax+0x04], 0x56BDA0
        W32(c.eax + 0x8u, c.esi);  // 005AF966 mov [eax+0x08], esi
        goto loc_005AF96D;  // 005AF969 jmp 0x005AF96D
    }
    c.eax = 0u;  // 005AF96B xor eax, eax
loc_005AF96D:
    Push(c, 0x0u);  // 005AF96D push 0x00
    Push(c, c.eax);  // 005AF96F push eax
    Push(c, c.esi);  // 005AF970 push esi
    Push(c, 0x0u);  // 005AF971 push 0x00
    Push(c, 0x0u);  // 005AF973 push 0x00
    Push(c, 0x0u);  // 005AF975 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AF97D);  // 005AF977 call [0x0092216C]
    Push(c, 0xCu);  // 005AF97D push 0x0C
    CallAt(c, R32(0x922928u), 0x005AF985);  // 005AF97F call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005AF985 add esp, 0x1C
    if (c.eax != 0) {  // 005AF98A jz 0x005AF99E
        W32(c.eax, 0x7F5BA0u);  // 005AF98C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56BFE0u);  // 005AF992 mov dword ptr [eax+0x04], 0x56BFE0
        W32(c.eax + 0x8u, c.esi);  // 005AF999 mov [eax+0x08], esi
        goto loc_005AF9A0;  // 005AF99C jmp 0x005AF9A0
    }
    c.eax = 0u;  // 005AF99E xor eax, eax
loc_005AF9A0:
    Push(c, 0x0u);  // 005AF9A0 push 0x00
    Push(c, c.eax);  // 005AF9A2 push eax
    Push(c, c.esi);  // 005AF9A3 push esi
    Push(c, 0x0u);  // 005AF9A4 push 0x00
    Push(c, 0x0u);  // 005AF9A6 push 0x00
    Push(c, 0x0u);  // 005AF9A8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AF9B0);  // 005AF9AA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005AF9B0 add esp, 0x18
    c.ebx = c.ebx + 1u;  // 005AF9B3 inc ebx
    c.eax = 0u;  // 005AF9B4 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x5u)) ? 1u : 0u);  // 005AF9B9 setl al
    W32(c.esp + 0x44u, c.ebx);  // 005AF9BC mov [esp+0x44], ebx
    if (c.eax != 0) goto loc_005ADC70;  // 005AF9C2 jnz 0x005ADC70
    c.eax = R32(0x921E54u);  // 005AF9C8 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005AF9CF jz 0x005AF9D6
        c.eax = c.eax + 0x4u;  // 005AF9D1 add eax, 0x04
        goto loc_005AF9D8;  // 005AF9D4 jmp 0x005AF9D8
    }
    c.eax = 0u;  // 005AF9D6 xor eax, eax
loc_005AF9D8:
    c.esi = R32(c.eax);  // 005AF9D8 mov esi, [eax]
    Push(c, 0xCu);  // 005AF9DA push 0x0C
    CallAt(c, R32(0x922928u), 0x005AF9E2);  // 005AF9DC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AF9E2 add esp, 0x04
    if (c.eax != 0) {  // 005AF9E7 jz 0x005AF9FB
        W32(c.eax, 0x7F5BA0u);  // 005AF9E9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x567510u);  // 005AF9EF mov dword ptr [eax+0x04], 0x567510
        W32(c.eax + 0x8u, c.esi);  // 005AF9F6 mov [eax+0x08], esi
        goto loc_005AF9FD;  // 005AF9F9 jmp 0x005AF9FD
    }
    c.eax = 0u;  // 005AF9FB xor eax, eax
loc_005AF9FD:
    Push(c, 0x0u);  // 005AF9FD push 0x00
    Push(c, c.eax);  // 005AF9FF push eax
    Push(c, c.esi);  // 005AFA00 push esi
    Push(c, 0x0u);  // 005AFA01 push 0x00
    Push(c, 0x0u);  // 005AFA03 push 0x00
    Push(c, 0x0u);  // 005AFA05 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AFA0D);  // 005AFA07 call [0x0092216C]
    Push(c, 0x8342CCu);  // 005AFA0D push 0x8342CC
    Push(c, 0x839384u);  // 005AFA12 push 0x839384
    CallAt(c, R32(0x9222E4u), 0x005AFA1D);  // 005AFA17 call [0x009222E4]
    Push(c, 0x83B5E0u);  // 005AFA1D push 0x83B5E0
    Push(c, 0x8083A8u);  // 005AFA22 push 0x8083A8
    CallAt(c, R32(0x9222E4u), 0x005AFA2D);  // 005AFA27 call [0x009222E4]
    Push(c, 0x839704u);  // 005AFA2D push 0x839704
    Push(c, 0x83935Cu);  // 005AFA32 push 0x83935C
    CallAt(c, R32(0x9222E4u), 0x005AFA3D);  // 005AFA37 call [0x009222E4]
    Push(c, 0x832FE0u);  // 005AFA3D push 0x832FE0
    Push(c, 0x839344u);  // 005AFA42 push 0x839344
    CallAt(c, R32(0x9222E4u), 0x005AFA4D);  // 005AFA47 call [0x009222E4]
    c.eax = R32(c.esp + 0x5Cu);  // 005AFA4D mov eax, [esp+0x5C]
    c.esp = c.esp + 0x38u;  // 005AFA51 add esp, 0x38
    ua = c.eax;
    W32(c.esp + 0x350u, 0xFFFFFFFFu);  // 005AFA56 mov dword ptr [esp+0x350], 0xFFFFFFFF
    if (ua != 0) {  // 005AFA61 jz 0x005AFA6C
        Push(c, c.eax);  // 005AFA63 push eax
        CallAt(c, 0x002F5E10, 0x005AFA69);  // 005AFA64 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005AFA69 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x348u);  // 005AFA6C mov ecx, [esp+0x348]
    c.edi = Pop(c);  // 005AFA73 pop edi
    c.esi = Pop(c);  // 005AFA74 pop esi
    c.ebp = Pop(c);  // 005AFA75 pop ebp
    W32(c.fs_base, c.ecx);  // 005AFA76 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005AFA7D pop ebx
    c.esp = c.esp + 0x344u;  // 005AFA7E add esp, 0x344
    return Ret(c);  // 005AFA84 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0057D520) { decomp::BroLvl_liberator_SetupShipsAndTurrets(ctx); }
DECOMP_FUNC(0057D8AD) { decomp::BroLvl_liberator_SetupShipsAndTurretsTail(ctx); }
DECOMP_FUNC(0057F850) { decomp::BroLvl_liberator_SaveStats(ctx); }
DECOMP_FUNC(0058ED20) { decomp::BroLvl_liberator_LookupThreadInfoByHash(ctx); }
DECOMP_FUNC(00595C00) { decomp::BroLvl_liberator_BomberDamageZones(ctx); }
DECOMP_FUNC(005A84DA) { decomp::BroLvl_liberator_SetupBomberCrew(ctx); }
DECOMP_FUNC(005AD710) { decomp::BroLvl_liberator_SetupBomberModels(ctx); }
DECOMP_FUNC(005AEB1D) { decomp::BroLvl_liberator_SetupBomberModelsTail(ctx); }
